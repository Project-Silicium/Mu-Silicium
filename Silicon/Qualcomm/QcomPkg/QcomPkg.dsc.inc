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
  *_CLANGPDB_AARCH64_CC_FLAGS = -D __DEPRECATED_AARCH64_4K_RUNTIME_GRANULARITY -D HAS_ACTLR_EL1_UNIMPLEMENTED_ERRATA=$(HAS_ACTLR_EL1_UNIMPLEMENTED_ERRATA) -D HAS_AMCNTENSET0_EL0_UNIMPLEMENTED_ERRATA=$(HAS_AMCNTENSET0_EL0_UNIMPLEMENTED_ERRATA) -D HAS_GIC_V3_WITHOUT_IRM_FLAG_SUPPORT_ERRATA=$(HAS_GIC_V3_WITHOUT_IRM_FLAG_SUPPORT_ERRATA) -D HAS_PSCI_MEMPROTECT_FAILING_ERRATA=$(HAS_PSCI_MEMPROTECT_FAILING_ERRATA)

[PcdsFixedAtBuild]
  #
  # ACPI
  #
  gEfiMdeModulePkgTokenSpaceGuid.PcdAcpiDefaultOemId|"QCOM  "

[LibraryClasses.AARCH64.SEC]
  #
  # HOB Libraries
  #
  PlatformPeiLib|QcomPkg/Library/PlatformPeiLib/PlatformPeiLib.inf

  #
  # Custom Libraries
  #
  ArmSmmuDetachLib|QcomPkg/Library/ArmSmmuDetachLib/ArmSmmuDetachLib.inf
  ConfigurationMapHelperLib|QcomPkg/Library/ConfigurationMapHelperLib/ConfigurationMapHelperLib.inf

[LibraryClasses.AARCH64.DXE_DRIVER]
  #
  # BDS Libraries
  #
  DeviceBootManagerLib|QcomPkg/Library/PlatformBootManagerLib/PlatformBootManagerLib.inf

  #
  # Kernel Errata Patcher Libraries
  #
  ErrataPatchesLib|QcomPkg/Library/ErrataPatchesLib/ErrataPatchesLib.inf

  #
  # Memory Libraries
  #
  RamManagerLib|QcomPkg/Library/RamManagerLib/RamManagerLib.inf
  RfsProtectionLib|QcomPkg/Library/RfsProtectionLib/RfsProtectionLib.inf

  #
  # SMBIOS Libraries
  #
  SmBiosTableLib|QcomPkg/Library/SmBiosTableLib/SmBiosTableLib.inf

[Components.AARCH64]
  #
  # Custom Drivers
  #
  QcomPkg/Drivers/DisplayReEnablerDxe/DisplayReEnablerDxe.inf
  QcomPkg/Drivers/IortDtDxe/IortDtDxe.inf
