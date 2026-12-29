#ifndef _SECURE_BOOT_HANDLER_H_
#define _SECURE_BOOT_HANDLER_H_

//
// File Paths
//
#define EFI_BOOTMGFW_FILE_PATH L"\\EFI\\Microsoft\\Boot\\bootmgfw.efi"
#define EFI_SIPOLICY_FILE_PATH L"\\EFI\\Microsoft\\Boot\\SiPolicy.p7b"

//
// Filesystem Callback
//
VOID
EFIAPI
FileSystemCallback (
  IN EFI_EVENT  Event,
  IN VOID      *Context
  );

#endif /* _SECURE_BOOT_HANDLER_H_ */
