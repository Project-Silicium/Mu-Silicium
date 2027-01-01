/* SPDX-License-Identifier: GPL-2.0 */
/* Copyright (c) 2020 MediaTek Inc. */

#include <Library/DebugLib.h>
#include <Library/IoLib.h>
#include <Library/MemoryMapHelperLib.h>
#include <Library/SpmiImplLib.h>
#include <Library/TimerLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiLib.h>

#include <Protocol/MtkSpmi.h>

#include "SpmiDxe.h"

//
// Global Variables
//
EFI_MEMORY_REGION_DESCRIPTOR  mPmifRegion;
MTK_SPMI_PROTOCOL             mSpmiProtocol;

STATIC
EFI_STATUS
SpmiWaitForState (
  IN UINT32  ExpectedState
  )
{
  UINTN   Spin;
  UINT32  Status;
  UINT32  State;

  for (Spin = 0; Spin < 10000; Spin++) {
    Status = MmioRead32 (mPmifRegion.Address + gSpmiPlatformInfo.RegisterOffset[SpmiSwinfStatus]);
    State = (Status >> PMIF_FSM_SHIFT) & PMIF_FSM_MASK;
    if (State == ExpectedState) {
      return EFI_SUCCESS;
    }

    MicroSecondDelay (10);
  }

  return EFI_TIMEOUT;
}

STATIC
EFI_STATUS
EFIAPI
SpmiRead8 (
  IN  MTK_SPMI_PROTOCOL  *This,
  IN  UINT8               SlaveId,
  IN  UINT16              Address,
  OUT UINT8               *Value
  )
{
  EFI_STATUS  Status;
  UINT32      Command;

  if ((This != &mSpmiProtocol) || (Value == NULL) || (SlaveId > 0x0F)) {
    return EFI_INVALID_PARAMETER;
  }

  Status = SpmiWaitForState (PMIF_FSM_IDLE);
  if (EFI_ERROR (Status)) {
    goto Exit;
  }

  Command = (PMIF_CMD_EXT_REG_LONG << PMIF_CMD_SHIFT) |
            ((UINT32)SlaveId << PMIF_SID_SHIFT) |
            Address;

  MmioWrite32 (mPmifRegion.Address + gSpmiPlatformInfo.RegisterOffset[SpmiSwinfAccess], Command);
  MemoryFence ();

  Status = SpmiWaitForState (PMIF_FSM_WAIT_VLDCLR);
  if (EFI_ERROR (Status)) {
    goto Exit;
  }

  *Value = (UINT8)MmioRead32 (mPmifRegion.Address + gSpmiPlatformInfo.RegisterOffset[SpmiSwinfReadData]);
  MmioWrite32 (mPmifRegion.Address + gSpmiPlatformInfo.RegisterOffset[SpmiSwinfValidClear], 1);
  MemoryFence ();

Exit:
  return Status;
}

STATIC
EFI_STATUS
EFIAPI
SpmiWrite8 (
  IN MTK_SPMI_PROTOCOL  *This,
  IN UINT8               SlaveId,
  IN UINT16              Address,
  IN UINT8               Value
  )
{
  EFI_STATUS  Status;
  UINT32      Command;

  if ((This != &mSpmiProtocol) || (SlaveId > 0x0F)) {
    return EFI_INVALID_PARAMETER;
  }

  Status = SpmiWaitForState (PMIF_FSM_IDLE);
  if (EFI_ERROR (Status)) {
    goto Exit;
  }

  MmioWrite32 (mPmifRegion.Address + gSpmiPlatformInfo.RegisterOffset[SpmiSwinfWriteData], Value);
  Command = (PMIF_CMD_EXT_REG_LONG << PMIF_CMD_SHIFT) |
            PMIF_WRITE_FLAG |
            ((UINT32)SlaveId << PMIF_SID_SHIFT) |
            Address;

  MmioWrite32 (mPmifRegion.Address + gSpmiPlatformInfo.RegisterOffset[SpmiSwinfAccess], Command);
  MemoryFence ();
  Status = SpmiWaitForState (PMIF_FSM_IDLE);

Exit:
  return Status;
}

MTK_SPMI_PROTOCOL mSpmiProtocol = {
  .Read8  = SpmiRead8,
  .Write8 = SpmiWrite8,
};

EFI_STATUS
EFIAPI
SpmiDxeEntryPoint (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
  EFI_STATUS  Status;

  Status = LocateMemoryRegionByName ("SPMI PMIF", &mPmifRegion);
  if (EFI_ERROR (Status)) {
    return Status;
  }

  Status = gBS->InstallMultipleProtocolInterfaces (&ImageHandle, &gMediaTekSpmiProtocolGuid, &mSpmiProtocol, NULL);
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_ERROR, "SpmiDxe: protocol installation failed: %r\n", Status));
  }

  return Status;
}
