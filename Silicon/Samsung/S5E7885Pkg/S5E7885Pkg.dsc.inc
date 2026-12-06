##
#  Copyright (c) 2011 - 2022, ARM Limited. All rights reserved.
#  Copyright (c) 2014, Linaro Limited. All rights reserved.
#  Copyright (c) 2015 - 2020, Intel Corporation. All rights reserved.
#  Copyright (c) 2018, Bingxing Wang. All rights reserved.
#  Copyright (c) Microsoft Corporation.
#
#  SPDX-License-Identifier: BSD-2-Clause-Patent
##

[Defines]
  #
  # Timer
  #
  USE_PHYSICAL_TIMER                         = 0

  #
  # KEP
  #
  HAS_CNTFRQ_EL0_EMPTY_ERRATA                = 0

!include SamsungPkg/SamsungPkg.dsc.inc

[BuildOptions]
  *_*_AARCH64_CC_FLAGS = -march=armv8-a+crypto+rcpc

[PcdsFixedAtBuild]
  #
  # ACPI
  #
!if $(SOC_TYPE) == 0
  gEfiMdeModulePkgTokenSpaceGuid.PcdAcpiDefaultOemTableId|0x2035383837453553
  gEfiMdeModulePkgTokenSpaceGuid.PcdAcpiDefaultOemRevision|0x7885
!elseif $(SOC_TYPE) == 1
  gEfiMdeModulePkgTokenSpaceGuid.PcdAcpiDefaultOemTableId|0x2034303937453553
  gEfiMdeModulePkgTokenSpaceGuid.PcdAcpiDefaultOemRevision|0x7904
!endif

  #
  # CPU
  #
  gArmPlatformTokenSpaceGuid.PcdCoreCount|8
  gArmPlatformTokenSpaceGuid.PcdClusterCount|2

  #
  # GIC
  #
  gArmTokenSpaceGuid.PcdGicDistributorBase|0x12301000
  gArmTokenSpaceGuid.PcdGicInterruptInterfaceBase|0x12302000

  #
  # GPIO
  # List Contents: 0x11CB0000, 0x13430000, 0x139B0000, 0x148F0000
  #
  gSamsungPkgTokenSpaceGuid.PcdGpioCtrlAddr|{ 0x00, 0x00, 0xCB, 0x11, 0x00, 0x00, 0x43, 0x13, 0x00, 0x00, 0x9B, 0x13, 0x00, 0x00, 0x8F, 0x14 }

  #
  # SPEEDY
  # List Contents: 0x11CE0000
  #
  gSamsungPkgTokenSpaceGuid.PcdSpeedyBusAddr|{ 0x00, 0x00, 0xCE, 0x11 }

  #
  # SMBIOS
  #
!if $(SOC_TYPE) == 0
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosProcessorModel|"Exynos (TM) 7885 @ 2.20 GHz"
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosProcessorPartNumber|"S5E7885"
!elseif $(SOC_TYPE) == 1
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosProcessorModel|"Exynos (TM) 7904 @ 1.80 GHz"
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosProcessorPartNumber|"S5E7904"
!endif

[LibraryClasses]
  #
  # SEC Libraries
  #
  PlatformSecLib|S5E7885Pkg/Library/PlatformSecLib/PlatformSecLib.inf

  #
  # Memory Libraries
  #
  IoMmuLib|MdeModulePkg/Library/IoMmuLibNull/IoMmuLibNull.inf

  #
  # IO Libraries
  #
  GpioBankLib|S5E7885Pkg/Library/GpioBankLib/GpioBankLib.inf
  HsI2cLib|S5E7885Pkg/Library/HsI2cLib/HsI2cLib.inf
  I2cLib|S5E7885Pkg/Library/I2cLib/I2cLib.inf

  #
  # Samsung Libraries
  #
  UsiLib|S5E7885Pkg/Library/UsiLib/UsiLib.inf

  #
  # Power Management Libraries
  #
  PmicLib|S5E7885Pkg/Library/PmicLib/PmicLib.inf

  #
  # Storage Libraries
  #
  PlatformMshcLib|S5E7885Pkg/Library/PlatformMshcLib/PlatformMshcLib.inf

  #
  # USB Libraries
  #
  PlatformUsbfnLib|S5E7885Pkg/Library/PlatformUsbfnLib/PlatformUsbfnLib.inf
