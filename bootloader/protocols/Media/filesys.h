#ifndef EFI_BOOT_FILE_FLAG
#define EFI_BOOT_FILE_FLAG
#include "../../boot.h"

typedef struct _EFI_LOAD_FILE_PROTOCOL EFI_LOAD_FILE_PROTOCOL;
typedef struct _EFI_SIMPLE_FILE_SYSTEM_PROTOCOL EFI_SIMPLE_FILE_SYSTEM_PROTOCOL;
typedef struct _EFI_FILE_PROTOCOL EFI_FILE_PROTOCOL;
typedef struct _EFI_TAPE_IO_PROTOCOL EFI_TAPE_IO_PROTOCOL;
typedef struct _EFI_DISK_IO_PROTOCOL EFI_DISK_IO_PROTOCOL;
typedef struct _EFI_DISK_IO2_PROTOCOL EFI_DISK_IO2_PROTOCOL;
typedef struct _EFI_BLOCK_IO_PROTOCOL EFI_BLOCK_IO_PROTOCOL;
typedef struct _EFI_BLOCK_IO2_PROTOCOL EFI_BLOCK_IO2_PROTOCOL;
typedef struct _EFI_BLOCK_IO_CRYPTO_PROTOCOL EFI_BLOCK_IO_CRYPTO_PROTOCOL;
typedef struct _EFI_ERASE_BLOCK_PROTOCOL EFI_ERASE_BLOCK_PROTOCOL;


//******************************************************
// Open Modes
//******************************************************
#define EFI_FILE_MODE_READ       0x0000000000000001
#define EFI_FILE_MODE_WRITE      0x0000000000000002
#define EFI_FILE_MODE_CREATE     0x8000000000000000

//******************************************************
// File Attributes
//******************************************************
#define EFI_FILE_READ_ONLY       0x0000000000000001
#define EFI_FILE_HIDDEN          0x0000000000000002
#define EFI_FILE_SYSTEM          0x0000000000000004
#define EFI_FILE_RESERVED        0x0000000000000008
#define EFI_FILE_DIRECTORY       0x0000000000000010
#define EFI_FILE_ARCHIVE         0x0000000000000020
#define EFI_FILE_VALID_ATTR      0x0000000000000037



typedef struct {
    EFI_EVENT                               Event;
    EFI_STATUS                              Status;
    UINTN                                   BufferSize;
    VOID                                    *Buffer;
} EFI_FILE_IO_TOKEN;

typedef struct {
    UINT64                                  Size;
    UINT64                                  FileSize;
    UINT64                                  PhysicalSize;
    EFI_TIME                                CreateTime;
    EFI_TIME                                LastAccessTime;
    EFI_TIME                                ModificationTime;
    UINT64                                  Attribute;
    CHAR16                                  FileName [];
} EFI_FILE_INFO;

typedef struct {
    UINT64                                  Size;
    BOOLEAN                                 ReadOnly;
    UINT64                                  VolumeSize;
    UINT64                                  FreeSpace;
    UINT32                                  BlockSize;
    CHAR16                                  VolumeLabel[];
} EFI_FILE_SYSTEM_INFO;

typedef struct {
    CHAR16                                  *VolumeLabel;
} EFI_FILE_SYSTEM_VOLUME_LABEL;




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



// Tape I/O

typedef EFI_STATUS (EFIAPI *EFI_TAPE_READ) (
    EFI_TAPE_IO_PROTOCOL                                *This,
    UINTN                                               *BufferSize,
    VOID                                                *Buffer
);

typedef EFI_STATUS (EFIAPI *EFI_TAPE_WRITE) (
    EFI_TAPE_IO_PROTOCOL                                *This,
    UINTN                                               *BufferSize,
    VOID                                                *Buffer
);

typedef EFI_STATUS (EFIAPI *EFI_TAPE_REWIND) (
    EFI_TAPE_IO_PROTOCOL                                *This
);

typedef EFI_STATUS (EFIAPI *EFI_TAPE_SPACE) (
    EFI_TAPE_IO_PROTOCOL                                *This,
    INTN                                                Direction,
    UINTN                                               Type
);

typedef EFI_STATUS (EFIAPI *EFI_TAPE_WRITEFM) (
    EFI_TAPE_IO_PROTOCOL                                *This,
    UINTN                                               Count
);

typedef EFI_STATUS (EFIAPI *EFI_TAPE_RESET) (
    EFI_TAPE_IO_PROTOCOL                                *This,
    BOOLEAN                                             ExtendedVerification
);

typedef struct _EFI_TAPE_IO_PROTOCOL {
    EFI_TAPE_READ                                       TapeRead;
    EFI_TAPE_WRITE                                      TapeWrite;
    EFI_TAPE_REWIND                                     TapeRewind;
    EFI_TAPE_SPACE                                      TapeSpace;
    EFI_TAPE_WRITEFM                                    TapeWriteFM;
    EFI_TAPE_RESET                                      TapeReset;
} EFI_TAPE_IO_PROTOCOL;


typedef struct {
    UINT64                                              Signature;
    UINT32                                              Revision;
    UINT32                                              BootDecSize;
    UINT32                                              BootDescCRC;
    EFI_GUID                                            TapeGUID;
    EFI_GUID                                            TapeType;
    EFI_GUID                                            TapeUnique;
    UINT32                                              BlLocation;
    UINT32                                              BlBlocksize;
    UINT32                                              BlFileSize;
    CHAR8                                               OSVersion[40];
    CHAR8                                               AppVersion[40];
    CHAR8                                               CreationDate[10];
    CHAR8                                               CreationTime[10];
    CHAR8                                               SystemName[256]; // UTF-8
    CHAR8                                               TapeTitle[120]; // UTF-8
    CHAR8                                               pad[468]; // Padding to 1024
} EFI_TAPE_HEADER;


//Disk I/O

typedef EFI_STATUS (EFIAPI *EFI_DISK_READ) (
    EFI_DISK_IO_PROTOCOL                                *This,
    UINT32                                              MediaId,
    UINT64                                              Offset,
    UINTN                                               BufferSize,
    VOID                                                *Buffer
);

typedef EFI_STATUS (EFIAPI *EFI_DISK_WRITE) (
    EFI_DISK_IO_PROTOCOL                                *This,
    UINT32                                              MediaId,
    UINT64                                              Offset,
    UINTN                                               BufferSize,
    VOID                                                *Buffer
);

typedef struct _EFI_DISK_IO_PROTOCOL {
    UINT64                                              Revision;
    EFI_DISK_READ                                       ReadDisk;
    EFI_DISK_WRITE                                      WriteDisk;  
};

// Disk I/O 2

typedef struct {
    EFI_EVENT                                           Event;
    EFI_STATUS                                          TransactionStatus;
} EFI_DISK_IO2_TOKEN;


typedef EFI_STATUS (EFIAPI *EFI_DISK_CANCEL_EX) (
    EFI_DISK_IO2_PROTOCOL                               *This
);

typedef EFI_STATUS (EFIAPI *EFI_DISK_READ_EX) (
    EFI_DISK_IO2_PROTOCOL                               *This,
    UINT32                                              MediaId,
    UINT64                                              Offset,
    EFI_DISK_IO2_TOKEN                                  *Token,
    UINTN                                               BufferSize,
    VOID                                                *Buffer
);

typedef EFI_STATUS (EFIAPI *EFI_DISK_WRITE_EX) (
    EFI_DISK_IO2_PROTOCOL                               *This,
    UINT32                                              MediaId,
    UINT64                                              Offset,
    EFI_DISK_IO2_TOKEN                                  *Token,
    UINTN                                               BufferSize,
    VOID                                                *Buffer
);

typedef EFI_STATUS (EFIAPI *EFI_DISK_FLUSH_EX) (
    EFI_DISK_IO2_PROTOCOL                               *This,
    EFI_DISK_IO2_TOKEN                                  *Token
);

typedef struct _EFI_DISK_IO2_PROTOCOL {
    UINT64                                              Revision;
    EFI_DISK_CANCEL_EX                                  Cancel;
    EFI_DISK_READ_EX                                    ReadDiskEx;
    EFI_DISK_WRITE_EX                                   WriteDiskEx;
    EFI_DISK_FLUSH_EX                                   FlushDiskEx;
} EFI_DISK_IO2_PROTOCOL;

#define EFI_DISK_IO2_PROTOCOL_REVISION 0x00020000

// BLOCK I/O

typedef struct {
    UINT32                                              MediaId;
    BOOLEAN                                             RemovableMedia;
    BOOLEAN                                             MediaPresent;
    BOOLEAN                                             LogicalPartition;
    BOOLEAN                                             ReadOnly;
    BOOLEAN                                             WriteCaching;
    UINT32                                              BlockSize;
    UINT32                                              IoAllign;
    EFI_LBA                                             LastBlock;
    EFI_LBA                                             LowestAllignedLba;
    UINT32                                              LogicalBlocksPerPhysicalBlock;
    UINT32                                              OptimalTransferLEngthGranularity;
} EFI_BLOCK_IO_MEDIA;

typedef EFI_STATUS (EFIAPI *EFI_BLOCK_RESET) (
    EFI_BLOCK_IO_PROTOCOL                               *This,
    BOOLEAN                                             ExtendedVerification
);

typedef EFI_STATUS (EFIAPI *EFI_BLOCK_READ) (
    EFI_BLOCK_IO_PROTOCOL                               *This,
    UINT32                                              MediaId,
    EFI_LBA                                             LBA,
    UINTN                                               BufferSize,
    VOID                                                *Buffer
);

typedef EFI_STATUS (EFIAPI *EFI_BLOCK_WRITE) (
    EFI_BLOCK_IO_PROTOCOL                               *This,
    UINT32                                              MediaId,
    EFI_LBA                                             LBA,
    UINTN                                               BufferSize,
    VOID                                                *Buffer
);

typedef EFI_STATUS (EFIAPI *EFI_BLOCK_FLUSH) (
    EFI_BLOCK_IO_PROTOCOL                               *This
);


typedef struct _EFI_BLOCK_IO_PROTOCOL {
    UINT64                                              Revision;
    EFI_BLOCK_IO_MEDIA                                  *Media;
    EFI_BLOCK_RESET                                     Reset;
    EFI_BLOCK_READ                                      ReadBlocks;
    EFI_BLOCK_WRITE                                     WriteBlocks;
    EFI_BLOCK_FLUSH                                     FlushBlocks;
} EFI_BLOCK_IO_PROTOCOL;

#define EFI_BLOCK_IO_PROTOCOL_REVISION2   0x00020001
#define EFI_BLOCK_IO_PROTOCOL_REVISION3   ((2<<16) | (31))



// BLOCK I/O 2

typedef struct {
    EFI_EVENT                                           Evet;
    EFI_STATUS                                          TransactionStatus;
} EFI_BLOCK_IO2_TOKEN;


typedef EFI_STATUS (EFIAPI *EFI_BLOCK_RESET_EX) (
    EFI_BLOCK_IO2_PROTOCOL                              *This,
    BOOLEAN                                             ExtendedVerification
);

typedef EFI_STATUS (EFIAPI *EFI_BLOCK_READ_EX) (
    EFI_BLOCK_IO2_PROTOCOL                              *This,
    UINT32                                              MediaId,
    EFI_LBA                                             LBA,
    EFI_BLOCK_IO2_TOKEN                                 *Token,
    UINTN                                               BufferSize,
    VOID                                                *Buffer
);

typedef EFI_STATUS (EFIAPI *EFI_BLOCK_WRITE_EX) (
    EFI_BLOCK_IO2_PROTOCOL                              *This,
    UINT32                                              MediaId,
    EFI_LBA                                             LBA,
    EFI_BLOCK_IO2_TOKEN                                 *Token,
    UINTN                                               BufferSize,
    VOID                                                *Buffer
);

typedef EFI_STATUS (EFIAPI *EFI_BLOCK_FLUSH_EX) (
    EFI_BLOCK_IO2_PROTOCOL                              *This,
    EFI_BLOCK_IO2_TOKEN                                 *Token
);

typedef struct _EFI_BLOCK_IO2_PROTOCOL {
    EFI_BLOCK_IO_MEDIA                                  *Media;
    EFI_BLOCK_RESET_EX                                  Reset;
    EFI_BLOCK_READ_EX                                   ReadBlocksEx;
    EFI_BLOCK_WRITE_EX                                  WriteBlocksEx;
    EFI_BLOCK_FLUSH_EX                                  FlushBlocksEx;
} EFI_BLOCK_IO2_PROTOCOL;


// Block I/O Crypto

typedef struct {
    EFI_GUID                                            Algorithm;
    UINT64                                              KeySize;
    UINT64                                              CryptoBlockSizeBitMask;
} EFI_BLOCK_IO_CRYPTO_CAPABILITY;

typedef struct {
    UINT64                                              InputSize;
} EFI_BLOCK_IO_CRYPTO_IV_INPUT;

typedef struct {
    EFI_BLOCK_IO_CRYPTO_IV_INPUT                        Header;
    UINT64                                              CryptoBlockNumber;
    UINT64                                              CryptoBlockByteSize;
} EFI_BLOCK_IO_CRYPTO_IV_INPUT_AES_XTS;

typedef struct {
    EFI_BLOCK_IO_CRYPTO_IV_INPUT                        Header;
    UINT64                                              CryptoBlockByteOffset;
    UINT64                                              CryptoBlockByteSize;
} EFI_BLOCK_IO_CRYPTO_IV_INPUT_AES_CBC_MICROSOFT_BITLOCKER;

typedef struct {
    BOOLEAN                                             Supported;
    UINT64                                              KeyCount;
    UINT64                                              CapabilityCount;
    EFI_BLOCK_IO_CRYPTO_CAPABILITY                      Capabilities [1];
} EFI_BLOCK_IO_CRYPTO_CAPABILITIES;

typedef struct {
    UINT64                                              Index;
    EFI_GUID                                            KeyOwnerGuid;
    EFI_BLOCK_IO_CRYPTO_CAPABILITY                      Capability;
    VOID                                                *CryptoKey;
} EFI_BLOCK_IO_CRYPTO_CONFIGURATION_TABLE_ENTRY;

typedef struct {
    UINT64                                              Index;
    EFI_GUID                                            KeyOwnerGuid;
    EFI_BLOCK_IO_CRYPTO_CAPABILITY                      Capability;
} EFI_BLOCK_IO_CRYPTO_RESPONSE_CONFIGURATION_ENTRY;

typedef struct {
    EFI_EVENT                                           Event;
    EFI_STATUS                                          TransactionStatus;
} EFI_BLOCK_IO_CRYPTO_TOKEN;



typedef EFI_STATUS (EFIAPI *EFI_BLOCK_IO_CRYPTO_RESET) (
    EFI_BLOCK_IO_CRYPTO_PROTOCOL                        *This,
    BOOLEAN                                             ExtendedVerification
);


typedef EFI_STATUS (EFIAPI *EFI_BLOCK_IO_CRYPTO_GET_CAPABILITIES) (
    EFI_BLOCK_IO_CRYPTO_PROTOCOL                        *This,
    EFI_BLOCK_IO_CRYPTO_CAPABILITIES                    *Capabilities
);

typedef EFI_STATUS (EFIAPI *EFI_BLOCK_IO_CRYPTO_SET_CONFIGURATION) (
    EFI_BLOCK_IO_CRYPTO_PROTOCOL                        *This,
    UINT64                                              ConfigurationCount,
    EFI_BLOCK_IO_CRYPTO_CONFIGURATION_TABLE_ENTRY       *ConfigurationTable,
    EFI_BLOCK_IO_CRYPTO_RESPONSE_CONFIGURATION_ENTRY    *ResultingTable
);

typedef EFI_STATUS (EFIAPI *EFI_BLOCK_IO_CRYPTO_GET_CONFIGURATION) (
    EFI_BLOCK_IO_CRYPTO_PROTOCOL                        *This,
    UINT64                                              StartIndex,
    UINT64                                              ConfigurationCount,
    EFI_GUID                                            *KeyOwnerGuid,
    EFI_BLOCK_IO_CRYPTO_RESPONSE_CONFIGURATION_ENTRY    *ConfigurationTable
);

typedef EFI_STATUS (EFIAPI *EFI_BLOCK_IO_CRYPTO_READ_EXTENDED) (
    EFI_BLOCK_IO_CRYPTO_PROTOCOL                        *This,
    UINT32                                              MediaId,
    EFI_LBA                                             LBA,
    EFI_BLOCK_IO_CRYPTO_TOKEN                           *Token,
    UINT64                                              BufferSize,
    VOID                                                *Buffer,
    UINT64                                              *Index,
    VOID                                                *CryptoIvInput
);

typedef EFI_STATUS (EFIAPI *EFI_BLOCK_IO_CRYPTO_WRITE_EXTENDED) (
    EFI_BLOCK_IO_CRYPTO_PROTOCOL                        *This,
    UINT32                                              MediaId,
    EFI_LBA                                             LBA,
    EFI_BLOCK_IO_CRYPTO_TOKEN                           *Token,
    UINT64                                              BufferSize,
    VOID                                                *Buffer,
    UINT64                                              *Index,
    VOID                                                *CryptoIvInput
);

typedef EFI_STATUS (EFIAPI *EFI_BLOCK_IO_CRYPTO_FLUSH) (
    EFI_BLOCK_IO_CRYPTO_PROTOCOL                        *This,
    EFI_BLOCK_IO_CRYPTO_TOKEN                           *Token
);

typedef struct _EFI_BLOCK_IO_CRYPTO_PROTOCOL {
    EFI_BLOCK_IO_MEDIA                                  *Media;
    EFI_BLOCK_IO_CRYPTO_RESET                           Reset;
    EFI_BLOCK_IO_CRYPTO_GET_CAPABILITIES                GetCapailities;
    EFI_BLOCK_IO_CRYPTO_SET_CONFIGURATION               SetConfiguration;
    EFI_BLOCK_IO_CRYPTO_GET_CONFIGURATION               GetConfiguration;
    EFI_BLOCK_IO_CRYPTO_READ_EXTENDED                   ReadExtended;
    EFI_BLOCK_IO_CRYPTO_WRITE_EXTENDED                  WriteExtended;
    EFI_BLOCK_IO_CRYPTO_FLUSH                           FlushBlocks;
} EFI_BLOCK_IO_CRYPTO_PROTOCOL;


// Erase Blocks

typedef struct {
    EFI_EVENT                                           Event;
    EFI_STATUS                                          TransactionStatus;
} EFI_ERASE_BLOCK_TOKEN;

typedef EFI_STATUS (EFIAPI *EFI_BLOCK_ERASE) (
    EFI_BLOCK_IO_PROTOCOL                               *This,
    UINT32                                              MediaId,
    EFI_LBA                                             LBA,
    EFI_ERASE_BLOCK_TOKEN                               *Token,
    UINTN                                               Size
);

typedef struct _EFI_ERASE_BLOCK_PROTOCOL {
    UINT64                                              Revision;
    UINT32                                              EraseLengthGranularity;
    EFI_BLOCK_ERASE                                     EraseBlocks;
} EFI_ERASE_BLOCK_PROTOCOL;


#define EFI_ERASE_BLOCK_PROTOCOL_REVISION ((2<<16) \(60))



#define EFI_LOAD_FILE_PROTOCOL_GUID                                         {0x56EC3091,0x954C,0x11d2, {0x8e,0x3f,0x00,0xa0,0xc9,0x69,0x72,0x3b}}
#define EFI_LOAD_FILE2_PROTOCOL_GUID                                        {0x4006c0c1,0xfcb3,0x403e, {0x99,0x6d,0x4a,0x6c,0x87,0x24,0xe0,0x6d}}
#define EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_GUID                                {0x0964e5b2,0x6459,0x11d2, {0x8e,0x39,0x00,0xa0,0xc9,0x69,0x72,0x3b}}
#define EFI_FILE_INFO_GUID                                                  {0x09576e92,0x6d3f,0x11d2, {0x8e,0x39,0x00,0xa0,0xc9,0x69,0x72,0x3b}}
#define EFI_FILE_SYSTEM_INFO_GUID                                           {0x09576e93,0x6d3f,0x11d2, {0x8e,0x39,0x00,0xa0,0xc9,0x69,0x72,0x3b}}
#define EFI_FILE_SYSTEM_VOLUME_LABEL_GUID                                   {0xdb47d7d3,0xfe81,0x11d3, {0x9a,0x35,0x00,0x90,0x27,0x3f,0xC1,0x4d}}
#define EFI_TAPE_IO_PROTOCOL_GUID                                           {0x1e93e633,0xd65a,0x459e, {0xab,0x84,0x93,0xd9,0xec,0x26,0x6d,0x18}}
#define EFI_DISK_IO_PROTOCOL_GUID                                           {0xCE345171,0xBA0B,0x11d2, {0x8e,0x4F,0x00,0xa0,0xc9,0x69,0x72,0x3b}}
#define EFI_DISK_IO2_PROTOCOL_GUID                                          {0x151c8eae,0x7f2c,0x472c, {0x9e,0x54,0x98,0x28,0x19,0x4f,0x6a,0x88}}
#define EFI_BLOCK_IO_PROTOCOL_GUID                                          {0x964e5b21,0x6459,0x11d2, {0x8e,0x39,0x00,0xa0,0xc9,0x69,0x72,0x3b}}
#define EFI_BLOCK_IO2_PROTOCOL_GUID                                         {0xa77b2472,0xe282,0x4e9f, {0xa2,0x45,0xc2,0xc0,0xe2,0x7b,0xbc,0xc1}}
#define EFI_BLOCK_IO_CRYPTO_PROTOCOL_GUID                                   {0xa00490ba,0x3f1a,0x4b4c, {0xab,0x90,0x4f,0xa9,0x97,0x26,0xa1,0xe8}}
#define EFI_BLOCK_IO_CRYPTO_ALGO_GUID_AES_XTS                               {0x2f87ba6a,0x5c04,0x4385, {0xa7,0x80,0xf3,0xbf,0x78,0xa9,0x7b,0xec}}
#define EFI_BLOCK_IO_CRYPTO_ALGO_GUID_AES_CBC_MICROSOFT_BITLOCKER           {0x689e4c62,0x70bf,0x4cf3, {0x88,0xbb,0x33,0xb3,0x18,0x26,0x86,0x70}}
#define EFI_ERASE_BLOCK_PROTOCOL_GUID                                       {0x95A9A93E,0xA86E,0x4926, {0xaa,0xef,0x99,0x18,0xe7,0x72,0xd9,0x87}}


#endif