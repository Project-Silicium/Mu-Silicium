/**
  USB Descriptors for the Mass Storage Function.

  Values follow the USB 2.0 Specification and the USB Mass Storage Class
  Bulk-Only Transport Revision 1.0.
**/

#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/UefiBootServicesTableLib.h>

#include <IndustryStandard/Usb.h>

#include "UsbMsdDxe.h"
#include "UsbMsdDesc.h"

EFI_USB_DEVICE_INFO UsbMsdDeviceInfo = {
  &mDeviceDescriptor,
  mConfigTable
};

/**
  Replaces the placeholder Serial Number String with the one reported by the
  Controller. A missing or oversized Serial leaves the placeholder in place,
  which is cosmetic only.

  @param[in] Dev           - The Device Instance.
**/
STATIC
VOID
UsbMsdBuildSerialNumber (IN USBMSD_DEV *Dev)
{
  EFI_STATUS Status;
  CHAR16     Serial[64];
  UINTN      Size;
  UINTN      Length;

  Size   = sizeof (Serial);
  Status = Dev->UsbfnIo->GetDeviceInfo (Dev->UsbfnIo, EfiUsbDeviceInfoSerialNumber, &Size, Serial);
  if (EFI_ERROR (Status)) {
    return;
  }

  if (Size < sizeof (CHAR16) * 2) {
    return;
  }

  Length = Size - sizeof (CHAR16);

  if (Length + 2 > sizeof (mStringSerial)) {
    return;
  }

  mStringSerial[0] = (UINT8)(Length + 2);
  mStringSerial[1] = USB_DESC_TYPE_STRING;

  CopyMem (&mStringSerial[2], Serial, Length);
}

/**
  Patches the Bulk Endpoint Max Packet Size to match the negotiated Bus Speed.

  The Controller enables its Endpoints from its own Speed lookup, but the Host
  reads these Descriptors, so the two have to agree.

  @param[in] Dev           - The Device Instance.
**/
STATIC
VOID
UsbMsdUpdateEndpointPacketSize (IN USBMSD_DEV *Dev)
{
  EFI_STATUS Status;
  UINT16     MaxPacketSize;

  Status = Dev->UsbfnIo->GetEndpointMaxPacketSize (Dev->UsbfnIo, UsbEndpointBulk, Dev->Speed, &MaxPacketSize);
  if (EFI_ERROR (Status) || MaxPacketSize == 0) {
    return;
  }

  mConfigDescriptor.EndpointIn.MaxPacketSize  = MaxPacketSize;
  mConfigDescriptor.EndpointOut.MaxPacketSize = MaxPacketSize;
}

EFI_STATUS
UsbMsdGetDescriptor (
  IN  USBMSD_DEV *Dev,
  IN  UINT16      Value,
  OUT VOID      **Buffer,
  OUT UINTN      *Length)
{
  UINT8 Type  = (UINT8)(Value >> 8);
  UINT8 Index = (UINT8)(Value & 0xFF);

  switch (Type) {
    case USB_DESC_TYPE_DEVICE:
      UsbMsdBuildSerialNumber (Dev);

      *Buffer = &mDeviceDescriptor;
      *Length = sizeof (mDeviceDescriptor);

      return EFI_SUCCESS;

    case USB_DESC_TYPE_CONFIG:
      UsbMsdUpdateEndpointPacketSize (Dev);

      *Buffer = &mConfigDescriptor;
      *Length = sizeof (mConfigDescriptor);

      return EFI_SUCCESS;

    case USB_DESC_TYPE_DEVICE_QUALIFIER:
      *Buffer = &mDeviceQualifier;
      *Length = sizeof (mDeviceQualifier);

      return EFI_SUCCESS;

    case USB_DESC_TYPE_STRING:
      switch (Index) {
        case USBMSD_STRING_INDEX_LANG:
          *Buffer = mStringLang;
          *Length = mStringLang[0];

          return EFI_SUCCESS;

        case USBMSD_STRING_INDEX_MFR:
          *Buffer = mStringManufacturer;
          *Length = mStringManufacturer[0];

          return EFI_SUCCESS;

        case USBMSD_STRING_INDEX_PROD:
          *Buffer = mStringProduct;
          *Length = mStringProduct[0];

          return EFI_SUCCESS;

        case USBMSD_STRING_INDEX_SERIAL:
          UsbMsdBuildSerialNumber (Dev);

          *Buffer = mStringSerial;
          *Length = mStringSerial[0];

          return EFI_SUCCESS;

        default:
          return EFI_NOT_FOUND;
      }

    default:
      return EFI_NOT_FOUND;
  }
}
