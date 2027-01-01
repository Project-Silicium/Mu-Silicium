##
#  Copyright (c) 2011 - 2015, ARM Limited. All rights reserved.
#  Copyright (c) 2014, Linaro Limited. All rights reserved.
#  Copyright (c) 2015 - 2016, Intel Corporation. All rights reserved.
#  Copyright (c) 2018 - 2019, Bingxing Wang. All rights reserved.
#  Copyright (c) 2026, Project Silicium. All rights reserved.
#
#  SPDX-License-Identifier: BSD-2-Clause-Patent
##

!include SiliciumPkg/SiliciumPkg.dsc.inc

[PcdsFixedAtBuild]
  #
  # ACPI
  #
  gEfiMdeModulePkgTokenSpaceGuid.PcdAcpiDefaultOemId|"MTK   "

[LibraryClasses.AARCH64.DXE_DRIVER]
  #
  # Clock Libraries
  #
  ClockImplLib|MediaTekNullPkg/Library/ClockImplNullLib/ClockImplNullLib.inf

  #
  # Memory Libraries
  #
  RamManagerLib|MediaTekPkg/Library/RamManagerLib/RamManagerLib.inf

  #
  # Power Management Libraries
  #
  PmicWrapperImplLib|MediaTekNullPkg/Library/PmicWrapperImplNullLib/PmicWrapperImplNullLib.inf
  SpmiImplLib|MediaTekNullPkg/Library/SpmiImplNullLib/SpmiImplNullLib.inf

  #
  # Storage Libraries
  #
  MsdcImplLib|MediaTekNullPkg/Library/MsdcImplNullLib/MsdcImplNullLib.inf

[Components.AARCH64]
  #
  # IO Drivers
  #
  MediaTekPkg/Drivers/GpioDxe/GpioDxe.inf

  #
  # Clock Drivers
  #
  MediaTekPkg/Drivers/ClockDxe/ClockDxe.inf

  #
  # Power Managment Drivers
  #
  MediaTekPkg/Drivers/MT6328PmicDxe/MT6328PmicDxe.inf
  MediaTekPkg/Drivers/MT6358PmicDxe/MT6358PmicDxe.inf
  MediaTekPkg/Drivers/MT6363PmicDxe/MT6363PmicDxe.inf
  MediaTekPkg/Drivers/PmicWrapperDxe/PmicWrapperDxe.inf
  MediaTekPkg/Drivers/SpmiDxe/SpmiDxe.inf

  #
  # Storage Drivers
  #
  MediaTekPkg/Drivers/MsdcDxe/MsdcDxe.inf
