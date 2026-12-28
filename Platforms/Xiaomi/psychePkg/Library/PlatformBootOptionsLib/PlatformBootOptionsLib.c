#include <Uefi.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/PlatformBootOptionsLib.h>

STATIC EFI_GUID mUiAppGuid = {
  0x462CAA21, 0x7614, 0x4503, { 0x83, 0x6E, 0x8A, 0xB6, 0xF4, 0x66, 0x23, 0x31 }
};

STATIC EFI_GUID mUefiShellGuid = {
  0x7C04A583, 0x9E3E, 0x4F1C, { 0xAD, 0x65, 0xE0, 0x52, 0x68, 0xD0, 0xB4, 0xD1 }
};

STATIC EFI_GUID mPsycheOtgGuid = {
  0x9C41E820, 0x6B5D, 0x4F31, { 0xA8, 0x12, 0x3D, 0x7E, 0x9B, 0x4C, 0x12, 0x03 }
};

STATIC EFI_GUID mPsycheUsbDbgGuid = {
  0x5F88D102, 0x7A1B, 0x4C93, { 0x9E, 0x44, 0x1B, 0x2C, 0x3D, 0x4E, 0x12, 0x05 }
};

STATIC EFI_GUID mBootMgrMenuGuid = {
  0xEEC25BDC, 0x67F2, 0x4D95, { 0xB1, 0xD5, 0xF8, 0x1B, 0x20, 0x39, 0xD1, 0x1D }
};

STATIC EFI_GUID mQcomChargerGuid = {
  0x7A3E91C4, 0x4B2D, 0x4F18, { 0x9E, 0x6A, 0x2C, 0x8D, 0x5F, 0x10, 0x3B, 0x77 }
};

STATIC EFI_PLATFORM_BOOT_OPTION mBootOptions[] = {
#ifndef MDEPKG_NDEBUG
  { L"USB Debug Server",              &mPsycheUsbDbgGuid, LOAD_OPTION_ACTIVE },
#else
  { L"Boot Manager Menu",             &mBootMgrMenuGuid,  LOAD_OPTION_ACTIVE },
  { L"USB Debug Server",              &mPsycheUsbDbgGuid, LOAD_OPTION_HIDDEN },
#endif
  { L"Offline Charging (Fast Charge)", &mQcomChargerGuid, LOAD_OPTION_HIDDEN },
  { L"UEFI Setup Menu",               &mUiAppGuid,        LOAD_OPTION_HIDDEN },
  { L"UEFI Shell",                    &mUefiShellGuid,    LOAD_OPTION_HIDDEN },
  { L"Boot USB Linux / OTG",          &mPsycheOtgGuid,    LOAD_OPTION_HIDDEN }
};

VOID
GetPlatformBootOptions (
  OUT EFI_PLATFORM_BOOT_OPTION **BootOption,
  OUT UINT8                     *BootOptionCount)
{
  *BootOption = AllocateCopyPool (sizeof (mBootOptions), mBootOptions);
  if (*BootOption == NULL) {
    *BootOptionCount = 0;
    return;
  }

  *BootOptionCount = (UINT8)ARRAY_SIZE (mBootOptions);
}
