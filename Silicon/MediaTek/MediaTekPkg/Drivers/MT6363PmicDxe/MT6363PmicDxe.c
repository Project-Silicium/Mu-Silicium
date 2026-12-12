/* SPDX-License-Identifier: GPL-2.0 */
/* Copyright (c) 2020 MediaTek Inc. */

#include <Library/UefiBootServicesTableLib.h>

#include <Protocol/MtkPmic.h>
#include <Protocol/MtkSpmi.h>

#define MT6363_SPMI_SLAVE_ID  0x04
#define MT6363_TOPSTATUS      0x001E
#define MT6363_PWRKEY_MASK    BIT1
#define MT6363_HOMEKEY_MASK   BIT3

STATIC MTK_SPMI_PROTOCOL *mSpmiProtocol;

STATIC
VOID
EFIAPI
PowerButtonPressed (
  OUT BOOLEAN  *Pressed
  )
{
  EFI_STATUS Status;
  UINT8      State;

  if (Pressed == NULL) {
    return;
  }

  *Pressed = FALSE;
  Status = mSpmiProtocol->Read8 (mSpmiProtocol, MT6363_SPMI_SLAVE_ID, MT6363_TOPSTATUS, &State);
  if (!EFI_ERROR (Status)) {
    *Pressed = (State & MT6363_PWRKEY_MASK) == 0;
  }
}

STATIC
VOID
EFIAPI
HomeButtonPressed (
  OUT BOOLEAN  *Pressed
  )
{
  EFI_STATUS Status;
  UINT8      State;

  if (Pressed == NULL) {
    return;
  }

  *Pressed = FALSE;
  Status = mSpmiProtocol->Read8 (mSpmiProtocol, MT6363_SPMI_SLAVE_ID, MT6363_TOPSTATUS, &State);
  if (!EFI_ERROR (Status)) {
    *Pressed = (State & MT6363_HOMEKEY_MASK) == 0;
  }
}

STATIC
EFI_STATUS
EFIAPI
RegulatorSetEnable (
  IN CONST CHAR8  *Name,
  IN BOOLEAN       Enable
  )
{
  return EFI_UNSUPPORTED;
}

STATIC
EFI_STATUS
EFIAPI
RegulatorIsEnabled (
  IN  CONST CHAR8  *Name,
  OUT BOOLEAN      *Enabled
  )
{
  return EFI_UNSUPPORTED;
}

STATIC
EFI_STATUS
EFIAPI
RegulatorSetVoltage (
  IN CONST CHAR8  *Name,
  IN UINT32        Voltage
  )
{
  return EFI_UNSUPPORTED;
}

STATIC
EFI_STATUS
EFIAPI
RegulatorGetVoltage (
  IN  CONST CHAR8  *Name,
  OUT UINT32       *Voltage
  )
{
  return EFI_UNSUPPORTED;
}

STATIC MTK_PMIC_PROTOCOL mPmicProtocol = {
  PowerButtonPressed,
  HomeButtonPressed,
  RegulatorSetEnable,
  RegulatorIsEnabled,
  RegulatorSetVoltage,
  RegulatorGetVoltage
};

EFI_STATUS
EFIAPI
InitPmic (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
  EFI_STATUS Status;

  Status = gBS->LocateProtocol (&gMediaTekSpmiProtocolGuid, NULL, (VOID **)&mSpmiProtocol);
  if (EFI_ERROR (Status)) {
    return Status;
  }

  return gBS->InstallMultipleProtocolInterfaces (
               &ImageHandle,
               &gMediaTekPmicProtocolGuid,
               &mPmicProtocol,
               NULL
               );
}
