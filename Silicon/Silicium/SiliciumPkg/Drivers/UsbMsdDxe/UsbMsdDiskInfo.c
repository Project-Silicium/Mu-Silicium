#include <Uefi.h>

#include <IndustryStandard/Emmc.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DevicePathLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Protocol/DiskInfo.h>

#include "UsbMsdDxe.h"

STATIC CONST CHAR8 mHexDigits[] = "0123456789ABCDEF";

STATIC
VOID
UsbMsdDecodeEmmcCid (
  IN OUT USBMSD_LUN *Lun,
  IN CONST EMMC_CID *Cid
  )
{
  CONST CHAR8 *Vendor;
  UINTN        Index;
  BOOLEAN      HasProduct;
  CHAR8        Product[16];
  CHAR8        Character;

  Vendor = NULL;
  switch (Cid->ManufacturerId) {
    case 0x02:
    case 0x45: Vendor = "SanDisk "; break;
    case 0x11: Vendor = "TOSHIBA "; break;
    case 0x13: Vendor = "MICRON  "; break;
    case 0x15: Vendor = "SAMSUNG "; break;
    case 0x70: Vendor = "KINGSTON"; break;
    case 0x90: Vendor = "SKHYNIX "; break;
  }

  if (Vendor != NULL) {
    CopyMem (Lun->VendorId, Vendor, sizeof (Lun->VendorId));
  } else {
    CopyMem (Lun->VendorId, "MMC-00  ", sizeof (Lun->VendorId));
    Lun->VendorId[4] = mHexDigits[Cid->ManufacturerId >> 4];
    Lun->VendorId[5] = mHexDigits[Cid->ManufacturerId & 0xF];
  }

  SetMem (Product, sizeof (Product), ' ');
  HasProduct = FALSE;
  for (Index = 0; Index < sizeof (Cid->ProductName); Index++) {
    Character = Cid->ProductName[sizeof (Cid->ProductName) - 1 - Index];
    if (Character >= 0x20 && Character <= 0x7E) {
      Product[Index] = Character;
      HasProduct |= (BOOLEAN)(Character != ' ');
    }
  }

  if (HasProduct) {
    CopyMem (Lun->ProductId, Product, sizeof (Product));
  }

  Lun->ProductRevision[0] = mHexDigits[Cid->ProductRevision >> 4];
  Lun->ProductRevision[1] = '.';
  Lun->ProductRevision[2] = mHexDigits[Cid->ProductRevision & 0xF];
  Lun->ProductRevision[3] = ' ';
}

STATIC
VOID
UsbMsdCopyInquiryField (
  OUT CHAR8      *Destination,
  IN CONST UINT8 *Source,
  IN UINTN        Size
  )
{
  CHAR8   Field[16];
  UINTN   Index;
  BOOLEAN HasText;

  SetMem (Field, sizeof (Field), ' ');
  HasText = FALSE;
  for (Index = 0; Index < Size; Index++) {
    if (Source[Index] >= 0x20 && Source[Index] <= 0x7E) {
      Field[Index] = (CHAR8)Source[Index];
      HasText |= (BOOLEAN)(Source[Index] != ' ');
    }
  }

  if (HasText) {
    CopyMem (Destination, Field, Size);
  }
}

VOID
UsbMsdReadDiskInfo (IN OUT USBMSD_LUN *Lun)
{
  EFI_STATUS                Status;
  EFI_HANDLE               *Handles;
  UINTN                     HandleCount;
  UINTN                     Index;
  EFI_BLOCK_IO_PROTOCOL    *BlockIo;
  EFI_DISK_INFO_PROTOCOL   *DiskInfo;
  EFI_DEVICE_PATH_PROTOCOL *DevicePath;
  EMMC_CID                  Cid;
  UINT8                     Inquiry[36];
  UINT32                    Size;

  CopyMem (Lun->VendorId, "UEFI    ", sizeof (Lun->VendorId));
  CopyMem (Lun->ProductId, "Mass Storage    ", sizeof (Lun->ProductId));
  CopyMem (Lun->ProductRevision, "1.00", sizeof (Lun->ProductRevision));
  if (Lun->BlkIo == NULL) {
    return;
  }

  Status = gBS->LocateHandleBuffer (ByProtocol, &gEfiDiskInfoProtocolGuid,
                                   NULL, &HandleCount, &Handles);
  if (EFI_ERROR (Status)) {
    return;
  }

  for (Index = 0; Index < HandleCount; Index++) {
    Status = gBS->HandleProtocol (Handles[Index], &gEfiBlockIoProtocolGuid, (VOID **)&BlockIo);
    if (EFI_ERROR (Status) || BlockIo != Lun->BlkIo) {
      continue;
    }

    Status = gBS->HandleProtocol (Handles[Index], &gEfiDiskInfoProtocolGuid, (VOID **)&DiskInfo);
    if (EFI_ERROR (Status) || DiskInfo->Inquiry == NULL) {
      break;
    }

    if (CompareGuid (&DiskInfo->Interface, &gEfiDiskInfoUfsInterfaceGuid)) {
      ZeroMem (Inquiry, sizeof (Inquiry));
      Size = sizeof (Inquiry);
      Status = DiskInfo->Inquiry (DiskInfo, Inquiry, &Size);
      if (!EFI_ERROR (Status) && Size >= sizeof (Inquiry) &&
          Inquiry[4] >= sizeof (Inquiry) - 5) {
        UsbMsdCopyInquiryField (Lun->VendorId, &Inquiry[8], sizeof (Lun->VendorId));
        UsbMsdCopyInquiryField (Lun->ProductId, &Inquiry[16], sizeof (Lun->ProductId));
        UsbMsdCopyInquiryField (Lun->ProductRevision, &Inquiry[32], sizeof (Lun->ProductRevision));
      }
      break;
    }

    DevicePath = DevicePathFromHandle (Handles[Index]);
    if (!CompareGuid (&DiskInfo->Interface, &gEfiDiskInfoSdMmcInterfaceGuid) ||
        DevicePath == NULL || DevicePathType (DevicePath) != HARDWARE_DEVICE_PATH ||
        DevicePathSubType (DevicePath) != HW_VENDOR_DP ||
        DevicePathNodeLength (DevicePath) < sizeof (VENDOR_DEVICE_PATH) ||
        !CompareGuid (&((VENDOR_DEVICE_PATH *)DevicePath)->Guid, &gEfiEmmcUserPartitionGuid)) {
      break;
    }

    ZeroMem (&Cid, sizeof (Cid));
    Size = sizeof (Cid);
    Status = DiskInfo->Inquiry (DiskInfo, &Cid, &Size);
    if (!EFI_ERROR (Status) && Size == sizeof (Cid)) {
      UsbMsdDecodeEmmcCid (Lun, &Cid);
    }

    break;
  }

  FreePool (Handles);
}
