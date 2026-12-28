#include <Uefi.h>
#include <Library/DevicePathLib.h>
#include <Library/IoLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/TimerLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiLib.h>
#include <Protocol/BlockIo.h>
#include <Protocol/LoadedImage.h>
#include <Protocol/SimpleFileSystem.h>
#include <Protocol/Usb2HostController.h>
#include <Protocol/UsbIo.h>

#define PMIC_ARB_CORE_BASE        0x0C440000U
#define PMIC_ARB_CHNLS_BASE       0x0C600000U
#define PMIC_ARB_OBSERVER_BASE    0x0E600000U
#define PMIC_ARB_CONFIG_BASE      0x0C40A000U
#define PMIC_ARB_VERSION          0x0000U
#define PMIC_ARB_FEATURES         0x0004U
#define PMIC_ARB_APID_MAP_BASE    0x0900U
#define PMIC_ARB_APID_OWNER_BASE  0x0700U
#define PMIC_ARB_MAX_APIDS        512U
#define PMIC_ARB_CMD              0x00U
#define PMIC_ARB_STATUS           0x08U
#define PMIC_ARB_WDATA0           0x10U
#define PMIC_ARB_RDATA0           0x18U
#define PMIC_ARB_OP_EXT_WRITEL    0U
#define PMIC_ARB_OP_EXT_READL     1U
#define PMIC_ARB_STATUS_DONE      BIT0
#define PMIC_ARB_STATUS_ERROR     (BIT1 | BIT2 | BIT3)

#define PM8150B_SID               2U
#define TYPE_C_STATUS_4_REG       0x130EU
#define TYPEC_VBUS_STATUS         BIT6
#define TYPEC_VBUS_ERROR          BIT5
#define DCDC_CMD_OTG_REG          0x1140U
#define DCDC_OTG_CFG_REG          0x1153U
#define OTG_EN_BIT                BIT0
#define OTG_EN_SRC_CFG_BIT        BIT1

STATIC EFI_GUID mQcomUsbConfigProtocolGuid = {
  0xE722B03F, 0xB250, 0x42CE, { 0x8E, 0xBD, 0x5B, 0xD5, 0x18, 0x12, 0xD0, 0x37 }
};

#define USB_CORE_0          0
#define USB_HOST_MODE_XHCI  1
#define USB_DEVICE_MODE_SS  4

typedef EFI_STATUS (EFIAPI *QCOM_USB_START_CONTROLLER)(IN VOID *This, IN UINT32 CoreNum, IN UINT32 ModeType);
typedef EFI_STATUS (EFIAPI *QCOM_USB_STOP_CONTROLLER)(IN VOID *This, IN UINT32 CoreNum, IN UINT32 ModeType);
typedef EFI_STATUS (EFIAPI *QCOM_USB_TOGGLE_MODE)(IN VOID *This, IN UINT32 CoreNum);

typedef struct {
  UINT64                    Revision;
  VOID                     *Fn[9];
  QCOM_USB_START_CONTROLLER StartController;
  QCOM_USB_STOP_CONTROLLER  StopController;
  VOID                     *Fn10;
  VOID                     *Fn11;
  QCOM_USB_TOGGLE_MODE      ToggleUsbMode;
} QCOM_USB_CONFIG_PROTOCOL_MIN;

STATIC INT32 FindApid (IN UINT16 Ppid, IN BOOLEAN RequireWriteOwner)
{
  UINT32 Count = MmioRead32 (PMIC_ARB_CORE_BASE + PMIC_ARB_FEATURES) & 0x7FFU;
  if ((Count == 0) || (Count > PMIC_ARB_MAX_APIDS)) Count = PMIC_ARB_MAX_APIDS;
  INT32 FirstMatch = -1;
  for (UINT32 i = 0; i < Count; i++) {
    UINT32 Map = MmioRead32 (PMIC_ARB_CORE_BASE + PMIC_ARB_APID_MAP_BASE + (i * 4U));
    if ((((Map >> 8) & 0xFFFU) != Ppid) || (Map == 0)) continue;
    if (FirstMatch < 0) FirstMatch = (INT32)i;
    UINT32 Owner = MmioRead32 (PMIC_ARB_CONFIG_BASE + PMIC_ARB_APID_OWNER_BASE + (i * 4U)) & 0x7U;
    if (Owner == 0) return (INT32)i;
  }
  return RequireWriteOwner ? -1 : FirstMatch;
}

STATIC EFI_STATUS WaitSpmi (IN UINTN StatusAddr)
{
  for (UINT32 r = 0; r < 1000; r++) {
    UINT32 s = MmioRead32 (StatusAddr);
    if ((s & PMIC_ARB_STATUS_DONE) != 0) {
      return ((s & PMIC_ARB_STATUS_ERROR) == 0) ? EFI_SUCCESS : EFI_DEVICE_ERROR;
    }
    MicroSecondDelay (1);
  }
  return EFI_TIMEOUT;
}

STATIC EFI_STATUS SpmiRead (IN UINT16 Addr, OUT UINT8 *Val)
{
  INT32 Apid = FindApid ((UINT16)((PM8150B_SID << 8) | (Addr >> 8)), FALSE);
  if (Apid < 0) return EFI_NOT_FOUND;
  UINTN Ch = PMIC_ARB_OBSERVER_BASE + (0x80U * (UINT32)Apid);
  MmioWrite32 (Ch + PMIC_ARB_CMD, (PMIC_ARB_OP_EXT_READL << 27) | ((Addr & 0xFFU) << 4));
  EFI_STATUS St = WaitSpmi (Ch + PMIC_ARB_STATUS);
  if (!EFI_ERROR (St)) *Val = (UINT8)MmioRead32 (Ch + PMIC_ARB_RDATA0);
  return St;
}

STATIC EFI_STATUS SpmiWrite (IN UINT16 Addr, IN UINT8 Val)
{
  INT32 Apid = FindApid ((UINT16)((PM8150B_SID << 8) | (Addr >> 8)), TRUE);
  if (Apid < 0) return EFI_ACCESS_DENIED;
  UINTN Ch = PMIC_ARB_CHNLS_BASE + (0x10000U * (UINT32)Apid);
  MmioWrite32 (Ch + PMIC_ARB_WDATA0, Val);
  MmioWrite32 (Ch + PMIC_ARB_CMD, (PMIC_ARB_OP_EXT_WRITEL << 27) | ((Addr & 0xFFU) << 4));
  return WaitSpmi (Ch + PMIC_ARB_STATUS);
}

STATIC EFI_STATUS SpmiMaskWrite (IN UINT16 Addr, IN UINT8 Mask, IN UINT8 Val)
{
  UINT8 Cur = 0;
  EFI_STATUS St = SpmiRead (Addr, &Cur);
  if (EFI_ERROR (St)) return St;
  return SpmiWrite (Addr, (UINT8)((Cur & ~Mask) | (Val & Mask)));
}

STATIC BOOLEAN IsUsbDevicePath (IN EFI_DEVICE_PATH_PROTOCOL *Dp)
{
  if (Dp == NULL) return FALSE;
  for (; !IsDevicePathEnd (Dp); Dp = NextDevicePathNode (Dp)) {
    if (DevicePathType (Dp) == MESSAGING_DEVICE_PATH &&
        (DevicePathSubType (Dp) == MSG_USB_DP || DevicePathSubType (Dp) == MSG_USB_CLASS_DP)) {
      return TRUE;
    }
  }
  return FALSE;
}

STATIC EFI_STATUS EnablePm8150bOtgVbus (VOID)
{
  UINT8 Typec = 0;
  EFI_STATUS St = SpmiRead (TYPE_C_STATUS_4_REG, &Typec);
  if (EFI_ERROR (St)) return St;
  Print (L"PM8150B TYPE_C_STATUS_4 = 0x%02x\r\n", Typec);
  if ((Typec & (TYPEC_VBUS_STATUS | TYPEC_VBUS_ERROR)) != 0) {
    Print (L"External VBUS detected! Unplug PC cable first.\r\n");
    return EFI_ACCESS_DENIED;
  }
  St = SpmiMaskWrite (DCDC_OTG_CFG_REG, OTG_EN_SRC_CFG_BIT, 0);
  if (EFI_ERROR (St)) return St;
  St = SpmiMaskWrite (DCDC_CMD_OTG_REG, OTG_EN_BIT, OTG_EN_BIT);
  if (EFI_ERROR (St)) return St;
  MicroSecondDelay (50000);
  return EFI_SUCCESS;
}

STATIC EFI_STATUS TryBootFromUsbHandle (IN EFI_HANDLE ImageHandle, IN EFI_HANDLE FsHandle, IN CHAR16 *FilePath)
{
  EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *Fs = NULL;
  EFI_FILE_PROTOCOL *Root = NULL, *File = NULL;
  EFI_STATUS St = gBS->HandleProtocol (FsHandle, &gEfiSimpleFileSystemProtocolGuid, (VOID **)&Fs);
  if (EFI_ERROR (St)) return St;
  St = Fs->OpenVolume (Fs, &Root);
  if (EFI_ERROR (St)) return St;
  St = Root->Open (Root, &File, FilePath, EFI_FILE_MODE_READ, 0);
  if (EFI_ERROR (St)) {
    Root->Close (Root);
    return St;
  }
  File->Close (File);
  Root->Close (Root);

  Print (L"Found %s on USB! Loading...\r\n", FilePath);
  EFI_DEVICE_PATH_PROTOCOL *Dp = FileDevicePath (FsHandle, FilePath);
  EFI_HANDLE ChildHandle = NULL;
  St = gBS->LoadImage (FALSE, ImageHandle, Dp, NULL, 0, &ChildHandle);
  FreePool (Dp);
  Print (L"  LoadImage(%s): %r\r\n", FilePath, St);
  if (EFI_ERROR (St)) return St;

  Print (L"  Starting %s...\r\n", FilePath);
  UINTN ExitDataSize = 0;
  CHAR16 *ExitData = NULL;
  St = gBS->StartImage (ChildHandle, &ExitDataSize, &ExitData);
  Print (L"  StartImage returned: %r\r\n", St);
  return St;
}

EFI_STATUS
EFIAPI
PsycheOtgMain (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE *SystemTable)
{
  gBS->SetWatchdogTimer (0, 0, 0, NULL);
  Print (L"\r\n=== Xiaomi 12X USB Host (OTG) + Direct USB Boot ===\r\n");

  /* Wait if PC cable (external VBUS) is still plugged in */
  UINT8 Typec = 0;
  if (!EFI_ERROR (SpmiRead (TYPE_C_STATUS_4_REG, &Typec)) &&
      ((Typec & (TYPEC_VBUS_STATUS | TYPEC_VBUS_ERROR)) != 0)) {
    Print (L"External VBUS detected (0x%02x)! Unplug PC cable, plug USB drive,\r\n", Typec);
    Print (L"then press [Power] to continue (or [Vol Up] to cancel)...\r\n");
    UINTN Idx; EFI_INPUT_KEY K;
    gBS->WaitForEvent (1, &gST->ConIn->WaitForKey, &Idx);
    gST->ConIn->ReadKeyStroke (gST->ConIn, &K);
    if (K.ScanCode == SCAN_UP) return EFI_SUCCESS;
  }

  /* Step 1: Cleanly tear down ANY active USB mode (Device OR stale Host) */
  QCOM_USB_CONFIG_PROTOCOL_MIN *UsbCfg = NULL;
  EFI_STATUS StCfg = gBS->LocateProtocol (&mQcomUsbConfigProtocolGuid, NULL, (VOID **)&UsbCfg);
  if (!EFI_ERROR (StCfg) && UsbCfg != NULL) {
    EFI_STATUS StStopDev  = UsbCfg->StopController (UsbCfg, USB_CORE_0, USB_DEVICE_MODE_SS);
    EFI_STATUS StStopHost = UsbCfg->StopController (UsbCfg, USB_CORE_0, USB_HOST_MODE_XHCI);
    Print (L"1. Stop USB Core 0: dev=%r host=%r\r\n", StStopDev, StStopHost);
    gBS->Stall (200000);
  }

  /* Step 2: Enable PM8150B 5V OTG VBUS boost and let USB device power up */
  EFI_STATUS StVbus = EnablePm8150bOtgVbus ();
  Print (L"2. PM8150B 5V OTG VBUS: %r\r\n", StVbus);
  if (StVbus == EFI_ACCESS_DENIED) {
    Print (L"Press any button to return...\r\n");
    UINTN Idx; EFI_INPUT_KEY K;
    gBS->WaitForEvent (1, &gST->ConIn->WaitForKey, &Idx);
    gST->ConIn->ReadKeyStroke (gST->ConIn, &K);
    return EFI_SUCCESS;
  }
  gBS->Stall (300000);

  /* Step 3: Start fresh xHCI Host controller */
  if (!EFI_ERROR (StCfg) && UsbCfg != NULL) {
    EFI_STATUS StStart = UsbCfg->StartController (UsbCfg, USB_CORE_0, USB_HOST_MODE_XHCI);
    Print (L"3. Start xHCI Host: %r\r\n", StStart);
  }

  /* Step 4: Retry enumeration up to 6 times (800ms each) */
  EFI_HANDLE UsbFsHandle = NULL;
  for (UINTN Try = 1; Try <= 6; Try++) {
    gBS->Stall (800000);

    UINTN HcCnt = 0; EFI_HANDLE *Hc = NULL;
    if (!EFI_ERROR (gBS->LocateHandleBuffer (ByProtocol, &gEfiUsb2HcProtocolGuid, NULL, &HcCnt, &Hc))) {
      for (UINTN i = 0; i < HcCnt; i++) gBS->ConnectController (Hc[i], NULL, NULL, TRUE);
      FreePool (Hc);
    }

    UINTN BlkCnt = 0; EFI_HANDLE *Blk = NULL;
    if (!EFI_ERROR (gBS->LocateHandleBuffer (ByProtocol, &gEfiBlockIoProtocolGuid, NULL, &BlkCnt, &Blk))) {
      for (UINTN i = 0; i < BlkCnt; i++) {
        if (IsUsbDevicePath (DevicePathFromHandle (Blk[i]))) {
          gBS->ConnectController (Blk[i], NULL, NULL, TRUE);
        }
      }
      FreePool (Blk);
    }

    UINTN FsCnt = 0; EFI_HANDLE *Fs = NULL;
    if (!EFI_ERROR (gBS->LocateHandleBuffer (ByProtocol, &gEfiSimpleFileSystemProtocolGuid, NULL, &FsCnt, &Fs))) {
      for (UINTN i = 0; i < FsCnt; i++) {
        if (IsUsbDevicePath (DevicePathFromHandle (Fs[i]))) {
          UsbFsHandle = Fs[i];
          break;
        }
      }
      FreePool (Fs);
    }

    UINTN DevCnt = 0; EFI_HANDLE *Devs = NULL;
    gBS->LocateHandleBuffer (ByProtocol, &gEfiUsbIoProtocolGuid, NULL, &DevCnt, &Devs);
    Print (L"   Scan %u/6: UsbHc=%u UsbIo=%u UsbFS=%s\r\n",
           (UINT32)Try, (UINT32)HcCnt, (UINT32)DevCnt, UsbFsHandle ? L"FOUND" : L"no");
    if (Devs != NULL) {
      for (UINTN d = 0; d < DevCnt && d < 6; d++) {
        EFI_USB_IO_PROTOCOL *Uio = NULL;
        EFI_USB_DEVICE_DESCRIPTOR Desc;
        if (!EFI_ERROR (gBS->HandleProtocol (Devs[d], &gEfiUsbIoProtocolGuid, (VOID **)&Uio)) &&
            !EFI_ERROR (Uio->UsbGetDeviceDescriptor (Uio, &Desc))) {
          Print (L"     USB[%u]: %04x:%04x\r\n", (UINT32)d, Desc.IdVendor, Desc.IdProduct);
        }
      }
      FreePool (Devs);
    }
    if (UsbFsHandle != NULL) break;
  }

  if (UsbFsHandle != NULL) {
    Print (L"\r\nUSB FAT partition FOUND!\r\n");
    Print (L"  [Power/Enter] = Boot Linux (systemd-boot)\r\n");
    Print (L"  [Vol Up]      = Return to Boot Menu (OTG stays active)\r\n");
    UINTN Idx; EFI_INPUT_KEY K;
    gBS->WaitForEvent (1, &gST->ConIn->WaitForKey, &Idx);
    gST->ConIn->ReadKeyStroke (gST->ConIn, &K);
    if (K.ScanCode != SCAN_UP) {
      gBS->Stall (400000);
      gST->ConIn->Reset (gST->ConIn, FALSE);
      EFI_STATUS StB = TryBootFromUsbHandle (ImageHandle, UsbFsHandle, L"\\EFI\\BOOT\\BOOTAA64.EFI");
      if (EFI_ERROR (StB)) {
        Print (L"Fallback: trying \\linux.efi directly...\r\n");
        TryBootFromUsbHandle (ImageHandle, UsbFsHandle, L"\\linux.efi");
      }
      Print (L"\r\nPress any button to return to Boot Menu...\r\n");
      gBS->WaitForEvent (1, &gST->ConIn->WaitForKey, &Idx);
      gST->ConIn->ReadKeyStroke (gST->ConIn, &K);
    }
  } else {
    Print (L"\r\nNo USB FAT partition found (keyboard/mouse OTG is active).\r\n");
    Print (L"Press any button to return to Boot Menu...\r\n");
    UINTN Idx; EFI_INPUT_KEY K;
    gBS->WaitForEvent (1, &gST->ConIn->WaitForKey, &Idx);
    gST->ConIn->ReadKeyStroke (gST->ConIn, &K);
  }
  return EFI_SUCCESS;
}
