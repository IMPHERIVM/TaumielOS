#ifndef EFI_BOOT_FILE_FLAG
#define EFI_BOOT_FILE_FLAG
#include "../../boot.h"

typedef struct _EFI_LOAD_FILE_PROTOCOL EFI_LOAD_FILE_PROTOCOL;
typedef struct _EFI_SIMPLE_FILE_SYSTEM_PROTOCOL EFI_SIMPLE_FILE_SYSTEM_PROTOCOL;
typedef struct _EFI_FILE_PROTOCOL EFI_FILE_PROTOCOL;



typedef struct {
    EFI_EVENT                               Event;
    EFI_STATUS                              Status;
    UINTN                                   BufferSize;
    VOID                                    *Buffer;
} EFI_FILE_IO_TOKEN;




typedef EFI_STATUS (EFIAPI *EFI_FILE_OPEN) (
    EFI_FILE_PROTOCOL                       *This,
    EFI_FILE_PROTOCOL                       **NewHandle,
    CHAR16                                  *FileName,
    UINT64                                  OpenMode,
    UINT64                                  Attributes
);

typedef EFI_STATUS (EFIAPI *EFI_FILE_CLOSE) (
    EFI_FILE_PROTOCOL                       *This
);

typedef EFI_STATUS (EFIAPI *EFI_FILE_DELETE) (
    EFI_FILE_PROTOCOL                       *This
);

typedef EFI_STATUS (EFIAPI *EFI_FILE_READ) (
    EFI_FILE_PROTOCOL                       *This,
    UINTN                                   *BufferSize,
    VOID                                    *Buffer
);

typedef EFI_STATUS (EFIAPI *EFI_FILE_WRITE) (
    EFI_FILE_PROTOCOL                       *This,
    UINTN                                   *BufferSize,
    VOID                                    *Buffer
);

typedef EFI_STATUS (EFIAPI *EFI_FILE_SET_POSITION) (
    EFI_FILE_PROTOCOL                       *This,
    UINT64                                  Position
);

typedef EFI_STATUS (EFIAPI *EFI_FILE_GET_POSITION) (
    EFI_FILE_PROTOCOL                       *This,
    UINT64                                  Position
);

typedef EFI_STATUS (EFIAPI *EFI_FILE_GET_INFO) (
    EFI_FILE_PROTOCOL                       *This,
    EFI_GUID                                *InformtaionType,
    UINTN                                   *BufferSize,
    VOID                                    *Buffer
);

typedef EFI_STATUS (EFIAPI *EFI_FILE_SET_INFO) (
    EFI_FILE_PROTOCOL                       *This,
    EFI_GUID                                *InformtaionType,
    UINTN                                   BufferSize,
    VOID                                    *Buffer
);

typedef EFI_STATUS (EFIAPI *EFI_FILE_FLUSH) (
    EFI_FILE_PROTOCOL                       *This
);

typedef EFI_STATUS (EFIAPI *EFI_FILE_OPEN_EX) (
    EFI_FILE_PROTOCOL                       *This,
    EFI_FILE_PROTOCOL                       **NewHandle,
    CHAR16                                  *FileName,
    UINT64                                  OpenMode,
    UINT64                                  Attributes,
    EFI_FILE_IO_TOKEN                       *Token
);

typedef EFI_STATUS (EFIAPI *EFI_FILE_READ_EX) (
    EFI_FILE_PROTOCOL                       *This,
    EFI_FILE_IO_TOKEN                       *Token
);

typedef EFI_STATUS (EFIAPI *EFI_FILE_WRITE_EX) (
    EFI_FILE_PROTOCOL                       *This,
    EFI_FILE_IO_TOKEN                       *Token
);

typedef EFI_STATUS (EFIAPI *EFI_FILE_FLUSH_EX) (
    EFI_FILE_PROTOCOL                       *This,
    EFI_FILE_IO_TOKEN                       *Token
);


typedef struct _EFI_FILE_PROTOCOL {
    UINT64                                  Revision;
    EFI_FILE_OPEN                           Open;
    EFI_FILE_CLOSE                          Close;
    EFI_FILE_DELETE                         Delete;
    EFI_FILE_READ                           Read;
    EFI_FILE_WRITE                          Write;
    EFI_FILE_GET_POSITION                   GetPosition;
    EFI_FILE_SET_POSITION                   SetPosition;
    EFI_FILE_GET_INFO                       GetInfo;
    EFI_FILE_SET_INFO                       SetInfo;
    EFI_FILE_FLUSH                          Flush;
    EFI_FILE_OPEN_EX                        OpenEx;
    EFI_FILE_READ_EX                        ReadEx;
    EFI_FILE_WRITE_EX                       WriteEx;
    EFI_FILE_FLUSH_EX                       FlushEx;
} EFI_FILE_PROTOCOL;









typedef EFI_STATUS (EFIAPI *EFI_LOAD_FILE) (
    EFI_LOAD_FILE_PROTOCOL                  *This,
    EFI_DEVICE_PATH_PROTOCOL                *FilePath,
    BOOLEAN                                 BootPolicy,
    UINTN                                   *BuffeSize,
    VOID                                    *Buffer
);


typedef struct _EFI_LOAD_FILE_PROTOCOL {
    EFI_LOAD_FILE           LoadFile;
} EFI_LOAD_FILE_PROTOCOL;

typedef EFI_LOAD_FILE_PROTOCOL EFI_LOAD_FILE2_PROTOCOL;




typedef EFI_STATUS (EFIAPI *EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_OPEN_VOLUME) (
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL                     *This,
    EFI_FILE_PROTOCOL                                   **Root
);

typedef struct _EFI_SIMPLE_FILE_SYSTEM_PROTOCOL {
    UINT64                                              Revision;
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_OPEN_VOLUME         OpenVolume;
} EFI_SIMPLE_FILE_SYSTEM_PROTOCOL;


#define EFI_FILE_PROTOCOL_REVISION           0x00010000
#define EFI_FILE_PROTOCOL_REVISION2          0x00020000
#define EFI_FILE_PROTOCOL_LATEST_REVISION EFI_FILE_PROTOCOL_REVISION2


#define EFI_LOAD_FILE_PROTOCOL_GUID             {0x56EC3091,0x954C,0x11d2, {0x8e,0x3f,0x00,0xa0,0xc9,0x69,0x72,0x3b}}
#define EFI_LOAD_FILE2_PROTOCOL_GUID            {0x4006c0c1,0xfcb3,0x403e, {0x99,0x6d,0x4a,0x6c,0x87,0x24,0xe0,0x6d}}
#define EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_GUID    {0x0964e5b22,0x6459,0x11d2, {0x8e,0x39,0x00,0xa0,0xc9,0x69,0x72,0x3b}}
#endif