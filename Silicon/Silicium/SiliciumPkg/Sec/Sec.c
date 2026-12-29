/**
  Copyright (c) 2011 - 2017, ARM Limited. All rights reserved.
  Copyright (c) 2026, Project Silicium. All rights reserved.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Library/PcdLib.h>
#include <Library/DebugLib.h>
#include <Library/PrePiLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/SerialPortLib.h>
#include <Library/PlatformSecLib.h>
#include <Library/PrePiHobListPointerLib.h>
#include <Library/CacheMaintenanceLib.h>
#include <Library/MemoryMapHelperLib.h>
#include <Library/TimerLib.h>
#include <Library/HobLib.h>

#include "Sec.h"

#ifndef MDEPKG_NDEBUG
STATIC
VOID
ClearFrameBuffer (VOID)
{
  EFI_STATUS                   Status;
  EFI_MEMORY_REGION_DESCRIPTOR FbRegion;

  // Locate Frame Buffer Memory Region
  Status = LocateMemoryRegionByName ("Display Reserved", &FbRegion);
  if (EFI_ERROR (Status)) {
    Status = LocateMemoryRegionByName ("Display_Reserved", &FbRegion);
  }

  // Clear Memory Region
  if (!EFI_ERROR (Status)) {
    ZeroMem ((VOID *)FbRegion.Address, FbRegion.Length);
  }
}

STATIC
VOID
PrintFirmwareDetails (VOID)
{
  // Get System Details
  CHAR8 *SystemManufacturer = FixedPcdGetPtr (PcdSmbiosSystemManufacturer);
  CHAR8 *SystemModel        = FixedPcdGetPtr (PcdSmbiosSystemModel);

  // Get Firmware Details
  CHAR16 *FirmwareVersion   = (CHAR16 *)PcdGetPtr (PcdFirmwareVersionString);
  CHAR8  *FirmwareBuildTime = __TIME__;
  CHAR8  *FirmwareBuildDate = __DATE__;

  // Print Firmware Details
  DEBUG ((EFI_D_WARN, "\n"));
  DEBUG ((EFI_D_WARN, "Project Silicium for %a %a\n",         SystemManufacturer, SystemModel));
  DEBUG ((EFI_D_WARN, "Firmware Version %s Build on %a %a\n", FirmwareVersion, FirmwareBuildDate, FirmwareBuildTime));
  DEBUG ((EFI_D_WARN, "\n"));
}
#endif

STATIC
EFI_STATUS
InitializeMemory (VOID)
{
  EFI_STATUS                    Status;
  EFI_MEMORY_REGION_DESCRIPTOR  UefiMemoryRegion;
  EFI_HOB_HANDOFF_INFO_TABLE   *HobList;

  // Locate DXE Heap Memory Region
  Status = LocateMemoryRegionByName ("DXE Heap", &UefiMemoryRegion);
  if (EFI_ERROR (Status)) {
    Status = LocateMemoryRegionByName ("DXE_Heap", &UefiMemoryRegion);
    if (EFI_ERROR (Status)) {
      DEBUG ((EFI_D_ERROR, "Failed to Locate DXE Heap Memory Region!\n"));
      return EFI_NOT_FOUND;
    }
  }

  // Save UEFI Memory Details
  UINTN UefiMemoryBase = UefiMemoryRegion.Address;
  UINTN UefiMemorySize = UefiMemoryRegion.Length;

  // Initialize HOB List
  HobList = HobConstructor ((VOID *)UefiMemoryBase, UefiMemorySize, (VOID *)UefiMemoryBase, (VOID *)(UefiMemoryBase + UefiMemorySize));
  PrePeiSetHobList (HobList);

  // Initialize MMU & Memory HOBs
  Status = MemoryPeim (UefiMemoryBase, UefiMemorySize);
  if (EFI_ERROR (Status)) {
    return Status;
  }

  // Build Stack HOB
  BuildStackHob (FixedPcdGet64 (PcdCPUCoresStackBase), FixedPcdGet32 (PcdCPUCorePrimaryStackSize));

  return EFI_SUCCESS;
}

STATIC
VOID
SecMain (VOID)
{
  EFI_STATUS Status;

  // Do Platform Specific Initialization
  PlatformInitialize ();

#ifndef MDEPKG_NDEBUG
  // Initialize Serial Port
  Status = SerialPortInitialize ();
  if (EFI_ERROR (Status)) {
    return;
  }

  // Clear Frame Buffer
  ClearFrameBuffer ();

  // Print Firmware Details
  PrintFirmwareDetails ();
#endif

  // Initialize Memory
  Status = InitializeMemory ();
  if (EFI_ERROR (Status)) {
    return;
  }

  // Build CPU HOB
  BuildCpuHob (ArmGetPhysicalAddressBits (), PcdGet8 (PcdPrePiCpuIoSize));

  // Initialize Platform HOBs
  Status = PlatformPeim ();
  if (EFI_ERROR (Status)) {
    return;
  }

  // Set Default Boot Mode
  SetBootMode (BOOT_WITH_DEFAULT_SETTINGS);

  // Run Library Constructors
  ProcessLibraryConstructorList ();

  // Decompress First FV
  Status = DecompressFirstFv ();
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_ERROR, "Failed to Decompress First FV! Status = %r\n", Status));
    return;
  }

  // Load DXE Core
  Status = LoadDxeCoreFromFv (NULL, 0);
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_ERROR, "Failed to Load DXE Core! Status = %r\n", Status));
  }
}

VOID
SecEntry (VOID)
{
  // Verify Exception Vector Table
  ASSERT (((UINTN)SecVectorTable & ARM_VECTOR_TABLE_ALIGNMENT) == 0);

  // Enable new Exception Vector Table
  ArmWriteVBar ((UINTN)SecVectorTable);

  // Invalidate Stack & UEFI FD D-Cache
  InvalidateDataCacheRange ((VOID *)FixedPcdGet64 (PcdCPUCoresStackBase), FixedPcdGet32 (PcdCPUCorePrimaryStackSize));
  InvalidateDataCacheRange ((VOID *)FixedPcdGet64 (PcdFdBaseAddress),     FixedPcdGet32 (PcdFdSize));

  // Enter Main SEC Function
  SecMain ();
}
