  INF MdeModulePkg/Core/Dxe/DxeMain.inf
  INF MdeModulePkg/Universal/PCD/Dxe/Pcd.inf
  INF ArmPkg/Drivers/CpuDxe/CpuDxe.inf
  INF MdeModulePkg/Core/RuntimeDxe/RuntimeDxe.inf

  INF Binaries/kiev/MbmPkg/Core/Drivers/MotHwIdDxe/MotHwIdDxe.inf
  INF Binaries/kiev/MbmPkg/Core/Drivers/MotUtagsDxe/MotUtagsDxe.inf
  INF Binaries/kiev/MbmPkg/Core/Drivers/MotUtagsDictDxe/MotUtagsDictDxe.inf

  INF MdeModulePkg/Universal/SecurityStubDxe/SecurityStubDxe.inf

  INF Binaries/kiev/QcomPkg/Drivers/TzDxe/ScmDxeLA.inf
  INF Binaries/kiev/QcomPkg/Drivers/TzDxe/TzDxeLA.inf

  INF MdeModulePkg/Universal/WatchdogTimerDxe/WatchdogTimer.inf
  INF MdeModulePkg/Universal/CapsuleRuntimeDxe/CapsuleRuntimeDxe.inf
  INF MdeModulePkg/Universal/ReportStatusCodeRouter/RuntimeDxe/ReportStatusCodeRouterRuntimeDxe.inf
  INF MdeModulePkg/Universal/StatusCodeHandler/RuntimeDxe/StatusCodeHandlerRuntimeDxe.inf
  #INF MdeModulePkg/Universal/TimestampDxe/TimestampDxe.inf
  INF MdeModulePkg/Universal/Variable/RuntimeDxe/VariableRuntimeDxe.inf
  INF EmbeddedPkg/EmbeddedMonotonicCounter/EmbeddedMonotonicCounter.inf
  INF EmbeddedPkg/SimpleTextInOutSerial/SimpleTextInOutSerial.inf
  INF MdeModulePkg/Universal/ResetSystemRuntimeDxe/ResetSystemRuntimeDxe.inf
  INF EmbeddedPkg/RealTimeClockRuntimeDxe/RealTimeClockRuntimeDxe.inf
  INF EmbeddedPkg/MetronomeDxe/MetronomeDxe.inf
  INF MdeModulePkg/Universal/PrintDxe/PrintDxe.inf
  INF MdeModulePkg/Universal/DevicePathDxe/DevicePathDxe.inf
  INF MdeModulePkg/Universal/Console/ConPlatformDxe/ConPlatformDxe.inf
  INF MdeModulePkg/Universal/Console/ConSplitterDxe/ConSplitterDxe.inf
  INF MdeModulePkg/Universal/Console/GraphicsConsoleDxe/GraphicsConsoleDxe.inf
  INF MdeModulePkg/Universal/HiiDatabaseDxe/HiiDatabaseDxe.inf

  INF Binaries/kiev/QcomPkg/Drivers/EnvDxe/EnvDxe.inf

  INF ArmPkg/Drivers/ArmGicDxe/ArmGicDxe.inf
  INF ArmPkg/Drivers/TimerDxe/TimerDxe.inf

  INF Binaries/kiev/QcomPkg/Drivers/ChipInfoDxe/ChipInfoDxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/SmemDxe/SmemDxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/ULogDxe/ULogDxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/NpaDxe/NpaDxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/CmdDbDxe/CmdDbDxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/PwrUtilsDxe/PwrUtilsDxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/RpmhDxe/RpmhDxe.inf
!if $(USE_CUSTOM_DISPLAY_DRIVER) == 1
  INF Binaries/kiev/QcomPkg/Drivers/CPRDxe/CPRDxe.inf
!endif
  INF Binaries/kiev/QcomPkg/Drivers/PdcDxe/PdcDxe.inf

  INF MdeModulePkg/Universal/Disk/DiskIoDxe/DiskIoDxe.inf
  INF MdeModulePkg/Universal/Disk/PartitionDxe/PartitionDxe.inf

  INF FatPkg/EnhancedFatDxe/Fat.inf

  INF MdeModulePkg/Universal/Disk/UnicodeCollation/EnglishDxe/EnglishDxe.inf

  INF Binaries/kiev/QcomPkg/Drivers/DALSYSDxe/DALSYSDxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/VcsDxe/VcsDxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/ClockDxe/ClockDxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/HALIOMMUDxe/HALIOMMUDxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/HWIODxe/HWIODxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/GpiDxe/GpiDxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/I2CDxe/I2CDxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/SPMIDxe/SPMIDxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/SdccDxe/SdccDxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/UFSDxe/UFSDxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/TLMMDxe/TLMMDxe.inf
  INF Binaries/kiev/MbmPkg/Core/Drivers/MotStorageDxe/MotStorageDxe.inf
  INF Binaries/kiev/MbmPkg/Core/Drivers/MotBootFlagsDxe/MotBootFlagsDxe.inf
  INF Binaries/kiev/MbmPkg/Core/Drivers/MotCoreServicesDxe/MotCoreServicesDxe.inf
  INF Binaries/kiev/MbmPkg/Core/Drivers/MbmModeDxe/MbmModeDxe.inf
  INF Binaries/kiev/MbmPkg/Core/Drivers/AbDxe/AbDxe.inf
  INF Binaries/kiev/MbmPkg/Core/Drivers/MotSolDxe/MotSolDxe.inf
  INF Binaries/kiev/MbmPkg/Core/Drivers/BacklightDxe/BacklightDxe.inf

!if $(USE_CUSTOM_DISPLAY_DRIVER) == 1
  INF Binaries/kiev/QcomPkg/Drivers/DisplayDxe/DisplayDxe.inf
!else
  INF SiliciumPkg/Drivers/SimpleFbDxe/SimpleFbDxe.inf
!endif

  INF Binaries/kiev/QcomPkg/Drivers/PlatformInfoDxe/PlatformInfoDxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/ButtonsDxe/ButtonsDxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/PmicDxe/PmicDxeLa.inf
  INF Binaries/kiev/QcomPkg/Drivers/ChargerExDxe/ChargerExDxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/QcomChargerDxe/QcomChargerDxeLA.inf
  INF Binaries/kiev/QcomPkg/Drivers/UsbPwrCtrlDxe/UsbPwrCtrlDxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/AdcDxe/AdcDxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/TsensDxe/TsensDxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/DDRInfoDxe/DDRInfoDxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/UsbfnDwc3Dxe/UsbfnDwc3Dxe.inf

  INF MdeModulePkg/Bus/Usb/UsbBusDxe/UsbBusDxe.inf
  INF MdeModulePkg/Bus/Usb/UsbKbDxe/UsbKbDxe.inf
  INF MdeModulePkg/Bus/Usb/UsbMassStorageDxe/UsbMassStorageDxe.inf

  INF Binaries/kiev/QcomPkg/Drivers/UsbMsdDxe/UsbMsdDxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/UsbDeviceDxe/UsbDeviceDxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/UsbConfigDxe/UsbConfigDxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/HashDxe/HashDxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/CipherDxe/CipherDxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/MacDxe/MacDxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/RNGDxe/RngDxe.inf

  INF MdeModulePkg/Universal/BdsDxe/BdsDxe.inf

  INF Binaries/kiev/QcomPkg/Drivers/PILDxe/PILDxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/PILProxyDxe/PILProxyDxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/ADSPDxe/ADSPDxe.inf
  INF Binaries/kiev/QcomPkg/Drivers/ShmBridgeDxe/ShmBridgeDxeLA.inf
