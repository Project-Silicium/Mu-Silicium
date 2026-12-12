#include <Library/ArmSmcLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/CacheMaintenanceLib.h>
#include <Library/DebugLib.h>
#include <Library/IoLib.h>
#include <Library/TimerLib.h>

#include "AutoRefreshDxe.h"
#include "MmuRegisters.h"

STATIC
EFI_STATUS
FlushTlb (IN UINTN Mmu)
{
  EFI_STATUS Status = EFI_TIMEOUT;

  MmioWrite32 (Mmu + DISP_MMU_INV_SEL, BIT1 | BIT0);
  MmioWrite32 (Mmu + DISP_MMU_INVALIDATE, DISP_MMU_INVALIDATE_ALL);
  MemoryFence ();

  for (UINTN Retry = 0; Retry < 1000; Retry++) {
    if (MmioRead32 (Mmu + DISP_MMU_CPE_DONE) != 0) {
      Status = EFI_SUCCESS;
      break;
    }

    MicroSecondDelay (1);
  }

  MmioWrite32 (Mmu + DISP_MMU_CPE_DONE, 0);
  return Status;
}

VOID
InitDisplayMmu (
  IN UINTN             Mmu,
  IN GCE_DISPLAY_LOOP *Loop)
{
  ZeroMem (Loop->FaultTarget, sizeof (Loop->FaultTarget));
  MemoryFence ();

  MmioOr32 (Mmu + DISP_MMU_CTRL, DISP_MMU_SYNC_INVALIDATE | DISP_MMU_MONITOR);
  MmioWrite32 (Mmu + DISP_MMU_DCM_DIS, 0);
  MmioAnd32 (Mmu + DISP_MMU_MISC_CTRL, ~(UINT32)DISP_MMU_MISC_CLEAR);
  MmioWrite32 (Mmu + DISP_MMU_INT_CONTROL0, DISP_MMU_L2_FAULTS);
  MmioWrite32 (Mmu + DISP_MMU_INT_MAIN_CONTROL, DISP_MMU_MAIN_FAULTS);
  MmioWrite32 (Mmu + DISP_MMU_IVRP_PADDR, (UINT32)(UINTN)Loop->FaultTarget);
  MemoryFence ();
}

STATIC
EFI_STATUS
ReportMapping (
  IN UINTN Address,
  IN UINTN Length)
{
  ARM_SMC_ARGS Args = { 0 };

  Args.Arg0 = HYP_PMM_TYPE2_INVALIDATE;
  Args.Arg1 = Address & ~(UINTN)EFI_PAGE_MASK;
  Args.Arg2 = (Address + Length - 1) & ~(UINTN)EFI_PAGE_MASK;
  Args.Arg3 = HYP_PMM_MM_TABLE;
  ArmCallSmc (&Args);

  if (Args.Arg0 != 0) {
    DEBUG ((EFI_D_ERROR, "Hyp MMU rejected %lx+%lx (%lx)\n", Address, Length, Args.Arg0));
    return EFI_DEVICE_ERROR;
  }

  return EFI_SUCCESS;
}

EFI_STATUS
InstallDisplayTable (
  IN  UINTN             Mmu,
  IN  GCE_DISPLAY_LOOP *Loop,
  IN  UINTN             FrameBuffer,
  IN  UINTN             FrameBufferLength)
{
  ARM_SMC_ARGS Args = { 0 };
  UINTN        Commands = (UINTN)Loop->Commands;
  UINTN        First    = FrameBuffer & ~(UINTN)SECTION_MASK;
  UINTN        Last     = FrameBuffer + FrameBufferLength;
  EFI_STATUS   Status;

  if ((((UINTN)Loop & (SIZE_64KB - 1)) != 0) ||
      ((UINTN)Loop + sizeof (*Loop) > SIZE_4GB) ||
      (Last > SIZE_4GB) || (FrameBufferLength == 0)) {
    return EFI_UNSUPPORTED;
  }

  Args.Arg0 = HYP_PMM_GET_TYPE2_ENABLED;
  Args.Arg1 = 0;
  Args.Arg2 = 0;
  Args.Arg3 = 0;
  ArmCallSmc (&Args);

  WriteBackInvalidateDataCacheRange (Loop, sizeof (*Loop));
  ZeroMem (Loop->SectionTable, sizeof (Loop->SectionTable));
  ZeroMem (Loop->PageTable, sizeof (Loop->PageTable));
  ZeroMem (Loop->FaultTarget, sizeof (Loop->FaultTarget));

  for (UINTN Address = First; Address < Last; Address += SIZE_1MB) {
    Loop->SectionTable[Address >> SECTION_SHIFT] = (UINT32)Address | PTE_SECTION;
  }

  Loop->SectionTable[Commands >> SECTION_SHIFT] = (UINT32)(UINTN)Loop->PageTable | PTE_TABLE;
  Loop->PageTable[(Commands & SECTION_MASK) >> EFI_PAGE_SHIFT] = (UINT32)Commands | PTE_PAGE;
  MemoryFence ();

  WriteBackInvalidateDataCacheRange (Loop, sizeof (*Loop));
  MemoryFence ();

  MmioWrite32 (Mmu + DISP_MMU_INT_CONTROL0, DISP_MMU_L2_FAULTS | DISP_MMU_FAULT_CLEAR);
  MmioWrite32 (Mmu + DISP_MMU_INT_CONTROL0, DISP_MMU_L2_FAULTS);

  MmioWrite32 (Mmu + DISP_MMU_PT_BASE, (UINT32)(UINTN)Loop->SectionTable);
  MemoryFence ();

  if (Args.Arg0 == 1) {
    Status = ReportMapping (First, ALIGN_VALUE (Last, SIZE_1MB) - First);
    if (!EFI_ERROR (Status)) {
      Status = ReportMapping (Commands, EFI_PAGE_SIZE);
    }

    if (EFI_ERROR (Status)) {
      return Status;
    }
  }

  return FlushTlb (Mmu);
}
