#include <Uefi.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/DevicePathLib.h>
#include <Library/IoLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/PrintLib.h>
#include <Library/TimerLib.h>
#include <Library/UefiBootManagerLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/UefiLib.h>
#include <Protocol/BlockIo.h>
#include <IndustryStandard/Usb.h>
#include <Protocol/UsbIo.h>

typedef EFI_USB_STRING_DESCRIPTOR USB_STRING_DESCRIPTOR;
#pragma pack(1)
typedef struct {
  UINT8  Length;
  UINT8  DescriptorType;
  UINT16 BcdUSB;
  UINT8  DeviceClass;
  UINT8  DeviceSubClass;
  UINT8  DeviceProtocol;
  UINT8  MaxPacketSize0;
  UINT8  NumConfigurations;
  UINT8  Reserved;
} USB_DEVICE_QUALIFIER_DESCRIPTOR;
#pragma pack()

typedef enum {
  UsbDeviceEventNoEvent,
  UsbDeviceEventDeviceStateChange,
  UsbDeviceEventTransferNotification,
  UsbDeviceEventOemEvent
} USB_DEVICE_EVENT;

typedef enum {
  UsbDeviceTransferStatusActive,
  UsbDeviceTransferStatusCompleteOK,
  UsbDeviceTransferStatusCancelled,
  UsbDeviceTransferStatusCompleteError
} USB_DEVICE_TRANSFER_STATUS;

typedef enum {
  UsbDeviceStateConnected,
  UsbDeviceStateDisconnected
} USB_DEVICE_STATE;

typedef struct {
  USB_DEVICE_TRANSFER_STATUS Status;
  UINT8 EndpointIndex;
  UINTN BytesCompleted;
  VOID *DataBuffer;
} USB_DEVICE_TRANSFER_OUTCOME;

typedef struct {
  EFI_GUID DataGuid;
  UINTN VersionNumber;
  UINTN Size;
  VOID *Context;
} USB_DEVICE_OEM_DATA;

typedef union {
  USB_DEVICE_STATE DeviceState;
  USB_DEVICE_TRANSFER_OUTCOME TransferOutcome;
  USB_DEVICE_OEM_DATA OemData;
} USB_DEVICE_EVENT_DATA;

typedef EFI_STATUS (*USB_DEVICE_START) (
  IN EFI_USB_DEVICE_DESCRIPTOR *DeviceDescriptor,
  IN VOID **Descriptors,
  IN USB_DEVICE_QUALIFIER_DESCRIPTOR *DeviceQualifierDescriptor,
  IN VOID *BinaryDeviceOjectStore,
  IN UINT8 StringDescriptorCount,
  IN USB_STRING_DESCRIPTOR **StringDescritors);
typedef EFI_STATUS (*USB_DEVICE_SEND) (IN UINT8 EndpointIndex, IN UINTN Size, IN VOID *Buffer);
typedef EFI_STATUS (EFIAPI *USB_DEVICE_HANDLE_EVENT) (OUT USB_DEVICE_EVENT *Event, OUT UINTN *DataSize, OUT USB_DEVICE_EVENT_DATA *EventData);
typedef EFI_STATUS (EFIAPI *USB_DEVICE_ALLOCATE_TRANSFER_BUFFER) (IN UINTN Size, OUT VOID **Buffer);
typedef EFI_STATUS (EFIAPI *USB_DEVICE_FREE_TRANSFER_BUFFER) (IN VOID *Buffer);
typedef EFI_STATUS (*USB_DEVICE_STOP) (VOID);

typedef struct {
  UINTN Revision;
  USB_DEVICE_START Start;
  USB_DEVICE_SEND Send;
  USB_DEVICE_HANDLE_EVENT HandleEvent;
  USB_DEVICE_ALLOCATE_TRANSFER_BUFFER AllocateTransferBuffer;
  USB_DEVICE_FREE_TRANSFER_BUFFER FreeTransferBuffer;
  USB_DEVICE_STOP Stop;
  VOID *AbortXfer;
  VOID *SetEndpointStallState;
  VOID *StartEx;
} EFI_USB_DEVICE_PROTOCOL;

extern EFI_GUID gEfiUsbDeviceProtocolGuid;
#include <Protocol/GraphicsOutput.h>
#include <Protocol/LoadedImage.h>
#include <Protocol/SimpleFileSystem.h>
#include <Protocol/SimplePointer.h>
#include <Protocol/Usb2HostController.h>
#include <Protocol/UsbIo.h>

typedef EFI_STATUS (EFIAPI *PMIC_PWRON_SET_SPARE_REG)(
  IN UINT32 PmicDeviceIndex,
  IN UINT32 SpareReg,
  IN UINT8  Data,
  IN UINT8  Mask
);

typedef struct {
  UINT64                    Revision;
  VOID                     *Fn[4];
  PMIC_PWRON_SET_SPARE_REG  SetSpareReg;
} QCOM_PMIC_PWRON_MIN;

STATIC EFI_GUID mQcomPmicPwrOnGuid = {
  0x9BA45B66, 0xEFA4, 0x441C, { 0xA3, 0xE4, 0xED, 0x22, 0x24, 0x78, 0x6B, 0xE2 }
};

STATIC EFI_GUID mUiAppFileGuid = {
  0x462CAA21, 0x7614, 0x4503, { 0x83, 0x6E, 0x8A, 0xB6, 0xF4, 0x66, 0x23, 0x31 }
};

STATIC EFI_GUID mFormBrowser2Guid = {
  0xb9d4c360, 0xbcfb, 0x4f9b, { 0x92, 0x98, 0x53, 0xc1, 0x36, 0x98, 0x22, 0x58 }
};

STATIC EFI_GUID mFormDisplayEngineGuid = {
  0x9bbe29e9, 0xfda1, 0x41ec, { 0xad, 0x52, 0x45, 0x22, 0x13, 0x74, 0x2d, 0x2e }
};

#define PSYCHE_LOG_BASE      0x9E400000ULL
#define PSYCHE_LOG_MAGIC     0x474F4C50U
#define PSYCHE_LOG_CAPACITY  (512U * 1024U)

typedef struct {
  UINT32 Magic;
  UINT32 WritePos;
  UINT32 TotalBytes;
  UINT32 Reserved;
  UINT8  Data[PSYCHE_LOG_CAPACITY];
} PSYCHE_RAM_LOG;

#define EP_BULK_IN   0x81
#define EP_BULK_OUT  0x01

#pragma pack(1)
typedef struct {
  EFI_USB_CONFIG_DESCRIPTOR    Config;
  EFI_USB_INTERFACE_DESCRIPTOR Interface;
  EFI_USB_ENDPOINT_DESCRIPTOR  EpIn;
  EFI_USB_ENDPOINT_DESCRIPTOR  EpOut;
} DBG_CFG_DESC;
#pragma pack()

STATIC EFI_USB_DEVICE_DESCRIPTOR mDevDesc = {
  sizeof (EFI_USB_DEVICE_DESCRIPTOR), USB_DESC_TYPE_DEVICE,
  0x0200, 0xFF, 0x00, 0x00, 64,
  0x1209, 0x120A, 0x0100,
  1, 2, 3, 1
};

STATIC DBG_CFG_DESC mCfgDesc = {
  { sizeof (EFI_USB_CONFIG_DESCRIPTOR), USB_DESC_TYPE_CONFIG, sizeof (DBG_CFG_DESC), 1, 1, 0, 0x80, 0xFA },
  { sizeof (EFI_USB_INTERFACE_DESCRIPTOR), USB_DESC_TYPE_INTERFACE, 0, 0, 2, 0xFF, 0x00, 0x00, 0 },
  { sizeof (EFI_USB_ENDPOINT_DESCRIPTOR), USB_DESC_TYPE_ENDPOINT, EP_BULK_IN,  USB_ENDPOINT_BULK, 512, 0 },
  { sizeof (EFI_USB_ENDPOINT_DESCRIPTOR), USB_DESC_TYPE_ENDPOINT, EP_BULK_OUT, USB_ENDPOINT_BULK, 512, 0 }
};

STATIC USB_DEVICE_QUALIFIER_DESCRIPTOR mQualDesc = {
  sizeof (USB_DEVICE_QUALIFIER_DESCRIPTOR), 6, 0x0200, 0xFF, 0, 0, 64, 1, 0
};

STATIC UINT8 mStrLang[] = { 4, 3, 0x09, 0x04 };
STATIC UINT8 mStrMfr[]  = { 14, 3, 'X',0,'i',0,'a',0,'o',0,'m',0,'i',0 };
STATIC UINT8 mStrProd[] = { 26, 3, 'p',0,'s',0,'y',0,'c',0,'h',0,'e',0,' ',0,'D',0,'e',0,'b',0,'u',0,'g',0 };
STATIC UINT8 mStrSer[]  = { 14, 3, 'P',0,'S',0,'Y',0,'C',0,'H',0,'E',0 };

STATIC VOID *mDescArray[] = { &mCfgDesc };
STATIC USB_STRING_DESCRIPTOR *mStrArray[] = {
  (USB_STRING_DESCRIPTOR *)mStrLang,
  (USB_STRING_DESCRIPTOR *)mStrMfr,
  (USB_STRING_DESCRIPTOR *)mStrProd,
  (USB_STRING_DESCRIPTOR *)mStrSer
};

STATIC EFI_GUID mQcomUsbConfigGuid = {
  0xE722B03F, 0xB250, 0x42CE, { 0x8E, 0xBD, 0x5B, 0xD5, 0x18, 0x12, 0xD0, 0x37 }
};

STATIC UINTN AppendStr (CHAR8 *Dst, UINTN Pos, UINTN Max, CONST CHAR8 *Fmt, ...)
{
  if (Pos + 1 >= Max) return Pos;
  VA_LIST Args;
  VA_START (Args, Fmt);
  UINTN n = AsciiVSPrint (Dst + Pos, Max - Pos, Fmt, Args);
  VA_END (Args);
  return Pos + n;
}

STATIC UINTN BuildDiagReport (CHAR8 *Out, UINTN Max)
{
  UINTN P = 0;
  P = AppendStr (Out, P, Max, "=== Xiaomi 12X (psyche) Live UEFI Diagnostics ===\n");

  EFI_STATUS St;
  UINTN Cnt = 0;
  EFI_HANDLE *H = NULL;

  St = gBS->LocateHandleBuffer (ByProtocol, &gEfiSimpleFileSystemProtocolGuid, NULL, &Cnt, &H);
  P = AppendStr (Out, P, Max, "SimpleFileSystem handles: %u (%r)\n", (UINT32)Cnt, St);
  if (!EFI_ERROR (St) && H != NULL) {
    for (UINTN i = 0; i < Cnt && i < 16; i++) {
      CHAR16 *Txt = ConvertDevicePathToText (DevicePathFromHandle (H[i]), TRUE, TRUE);
      P = AppendStr (Out, P, Max, "  FS[%u]: %s\n", (UINT32)i, Txt ? Txt : L"NULL");
      if (Txt) FreePool (Txt);
    }
    FreePool (H);
  }

  Cnt = 0; H = NULL;
  St = gBS->LocateHandleBuffer (ByProtocol, &gEfiBlockIoProtocolGuid, NULL, &Cnt, &H);
  P = AppendStr (Out, P, Max, "BlockIo handles: %u (%r)\n", (UINT32)Cnt, St);
  if (H) FreePool (H);

  Cnt = 0; H = NULL;
  St = gBS->LocateHandleBuffer (ByProtocol, &gEfiUsb2HcProtocolGuid, NULL, &Cnt, &H);
  P = AppendStr (Out, P, Max, "Usb2Hc handles: %u (%r)\n", (UINT32)Cnt, St);
  if (H) FreePool (H);

  Cnt = 0; H = NULL;
  St = gBS->LocateHandleBuffer (ByProtocol, &gEfiUsbIoProtocolGuid, NULL, &Cnt, &H);
  P = AppendStr (Out, P, Max, "UsbIo handles: %u (%r)\n", (UINT32)Cnt, St);
  if (H) FreePool (H);

  Cnt = 0; H = NULL;
  St = gBS->LocateHandleBuffer (ByProtocol, &gEfiSimplePointerProtocolGuid, NULL, &Cnt, &H);
  P = AppendStr (Out, P, Max, "SimplePointer handles: %u (%r)\n", (UINT32)Cnt, St);
  if (H) FreePool (H);

  VOID *UsbCfg = NULL;
  St = gBS->LocateProtocol (&mQcomUsbConfigGuid, NULL, &UsbCfg);
  P = AppendStr (Out, P, Max, "QcomUsbConfig: %r (ptr=0x%lx)\n", St, (UINTN)UsbCfg);

  VOID *PwrOn = NULL;
  St = gBS->LocateProtocol (&mQcomPmicPwrOnGuid, NULL, &PwrOn);
  P = AppendStr (Out, P, Max, "QcomPmicPwrOn: %r (ptr=0x%lx)\n", St, (UINTN)PwrOn);

  VOID *Fb2 = NULL, *Fde = NULL;
  St = gBS->LocateProtocol (&mFormBrowser2Guid, NULL, &Fb2);
  P = AppendStr (Out, P, Max, "FormBrowser2: %r (ptr=0x%lx)\n", St, (UINTN)Fb2);
  St = gBS->LocateProtocol (&mFormDisplayEngineGuid, NULL, &Fde);
  P = AppendStr (Out, P, Max, "FormDisplayEngine: %r (ptr=0x%lx)\n", St, (UINTN)Fde);

  volatile PSYCHE_RAM_LOG *Log = (volatile PSYCHE_RAM_LOG *)(UINTN)PSYCHE_LOG_BASE;
  P = AppendStr (Out, P, Max, "RAM Log: magic=0x%08x writePos=%u total=%u\n",
                 Log->Magic, Log->WritePos, Log->TotalBytes);
  return P;
}

STATIC UINTN CopyRamLog (CHAR8 *Out, UINTN Max)
{
  volatile PSYCHE_RAM_LOG *Log = (volatile PSYCHE_RAM_LOG *)(UINTN)PSYCHE_LOG_BASE;
  if (Log->Magic != PSYCHE_LOG_MAGIC) {
    return AsciiSPrint (Out, Max, "RAM Log not initialized (magic=0x%08x)\n", Log->Magic);
  }
  UINT32 Total = Log->TotalBytes;
  UINT32 Wp    = Log->WritePos;
  UINT32 Len   = (Total < PSYCHE_LOG_CAPACITY) ? Total : PSYCHE_LOG_CAPACITY;
  if (Len > Max) Len = (UINT32)Max;

  if (Total <= PSYCHE_LOG_CAPACITY) {
    UINT32 Start = (Total > Len) ? (Total - Len) : 0;
    CopyMem (Out, (VOID *)(Log->Data + Start), Len);
  } else {
    UINT32 Tail = PSYCHE_LOG_CAPACITY - Wp;
    if (Len <= Tail) {
      CopyMem (Out, (VOID *)(Log->Data + Wp + (Tail - Len)), Len);
    } else {
      UINT32 First = Len - Wp;
      if (First > Tail) First = Tail;
      CopyMem (Out, (VOID *)(Log->Data + PSYCHE_LOG_CAPACITY - First), First);
      CopyMem (Out + First, (VOID *)Log->Data, Len - First);
    }
  }
  return Len;
}

EFI_STATUS
EFIAPI
PsycheUsbDebugMain (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE *SystemTable)
{
  gBS->SetWatchdogTimer (0, 0, 0, NULL);
  Print (L"\r\n=== Xiaomi 12X (psyche) USB Debug Server (1209:120A) ===\r\n");

  EFI_USB_DEVICE_PROTOCOL *Usb = NULL;
  EFI_STATUS St = gBS->LocateProtocol (&gEfiUsbDeviceProtocolGuid, NULL, (VOID **)&Usb);
  Print (L"Locate EFI_USB_DEVICE_PROTOCOL: %r\r\n", St);
  if (EFI_ERROR (St) || Usb == NULL) {
    gBS->Stall (4000000);
    return St;
  }

  St = Usb->Start (&mDevDesc, mDescArray, &mQualDesc, NULL, 4, mStrArray);
  Print (L"UsbDevice->Start (1209:120A): %r\r\n", St);
  if (EFI_ERROR (St)) {
    gBS->Stall (4000000);
    return St;
  }

  VOID *RxBuf = NULL;
  VOID *TxBuf = NULL;
  UINTN TxCap = 128 * 1024;
  Usb->AllocateTransferBuffer (4096, &RxBuf);
  Usb->AllocateTransferBuffer (TxCap, &TxBuf);

  Print (L"Listening on USB 1209:120A! [Vol Up] = Exit to Boot Menu\r\n");

  BOOLEAN Connected = FALSE;
  BOOLEAN RxQueued  = FALSE;
  BOOLEAN TxBusy    = FALSE;
  BOOLEAN Running   = TRUE;

  while (Running) {
    // Check Volume Up to exit cleanly
    EFI_INPUT_KEY Key;
    if (!EFI_ERROR (gST->ConIn->ReadKeyStroke (gST->ConIn, &Key))) {
      if (Key.ScanCode == SCAN_UP) {
        break;
      }
    }

    USB_DEVICE_EVENT Ev = UsbDeviceEventNoEvent;
    UINTN EvSize = sizeof (USB_DEVICE_EVENT_DATA);
    USB_DEVICE_EVENT_DATA EvData;
    ZeroMem (&EvData, sizeof (EvData));

    St = Usb->HandleEvent (&Ev, &EvSize, &EvData);
    if (EFI_ERROR (St)) {
      continue;
    }

    if (Ev == UsbDeviceEventDeviceStateChange) {
      if (EvData.DeviceState == UsbDeviceStateConnected) {
        Connected = TRUE;
        Print (L"USB Host connected!\r\n");
        if (!RxQueued) {
          RxQueued = (Usb->Send (EP_BULK_OUT, 512, RxBuf) == EFI_SUCCESS);
        }
      } else {
        Connected = FALSE;
        RxQueued  = FALSE;
        TxBusy    = FALSE;
      }
    } else if (Ev == UsbDeviceEventTransferNotification) {
      USB_DEVICE_TRANSFER_OUTCOME *Tr = &EvData.TransferOutcome;
      if ((Tr->EndpointIndex == EP_BULK_OUT) || (Tr->EndpointIndex == 1 && Tr->DataBuffer == RxBuf)) {
        RxQueued = FALSE;
        if (Tr->Status == UsbDeviceTransferStatusCompleteOK && Tr->BytesCompleted > 0 && !TxBusy) {
          UINT8 Cmd = ((UINT8 *)RxBuf)[0];
          Print (L"CMD: '%c'\r\n", (CHAR16)Cmd);

          UINT32 PayloadLen = 0;
          CHAR8 *Out = (CHAR8 *)TxBuf + 4;
          UINTN MaxPayload = TxCap - 4;

          if (Cmd == 'L') {
            PayloadLen = (UINT32)CopyRamLog (Out, MaxPayload);
          } else if (Cmd == 'D') {
            PayloadLen = (UINT32)BuildDiagReport (Out, MaxPayload);
          } else if (Cmd == 'F') {
            QCOM_PMIC_PWRON_MIN *PwrOn = NULL;
            EFI_STATUS StLoc = gBS->LocateProtocol (&mQcomPmicPwrOnGuid, NULL, (VOID **)&PwrOn);
            EFI_STATUS StSet = EFI_NOT_FOUND;
            if (!EFI_ERROR (StLoc) && PwrOn != NULL && PwrOn->SetSpareReg != NULL) {
              /* PMIC 0 (PM8150), EFI_PM_PON_SOFT_SPARE=3, FASTBOOT_MODE=2 (<<1 = 0x04), mask=0xFE */
              StSet = PwrOn->SetSpareReg (0, 3, (UINT8)(2U << 1), 0xFE);
            }
            PayloadLen = (UINT32)AsciiSPrint (Out, MaxPayload,
              "Rebooting to Fastboot (PmicPwrOn=%r SetSpareReg=%r)...\n", StLoc, StSet);
            *(UINT32 *)TxBuf = PayloadLen;
            Usb->Send (EP_BULK_IN, PayloadLen + 4, TxBuf);
            gBS->Stall (500000);
            Usb->Stop ();
            gRT->ResetSystem (EfiResetCold, EFI_SUCCESS, 0, NULL);
          } else if (Cmd == 'E') {
            /* Set fastboot safety net before ConnectAll */
            QCOM_PMIC_PWRON_MIN *PwrOn = NULL;
            if (!EFI_ERROR (gBS->LocateProtocol (&mQcomPmicPwrOnGuid, NULL, (VOID **)&PwrOn)) && PwrOn && PwrOn->SetSpareReg) {
              PwrOn->SetSpareReg (0, 3, (UINT8)(2U << 1), 0xFE);
            }
            DEBUG ((DEBUG_ERROR, "[DBG] Calling EfiBootManagerConnectAll()...\n"));
            EfiBootManagerConnectAll ();
            DEBUG ((DEBUG_ERROR, "[DBG] EfiBootManagerConnectAll() DONE! Calling RefreshAllBootOption()...\n"));
            EfiBootManagerRefreshAllBootOption ();
            DEBUG ((DEBUG_ERROR, "[DBG] RefreshAllBootOption() DONE!\n"));
            PayloadLen = (UINT32)AsciiSPrint (Out, MaxPayload, "ConnectAll + RefreshAllBootOption SUCCESS!\n");
          } else if (Cmd == 'U') {
            /* Set fastboot safety net in case UiApp crashes/reboots */
            QCOM_PMIC_PWRON_MIN *PwrOn = NULL;
            if (!EFI_ERROR (gBS->LocateProtocol (&mQcomPmicPwrOnGuid, NULL, (VOID **)&PwrOn)) && PwrOn && PwrOn->SetSpareReg) {
              PwrOn->SetSpareReg (0, 3, (UINT8)(2U << 1), 0xFE);
            }
            EFI_LOADED_IMAGE_PROTOCOL *Li = NULL;
            EFI_STATUS StLi = gBS->HandleProtocol (ImageHandle, &gEfiLoadedImageProtocolGuid, (VOID **)&Li);
            EFI_STATUS StLoad = EFI_NOT_FOUND, StStart = EFI_NOT_FOUND;
            if (!EFI_ERROR (StLi) && Li != NULL) {
              MEDIA_FW_VOL_FILEPATH_DEVICE_PATH FileNode;
              EfiInitializeFwVolDevicepathNode (&FileNode, &mUiAppFileGuid);
              EFI_DEVICE_PATH_PROTOCOL *Dp = AppendDevicePathNode (
                DevicePathFromHandle (Li->DeviceHandle), (EFI_DEVICE_PATH_PROTOCOL *)&FileNode);
              EFI_HANDLE UiHandle = NULL;
              StLoad = gBS->LoadImage (FALSE, ImageHandle, Dp, NULL, 0, &UiHandle);
              if (Dp) FreePool (Dp);
              if (!EFI_ERROR (StLoad)) {
                PayloadLen = (UINT32)AsciiSPrint (Out, MaxPayload, "UiApp LoadImage=Success, launching UiApp now!\n");
                *(UINT32 *)TxBuf = PayloadLen;
                Usb->Send (EP_BULK_IN, PayloadLen + 4, TxBuf);
                gBS->Stall (300000);
                StStart = gBS->StartImage (UiHandle, NULL, NULL);
                /* If UiApp returns (or user exits), we resume USB Debug! */
                PayloadLen = (UINT32)AsciiSPrint (Out, MaxPayload, "UiApp returned: %r\n", StStart);
                Print (L"UiApp returned: %r\r\n", StStart);
                goto skip_send;
              }
            }
            PayloadLen = (UINT32)AsciiSPrint (Out, MaxPayload, "UiApp test: Li=%r Load=%r Start=%r\n", StLi, StLoad, StStart);
          } else if (Cmd == 'R') {
            PayloadLen = (UINT32)AsciiSPrint (Out, MaxPayload, "Rebooting...\n");
            *(UINT32 *)TxBuf = PayloadLen;
            Usb->Send (EP_BULK_IN, PayloadLen + 4, TxBuf);
            gBS->Stall (500000);
            Usb->Stop ();
            gRT->ResetSystem (EfiResetCold, EFI_SUCCESS, 0, NULL);
          } else if (Cmd == 'M') {
            PayloadLen = (UINT32)AsciiSPrint (Out, MaxPayload, "Exiting to Boot Menu...\n");
            *(UINT32 *)TxBuf = PayloadLen;
            Usb->Send (EP_BULK_IN, PayloadLen + 4, TxBuf);
            gBS->Stall (300000);
            Running = FALSE;
            break;
          } else {
            PayloadLen = (UINT32)AsciiSPrint (Out, MaxPayload, "Unknown cmd '%c'. Use L, D, F, R, M.\n", Cmd);
          }

          *(UINT32 *)TxBuf = PayloadLen;
          TxBusy = (Usb->Send (EP_BULK_IN, PayloadLen + 4, TxBuf) == EFI_SUCCESS);
skip_send:
          ;
        }
        if (Connected && !RxQueued && Running) {
          RxQueued = (Usb->Send (EP_BULK_OUT, 512, RxBuf) == EFI_SUCCESS);
        }
      } else if ((Tr->EndpointIndex == EP_BULK_IN) || (Tr->DataBuffer == TxBuf)) {
        TxBusy = FALSE;
      }
    }
  }

  Usb->Stop ();
  if (RxBuf) Usb->FreeTransferBuffer (RxBuf);
  if (TxBuf) Usb->FreeTransferBuffer (TxBuf);
  return EFI_SUCCESS;
}
