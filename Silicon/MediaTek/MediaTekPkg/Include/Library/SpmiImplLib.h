#ifndef _SPMI_IMPL_LIB_H_
#define _SPMI_IMPL_LIB_H_

#include <Uefi.h>

typedef enum {
  SpmiSwinfAccess,
  SpmiSwinfWriteData,
  SpmiSwinfReadData,
  SpmiSwinfValidClear,
  SpmiSwinfStatus,
  SpmiSwinfRegisterCount
} MTK_SPMI_REGISTER;

typedef struct {
  UINT32  RegisterOffset[SpmiSwinfRegisterCount];
} MTK_SPMI_PLATFORM_INFO;

extern MTK_SPMI_PLATFORM_INFO gSpmiPlatformInfo;

#endif
