#include <Uefi.h>
#include <Library/DebugLib.h>
#include <Library/UefiBootServicesTableLib.h>

STATIC EFI_GUID mNpaProtocolGuid = {
  0x79D6C870, 0x725E, 0x489E, { 0xA0, 0xA1, 0x27, 0xE7, 0xA5, 0xD0, 0xCB, 0x35 }
};

typedef struct {
  UINT64 Revision;
  EFI_STATUS (EFIAPI *Init) (VOID);
  EFI_STATUS (EFIAPI *CreateSyncClientEx) (CONST CHAR8 *ResourceName, CONST CHAR8 *ClientName, UINT32 ClientType, UINT32 ClientValue, VOID *ClientRef, VOID **Handle);
  VOID *CompleteRequest;
  VOID *DefineNode;
  VOID *AssignResourceState;
  VOID *ResourceAvailableCb;
  EFI_STATUS (EFIAPI *RemoteDefineResourceCb) (VOID *RemoteDef, UINT32 InitialState, VOID *Callback, VOID *Context);
  VOID *RemotePlugin0;
  VOID *RemotePlugin1;
  VOID *RemotePlugin2;
  VOID *RemoteResourceAvailableCb;
  VOID *DalEvent;
  VOID *CreateEventCb;
  VOID *ResourceAvailable;
  EFI_STATUS (EFIAPI *DestroyClient) (VOID *Handle);
  EFI_STATUS (EFIAPI *ModifyRequest) (VOID *Handle, INT32 Delta);
  EFI_STATUS (EFIAPI *IssueImpulseRequest) (VOID *Handle);
  EFI_STATUS (EFIAPI *IssueVectorRequest) (VOID *Handle, UINT32 NumElems, UINT32 *Vector);
} NPA_PROTOCOL;

typedef struct {
  UINT32 (EFIAPI *UpdateFcn) (VOID *Resource, VOID *Client);
  UINT64  SupportedClients;
  VOID   *CreateClientFcn;
  VOID   *DestroyClientFcn;
  VOID   *CreateClientExFcn;
  VOID   *CancelClientFcn;
} NPA_RESOURCE_PLUGIN;

typedef struct {
  CONST CHAR8  *LocalResourceName;
  CONST CHAR8  *RemoteResourceName;
  CONST CHAR8  *ProtocolType;
  VOID         *Plugin;
  VOID         *DriverFcn;
  CONST CHAR8  *Units;
  UINT32       Max;
  UINT32       Attributes;
  VOID         *Data;
  VOID         *Reserved;
} NPA_REMOTE_RESOURCE_DEF;

typedef struct {
  UINT32  Key;
  UINT32  Len;
  UINT32  Val;
} RPM_KVP_ENTRY;

STATIC
UINT32
EFIAPI
NpaLdoVectorUpdate (
  IN VOID  *Resource,
  IN VOID  *Client)
{
  UINT32  *StateVec;
  UINT32  *ReqVec;
  UINT32  ClientType;
  UINT32  PendingIdx;
  UINT32  NumElems;
  UINT32  *Vec;
  UINTN   Index;

  StateVec = *(UINT32 **)((UINT8 *)Resource + 0x50);
  ReqVec   = *(UINT32 **)((UINT8 *)Resource + 0x58);
  if (StateVec == NULL || Client == NULL) {
    return 0;
  }

  ClientType = *(UINT32 *)((UINT8 *)Client + 0x30);
  PendingIdx = (*(UINT32 *)((UINT8 *)Client + 0x68)) ^ 1;
  NumElems   = *(UINT32 *)((UINT8 *)Client + 0x38 + PendingIdx * 0x18);
  Vec        = *(UINT32 **)((UINT8 *)Client + 0x38 + PendingIdx * 0x18 + 0x08);

  if (ClientType == 0x400 && Vec != NULL && NumElems > 0) {
    if (NumElems > 9) {
      NumElems = 9;
    }

    for (Index = 0; Index < NumElems; Index++) {
      StateVec[Index] = Vec[Index];
      if (ReqVec != NULL) {
        ReqVec[Index] = Vec[Index];
      }
    }

    return NumElems >= 9 ? Vec[8] : 0;
  }

  return 0;
}

STATIC
UINT32
EFIAPI
NpaDummyDriver (
  IN VOID    *Resource,
  IN VOID    *Client,
  IN UINT32  State)
{
  return State;
}

STATIC NPA_RESOURCE_PLUGIN mLdoVecPlugin = {
  NpaLdoVectorUpdate,
  0x1400,
  NULL,
  NULL,
  NULL,
  NULL
};

STATIC
VOID
EFIAPI
SdCardInitNotify (
  IN EFI_EVENT  Event,
  IN VOID       *Context)
{
  EFI_STATUS               Status;
  NPA_PROTOCOL             *Npa;
  UINTN                    Index;
  VOID                     *Client;
  STATIC RPM_KVP_ENTRY            Kvps[3][3];
  STATIC NPA_REMOTE_RESOURCE_DEF  RemoteDefs[3];
  STATIC CHAR8                    RemoteNames[3][9] = {
    { 'l', 'd', 'o', 'a', 22 },
    { 'l', 'd', 'o', 'a', 5 },
    { 'l', 'd', 'o', 'a', 7 }
  };
  STATIC CONST UINT32      Ids[3] = { 22, 5, 7 };
  STATIC CONST UINT32      Uvs[3] = { 2960000, 2960000, 1256000 };
  STATIC CONST CHAR8       *LocalNames[3] = {
    "/pmic/device/ldo/A/ldo22/vec",
    "/pmic/device/ldo/A/ldo5/vec",
    "/pmic/device/ldo/A/ldo7/vec"
  };
  STATIC CONST CHAR8       *ClientNames[3] = {
    "sd_l22",
    "sd_l5",
    "sd_l7"
  };

  gBS->CloseEvent (Event);

  Status = gBS->LocateProtocol (&mNpaProtocolGuid, NULL, (VOID **)&Npa);
  if (EFI_ERROR (Status) || Npa == NULL) {
    DEBUG ((EFI_D_ERROR, "%a: Failed to Locate NPA Protocol! Status = %r\n", __FUNCTION__, Status));
    return;
  }

  for (Index = 0; Index < ARRAY_SIZE (Ids); Index++) {
    RemoteDefs[Index].LocalResourceName  = LocalNames[Index];
    RemoteDefs[Index].RemoteResourceName = RemoteNames[Index];
    RemoteDefs[Index].ProtocolType       = "/protocol/rpm/rpm";
    RemoteDefs[Index].Plugin             = &mLdoVecPlugin;
    RemoteDefs[Index].DriverFcn          = (VOID *)NpaDummyDriver;
    RemoteDefs[Index].Units              = "kvps";
    RemoteDefs[Index].Max                = 9;
    RemoteDefs[Index].Attributes         = 0x84;
    RemoteDefs[Index].Data               = NULL;
    RemoteDefs[Index].Reserved           = NULL;

    Status = Npa->RemoteDefineResourceCb (&RemoteDefs[Index], 0, NULL, NULL);
    if (EFI_ERROR (Status)) {
      DEBUG ((EFI_D_ERROR, "%a: Failed to Define %a! Status = %r\n", __FUNCTION__, LocalNames[Index], Status));
      continue;
    }

    Client = NULL;
    Status = Npa->CreateSyncClientEx (LocalNames[Index], ClientNames[Index], 0x400, 0, NULL, &Client);
    if (EFI_ERROR (Status) || Client == NULL) {
      DEBUG ((EFI_D_ERROR, "%a: Failed to Create Client %a! Status = %r\n", __FUNCTION__, ClientNames[Index], Status));
      continue;
    }

    Kvps[Index][0].Key = 0x6E657773;
    Kvps[Index][0].Len = 4;
    Kvps[Index][0].Val = 1;
    Kvps[Index][1].Key = 0x646D736C;
    Kvps[Index][1].Len = 4;
    Kvps[Index][1].Val = 7;
    Kvps[Index][2].Key = 0x00007675;
    Kvps[Index][2].Len = 4;
    Kvps[Index][2].Val = Uvs[Index];

    Status = Npa->IssueVectorRequest (Client, 9, (UINT32 *)Kvps[Index]);
    if (EFI_ERROR (Status)) {
      DEBUG ((EFI_D_ERROR, "%a: Failed to Vote %a! Status = %r\n", __FUNCTION__, ClientNames[Index], Status));
      continue;
    }
  }
}

EFI_STATUS
EFIAPI
EnableSdPwr (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable)
{
  EFI_STATUS  Status;
  EFI_EVENT   InitEvent;

  Status = gBS->CreateEventEx (
    EVT_NOTIFY_SIGNAL,
    TPL_CALLBACK,
    SdCardInitNotify,
    NULL,
    &gSdCardInitGuid,
    &InitEvent
  );
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_ERROR, "%a: Failed to Register SD Init Event! Status = %r\n", __FUNCTION__, Status));
  }

  return Status;
}
