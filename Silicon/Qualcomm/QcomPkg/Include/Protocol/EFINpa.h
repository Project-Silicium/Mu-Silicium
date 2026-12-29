#ifndef _EFI_NPA_H_
#define _EFI_NPA_H_

#define EFI_NPA_PROTOCOL_GUID { 0x79D6C870, 0x725E, 0x489E, { 0xA0, 0xA1, 0x27, 0xE7, 0xA5, 0xD0, 0xCB, 0x35 } }

typedef struct _EFI_NPA_PROTOCOL EFI_NPA_PROTOCOL;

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
    UINT32        Max;
    UINT32        Attributes;
    VOID         *Data;
    VOID         *Reserved;
} NPA_REMOTE_RESOURCE_DEF;

typedef struct {
    UINT32  Key;
    UINT32  Len;
    UINT32  Val;
} RPM_KVP_ENTRY;

typedef
EFI_STATUS
(EFIAPI *EFI_NPA_INIT) (VOID);

typedef
EFI_STATUS
(EFIAPI *EFI_NPA_CREATE_SYNC_CLIENT_EX) (
    IN  CONST CHAR8 *ResourceName,
    IN  CONST CHAR8 *ClientName,
    IN  UINT32      ClientType,
    IN  UINT32      ClientValue,
    IN  VOID        *ClientRef,
    OUT VOID        **Handle
);

typedef
EFI_STATUS
(EFIAPI *EFI_NPA_REMOTE_DEFINE_RESOURCE_CB) (
    IN  NPA_REMOTE_RESOURCE_DEF *RemoteDef,
    IN  UINT32                  InitialState,
    IN  VOID                    *Callback,
    IN  VOID                    *Context
);

typedef
EFI_STATUS
(EFIAPI *EFI_NPA_DESTROY_CLIENT) (
    IN  VOID *Handle
);

typedef
EFI_STATUS
(EFIAPI *EFI_NPA_MODIFY_REQUEST) (
    IN  VOID  *Handle,
    IN  INT32 Delta
);

typedef
EFI_STATUS
(EFIAPI *EFI_NPA_ISSUE_IMPULSE_REQUEST) (
    IN  VOID *Handle
);

typedef
EFI_STATUS
(EFIAPI *EFI_NPA_ISSUE_VECTOR_REQUEST) (
    IN  VOID   *Handle,
    IN  UINT32 NumElems,
    IN  UINT32 *Vector
);

struct _EFI_NPA_PROTOCOL {
    UINT64                             Revision;
    EFI_NPA_INIT                       Init;
    EFI_NPA_CREATE_SYNC_CLIENT_EX      CreateSyncClientEx;
    VOID                              *CompleteRequest;
    VOID                              *DefineNode;
    VOID                              *AssignResourceState;
    VOID                              *ResourceAvailableCb;
    EFI_NPA_REMOTE_DEFINE_RESOURCE_CB  RemoteDefineResourceCb;
    VOID                              *RemotePlugin0;
    VOID                              *RemotePlugin1;
    VOID                              *RemotePlugin2;
    VOID                              *RemoteResourceAvailableCb;
    VOID                              *DalEvent;
    VOID                              *CreateEventCb;
    VOID                              *ResourceAvailable;
    EFI_NPA_DESTROY_CLIENT             DestroyClient;
    EFI_NPA_MODIFY_REQUEST             ModifyRequest;
    EFI_NPA_ISSUE_IMPULSE_REQUEST      IssueImpulseRequest;
    EFI_NPA_ISSUE_VECTOR_REQUEST       IssueVectorRequest;
};

extern EFI_GUID gEfiNpaProtocolGuid;

#endif /* _EFI_NPA_H_ */
