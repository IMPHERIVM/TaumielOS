#ifndef BLUETOOTH_FLAG
#define BLUETOOTH_FLAG
#include "../bootloader/boot.h"


typedef struct _EFI_BLUETOOTH_HC_PROTOCOL EFI_BLUETOOTH_HC_PROTOCOL;
typedef struct _EFI_BLUETOOTH_IO_PROTOCOL EFI_BLUETOOTH_IO_PROTOCOL;
typedef struct _EFI_BLUETOOTH_CONFIG_PROTOCOL EFI_BLUETOOTH_CONFIG_PROTOCOL;
typedef struct _EFI_BLUETOOTH_ATTRIBUTE_PROTOCOL EFI_BLUETOOTH_ATTRIBUTE_PROTOCOL;
typedef struct _EFI_BLUETOOTH_LE_CONFIG_PROTOCOL EFI_BLUETOOTH_LE_CONFIG_PROTOCOL;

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

// Config Protocols

#define BLUETOOTH_HCI_COMMAND_LOCAL_READABLE_NAME_MAX_SIZE 248

typedef struct {
    BLUETOOTH_ADDRESS                                               BDAddr;
    UINT8                                                           RemoteDeviceState;
    BLUETOOTH_CLASS_OF_DEVICE                                       ClassOfDevice;
    UINT8                                                           RemoteDeviceName[BLUETOOTH_HCI_COMMAND_LOCAL_READABLE_NAME_MAX_SIZE];
} EFI_BLUETOOTH_SCAN_CALLBACK_INFORMATION;

typedef enum {
    EfiBluetoothConfigDataTypeDeviceName,
    EfiBluetoothConfigDataTypeClassOfDevice,
    EfiBluetoothConfigDataTypeRemoteDeviceState,
    EfiBluetoothConfigDataTypeSdpInfo,
    EfiBluetoothConfigDataTypeBDADDR,
    EfiBluetoothConfigDataTypeDiscoverable,
    EfiBluetoothConfigDataTypeControllerStorePairedDeciveList,
    EfiBluetoothConfigDataTypeAvailableDeviceList,
    EfiBluetoothConfigDataTypeRandomAddress,
    EfiBluetoothConfigDataTypeRSSI,
    EfiBluetoothConfigDataTypeAdvertisementData,
    EfiBluetoothConfigDataTypeIoCapability,
    EfiBluetoothConfigDataTypeOOBDataFlag,
    EfiBluetoothConfigDataTypeKeyType,
    EfiBluetoothConfigDataTypeEncKeySize,
    EfiBluetoothConfigDataTypeMax,
} EFI_BLUETOOTH_CONFIG_DATA_TYPE;

typedef enum {
    EfiBluetoothCallbackTypeUserPasskeyNotification,
    EfiBluetoothCallbackTypeUserConfirmationRequest,
    EfiBluetoothCallbackTypeOOBDataRequest,
    EfiBluetoothCallbackTypePinCodeRequest,
    EfiBluetoothCallbackTypeMax,
}EFI_BLUETOOTH_PIN_CALLBACK_TYPE;

typedef enum {
    EfiBluetoothConnCallBackTypeDisconnected,
    EfiBluetoothConnCallbackTypeConnected,
    EfiBluetoothConnCallbackTypeAuthenticated,
    EfiBluetoothConnCallbackTypeEncrypted,
} EFI_BLUETOOTH_CONNECT_COMPLETE_CALLBACK_TYPE;

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_CONFIG_INIT) (
    EFI_BLUETOOTH_CONFIG_PROTOCOL                                   *This
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_CONFIG_SCAN_CALLBACK_FUNCTION) (
    EFI_BLUETOOTH_CONFIG_PROTOCOL                                   *This,
    VOID                                                            *Context,
    EFI_BLUETOOTH_SCAN_CALLBACK_INFORMATION                         *CallbackInfo
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_CONFIG_SCAN) (
    EFI_BLUETOOTH_CONFIG_PROTOCOL                                   *This,
    BOOLEAN                                                         ReScan,
    UINT8                                                           ScanType,
    EFI_BLUETOOTH_CONFIG_SCAN_CALLBACK_FUNCTION                     Callback,
    VOID                                                            *Context
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_CONFIG_CONNECT) (
    EFI_BLUETOOTH_CONFIG_PROTOCOL                                   *This,
    BLUETOOTH_ADDRESS                                               *BD_ADDR
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_CONFIG_DISCONNECT) (
    EFI_BLUETOOTH_CONFIG_PROTOCOL                                   *This,
    BLUETOOTH_ADDRESS                                               *BD_ADDR,
    UINT8                                                           *Reason
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_CONFIG_GET_DATA) (
    EFI_BLUETOOTH_CONFIG_PROTOCOL                                   *This,
    EFI_BLUETOOTH_CONFIG_DATA_TYPE                                  DataType,
    UINTN                                                           *DataSize,
    VOID                                                            *Data
);

typedef EFI_BLUETOOTH_CONFIG_REMOTE_DEVICE_STATE_TYPE UINT32;
#define EFI_BLUETOOTH_CONFIG_REMOTE_DEVICE_STATE_CONNECTED 0x1
#define EFI_BLUETOOTH_CONFIG_REMOTE_DEVICE_STATE_PAIRED 0x2

#define BLUETOOTH_HCI_LINK_KEY_SIZE 16

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_CONFIG_SET_DATA) (
    EFI_BLUETOOTH_CONFIG_PROTOCOL                                   *This,
    EFI_BLUETOOTH_CONFIG_DATA_TYPE                                  DataType,
    UINTN                                                           DataSize,
    VOID                                                            *Data
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_CONFIG_GET_REMOTE_DATA) (
    EFI_BLUETOOTH_CONFIG_PROTOCOL                                   *This,
    EFI_BLUETOOTH_CONFIG_DATA_TYPE                                  DataType,
    BLUETOOTH_ADDRESS                                               *BDAddr,
    UINTN                                                           *DataSize,
    VOID                                                            *Data
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_CONFIG_REGISTER_PIN_CALLBACK_FUNCTION) (
    EFI_BLUETOOTH_CONFIG_PROTOCOL                                   *This,
    VOID                                                            *Context,
    EFI_BLUETOOTH_PIN_CALLBACK_TYPE                                 *CallbackType,
    VOID                                                            *InputBuffer,
    UINTN                                                           *InputBufferSize,
    VOID                                                            **OutputBuffer,
    UINTN                                                           *OutputBufferSize
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_CONFIG_REGISTER_PIN_CALLBACK) (
    EFI_BLUETOOTH_CONFIG_PROTOCOL                                   *This,
    EFI_BLUETOOTH_CONFIG_REGISTER_PIN_CALLBACK_FUNCTION             *Callback,
    VOID                                                            *Context
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_CONFIG_REGISTER_GET_LINK_KEY_CALLBACK_FUNCTION) (
    EFI_BLUETOOTH_CONFIG_PROTOCOL                                   *This,
    VOID                                                            *Context,
    BLUETOOTH_ADDRESS                                               *BDAddr,
    UINT8                                                           LinKey[BLUETOOTH_HCI_LINK_KEY_SIZE]
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_CONFIG_REGISTER_GET_LINK_KEY_CALLBACK) (
    EFI_BLUETOOTH_CONFIG_PROTOCOL                                   *This,
    EFI_BLUETOOTH_CONFIG_REGISTER_GET_LINK_KEY_CALLBACK_FUNCTION    Callback,
    VOID                                                            *Context
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_CONFIG_REGISTER_SET_LINK_KEY_CALLBACK_FUNCION) (
    EFI_BLUETOOTH_CONFIG_PROTOCOL                                    *This,
    VOID                                                            *Context,
    BLUETOOTH_ADDRESS                                               *BDAddr,
    UINT8                                                           LinkKey[BLUETOOTH_HCI_LINK_KEY_SIZE]
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_CONFIG_REGISTER_SET_LINK_KEY_CALLBACK) (
    EFI_BLUETOOTH_CONFIG_PROTOCOL                                   *This,
    EFI_BLUETOOTH_CONFIG_REGISTER_SET_LINK_KEY_CALLBACK_FUNCION     *Callback,
    VOID                                                            *Context
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_CONFIG_REGISTER_CONNECT_COMPLETE_CALLBACK_FUNCTION) (
    EFI_BLUETOOTH_CONFIG_PROTOCOL                                   *This,
    VOID                                                            *Context,
    EFI_BLUETOOTH_CONNECT_COMPLETE_CALLBACK_TYPE                    CallbackType,
    BLUETOOTH_ADDRESS                                               *BDAddr,
    VOID                                                            *InputBuffer,
    UINTN                                                           InputBufferSize
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_CONFIG_REGISTER_CONNECT_COMPLETE_CALLBACK) (
    EFI_BLUETOOTH_CONFIG_PROTOCOL                                       *This,
    EFI_BLUETOOTH_CONFIG_REGISTER_CONNECT_COMPLETE_CALLBACK_FUNCTION    Callback,
    VOID                                                                *Context
);

typedef struct _EFI_BLUETOOTH_CONFIG_PROTOCOL {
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

// Attributes

typedef struct {
    UINT16                                                          AttributeHandle;
} EFI_BLUETOOTH_ATTRIBUTE_CALLBACK_PARAMETER_NOTIFICATION;

typedef struct {
    UINT16                                                          AttributeHandle;
} EFI_BLUETOOTH_ATTRIBUTE_CALLBACK_PARAMETER_INDICATION;

typedef struct {
    UINT32                              Version;
    UINT8                               AttributeOpCode;
    union {
        EFI_BLUETOOTH_ATTRIBUTE_CALLBACK_PARAMETER_NOTIFICATION     Notification;
        EFI_BLUETOOTH_ATTRIBUTE_CALLBACK_PARAMETER_INDICATION       Indication;
    } Parameter;
} EFI_BLUETOOTH_ATTRIBUTE_CALLBACK_PARAMETER;

typedef struct {
    UINT8           Length;
    union {
        UINT16      Uuid16;
        UINT32      Uuid32;
        UINT8       Uuid128[16];
    } Data;
} EFI_BLUETOOTH_UUID;

typedef union {
    struct {
        UINT16          Readable : 1;
        UINT16          ReadEncryption : 1;
        UINT16          ReadAuthorization : 1;
        UINT16          ReadKeySize : 5;
        UINT16          Reserved1 : 7;
        UINT16          Writeable : 1;
        UINT16          WriteEncryption : 1;
        UINT16          WriteAuthentication : 1;
        UINT16          WriteAuthorization : 1;
        UINT16          WriteKeySize : 5;
        UINT16          Reserved2 : 7;
    } Permission;
    UINT32              Data32;
} EFI_BLUETOOTH_ATTRIBUTE_PERMISSION;

typedef struct {
    EFI_BLUETOOTH_UUID                                              Type;
    UINT16                                                          Length;
    UINT16                                                          AttributeHandle;
    EFI_BLUETOOTH_ATTRIBUTE_PERMISSION                              AttributePermission;
} EFI_BLUETOOTH_ATTRIBUTE_HEADER;

typedef struct {
    EFI_BLUETOOTH_ATTRIBUTE_HEADER                                  Header;
    UINT16                                                          EndGroupHandle;
    EFI_BLUETOOTH_UUID                                              ServiceUuid;
} EFI_BLUETOOTH_GATT_PRIMARY_SERVICE_INFO;

typedef struct {
    EFI_BLUETOOTH_ATTRIBUTE_HEADER                                  Header;
    UINT16                                                          StartGroupHandle;
    UINT16                                                          EndGroupHandle;
    EFI_BLUETOOTH_UUID                                              ServiceUuid;
} EFI_BLUETOOTH_GATT_INCLUDE_SERVICE_INFO;

typedef struct {
    EFI_BLUETOOTH_ATTRIBUTE_HEADER                                  Header;
    UINT8                                                           CharasteristicProperties;
    UINT16                                                          CharasteristicValueHandle;
    EFI_BLUETOOTH_UUID                                              CharacteristicUuid;
} EFI_BLUETOOTH_GATT_CHARACTERISTIC_INFO;

typedef struct {
    EFI_BLUETOOTH_ATTRIBUTE_HEADER                                  Header;
    EFI_BLUETOOTH_UUID                                              CharacteristicDescriptorUuid;
} EFI_BLUETOOTH_GATT_CHARACTERISTIC_DESCRIPTOR_INFO;

typedef struct {
    UINT8                                                           Address[6];
    UINT8                                                           Type;
} BLUETOOTH_LE_ADDRESS;

typedef struct {
    UINT32                                                          Version;
    BLUETOOTH_LE_ADDRESS                                            BD_ADDR;
    BLUETOOTH_LE_ADDRESS                                            DirectAddress;
    UINT8                                                           RSSI;
    UINTN                                                           AdvertismentDataSize;
    VOID                                                            *AdvertismentData;
} EFI_BLUETOOTH_LE_DEVICE_INFO;

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_ATTRIBUTE_CALLBACK_FUNCTION) (
    EFI_BLUETOOTH_ATTRIBUTE_PROTOCOL                                *This,
    VOID                                                            *Data,
    UINTN                                                           DataLength,
    VOID                                                            *Context
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_ATTRIBUTE_SEND_REQUEST) (
    EFI_BLUETOOTH_ATTRIBUTE_PROTOCOL                                *This,
    VOID                                                            *Data,
    UINTN                                                           DataLength,
    EFI_BLUETOOTH_ATTRIBUTE_CALLBACK_FUNCTION                       Callback,
    VOID                                                            *Context
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_ATTRIBUTE_REGISTER_FOR_SERVER_NOTIFICATION) (
    EFI_BLUETOOTH_ATTRIBUTE_PROTOCOL                                *This,
    EFI_BLUETOOTH_ATTRIBUTE_CALLBACK_PARAMETER                      *CallbackParameter,
    EFI_BLUETOOTH_ATTRIBUTE_CALLBACK_FUNCTION                       Callback,
    VOID                                                            *Context
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_ATTRIBUTE_GET_SERVICE_INFO) (
    EFI_BLUETOOTH_ATTRIBUTE_PROTOCOL                                *This,
    UINTN                                                           *ServiceInfoSize,
    VOID                                                            **ServiceInfo
);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_ATTRIBUTE_GET_DEVICE_INFO) (
    EFI_BLUETOOTH_ATTRIBUTE_PROTOCOL                                *This,
    UINTN                                                           *DeviceInfoSize,
    VOID                                                            **DeviceInfo
);

typedef struct _EFI_BLUETOOTH_ATTRIBUTE_PROTOCOL {
    EFI_BLUETOOTH_ATTRIBUTE_SEND_REQUEST                            SendRequest;
    EFI_BLUETOOTH_ATTRIBUTE_REGISTER_FOR_SERVER_NOTIFICATION        RegisterForServerNotification;
    EFI_BLUETOOTH_ATTRIBUTE_GET_SERVICE_INFO                        GetServiceInfo;
    EFI_BLUETOOTH_ATTRIBUTE_GET_DEVICE_INFO                         GetDeviceInfo;
} EFI_BLUETOOTH_ATTRIBUTE_PROTOCOL;

//Pendiente
typedef struct _EFI_BLUETOOTH_LE_CONFIG_PROTOCOL {
    EFI_BLUETOOTH_LE_CONFIG_INIT                                    Init;
    EFI_BLUETOOTH_LE_CONFIG_SCAN                                    Scan;
    EFI_BLUETOOTH_LE_CONFIG_CONNECT                                 Connect;
    EFI_BLUETOOTH_LE_CONFIG_DISCONNECT                              Disconnect;
    EFI_BLUETOOTH_LE_CONFIG_GET_DATA                                GetData;
    EFI_BLUETOOTH_LE_CONFIG_SET_DATA                                SetData;
    EFI_BLUETOOTH_LE_CONFIG_GET_REMOTE_DATA                         GetRemoteData;
} EFI_BLUETOOTH_LE_CONFIG_PROTOCOL;

#define EFI_BLUETOOTH_HC_PROTOCOL_GUID                          {0xb3930571,0xbeba,0x4fc5, {0x92,0x3,0x94,0x27,0x24,0x2e,0x6a,0x43}}
#define EFI_BLUETOOTH_IO_SERVICE_BINDING_PROTOCOL_GUID          {0x388278d3,0x7b85,0x42f0, {0xab,0xa9,0xfb,0x4b,0xfd,0x69,0xf5,0xab}}
#define EFI_BLUETOOTH_IO_PROTOCOL_GUID                          {0x467313de,0x4e30,0x43f1, {0x94,0x3e,0x32,0x3f,0x89,0x84,0x5d,0xb5}}
#define EFI_BLUETOOTH_CONFIG_PROTOCOL_GUID                      {0x62960cf3,0x40ff,0x4263, {0xa7,0x7c,0xdf,0xde,0xbd,0x19,0x1b,0x4b}}
#define EFI_BLUETOOTH_ATTRIBUTE_PROTOCOL_GUID                   {0x898890e9,0x84b2,0x4f3a, {0x8c,0x58,0xd8,0x57,0x78,0x13,0xe0,0xac}}
#define EFI_BLUETOOTH_ATTRIBUTE_SERVICE_BINDING_PROTOCOL_GUID   {0x5639867a,0x8c8e,0x408d, {0xac,0x2f,0x4b,0x61,0xbd,0xc0,0xbb,0xbb}}
#define EFI_BLUETOOTH_LE_CONFIG_PROTOCOL_GUID                   {0x8f76da58,0x1f99,0x4275, {0xa4,0xec,0x47,0x56,0x51,0x5b,0x1c,0xe8}}


#endif