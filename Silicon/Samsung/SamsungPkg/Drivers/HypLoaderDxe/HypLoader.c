/**
  Copyright (c) 2014, Samsung Electronics Co., Ltd.
  Copyright (c) 2026, Project Silicium.

  This program is free software; you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation; either version 2 of the License, or
  (at your option) any later version.

  This program is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.
**/

#include <Library/DebugLib.h>
#include <Library/DxeServicesLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/CacheMaintenanceLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/ArmSmcLib.h>

#include <AArch64/AArch64.h>

#include "HypLoader.h"

//
// HYP Memory Region
//
STATIC EFI_PHYSICAL_ADDRESS HypRegionBase   = 0;
STATIC UINTN                HypRegionLength = 0;

STATIC
EFI_STATUS
StartHyp (VOID)
{
  ARM_SMC_ARGS Vmm = {0};

  // Set VMM Arguments
  Vmm.Arg0 = VMM_CALL_MAGIC_64;
  Vmm.Arg1 = (UINTN)HypRegionBase;
  Vmm.Arg2 = VMM_STACK_OFFSET;
  Vmm.Arg3 = VMM_MODE_AARCH64;
  Vmm.Arg4 = (UINTN)HypRegionBase;
  Vmm.Arg5 = HypRegionLength;

  // Start Hypervisor
  ArmCallSmc (&Vmm);

  // Verify SMC Return Value
  if (Vmm.Arg0 != 0) {
    DEBUG ((EFI_D_ERROR, "Failed to Start Hypervisor! SMC Return = %d\n", Vmm.Arg0));
    return EFI_ABORTED;
  }

  return EFI_SUCCESS;
}

STATIC
EFI_STATUS
LoadHyp (VOID)
{
  EFI_STATUS  Status;
  UINT8      *Binary;
  UINTN       BinarySize;

  // Get Hypervisor Binary
  Status = GetSectionFromAnyFv (FixedPcdGetPtr (PcdHypFile), EFI_SECTION_RAW, 0, (VOID *)&Binary, &BinarySize);
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_ERROR, "Failed to get SoC Hypervisor Binary!\n"));
    return Status;
  }

  // Set Hypervisor Region Length
  HypRegionLength = EFI_SIZE_TO_PAGES (BinarySize);

  // Allocate Memory
  Status = gBS->AllocatePages (AllocateAnyPages, EfiReservedMemoryType, HypRegionLength, &HypRegionBase);
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_ERROR, "Failed to Allocate Memory for Hypervisor!\n"));
    return Status;
  }

  // Relocate Hypervisor Binary
  CopyMem ((VOID *)(UINTN)HypRegionBase, Binary, BinarySize);

  // Flush Cache
  WriteBackInvalidateDataCacheRange ((VOID *)(UINTN)HypRegionBase, BinarySize);
  InvalidateInstructionCacheRange   ((VOID *)(UINTN)HypRegionBase, BinarySize);

  // Show Progress
  DEBUG ((EFI_D_WARN, "Hypervisor Loaded at 0x%llx (%u KiB)\n", HypRegionBase, BinarySize / SIZE_1KB));

  return EFI_SUCCESS;
}

EFI_STATUS
EFIAPI
HypLoaderEntry (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE *SystemTable)
{
  EFI_STATUS Status;

  // Verify Current Exception Level
  if (ArmReadCurrentEL () == AARCH64_EL2) {
    return EFI_ALREADY_STARTED;
  }

  // Load Hypervisor
  Status = LoadHyp ();
  ASSERT_EFI_ERROR (Status);

  // Start Hypervisor
  Status = StartHyp ();
  ASSERT_EFI_ERROR (Status);

  return EFI_SUCCESS;
}
