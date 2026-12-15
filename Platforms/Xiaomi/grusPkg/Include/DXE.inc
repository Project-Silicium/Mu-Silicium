  INF MdeModulePkg/Core/Dxe/DxeMain.inf
  INF MdeModulePkg/Universal/PCD/Dxe/Pcd.inf
  INF ArmPkg/Drivers/CpuDxe/CpuDxe.inf
  INF MdeModulePkg/Core/RuntimeDxe/RuntimeDxe.inf
  INF MdeModulePkg/Universal/SecurityStubDxe/SecurityStubDxe.inf

  INF Binaries/grus/QcomPkg/Drivers/TzDxe/TzDxeLA.inf

  INF MdeModulePkg/Universal/WatchdogTimerDxe/WatchdogTimer.inf
  INF MdeModulePkg/Universal/CapsuleRuntimeDxe/CapsuleRuntimeDxe.inf
  INF MdeModulePkg/Universal/ReportStatusCodeRouter/RuntimeDxe/ReportStatusCodeRouterRuntimeDxe.inf
  INF MdeModulePkg/Universal/StatusCodeHandler/RuntimeDxe/StatusCodeHandlerRuntimeDxe.inf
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

  INF Binaries/grus/QcomPkg/Drivers/EnvDxe/EnvDxe.inf

  INF ArmPkg/Drivers/ArmGicDxe/ArmGicDxe.inf
  INF ArmPkg/Drivers/TimerDxe/TimerDxe.inf

  INF Binaries/grus/QcomPkg/Drivers/ChipInfoDxe/ChipInfoDxe.inf
  INF Binaries/grus/QcomPkg/Drivers/SmemDxe/SmemDxe.inf
  INF Binaries/grus/QcomPkg/Drivers/ULogDxe/ULogDxe.inf
  INF Binaries/grus/QcomPkg/Drivers/NpaDxe/NpaDxe.inf
  INF Binaries/grus/QcomPkg/Drivers/CmdDbDxe/CmdDbDxe.inf
  INF Binaries/grus/QcomPkg/Drivers/RpmhDxe/RpmhDxe.inf
!if $(USE_CUSTOM_DISPLAY_DRIVER) == 1
  INF Binaries/grus/QcomPkg/Drivers/CPRDxe/CPRDxe.inf
!endif
  INF Binaries/grus/QcomPkg/Drivers/PdcDxe/PdcDxe.inf

  INF MdeModulePkg/Universal/Disk/DiskIoDxe/DiskIoDxe.inf
  INF MdeModulePkg/Universal/Disk/PartitionDxe/PartitionDxe.inf
  INF FatPkg/EnhancedFatDxe/Fat.inf
  INF MdeModulePkg/Universal/Disk/UnicodeCollation/EnglishDxe/EnglishDxe.inf

  INF Binaries/grus/QcomPkg/Drivers/DALSYSDxe/DALSYSDxe.inf
  INF Binaries/grus/QcomPkg/Drivers/ClockDxe/ClockDxe.inf
  INF Binaries/grus/QcomPkg/Drivers/HALIOMMUDxe/HALIOMMUDxe.inf
  INF Binaries/grus/QcomPkg/Drivers/HWIODxe/HWIODxe.inf
  INF Binaries/grus/QcomPkg/Drivers/GpiDxe/GpiDxe.inf
  INF Binaries/grus/QcomPkg/Drivers/SPMIDxe/SPMIDxe.inf
  #INF Binaries/grus/QcomPkg/Drivers/SdccDxe/SdccDxe.inf
  #INF Binaries/grus/QcomPkg/Drivers/UFSDxe/UFSDxe.inf
  INF Binaries/grus/QcomPkg/Drivers/TLMMDxe/TLMMDxe.inf

!if $(USE_CUSTOM_DISPLAY_DRIVER) == 1
  INF Binaries/grus/QcomPkg/Drivers/DisplayDxe/DisplayDxe.inf
  INF QcomPkg/Drivers/DisplayReEnablerDxe/DisplayReEnablerDxe.inf
!else
  INF SiliciumPkg/Drivers/SimpleFbDxe/SimpleFbDxe.inf
!endif

  INF Binaries/grus/QcomPkg/Drivers/PlatformInfoDxe/PlatformInfoDxe.inf
  INF Binaries/grus/QcomPkg/Drivers/ButtonsDxe/ButtonsDxe.inf
  INF Binaries/grus/QcomPkg/Drivers/PmicDxe/PmicDxeLa.inf
  INF Binaries/grus/QcomPkg/Drivers/ChargerExDxe/ChargerExDxe.inf
  INF Binaries/grus/QcomPkg/Drivers/QcomChargerDxe/QcomChargerDxeLA.inf
  #INF Binaries/grus/QcomPkg/Drivers/UsbPwrCtrlDxe/UsbPwrCtrlDxe.inf
  INF Binaries/grus/QcomPkg/Drivers/AdcDxe/AdcDxe.inf
  INF Binaries/grus/QcomPkg/Drivers/TsensDxe/TsensDxe.inf
  INF Binaries/grus/QcomPkg/Drivers/LimitsDxe/LimitsDxe.inf
  INF Binaries/grus/QcomPkg/Drivers/DDRInfoDxe/DDRInfoDxe.inf
  INF Binaries/grus/QcomPkg/Drivers/UsbfnDwc3Dxe/UsbfnDwc3Dxe.inf

  INF MdeModulePkg/Bus/Usb/UsbBusDxe/UsbBusDxe.inf
  INF MdeModulePkg/Bus/Usb/UsbKbDxe/UsbKbDxe.inf
  INF MdeModulePkg/Bus/Usb/UsbMassStorageDxe/UsbMassStorageDxe.inf

  INF Binaries/grus/QcomPkg/Drivers/UsbMsdDxe/UsbMsdDxe.inf
  INF Binaries/grus/QcomPkg/Drivers/UsbDeviceDxe/UsbDeviceDxe.inf
  INF Binaries/grus/QcomPkg/Drivers/UsbConfigDxe/UsbConfigDxe.inf
  INF Binaries/grus/QcomPkg/Drivers/HashDxe/HashDxe.inf
  INF Binaries/grus/QcomPkg/Drivers/RNGDxe/RngDxe.inf

  INF MdeModulePkg/Universal/BdsDxe/BdsDxe.inf
