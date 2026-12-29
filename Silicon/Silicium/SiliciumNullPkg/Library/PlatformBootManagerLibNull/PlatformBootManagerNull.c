#include <Library/DeviceBootManagerLib.h>

EFI_HANDLE
EFIAPI
DeviceBootManagerBeforeConsole (
  OUT EFI_DEVICE_PATH_PROTOCOL  **DevicePath,
  OUT BDS_CONSOLE_CONNECT_ENTRY **PlatformConsoles)
{
  return NULL;
}

EFI_DEVICE_PATH_PROTOCOL**
EFIAPI
DeviceBootManagerAfterConsole (VOID)
{
  return NULL;
}

VOID
EFIAPI
DeviceBootManagerBdsEntry (VOID)
{
  return;
}
