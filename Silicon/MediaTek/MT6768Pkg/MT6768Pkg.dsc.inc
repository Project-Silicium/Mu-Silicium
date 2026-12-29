##
#  Copyright (c) 2011 - 2022, ARM Limited. All rights reserved.
#  Copyright (c) 2014, Linaro Limited. All rights reserved.
#  Copyright (c) 2015 - 2020, Intel Corporation. All rights reserved.
#  Copyright (c) 2018, Bingxing Wang. All rights reserved.
#  Copyright (c) 2026, Project Silicium. All rights reserved.
#  Copyright (c) Microsoft Corporation.
#
#  SPDX-License-Identifier: BSD-2-Clause-Patent
##

[Defines]
  #
  # Timer
  #
  USE_PHYSICAL_TIMER                         = 1

!include MediaTekPkg/MediaTekPkg.dsc.inc

[BuildOptions]
  *_*_AARCH64_CC_FLAGS = -march=armv8.2-a+crypto+rcpc

[PcdsFixedAtBuild]
  #
  # ACPI
  #
!if $(SOC_TYPE) == 1
  gEfiMdeModulePkgTokenSpaceGuid.PcdAcpiDefaultOemRevision|0x6769
  gEfiMdeModulePkgTokenSpaceGuid.PcdAcpiDefaultOemTableId|0x205439363736544D
!else
  gEfiMdeModulePkgTokenSpaceGuid.PcdAcpiDefaultOemRevision|0x6768
  gEfiMdeModulePkgTokenSpaceGuid.PcdAcpiDefaultOemTableId|0x202038363736544D
!endif

  #
  # CPU
  #
  gArmPlatformTokenSpaceGuid.PcdClusterCount|2
  gArmPlatformTokenSpaceGuid.PcdCoreCount|8

  #
  # GIC
  #
  gArmTokenSpaceGuid.PcdGicDistributorBase|0xC000000
  gArmTokenSpaceGuid.PcdGicRedistributorsBase|0xC040000

  #
  # SMBIOS
  #
!if $(SOC_TYPE) == 1
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosProcessorModel|"MediaTek (TM) Helio G80 @ 2.00 GHz"
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosProcessorPartNumber|"MT6769T"
!else
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosProcessorModel|"MediaTek (TM) Helio P65 @ 2.00 GHz"
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosProcessorPartNumber|"MT6768"
!endif

[LibraryClasses.AARCH64.SEC]
  #
  # PrePi Libraries
  #
  PlatformSecLib|MT6768Pkg/Library/PlatformSecLib/PlatformSecLib.inf

[LibraryClasses.AARCH64.DXE_DRIVER]
  #
  # IO Libraries
  #
  GpioImplLib|MT6768Pkg/Library/GpioImplLib/GpioImplLib.inf

  #
  # Clock Libraries
  #
  ClockImplLib|MT6768Pkg/Library/ClockImplLib/ClockImplLib.inf

  #
  # Power Management Libraries
  #
  PmicWrapperImplLib|MT6768Pkg/Library/PmicWrapperImplLib/PmicWrapperImplLib.inf

  #
  # Storage Libraries
  #
  MsdcImplLib|MT6768Pkg/Library/MsdcImplLib/MsdcImplLib.inf
