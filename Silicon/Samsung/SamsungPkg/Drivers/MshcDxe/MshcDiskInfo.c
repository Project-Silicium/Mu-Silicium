#include <Uefi.h>

#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>

#include "MshcDxe.h"

EFI_STATUS
EFIAPI
MshcDiskInfoInquiry (
  IN EFI_DISK_INFO_PROTOCOL *This,
  IN OUT VOID              *InquiryData,
  IN OUT UINT32            *InquiryDataSize
  )
{
  MSHC_INSTANCE *Instance;
  UINT32         Cid[4];
  UINT32         BufferSize;
  UINTN          Index;

  if (This == NULL || InquiryDataSize == NULL) {
    return EFI_INVALID_PARAMETER;
  }

  BufferSize = *InquiryDataSize;
  *InquiryDataSize = sizeof (Cid);
  if (BufferSize < sizeof (Cid)) {
    return EFI_BUFFER_TOO_SMALL;
  }

  if (InquiryData == NULL) {
    return EFI_INVALID_PARAMETER;
  }

  Instance = MSHC_INSTANCE_FROM_DISKINFO (This);
  if (!Instance->Media.MediaPresent) {
    return EFI_NO_MEDIA;
  }

  for (Index = 0; Index < ARRAY_SIZE (Cid); Index++) {
    Cid[Index] = Instance->CardInfo.CID[ARRAY_SIZE (Cid) - 1 - Index];
  }

  CopyMem (InquiryData, Cid, sizeof (Cid));
  return EFI_SUCCESS;
}

EFI_STATUS
EFIAPI
MshcDiskInfoIdentify (
  IN EFI_DISK_INFO_PROTOCOL *This,
  IN OUT VOID              *IdentifyData,
  IN OUT UINT32            *IdentifyDataSize
  )
{
  if (This == NULL || IdentifyDataSize == NULL) {
    return EFI_INVALID_PARAMETER;
  }

  return EFI_NOT_FOUND;
}

EFI_STATUS
EFIAPI
MshcDiskInfoSenseData (
  IN EFI_DISK_INFO_PROTOCOL *This,
  IN OUT VOID              *SenseData,
  IN OUT UINT32            *SenseDataSize,
  OUT UINT8                *SenseDataNumber
  )
{
  if (This == NULL || SenseDataSize == NULL || SenseDataNumber == NULL) {
    return EFI_INVALID_PARAMETER;
  }

  return EFI_NOT_FOUND;
}

EFI_STATUS
EFIAPI
MshcDiskInfoWhichIde (
  IN EFI_DISK_INFO_PROTOCOL *This,
  OUT UINT32               *IdeChannel,
  OUT UINT32               *IdeDevice
  )
{
  if (This == NULL || IdeChannel == NULL || IdeDevice == NULL) {
    return EFI_INVALID_PARAMETER;
  }

  return EFI_UNSUPPORTED;
}
