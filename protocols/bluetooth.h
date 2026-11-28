#ifndef BLUETOOTH_FLAG
#define BLUETOOTH_FLAG
#include "../bootloader/boot.h"


typedef struct _EFI_BLUETOOTH_HC_PROTOCOL EFI_BLUETOOTH_HC_PROTOCOL;
typedef struct _EFI_BLUETOOT_IO_PROTOCOL EFI_BLUETOOTH_IO_PROTOCOL;
typedef struct _EFI_BLUETOOT_CONFIG_PROTOCOL EFI_BLUETOOTH_CONFIG_PROTOCOL;

typedef EFI_STATUS (EFIAPI *EFI_BULETOOTH_HC_SEND_COMMAND) (
    EFI_BLUETOOTH_HC_PROTOCOL                   *This,
    UINTN                                       *BufferSize,
    VOID                                        *Buffer,
    UINTN                                       TimeOut
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_HC_RECEIVE_EVENT) (
    EFI_BLUETOOTH_HC_PROTOCOL                   *This,
    UINTN                                       *BufferSize,
    VOID                                        *Buffer,
    UINTN                                       TimeOut
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_HC_ASYNC_FUNC_CALLBACK) (
    VOID                                        *Data,
    UINTN                                       DataLength,
    VOID                                        *Context
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_HC_ASYNC_RECEIVE_EVENT) (
    EFI_BLUETOOTH_HC_PROTOCOL                   *This,
    BOOLEAN                                     IsNewTransfer,
    UINTN                                       PollingInterval,
    UINTN                                       DataLength,
    EFI_BLUETOOTH_HC_ASYNC_FUNC_CALLBACK        Callback,
    VOID                                        *Context
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_HC_ASYNC_FUNC_CALLBACK) (
    VOID                                        *Data,
    UINTN                                       DataLength,
    VOID                                        *Context
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_HC_SEND_ACL_DATA) (
    EFI_BLUETOOTH_HC_PROTOCOL                   *This,
    UINTN                                       *BufferSize,
    VOID                                        *Buffer,
    UINTN                                       Timeout
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_HC_RECEIVE_ACL_DATA) (
    EFI_BLUETOOTH_HC_PROTOCOL                   *This,
    UINTN                                       *BufferSize,
    VOID                                        *Buffer,
    UINTN                                       Timeout
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_HC_ASYNC_RECEIVE_ACL_DATA) (
    EFI_BLUETOOTH_HC_PROTOCOL                   *This,
    BOOLEAN                                     IsNewTransfer,
    UINTN                                       PollingInterval,
    UINTN                                       DataLength,
    EFI_BLUETOOTH_HC_ASYNC_FUNC_CALLBACK        Callback,
    VOID                                        *Context
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_HC_SEND_SCO_DATA) (
    EFI_BLUETOOTH_HC_SEND_SCO_DATA              *This,
    UINTN                                       *BufferSize,
    VOID                                        *Buffer,
    UINTN                                       Timeout
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_HC_RECEIVE_SCO_DATA) (
    EFI_BLUETOOTH_HC_PROTOCOL                   *This,
    UINTN                                       *BufferSize,
    VOID                                        *Buffer,
    UINTN                                       Timeout
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_HC_ASYNC_RECEIVE_SCO_DATA) (
    EFI_BLUETOOTH_HC_PROTOCOL                   *This,
    BOOLEAN                                     IsNewTransfer,
    UINTN                                       PollingInterval,
    UINTN                                       DataLength,
    EFI_BLUETOOTH_HC_ASYNC_FUNC_CALLBACK        Callback,
    VOID                                        *Context
);

typedef struct _EFI_BLUETOOTH_HC_PROTOCOL {
    EFI_BULETOOTH_HC_SEND_COMMAND                                   SendCommand;
    EFI_BLUETOOTH_HC_RECEIVE_EVENT                                  ReceiveEvent;
    EFI_BLUETOOTH_HC_ASYNC_RECEIVE_EVENT                            AsyncReceiveEvent;
    EFI_BLUETOOTH_HC_SEND_ACL_DATA                                  SendACLData;
    EFI_BLUETOOTH_HC_RECEIVE_ACL_DATA                               ReceiveACLData;
    EFI_BLUETOOTH_HC_ASYNC_RECEIVE_ACL_DATA                         AsyncReceiveACLData;
    EFI_BLUETOOTH_HC_SEND_SCO_DATA                                  SendSCOData;
    EFI_BLUETOOTH_HC_RECEIVE_SCO_DATA                               ReceiveSCOData;
    EFI_BLUETOOTH_HC_ASYNC_RECEIVE_SCO_DATA                         AsyncReceiveSCOData;
} EFI_BLUETOOTH_HC_PROTOCOL;

typedef struct {
    UINT8   Address[6];
} BLUETOOTH_ADDRESS;

typedef struct {
    UINT8                                                           FormatType:2;
    UINT8                                                           MinorDeviceClass:6;
    UINT16                                                          MajorDeviceClass:5;
    UINT16                                                          MajorServiceClass:11;
} BLUETOOTH_CLASS_OF_DEVICE;

typedef struct {
    UINT32                                                          Version;
    BLUETOOTH_ADDRESS                                               BD_ADDR;
    UINT8                                                           PageScanRepetitionMode;
    BLUETOOTH_CLASS_OF_DEVICE                                       ClassOfDevice;
    UINT16                                                          ClocKOffset;
    UINT8                                                           RSSI;
    UINT8                                                           ExtendedInquiryResponse[240];
} EFI_BLUETOOTH_DEVICE_INFO;


typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_IO_GET_DEVICE_INFO) (
    EFI_BLUETOOTH_IO_PROTOCOL                                       *This,
    UINTN                                                           *DeviceInfoSize,
    VOID                                                            **DeviceInfo
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_IO_GET_SDP_INFO) (
    EFI_BLUETOOTH_IO_PROTOCOL                                       *This,
    UINTN                                                           *SdpInfoSize,
    VOID                                                            **SdpInfo
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_IO_L2CAP_RAW_SEND) (
    EFI_BLUETOOTH_IO_PROTOCOL                                       *This,
    UINTN                                                           *BufferSize,
    VOID                                                            *Buffer,
    UINTN                                                           Timeout
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_IO_L2CAP_RAW_RECEIVE) (
    EFI_BLUETOOTH_IO_PROTOCOL                                       *This,
    UINTN                                                           *BufferSize,
    VOID                                                            *Buffer,
    UINTN                                                           Timeout
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_IO_ASYNC_FUNC_CALLBACK) (
    UINT16                                                          ChannelID,
    VOID                                                            *Data,
    UINTN                                                           DataLength,
    VOID                                                            *Context
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_IO_L2CAP_RAW_ASYNC_RECEIVE) (
    EFI_BLUETOOTH_IO_PROTOCOL                                       *This,
    BOOLEAN                                                         IsNewTransfer,
    UINTN                                                           PollingInterval,
    UINTN                                                           DataLength,
    EFI_BLUETOOTH_IO_ASYNC_FUNC_CALLBACK                            Callback,
    VOID                                                            *Context
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_IO_L2CAP_SEND) (
    EFI_BLUETOOTH_IO_PROTOCOL                                       *This,
    EFI_HANDLE                                                      Handle,
    UINTN                                                           *BufferSize,
    VOID                                                            *Buffer,
    UINTN                                                           Timeout
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_IO_L2CAP_RECEIVE) (
    EFI_BLUETOOTH_IO_PROTOCOL                                       *This,
    EFI_HANDLE                                                      Handle,
    UINTN                                                           *BufferSize,
    VOID                                                            **Buffer,
    UINTN                                                           Timeout
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_IO_CHANNEL_SERVICE_CALLBACK) (
    VOID                                                            *Data,
    UINTN                                                           DataLength,
    VOID                                                            *Context
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_IO_L2CAP_ASYNC_RECEIVE) (
    EFI_BLUETOOTH_IO_PROTOCOL                                       *This,
    EFI_HANDLE                                                      Handle,
    EFI_BLUETOOTH_IO_CHANNEL_SERVICE_CALLBACK                       Callback,
    VOID                                                            *Context
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_IO_L2CAP_CONNECT) (
    EFI_BLUETOOTH_IO_PROTOCOL                                       *This,
    EFI_HANDLE                                                      *Handle,
    UINT16                                                          Psm,
    UINT16                                                          Mtu,
    EFI_BLUETOOTH_IO_CHANNEL_SERVICE_CALLBACK                       Callback,
    VOID                                                            *Context
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_L2CAP_DISCONNECT) (
    EFI_BLUETOOTH_L2CAP_DISCONNECT                                  *This,
    EFI_HANDLE                                                      Handle
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_IO_L2CAP_REGISTER_SERVICE) (
    EFI_BLUETOOTH_IO_PROTOCOL                                       *This,
    EFI_HANDLE                                                      *Handle,
    UINT16                                                          Psm,
    UINT16                                                          Mtu,
    EFI_BLUETOOTH_IO_CHANNEL_SERVICE_CALLBACK                       Callback,
    VOID                                                            *Context
);

typedef struct _EFI_BLUETOOT_IO_PROTOCOL {
    EFI_BLUETOOTH_IO_GET_DEVICE_INFO                                GetDeviceInfo;
    EFI_BLUETOOTH_IO_GET_SDP_INFO                                   GetSdpInfo;
    EFI_BLUETOOTH_IO_L2CAP_RAW_SEND                                 L2CapRawSend;
    EFI_BLUETOOTH_IO_L2CAP_RAW_RECEIVE                              L2CapRawReceive;
    EFI_BLUETOOTH_IO_L2CAP_RAW_ASYNC_RECEIVE                        L2CapRawAsyncReceive;
    EFI_BLUETOOTH_IO_L2CAP_SEND                                     L2CapSend;
    EFI_BLUETOOTH_IO_L2CAP_RECEIVE                                  L2CapReceive;
    EFI_BLUETOOTH_IO_L2CAP_ASYNC_RECEIVE                            L2CapAsyncReceive;
    EFI_BLUETOOTH_IO_L2CAP_CONNECT                                  L2CapConnect;
    EFI_BLUETOOTH_L2CAP_DISCONNECT                                  L2CapDisconnect;
    EFI_BLUETOOTH_IO_L2CAP_REGISTER_SERVICE                         L2CapRegisterService;
} EFI_BLUETOOTH_IO_PROTOCOL;

typedef struct _EFI_BLUETOOT_CONFIG_PROTOCOL {
    EFI_BLUETOOTH_CONFIG_INIT                                       Init;
    EFI_BLUETOOTH_CONFIG_SCAN                                       Scan;
    EFI_BLUETOOTH_CONFIG_CONNECT                                    Connect;
    EFI_BLUETOOTH_CONFIG_DISCONNECT                                 Disconnect;
    EFI_BLUETOOTH_CONFIG_GET_DATA                                   GetData;
    EFI_BLUETOOTH_CONFIG_SET_DATA                                   SetData;
    EFI_BLUETOOTH_CONFIG_GET_REMOTE_DATA                            GetRemoteData;
    EFI_BLUETOOTH_CONFIG_REGISTER_PIN_CALLBACK                      RegisterPinCallback;
    EFI_BLUETOOTH_CONFIG_REGISTER_GET_LINK_KEY_CALLBACK             RegisterGetLinkKeyCallback;
    EFI_BLUETOOTH_CONFIG_REGISTER_SET_LINK_KEY_CALLBACK             RegisterSetLinkKeyCallback;
    EFI_BLUETOOTH_CONFIG_REGISTER_CONNECT_COMPLETE_CALLBACK         RegisterLinkConnectCompleteCallback; 
} EFI_BLUETOOTH_CONFIG_PROTOCOL;

#define EFI_BLUETOOTH_HC_PROTOCOL_GUID                      {0xb3930571,0xbeba,0x4fc5, {0x92,0x3,0x94,0x27,0x24,0x2e,0x6a,0x43}}
#define EFI_BLUETOOTH_IO_SERVICE_BINDING_PROTOCOL_GUID      {0x388278d3,0x7b85,0x42f0, {0xab,0xa9,0xfb,0x4b,0xfd,0x69,0xf5,0xab}}
#define EFI_BLUETOOTH_IO_PROTOCOL_GUID                      {0x467313de,0x4e30,0x43f1, {0x94,0x3e,0x32,0x3f,0x89,0x84,0x5d,0xb5}}
#define EFI_BLUETOOTH_CONFIG_PROTOCOL_GUID                  {0x62960cf3,0x40ff,0x4263, {0xa7,0x7c,0xdf,0xde,0xbd,0x19,0x1b,0x4b}}

#endif