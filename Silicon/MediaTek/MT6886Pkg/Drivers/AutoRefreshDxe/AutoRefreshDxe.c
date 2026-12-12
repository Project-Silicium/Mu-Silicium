/* SPDX-License-Identifier: GPL-2.0 */
/* Copyright (c) 2020 MediaTek Inc. */

#include <Library/ArmSmcLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/CacheMaintenanceLib.h>
#include <Library/DebugLib.h>
#include <Library/IoLib.h>
#include <Library/MemoryMapHelperLib.h>
#include <Library/TimerLib.h>
#include <Library/UefiBootServicesTableLib.h>

#include <Protocol/MtkClock.h>

#include "AutoRefreshDxe.h"
#include "DsiRegisters.h"
#include "GceRegisters.h"
#include "MmInfraRegisters.h"
#include "MmuRegisters.h"
#include "MutexRegisters.h"
#include "OvlRegisters.h"
#include "SmiRegisters.h"

STATIC
UINT32
TranslatedPorts (
  IN UINTN  Larb,
  IN UINT32 Count)
{
  UINT32 Mask = 0;

  for (UINT32 Port = 0; Port < Count; Port++) {
    if ((MmioRead32 (Larb + LARB_NONSEC_CON (Port)) & LARB_MMU_EN) != 0) {
      Mask |= 1 << Port;
    }
  }

  return Mask;
}

STATIC
EFI_STATUS
CheckScanout (IN UINTN FrameBuffer)
{
  EFI_MEMORY_REGION_DESCRIPTOR Ovl;
  EFI_MEMORY_REGION_DESCRIPTOR Larb0;
  EFI_MEMORY_REGION_DESCRIPTOR Larb1;
  EFI_STATUS                   Status;
  UINT64                       Scanout;
  UINT32                       Ports0;
  UINT32                       Ports1;

  if (EFI_ERROR (Status = LocateMemoryRegionByName ("Display OVL", &Ovl)) ||
      EFI_ERROR (Status = LocateMemoryRegionByName ("SMI Larb 0", &Larb0)) ||
      EFI_ERROR (Status = LocateMemoryRegionByName ("SMI Larb 1", &Larb1))) {
    return Status;
  }

  Scanout  = MmioRead32 (Ovl.Address + OVL_L0_ADDR);
  Scanout |= LShiftU64 (MmioRead32 (Ovl.Address + OVL_L0_ADDR_MSB) & OVL_L0_ADDR_MSB_MASK, 32);
  Ports0   = TranslatedPorts (Larb0.Address, LARB0_PORTS);
  Ports1   = TranslatedPorts (Larb1.Address, LARB1_PORTS);

  if ((Scanout != FrameBuffer) &&
      (((Ports0 & (1 << LARB0_OVL1_2L)) != 0) || ((Ports1 & (1 << LARB1_OVL1_2L)) != 0))) {
    DEBUG ((DEBUG_ERROR, "Scanout is remapped by the bootloader table\n"));
    return EFI_UNSUPPORTED;
  }

  return EFI_SUCCESS;
}

STATIC EFI_STATUS
ResetDisplayThread (IN UINTN Thread)
{
  MmioWrite32 (Thread + GCE_THR_RESET, BIT0);
  for (UINTN Retry = 0; Retry < 100; Retry++) {
    if ((MmioRead32 (Thread + GCE_THR_RESET) & BIT0) == 0) {
      return EFI_SUCCESS;
    }

    MicroSecondDelay (1);
  }

  return EFI_TIMEOUT;
}

STATIC VOID
PrepareCommands (
  IN UINTN  Thread,
  IN UINT32 Pc,
  IN UINT32 Count)
{
  MmioWrite32 (Thread + GCE_THR_IRQ_ENABLE, 0);
  MmioWrite32 (Thread + GCE_THR_IRQ_STATUS, 0);
  MmioWrite32 (Thread + GCE_THR_SUSPEND, 0);
  MmioWrite32 (Thread + GCE_THR_INST_CYCLES, 0);
  MmioWrite32 (Thread + GCE_THR_CFG, GCE_DISPLAY_PRIORITY);
  MmioWrite32 (Thread + GCE_THR_SPR0, 0);
  MmioWrite32 (Thread + GCE_THR_END, Pc + Count);
  MmioWrite32 (Thread + GCE_THR_PC, Pc);
}

STATIC
VOID
RunCommands (
  IN UINTN  Thread,
  IN UINT32 Pc,
  IN UINT32 Count)
{
  PrepareCommands (Thread, Pc, Count);
  MemoryFence ();
  MmioWrite32 (Thread + GCE_THR_ENABLE, BIT0);
}

STATIC
EFI_STATUS
RunDisplayLoop (
  IN UINTN             Gce,
  IN UINTN             Dsi,
  IN GCE_DISPLAY_LOOP *Loop,
  IN BOOLEAN           UseTe)
{
  UINTN      Thread = Gce + GCE_DISPLAY_THREAD;
  UINT32     Pc     = (UINT32)((UINTN)Loop->Commands >> GCE_PC_SHIFT);
  UINT32     Wait;
  UINT32     Offset;
  UINT32     Irq;
  EFI_STATUS Status;

  CONST UINT64 Program[] = {
    GCE_CLEAR (GCE_DSI0_TE),
    UseTe ? GCE_WAIT_CLEAR (GCE_DSI0_TE) : GCE_CLEAR (GCE_DSI0_TE),
    GCE_MASK (DSI_BUSY),
    GCE_POLL_ZERO (GCE_DSI0 + DSI_INTSTA),
    GCE_CLEAR (GCE_DSI0_FRAME_DONE),
    GCE_WRITE (GCE_MUTEX + DISP_REG_MUTEX_EN (0), MUTEX_ENABLE),
    GCE_WRITE (GCE_DSI0 + DSI_CMDQ0, DSI_WRITE_MEMORY_START),
    GCE_WRITE (GCE_DSI0 + DSI_CMDQ_SIZE, CMDQ_SIZE_SEL | 1),
    GCE_WRITE (GCE_DSI0 + DSI_START, 0),
    GCE_WRITE (GCE_DSI0 + DSI_START, DSI_START_EN),
    GCE_WAIT_CLEAR (GCE_DSI0_FRAME_DONE),
    GCE_ADD_SPR0 (1),
    GCE_JUMP_ABS (Pc)
  };

  CopyMem (Loop->Commands, Program, sizeof (Program));
  WriteBackInvalidateDataCacheRange (Loop->Commands, sizeof (Program));
  RunCommands (Thread, Pc, ARRAY_SIZE (Program));

  for (UINTN Retry = 0; Retry < 150; Retry++) {
    MicroSecondDelay (1000);
    Irq = MmioRead32 (Thread + GCE_THR_IRQ_STATUS);
    if ((Irq & GCE_IRQ_ERROR) != 0) {
      break;
    }

    if (MmioRead32 (Thread + GCE_THR_SPR0) >= 2) {
      return EFI_SUCCESS;
    }
  }

  Offset = MmioRead32 (Thread + GCE_THR_PC) - Pc;
  Wait   = MmioRead32 (Thread + GCE_THR_WAIT_TOKEN);
  Status = ResetDisplayThread (Thread);
  MmioWrite32 (Thread + GCE_THR_ENABLE, 0);
  DEBUG ((EFI_D_ERROR, "GCE-D3 te=%u stalled at instruction %u wait=%x irq=%x dsi=%x reset=%r\n",
          UseTe, Offset, Wait, Irq, MmioRead32 (Dsi + DSI_INTSTA), Status));

  return (Irq & GCE_IRQ_ERROR) ? EFI_DEVICE_ERROR : EFI_TIMEOUT;
}

STATIC
EFI_STATUS
WaitDsiIdle (IN UINTN Dsi)
{
  for (UINTN Retry = 0; Retry < 500; Retry++) {
    if ((MmioRead32 (Dsi + DSI_INTSTA) & DSI_BUSY) == 0) {
      return EFI_SUCCESS;
    }

    MicroSecondDelay (100);
  }

  return EFI_NOT_READY;
}

STATIC EFI_STATUS
EnableGceClocks (VOID)
{
  STATIC CONST CHAR8 *Names[] = { "mminfra_gce_d", "mminfra_gce_m", "mminfra_gce_26m" };
  MTK_CLOCK_PROTOCOL *Clock;
  EFI_STATUS          Status;
  BOOLEAN             Enabled;
  UINT32              Id;

  Status = gBS->LocateProtocol (&gMediaTekClockProtocolGuid, NULL, (VOID **)&Clock);
  if (EFI_ERROR (Status)) {
    return Status;
  }

  for (UINTN Index = 0; Index < ARRAY_SIZE (Names); Index++) {
    Status = Clock->GetId (Names[Index], &Id);
    if (EFI_ERROR (Status)) {
      return Status;
    }

    Status = Clock->SetEnable (Id, TRUE);
    if (EFI_ERROR (Status)) {
      return Status;
    }

    Status = Clock->IsEnabled (Id, &Enabled);
    if (EFI_ERROR (Status) || !Enabled) {
      return EFI_DEVICE_ERROR;
    }
  }

  return EFI_SUCCESS;
}

STATIC
EFI_STATUS
StartDisplayLoop (
  IN UINTN                               Gce,
  IN UINTN                               Dsi,
  IN UINTN                               Mmu,
  IN CONST EFI_MEMORY_REGION_DESCRIPTOR *FrameBuffer,
  IN GCE_DISPLAY_LOOP                   *Loop)
{
  UINTN          Thread = Gce + GCE_DISPLAY_THREAD;
  UINT32         Slots;
  UINT32         Bus;
  UINT32         Control;
  UINT32         TxRx;
  EFI_STATUS     Status;
  ARM_SMC_ARGS   Args = { 0 };

  if ((MmioRead32 (Dsi + DSI_MODE_CTRL) & DSI_MODE_MASK) != 0) {
    return EFI_UNSUPPORTED;
  }

  if (MmioRead32 (Gce + GCE_LOADED_THREADS) != 0) {
    return EFI_NOT_READY;
  }

  Status = CheckScanout (FrameBuffer->Address);
  if (EFI_ERROR (Status)) {
    return Status;
  }

  Args.Arg0 = MTK_SIP_CMDQ_CONTROL;
  Args.Arg1 = CMDQ_MMINFRA_CMD;
  Args.Arg2 = MMINFRA_INIT;
  Args.Arg3 = 0;
  ArmCallSmc (&Args);

  Args.Arg0 = MTK_SIP_CMDQ_CONTROL;
  Args.Arg1 = CMDQ_MMINFRA_CMD;
  Args.Arg2 = MMINFRA_RFIFO_INIT;
  Args.Arg3 = 0;
  ArmCallSmc (&Args);

  Control = MmioRead32 (Gce + GCE_GCTL_VALUE);
  Bus     = MmioRead32 (Gce + GCE_BUS_GCTL);
  Slots   = MmioRead32 (Gce + GCE_SLOT_CYCLES);
  TxRx    = MmioRead32 (Dsi + DSI_TXRX_CTRL);
  MmioWrite32 (Gce + GCE_GCTL_VALUE, Control | GCE_APSRC_REQUEST);
  MmioWrite32 (Gce + GCE_BUS_GCTL, Bus | GCE_ULTRA_EN);
  MmioWrite32 (Gce + GCE_SLOT_CYCLES, GCE_ACTIVE_SLOT_CYCLES);

  Status = ResetDisplayThread (Thread);
  if (EFI_ERROR (Status)) {
    goto RestoreBus;
  }

  Status = WaitDsiIdle (Dsi);
  if (EFI_ERROR (Status)) {
    goto RestoreBus;
  }

  InitDisplayMmu (Mmu, Loop);

  Args.Arg0 = MTK_SIP_IOMMU_CONTROL;
  Args.Arg1 = IOMMU_SECURE_BANK_INIT;
  Args.Arg2 = 0;
  Args.Arg3 = 0;
  ArmCallSmc (&Args);

  if (Args.Arg0 != 0) {
    DEBUG ((DEBUG_ERROR, "M4U secure bank init failed (%lx)\n", Args.Arg0));
    Status = EFI_DEVICE_ERROR;
  } else {
    Status = InstallDisplayTable (Mmu, Loop, FrameBuffer->Address, FrameBuffer->Length);
  }

  MmioWrite32 (Mmu + DISP_MMU_INT_CONTROL0, 0);
  MmioWrite32 (Mmu + DISP_MMU_INT_MAIN_CONTROL, 0);

  if (EFI_ERROR (Status)) {
    goto RestoreBus;
  }

  MmioOr32 (Dsi + DSI_SHADOW_DEBUG, DSI_BYPASS_SHADOW | DSI_READ_WORKING);
  MmioAnd32 (Dsi + DSI_CON_CTRL, ~DSI_CM_MODE_WAIT_DATA_EVERY_LINE_EN);
  MmioOr32 (Dsi + DSI_CMD_TYPE1_HS, CMD_HS_HFP_BLANKING_HS_EN);
  MmioWrite32 (Dsi + DSI_TXRX_CTRL, TxRx | DSI_EXT_TE_EN | DSI_HSTX_CKLP_EN);

  Status = RunDisplayLoop (Gce, Dsi, Loop, TRUE);
  if (Status == EFI_TIMEOUT) {
    // No tearing signal.
    MmioWrite32 (Dsi + DSI_TXRX_CTRL, TxRx);
    Status = WaitDsiIdle (Dsi);
    if (!EFI_ERROR (Status)) {
      Status = RunDisplayLoop (Gce, Dsi, Loop, FALSE);
    }
  }

  if (!EFI_ERROR (Status)) {
    return EFI_SUCCESS;
  }

  MmioWrite32 (Dsi + DSI_TXRX_CTRL, TxRx);

RestoreBus:
  MmioWrite32 (Gce + GCE_SLOT_CYCLES, Slots);
  MmioWrite32 (Gce + GCE_BUS_GCTL, Bus);
  MmioWrite32 (Gce + GCE_GCTL_VALUE, Control);
  return Status;
}

EFI_STATUS
EFIAPI
InitAutoRefresh (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE *SystemTable)
{
  EFI_MEMORY_REGION_DESCRIPTOR Gce;
  EFI_MEMORY_REGION_DESCRIPTOR Dsi;
  EFI_MEMORY_REGION_DESCRIPTOR Mmu;
  EFI_MEMORY_REGION_DESCRIPTOR FrameBuffer;
  EFI_MEMORY_REGION_DESCRIPTOR Loop;
  EFI_STATUS                   Status;

  if (EFI_ERROR (Status = LocateMemoryRegionByName ("GCE D", &Gce)) ||
      EFI_ERROR (Status = LocateMemoryRegionByName ("DSI0", &Dsi)) ||
      EFI_ERROR (Status = LocateMemoryRegionByName ("Display IOMMU", &Mmu)) ||
      EFI_ERROR (Status = LocateMemoryRegionByName ("Display Reserved", &FrameBuffer)) ||
      EFI_ERROR (Status = LocateMemoryRegionByName ("GCE Display Loop", &Loop))) {
    goto Finish;
  }

  if (Loop.Length < sizeof (GCE_DISPLAY_LOOP)) {
    Status = EFI_BUFFER_TOO_SMALL;
    goto Finish;
  }

  Status = EnableGceClocks ();
  if (!EFI_ERROR (Status)) {
    Status = StartDisplayLoop (Gce.Address, Dsi.Address, Mmu.Address, &FrameBuffer, (GCE_DISPLAY_LOOP *)Loop.Address);
  }

Finish:
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_ERROR, "GCE-D3 unavailable (%r)\n", Status));
  }

  return Status;
}
