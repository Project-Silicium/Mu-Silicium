#include <Uefi.h>

#include <Library/SpmiImplLib.h>

MTK_SPMI_PLATFORM_INFO gSpmiPlatformInfo = {
  .RegisterOffset = {
    [SpmiSwinfAccess]       = 0x0880,
    [SpmiSwinfWriteData]    = 0x0884,
    [SpmiSwinfReadData]     = 0x0894,
    [SpmiSwinfValidClear]   = 0x08A4,
    [SpmiSwinfStatus]       = 0x08A8,
  },
};
