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

[BuildOptions]
  *_CLANGPDB_AARCH64_CC_FLAGS = -D HAS_CNTFRQ_EL0_EMPTY_ERRATA=$(HAS_CNTFRQ_EL0_EMPTY_ERRATA)

[PcdsFixedAtBuild]
  #
  # ACPI
  #
  gEfiMdeModulePkgTokenSpaceGuid.PcdAcpiDefaultOemId|"SAMSUN"

[LibraryClasses.AARCH64.DXE_DRIVER]
  #
  # IO Libraries
  #
  GpioBankLib|SamsungNullPkg/Library/GpioBankNullLib/GpioBankNullLib.inf
  HsI2cLib|SamsungNullPkg/Library/HsI2cNullLib/HsI2cNullLib.inf
  I2cLib|SamsungNullPkg/Library/I2cNullLib/I2cNullLib.inf

  #
  # Kernel Errata Patcher Libraries
  #
  ErrataPatchesLib|SamsungPkg/Library/ErrataPatchesLib/ErrataPatchesLib.inf

  #
  # Memory Libraries
  #
  RamManagerLib|SamsungPkg/Library/RamManagerLib/RamManagerLib.inf

  #
  # Power Management Libraries
  #
  PmicLib|SamsungNullPkg/Library/PmicNullLib/PmicNullLib.inf

  #
  # Samsung Libraries
  #
  UsiLib|SamsungNullPkg/Library/UsiNullLib/UsiNullLib.inf

  #
  # Storage Libraries
  #
  PlatformMshcLib|SamsungNullPkg/Library/PlatformMshcLibNull/PlatformMshcLibNull.inf
  PlatformUfsLib|SamsungNullPkg/Library/PlatformUfsLibNull/PlatformUfsLibNull.inf
  UfsCalAdapterLib|SamsungPkg/Library/UfsCalAdapterLib/UfsCalAdapterLib.inf

  #
  # USB Libraries
  #
  PlatformUsbfnLib|SamsungNullPkg/Library/PlatformUsbfnLibNull/PlatformUsbfnLibNull.inf

[Components.AARCH64]
  #
  # Custom Drivers
  #
  SamsungPkg/Drivers/HypLoaderDxe/HypLoaderDxe.inf

  #
  # IO Drivers
  #
  SamsungPkg/Drivers/GpioDxe/GpioDxe.inf
  SamsungPkg/Drivers/HsI2cDxe/HsI2cDxe.inf
  SamsungPkg/Drivers/I2cDxe/I2cDxe.inf
  SamsungPkg/Drivers/SpeedyDxe/SpeedyDxe.inf

  #
  # Power Management Drivers
  #
  SamsungPkg/Drivers/PmicDxe/PmicDxe.inf

  #
  # Samsung Drivers
  #
  SamsungPkg/Drivers/ChipInfoDxe/ChipInfoDxe.inf
  SamsungPkg/Drivers/UsiDxe/UsiDxe.inf

  #
  # Storage Drivers
  #
  SamsungPkg/Drivers/MshcDxe/MshcDxe.inf
  SamsungPkg/Drivers/UfsDxe/UfsDxe.inf

  #
  # USB Drivers
  #
  SamsungPkg/Drivers/UsbfnDwc3Dxe/UsbfnDwc3Dxe.inf
