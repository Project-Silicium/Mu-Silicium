  INF MdeModulePkg/Core/Dxe/DxeMain.inf
  INF MdeModulePkg/Universal/PCD/Dxe/Pcd.inf
  INF ArmPkg/Drivers/CpuDxe/CpuDxe.inf
  INF MdeModulePkg/Core/RuntimeDxe/RuntimeDxe.inf


  INF MdeModulePkg/Universal/SecurityStubDxe/SecurityStubDxe.inf

  INF Binaries/m23xq/QcomPkg/Drivers/TzDxe/ScmDxeLA.inf
  INF Binaries/m23xq/QcomPkg/Drivers/TzDxe/TzDxeLA.inf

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
  INF MdeModulePkg/Universal/DevicePathDxe/DevicePathDxe.inf
  INF MdeModulePkg/Universal/Console/ConPlatformDxe/ConPlatformDxe.inf
  INF MdeModulePkg/Universal/Console/ConSplitterDxe/ConSplitterDxe.inf
  INF MdeModulePkg/Universal/Console/GraphicsConsoleDxe/GraphicsConsoleDxe.inf
  INF MdeModulePkg/Universal/HiiDatabaseDxe/HiiDatabaseDxe.inf

  INF Binaries/m23xq/QcomPkg/Drivers/EnvDxe/EnvDxe.inf

  INF ArmPkg/Drivers/ArmGicDxe/ArmGicDxe.inf
  INF ArmPkg/Drivers/TimerDxe/TimerDxe.inf

  INF Binaries/m23xq/QcomPkg/Drivers/ChipInfoDxe/ChipInfoDxe.inf
  INF Binaries/m23xq/QcomPkg/Drivers/SmemDxe/SmemDxe.inf
  INF Binaries/m23xq/QcomPkg/Drivers/ULogDxe/ULogDxe.inf
  INF Binaries/m23xq/QcomPkg/Drivers/NpaDxe/NpaDxe.inf
  INF Binaries/m23xq/QcomPkg/Drivers/CmdDbDxe/CmdDbDxe.inf
  INF Binaries/m23xq/QcomPkg/Drivers/PwrUtilsDxe/PwrUtilsDxe.inf
  INF Binaries/m23xq/QcomPkg/Drivers/RpmhDxe/RpmhDxe.inf
!if $(USE_CUSTOM_DISPLAY_DRIVER) == 1
  INF Binaries/m23xq/QcomPkg/Drivers/CPRDxe/CPRDxe.inf
!endif
  INF Binaries/m23xq/QcomPkg/Drivers/PdcDxe/PdcDxe.inf

  INF MdeModulePkg/Universal/Disk/DiskIoDxe/DiskIoDxe.inf
  INF MdeModulePkg/Universal/Disk/PartitionDxe/PartitionDxe.inf

  INF FatPkg/EnhancedFatDxe/Fat.inf

  INF MdeModulePkg/Universal/Disk/UnicodeCollation/EnglishDxe/EnglishDxe.inf

  INF Binaries/m23xq/QcomPkg/Drivers/DALSYSDxe/DALSYSDxe.inf
  INF Binaries/m23xq/QcomPkg/Drivers/VcsDxe/VcsDxe.inf
  INF Binaries/m23xq/QcomPkg/Drivers/ClockDxe/ClockDxe.inf
  INF Binaries/m23xq/QcomPkg/Drivers/HALIOMMUDxe/HALIOMMUDxe.inf
  INF Binaries/m23xq/QcomPkg/Drivers/HWIODxe/HWIODxe.inf
  INF Binaries/m23xq/QcomPkg/Drivers/GpiDxe/GpiDxe.inf
  INF Binaries/m23xq/QcomPkg/Drivers/I2CDxe/I2CDxe.inf
  INF Binaries/m23xq/QcomPkg/Drivers/SPMIDxe/SPMIDxe.inf
  INF Binaries/m23xq/QcomPkg/Drivers/SdccDxe/SdccDxe.inf
  INF Binaries/m23xq/QcomPkg/Drivers/UFSDxe/UFSDxe.inf
  INF Binaries/m23xq/QcomPkg/Drivers/TLMMDxe/TLMMDxe.inf

!if $(USE_CUSTOM_DISPLAY_DRIVER) == 1
  INF Binaries/m23xq/QcomPkg/Drivers/DisplayDxe/DisplayDxe.inf
!else
  INF SiliciumPkg/Drivers/SimpleFbDxe/SimpleFbDxe.inf
!endif

  INF Binaries/m23xq/QcomPkg/Drivers/PlatformInfoDxe/PlatformInfoDxe.inf
  INF Binaries/m23xq/QcomPkg/Drivers/ButtonsDxe/ButtonsDxe.inf
  INF Binaries/m23xq/QcomPkg/Drivers/PmicDxe/PmicDxeLa.inf
  INF Binaries/m23xq/QcomPkg/Drivers/ChargerExDxe/ChargerExDxe.inf
  INF Binaries/m23xq/QcomPkg/Drivers/UsbPwrCtrlDxe/UsbPwrCtrlDxe.inf
  INF Binaries/m23xq/QcomPkg/Drivers/AdcDxe/AdcDxe.inf
  INF Binaries/m23xq/QcomPkg/Drivers/TsensDxe/TsensDxe.inf
  INF Binaries/m23xq/QcomPkg/Drivers/DDRInfoDxe/DDRInfoDxe.inf
  INF Binaries/m23xq/QcomPkg/Drivers/UsbfnDwc3Dxe/UsbfnDwc3Dxe.inf

  INF MdeModulePkg/Bus/Usb/UsbBusDxe/UsbBusDxe.inf
  INF MdeModulePkg/Bus/Usb/UsbKbDxe/UsbKbDxe.inf
  INF MdeModulePkg/Bus/Usb/UsbMassStorageDxe/UsbMassStorageDxe.inf

  INF Binaries/m23xq/QcomPkg/Drivers/UsbMsdDxe/UsbMsdDxe.inf
  INF Binaries/m23xq/QcomPkg/Drivers/UsbDeviceDxe/UsbDeviceDxe.inf
  INF Binaries/m23xq/QcomPkg/Drivers/UsbConfigDxe/UsbConfigDxe.inf
  INF Binaries/m23xq/QcomPkg/Drivers/HashDxe/HashDxe.inf
  INF Binaries/m23xq/QcomPkg/Drivers/CipherDxe/CipherDxe.inf
  INF Binaries/m23xq/QcomPkg/Drivers/MacDxe/MacDxe.inf
  INF Binaries/m23xq/QcomPkg/Drivers/RNGDxe/RngDxe.inf

  INF MdeModulePkg/Universal/BdsDxe/BdsDxe.inf

  INF Binaries/m23xq/QcomPkg/Drivers/ShmBridgeDxe/ShmBridgeDxeLA.inf
