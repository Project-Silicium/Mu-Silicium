/**
  Copyright (c) DuoWoA authors. All rights reserved.
  Copyright (c) Project Silicium. All rights reserved.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Library/BaseLib.h>
#include <Library/DebugLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/PcdLib.h>

#include <Protocol/VariablePolicy.h>

#include <Guid/GlobalVariable.h>
#include <Guid/ImageAuthentication.h>

#include "SecureBootHandler.h"

//
// Global Variables
//
VOID *RegisteredSfsProtocol = NULL;

#if ENABLE_SECUREBOOT == 1
STATIC
EFI_STATUS
SetRuntimeVariable (
  IN       CHAR16   *VariableName,
  IN CONST EFI_GUID *VariableGroupGuid,
  IN CONST VOID     *Data,
  IN CONST UINTN     DataSize)
{
  // Verify Parameters
  if ((Data == NULL) || (DataSize == 0)) {
    return EFI_INVALID_PARAMETER;
  }

  // Set Secure Boot Variable
  return gRT->SetVariable (VariableName, (EFI_GUID *)VariableGroupGuid, EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS, DataSize, (VOID *)Data);
}

STATIC
EFI_STATUS
LockRuntimeVariable (
  IN EDKII_VARIABLE_POLICY_PROTOCOL *VariablePolicy,
  IN CONST CHAR16                   *VariableName,
  IN CONST EFI_GUID                 *VariableGroupGuid)
{
  EFI_STATUS             Status;
  VARIABLE_POLICY_ENTRY *Policy;
  UINT8                 *PolicyBuffer;
  UINTN                  NameSize;
  UINTN                  PolicySize;

  // Get Memory Sizes
  NameSize   = StrSize (VariableName);
  PolicySize = sizeof (VARIABLE_POLICY_ENTRY) + NameSize;

  // Allocate Memory
  PolicyBuffer = AllocateZeroPool (PolicySize);
  if (PolicyBuffer == NULL) {
    return EFI_OUT_OF_RESOURCES;
  }

  // Set Variable Policy Details
  Policy                     = (VARIABLE_POLICY_ENTRY *)PolicyBuffer;
  Policy->Version            = VARIABLE_POLICY_ENTRY_REVISION;
  Policy->Size               = (UINT16)PolicySize;
  Policy->Namespace          = *VariableGroupGuid;
  Policy->MinSize            = 0;
  Policy->MaxSize            = MAX_UINT32;
  Policy->AttributesMustHave = 0;
  Policy->AttributesCantHave = 0;
  Policy->LockPolicyType     = VARIABLE_POLICY_TYPE_LOCK_NOW;
  Policy->OffsetToName       = sizeof (VARIABLE_POLICY_ENTRY);

  // Copy Variable Name
  CopyMem (PolicyBuffer + Policy->OffsetToName, VariableName, NameSize);

  // Register Variable Policy
  Status = VariablePolicy->RegisterVariablePolicy (Policy);

  // Free Buffer
  FreePool (PolicyBuffer);

  return Status;
}

STATIC
EFI_STATUS
SetSecureBootVariables (VOID)
{
  EFI_STATUS Status;

  // Set Default Values
  UINT8 SetupMode      = 0;
  UINT8 SecureBootMode = 1;

  // Set Secure Boot Variables
  Status  = SetRuntimeVariable (EFI_IMAGE_SECURITY_DATABASE,  &gEfiImageSecurityDatabaseGuid, FixedPcdGetPtr (PcdDefaultDb),  FixedPcdGetSize (PcdDefaultDb));
  Status |= SetRuntimeVariable (EFI_IMAGE_SECURITY_DATABASE1, &gEfiImageSecurityDatabaseGuid, FixedPcdGetPtr (PcdDefaultDbx), FixedPcdGetSize (PcdDefaultDbx));
  Status |= SetRuntimeVariable (EFI_KEY_EXCHANGE_KEY_NAME,    &gEfiGlobalVariableGuid,        FixedPcdGetPtr (PcdDefaultKek), FixedPcdGetSize (PcdDefaultKek));
  Status |= SetRuntimeVariable (EFI_PLATFORM_KEY_NAME,        &gEfiGlobalVariableGuid,        FixedPcdGetPtr (PcdDefaultPk),  FixedPcdGetSize (PcdDefaultPk));
  Status |= SetRuntimeVariable (EFI_SETUP_MODE_NAME,          &gEfiGlobalVariableGuid,        &SetupMode,                     sizeof (SetupMode));
  Status |= SetRuntimeVariable (EFI_SECURE_BOOT_MODE_NAME,    &gEfiGlobalVariableGuid,        &SecureBootMode,                sizeof (SecureBootMode));

  // Check for Errors
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_ERROR, "%a: Failed to Set Secure Boot Variables!\n", __FUNCTION__));
    return Status;
  }

  return EFI_SUCCESS;
}

STATIC
EFI_STATUS
LockSecureBootVariables (VOID)
{
  EFI_STATUS                      Status;
  EDKII_VARIABLE_POLICY_PROTOCOL *VariablePolicyProtocol;

  // Locate Variable Policy Protocol
  Status = gBS->LocateProtocol (&gEdkiiVariablePolicyProtocolGuid, NULL, (VOID *)&VariablePolicyProtocol);
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_ERROR, "%a: Failed to Locate Variable Policy Protocol!\n", __FUNCTION__));
    return Status;
  }

  // Lock Secure Boot Variables
  Status  = LockRuntimeVariable (VariablePolicyProtocol, EFI_IMAGE_SECURITY_DATABASE,  &gEfiImageSecurityDatabaseGuid);
  Status |= LockRuntimeVariable (VariablePolicyProtocol, EFI_IMAGE_SECURITY_DATABASE1, &gEfiImageSecurityDatabaseGuid);
  Status |= LockRuntimeVariable (VariablePolicyProtocol, EFI_KEY_EXCHANGE_KEY_NAME,    &gEfiGlobalVariableGuid);
  Status |= LockRuntimeVariable (VariablePolicyProtocol, EFI_PLATFORM_KEY_NAME,        &gEfiGlobalVariableGuid);
  Status |= LockRuntimeVariable (VariablePolicyProtocol, EFI_SETUP_MODE_NAME,          &gEfiGlobalVariableGuid);
  Status |= LockRuntimeVariable (VariablePolicyProtocol, EFI_SECURE_BOOT_MODE_NAME,    &gEfiGlobalVariableGuid);

  // Check for Errors
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_ERROR, "%a: Failed to Lock Secure Boot Variables!\n"));
    return Status;
  }

  return EFI_SUCCESS;
}
#endif

VOID
EFIAPI
SetupSecureBoot (
  IN EFI_EVENT  Event,
  IN VOID      *Context)
{
  EFI_STATUS  Status;
  EFI_EVENT   CallbackEvent;

#if ENABLE_SECUREBOOT == 1
  // Set Secure Boot Variables
  Status = SetSecureBootVariables ();
  ASSERT_EFI_ERROR (Status);

  // Lock Secure Boot Variables
  Status = LockSecureBootVariables ();
  ASSERT_EFI_ERROR (Status);
#endif

  // Create Filesystem Callback Event
  Status = gBS->CreateEvent (EVT_NOTIFY_SIGNAL, TPL_CALLBACK, FileSystemCallback, NULL, &CallbackEvent);
  ASSERT_EFI_ERROR (Status);

  // Register Protocol Notify
  Status = gBS->RegisterProtocolNotify (&gEfiSimpleFileSystemProtocolGuid, CallbackEvent, &RegisteredSfsProtocol);
  ASSERT_EFI_ERROR (Status);

  // Process Already Present File Systems
  if (!EFI_ERROR (Status)) {
    gBS->SignalEvent (CallbackEvent);
  }

  // Close Event
  gBS->CloseEvent (Event);
}

EFI_STATUS
EFIAPI
SecureBootHandlerEntry (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE *SystemTable)
{
  EFI_EVENT EndOfDxeEvent;

  // Create EndOfDxe Event
  return gBS->CreateEventEx (EVT_NOTIFY_SIGNAL, TPL_CALLBACK, SetupSecureBoot, NULL, &gEfiEndOfDxeEventGroupGuid, &EndOfDxeEvent);
}
