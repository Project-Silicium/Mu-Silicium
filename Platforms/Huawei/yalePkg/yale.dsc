##
#  Copyright (c) 2011 - 2022, ARM Limited. All rights reserved.
#  Copyright (c) 2014, Linaro Limited. All rights reserved.
#  Copyright (c) 2015 - 2020, Intel Corporation. All rights reserved.
#  Copyright (c) 2018, Bingxing Wang. All rights reserved.
#  Copyright (c) Microsoft Corporation.
#
#  SPDX-License-Identifier: BSD-2-Clause-Patent
##

################################################################################
#
# Defines Section - statements that will be processed to create a Makefile.
#
################################################################################
[Defines]
  PLATFORM_NAME                  = yale
  PLATFORM_GUID                  = 2E4317CA-88EC-4259-ADDC-88BBA3B395F1
  PLATFORM_VERSION               = 0.1
  DSC_SPECIFICATION              = 0x00010005
  OUTPUT_DIRECTORY               = Build/yalePkg
  SUPPORTED_ARCHITECTURES        = AARCH64
  BUILD_TARGETS                  = RELEASE|DEBUG
  SKUID_IDENTIFIER               = DEFAULT
  FLASH_DEFINITION               = yalePkg/yale.fdf
  USE_CUSTOM_DISPLAY_DRIVER      = 0

!include Hi3680Pkg/Hi3680Pkg.dsc.inc

[PcdsFixedAtBuild]
  gArmTokenSpaceGuid.PcdSystemMemoryBase|0x00000000
  gArmTokenSpaceGuid.PcdSystemMemorySize|0x180000000

  #
  # UEFI Stack
  #
  gArmPlatformTokenSpaceGuid.PcdCPUCoresStackBase|0xBFE00000
  gArmPlatformTokenSpaceGuid.PcdCPUCorePrimaryStackSize|0x40000

  #
  # SMBIOS
  #
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosSystemManufacturer|"HUAWEI"
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosSystemModel|"nova 5T"
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosSystemRetailModel|"yale"
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosSystemRetailSku|"HUAWEI_nova_5T_yale"
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosSystemBoardModel|"HUAWEI nova 5T"

  #
  # Simple Frame Buffer
  #
  gSiliciumPkgTokenSpaceGuid.PcdFrameBufferWidth|1080
  gSiliciumPkgTokenSpaceGuid.PcdFrameBufferHeight|2340
  gSiliciumPkgTokenSpaceGuid.PcdFrameBufferColorDepth|32

[LibraryClasses]
  #
  # Memory Libraries
  #
  MemoryMapLib|yalePkg/Library/MemoryMapLib/MemoryMapLib.inf

[Components]
  #
  # ACPI Tables
  #
  #yale/AcpiTables.inf

  #
  # Input
  #
  # SiliciumPkg/Drivers/KeypadDxe/KeypadDxe.inf
  # SiliciumPkg/Drivers/KeypadDeviceDxe/KeypadDeviceDxe.inf
