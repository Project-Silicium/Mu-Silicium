APRIORI DXE {
  INF MdeModulePkg/Core/Dxe/DxeMain.inf
  INF MdeModulePkg/Universal/PCD/Dxe/Pcd.inf
  INF QcomPkg/Drivers/IortDtDxe/IortDtDxe.inf

  INF Binaries/qwbarley/QcomPkg/Drivers/EnvDxe/EnvDxeEnhanced.inf

  INF MdeModulePkg/Universal/ReportStatusCodeRouter/RuntimeDxe/ReportStatusCodeRouterRuntimeDxe.inf
  INF MdeModulePkg/Universal/StatusCodeHandler/RuntimeDxe/StatusCodeHandlerRuntimeDxe.inf
  INF MdeModulePkg/Core/RuntimeDxe/RuntimeDxe.inf
  INF ArmPkg/Drivers/CpuDxe/CpuDxe.inf
  INF ArmPkg/Drivers/ArmGicDxe/ArmGicDxe.inf
  INF EmbeddedPkg/MetronomeDxe/MetronomeDxe.inf
  INF ArmPkg/Drivers/TimerDxe/TimerDxe.inf

  INF Binaries/qwbarley/QcomPkg/Drivers/SmemDxe/SmemDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/DALSYSDxe/DALSYSDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/HWIODxe/HWIODxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/ChipInfoDxe/ChipInfoDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/PlatformInfoDxe/PlatformInfoDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/HALIOMMUDxe/HALIOMMUDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/ULogDxe/ULogDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/IPCCDxe/IPCCDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/CmdDbDxe/CmdDbDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/PwrUtilsDxe/PwrUtilsDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/NpaDxe/NpaDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/RpmhDxe/RpmhDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/ShmBridgeDxe/ShmBridgeDxeLA.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/TzDxe/ScmDxeCompat.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/MailboxDxe/MailboxDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/QcomScmiDxe/QcomScmiDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/VcsDxe/VcsDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/ClockDxe/ClockDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/ICBDxe/ICBDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/TLMMDxe/TLMMDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/QupDxe/QupDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/I2CDxe/I2CDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/I3CMasterDxe/I3CMasterDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/SPMIDxe/SPMIDxe.inf

  INF MdeModulePkg/Universal/ResetSystemRuntimeDxe/ResetSystemRuntimeDxe.inf

  INF Binaries/qwbarley/QcomPkg/Drivers/PmicDxe/PmicDxeLa.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/ZteBoardIdDxe/ZteBoardIdDxe.inf
  INF Binaries/qwbarley/MdeModulePkg/Universal/Disk/DiskIoDxe/DiskIoDxe.inf
  INF Binaries/qwbarley/MdeModulePkg/Universal/Disk/PartitionDxe/PartitionDxe.inf

  INF MdeModulePkg/Universal/Disk/UnicodeCollation/EnglishDxe/EnglishDxe.inf

  INF Binaries/qwbarley/QcomPkg/Drivers/SdccDxe/SdccDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/UFSDxe/UFSDxe.inf

  INF FatPkg/EnhancedFatDxe/Fat.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/CfgUtilDxe/CfgUtilDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/VendorLogfsDxe/VendorLogfsDxe.inf

  INF Binaries/qwbarley/QcomPkg/Drivers/TzDxe/TzDxeLA.inf

  INF MdeModulePkg/Universal/Variable/RuntimeDxe/VariableRuntimeDxe.inf

  INF Binaries/qwbarley/QcomPkg/Drivers/DDRInfoDxe/DDRInfoDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/FeatureEnablerDxe/FeatureEnablerDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/PILProxyDxe/PILProxyDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/PILDxe/PILDxe.inf

  INF MdeModulePkg/Universal/WatchdogTimerDxe/WatchdogTimer.inf

!if $(ENABLE_SECUREBOOT) == 1
  INF $(ONE_CRYPTO_PATH)/$(TARGET)/AARCH64/OneCryptoBin/OneCryptoBinDxe.inf
  INF $(ONE_CRYPTO_PATH)/$(TARGET)/AARCH64/OneCryptoLoaders/OneCryptoLoaderDxe.inf
!endif

  INF MdeModulePkg/Universal/SecurityStubDxe/SecurityStubDxe.inf
  INF EmbeddedPkg/EmbeddedMonotonicCounter/EmbeddedMonotonicCounter.inf
  INF EmbeddedPkg/RealTimeClockRuntimeDxe/RealTimeClockRuntimeDxe.inf
  INF MdeModulePkg/Universal/DevicePathDxe/DevicePathDxe.inf
  INF MdeModulePkg/Universal/CapsuleRuntimeDxe/CapsuleRuntimeDxe.inf
  INF MdeModulePkg/Universal/HiiDatabaseDxe/HiiDatabaseDxe.inf
  INF MdeModulePkg/Universal/BdsDxe/BdsDxe.inf

  INF Binaries/qwbarley/QcomPkg/Drivers/SPIDxe/SPIDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/PmicGlinkDxe/PmicGlinkSoccpDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/UsbPwrCtrlDxe/UsbPwrCtrlDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/QcomChargerDxe/QcomChargerDxeLAGio.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/ChargerExDxe/ChargerExDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/UsbfnDwc3Dxe/UsbfnDwc3Dxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/XhciPciEmulationDxe/XhciPciEmulationDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/XhciDxe/XhciDxe.inf

  INF MdeModulePkg/Bus/Usb/UsbBusDxe/UsbBusDxe.inf
  INF MdeModulePkg/Bus/Usb/UsbKbDxe/UsbKbDxe.inf
  INF MdeModulePkg/Bus/Usb/UsbMassStorageDxe/UsbMassStorageDxe.inf

  INF Binaries/qwbarley/QcomPkg/Drivers/UsbMsdDxe/UsbMsdDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/UsbDeviceDxe/UsbDeviceDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/UsbConfigDxe/UsbConfigDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/ButtonsDxe/ButtonsDxe.inf

!if $(USE_CUSTOM_DISPLAY_DRIVER) == 1
  INF Binaries/qwbarley/QcomPkg/Drivers/DisplayDxe/DisplayDxe.inf
!else
  INF SiliciumPkg/Drivers/SimpleFbDxe/SimpleFbDxe.inf
!endif

  INF Binaries/qwbarley/QcomPkg/Drivers/TsensDxe/TsensDxe.inf
!if $(USE_CUSTOM_DISPLAY_DRIVER) == 1
  INF Binaries/qwbarley/QcomPkg/Drivers/CPRDxe/CPRDxe.inf
!endif
  INF Binaries/qwbarley/QcomPkg/Drivers/GpiDxe/GpiDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/UCDxe/UCDxe.inf
  INF Binaries/qwbarley/QcomPkg/Drivers/RNGDxe/RngDxe.inf

  INF EmbeddedPkg/SimpleTextInOutSerial/SimpleTextInOutSerial.inf
  INF MdeModulePkg/Universal/Console/ConPlatformDxe/ConPlatformDxe.inf
  INF MdeModulePkg/Universal/Console/ConSplitterDxe/ConSplitterDxe.inf
  INF MdeModulePkg/Universal/Console/GraphicsConsoleDxe/GraphicsConsoleDxe.inf

  INF Binaries/qwbarley/QcomPkg/Drivers/RscDxe/RscDxe.inf
}
