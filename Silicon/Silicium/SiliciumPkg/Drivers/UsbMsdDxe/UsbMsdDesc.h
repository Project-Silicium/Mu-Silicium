#ifndef _USB_MSD_DESC_H_
#define _USB_MSD_DESC_H_

#define USBMSD_INTERFACE_CLASS     0x08
#define USBMSD_INTERFACE_SUBCLASS  0x06
#define USBMSD_INTERFACE_PROTOCOL  0x50

#define USB_DESC_TYPE_DEVICE_QUALIFIER 0x06

#define USBMSD_STRING_INDEX_LANG   0
#define USBMSD_STRING_INDEX_MFR    1
#define USBMSD_STRING_INDEX_PROD   2
#define USBMSD_STRING_INDEX_SERIAL 3

#define USBMSD_EP_ADDR(Ep, In) ((UINT8)((Ep) | ((In) ? BIT7 : 0)))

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
} USBMSD_DEVICE_QUALIFIER_DESCRIPTOR;
#pragma pack()

#pragma pack(1)
typedef struct {
  EFI_USB_CONFIG_DESCRIPTOR    Config;
  EFI_USB_INTERFACE_DESCRIPTOR Interface;
  EFI_USB_ENDPOINT_DESCRIPTOR  EndpointIn;
  EFI_USB_ENDPOINT_DESCRIPTOR  EndpointOut;
} USBMSD_CONFIG_DESCRIPTOR;
#pragma pack()

STATIC EFI_USB_DEVICE_DESCRIPTOR mDeviceDescriptor = {
  sizeof (EFI_USB_DEVICE_DESCRIPTOR),
  USB_DESC_TYPE_DEVICE,
  0x0200,
  0x00,
  0x00,
  0x00,
  64,
  0x04E8,
  0x6421,
  0x0100,
  USBMSD_STRING_INDEX_MFR,
  USBMSD_STRING_INDEX_PROD,
  USBMSD_STRING_INDEX_SERIAL,
  1                                  
};

STATIC USBMSD_CONFIG_DESCRIPTOR mConfigDescriptor = {
  {
    sizeof (EFI_USB_CONFIG_DESCRIPTOR),
    USB_DESC_TYPE_CONFIG,
    sizeof (USBMSD_CONFIG_DESCRIPTOR),
    1,
    1,
    0,
    0x80,
    0xFA
  },
  {
    sizeof (EFI_USB_INTERFACE_DESCRIPTOR),
    USB_DESC_TYPE_INTERFACE,
    0,
    0,
    2,
    USBMSD_INTERFACE_CLASS,
    USBMSD_INTERFACE_SUBCLASS,
    USBMSD_INTERFACE_PROTOCOL,
    0
  },
  {
    sizeof (EFI_USB_ENDPOINT_DESCRIPTOR),
    USB_DESC_TYPE_ENDPOINT,
    USBMSD_EP_ADDR (USBMSD_BULK_EP, TRUE),
    USB_ENDPOINT_BULK,
    512,
    0
  },
  {
    sizeof (EFI_USB_ENDPOINT_DESCRIPTOR),
    USB_DESC_TYPE_ENDPOINT,
    USBMSD_EP_ADDR (USBMSD_BULK_EP, FALSE),
    USB_ENDPOINT_BULK,
    512,
    0
  }
};

STATIC USBMSD_DEVICE_QUALIFIER_DESCRIPTOR mDeviceQualifier = {
  sizeof (USBMSD_DEVICE_QUALIFIER_DESCRIPTOR),
  USB_DESC_TYPE_DEVICE_QUALIFIER,
  0x0200,
  0x00,
  0x00,
  0x00,
  64,
  1,
  0
};

STATIC UINT8 mStringLang[] = {
  4, USB_DESC_TYPE_STRING, 0x09, 0x04 // English, United States
};

STATIC UINT8 mStringManufacturer[] = {
  18, USB_DESC_TYPE_STRING,
  'S', 0, 'A', 0, 'M', 0, 'S', 0, 'U', 0, 'N', 0, 'G', 0, ' ', 0
};

STATIC UINT8 mStringProduct[] = {
  34, USB_DESC_TYPE_STRING,
  'U', 0, 'S', 0, 'B', 0, ' ', 0, 'M', 0, 'A', 0, 'S', 0, 'S', 0,
  ' ', 0, 'S', 0, 'T', 0, 'O', 0, 'R', 0, 'A', 0, 'G', 0, 'E', 0
};

STATIC UINT8 mStringSerial[130] = {
  18, USB_DESC_TYPE_STRING,
  '0', 0, '1', 0, '2', 0, '3', 0, '4', 0, '5', 0, '6', 0, '7', 0
};

STATIC EFI_USB_ENDPOINT_DESCRIPTOR *mEndpointTable[] = {
  &mConfigDescriptor.EndpointIn,
  &mConfigDescriptor.EndpointOut
};

STATIC EFI_USB_INTERFACE_INFO mInterfaceInfo = {
  &mConfigDescriptor.Interface,
  mEndpointTable
};

STATIC EFI_USB_INTERFACE_INFO *mInterfaceTable[] = {
  &mInterfaceInfo
};

STATIC EFI_USB_CONFIG_INFO mConfigInfo = {
  &mConfigDescriptor.Config,
  mInterfaceTable
};

STATIC EFI_USB_CONFIG_INFO *mConfigTable[] = {
  &mConfigInfo
};

#endif /* _USB_MSD_DESC_H_ */