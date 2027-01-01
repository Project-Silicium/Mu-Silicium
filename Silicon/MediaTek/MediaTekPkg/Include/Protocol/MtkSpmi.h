#ifndef _MTK_SPMI_H_
#define _MTK_SPMI_H_

#include <Uefi.h>

typedef struct _MTK_SPMI_PROTOCOL MTK_SPMI_PROTOCOL;

typedef
EFI_STATUS
(EFIAPI *MTK_SPMI_READ8)(
  IN  MTK_SPMI_PROTOCOL  *This,
  IN  UINT8               SlaveId,
  IN  UINT16              Address,
  OUT UINT8               *Value
  );

typedef
EFI_STATUS
(EFIAPI *MTK_SPMI_WRITE8)(
  IN MTK_SPMI_PROTOCOL  *This,
  IN UINT8               SlaveId,
  IN UINT16              Address,
  IN UINT8               Value
  );

struct _MTK_SPMI_PROTOCOL {
  MTK_SPMI_READ8  Read8;
  MTK_SPMI_WRITE8 Write8;
};

extern EFI_GUID gMediaTekSpmiProtocolGuid;

#endif
