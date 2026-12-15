// Version: Pre-Alpha 0.0.0.5
#ifndef EFI_BOOT_FILE_FLAG
#define EFI_BOOT_FILE_FLAG
#include "../../boot.h"

typedef struct _EFI_LOAD_FILE_PROTOCOL                              EFI_LOAD_FILE_PROTOCOL;
typedef struct _EFI_SIMPLE_FILE_SYSTEM_PROTOCOL                     EFI_SIMPLE_FILE_SYSTEM_PROTOCOL;
typedef struct _EFI_FILE_PROTOCOL                                   EFI_FILE_PROTOCOL;
typedef struct _EFI_TAPE_IO_PROTOCOL                                EFI_TAPE_IO_PROTOCOL;
typedef struct _EFI_DISK_IO_PROTOCOL                                EFI_DISK_IO_PROTOCOL;
typedef struct _EFI_DISK_IO2_PROTOCOL                               EFI_DISK_IO2_PROTOCOL;
typedef struct _EFI_BLOCK_IO_PROTOCOL                               EFI_BLOCK_IO_PROTOCOL;
typedef struct _EFI_BLOCK_IO2_PROTOCOL                              EFI_BLOCK_IO2_PROTOCOL;
typedef struct _EFI_BLOCK_IO_CRYPTO_PROTOCOL                        EFI_BLOCK_IO_CRYPTO_PROTOCOL;
typedef struct _EFI_ERASE_BLOCK_PROTOCOL                            EFI_ERASE_BLOCK_PROTOCOL;
typedef struct _EFI_ATA_PASS_THRU_PROTOCOL                          EFI_ATA_PASS_THRU_PROTOCOL;
typedef struct _EFI_STORAGE_SECURITY_COMMAND_PROTOCOL               EFI_STORAGE_SECURITY_COMMAND_PROTOCOL;
typedef struct _EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL                  EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL;
typedef struct _EFI_SD_MMC_PASS_THRU_PROTOCOL                       EFI_SD_MMC_PASS_THRU_PROTOCOL;
typedef struct _EFI_RAM_DISK_PROTOCOL                               EFI_RAM_DISK_PROTOCOL;
typedef struct _EFI_NVDIMM_LABEL_PROTOCOL                           EFI_NVDIMM_LABEL_PROTOCOL;
typedef struct _EFI_UFS_DEVICE_CONFIG_PROTOCOL                      EFI_UFS_DEVICE_CONFIG_PROTOCOL;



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


// ATA Pass Thru Protocol


typedef struct {
    UINT32                                              Attributes;
    UINT32                                              IoAllign;
} EFI_ATA_PASS_THRU_MODE;


#define EFI_ATA_PASS_THRU_ATTRIBUTES_PHYSICAL     0x0001
#define EFI_ATA_PASS_THRU_ATTRIBUTES_LOGICAL      0x0002
#define EFI_ATA_PASS_THRU_ATTRIBUTES_NONBLOCKIO   0x0004

typedef struct {
    UINT8                                               Reserved1[2];
    UINT8                                               AtaCommand;
    UINT8                                               AtaFeatures;
    UINT8                                               AtaSectorNumber;
    UINT8                                               AtaCylinderLow;
    UINT8                                               AtaCylinderHigh;
    UINT8                                               AtaDeviceHead;
    UINT8                                               AtaSectorNumberExp;
    UINT8                                               AtaCylinderLowExp;
    UINT8                                               AtaCylinderHighExp;
    UINT8                                               AtaFeaturesExp;
    UINT8                                               AtaSectorCount;
    UINT8                                               AtaSectorCountExp;
    UINT8                                               Reserved2[6];
} EFI_ATA_COMMAND_BLOCK;

typedef struct {
    UINT8                                               Reserved1[2];
    UINT8                                               AtaStatus;
    UINT8                                               AtaError;
    UINT8                                               AtaSectorNumber;
    UINT8                                               AtaCylinderLow;
    UINT8                                               AtaCylinderHigh;
    UINT8                                               AtaDeviceHead;
    UINT8                                               AtaSectorNumberExp;
    UINT8                                               AtaCylinderLowExp;
    UINT8                                               AtaCylinderHighExp;
    UINT8                                               Reserved2;
    UINT8                                               AtaSectorCount;
    UINT8                                               AtaSectorCountExp;
} EFI_ATA_STATUS_BLOCK;



typedef UINT8 EFI_ATA_PASS_THRU_CMD_PROTOCOL;
typedef UINT8 EFI_ATA_PASS_THRU_LENGTH;

#define EFI_ATA_PASS_THRU_PROTOCOL_ATA_HARDWARE_RESET   0x00
#define EFI_ATA_PASS_THRU_PROTOCOL_ATA_SOFTWARE_RESET   0x01
#define EFI_ATA_PASS_THRU_PROTOCOL_ATA_NON_DATA         0x02
#define EFI_ATA_PASS_THRU_PROTOCOL_PIO_DATA_IN          0x04
#define EFI_ATA_PASS_THRU_PROTOCOL_PIO_DATA_OUT         0x05
#define EFI_ATA_PASS_THRU_PROTOCOL_DMA                  0x06
#define EFI_ATA_PASS_THRU_PROTOCOL_DMA_QUEUED           0x07
#define EFI_ATA_PASS_THRU_PROTOCOL_DEVICE_DIAGNOSTIC    0x08
#define EFI_ATA_PASS_THRU_PROTOCOL_DEVICE_RESET         0x09
#define EFI_ATA_PASS_THRU_PROTOCOL_UDMA_DATA_IN         0x0A
#define EFI_ATA_PASS_THRU_PROTOCOL_UDMA_DATA_OUT        0x0B
#define EFI_ATA_PASS_THRU_PROTOCOL_FPDMA                0x0C
#define EFI_ATA_PASS_THRU_PROTOCOL_RETURN_RESPONSE      0xFF



#define EFI_ATA_PASS_THRU_LENGTH_BYTES                  0x80


#define EFI_ATA_PASS_THRU_LENGTH_MASK                   0x70
#define EFI_ATA_PASS_THRU_LENGTH_NO_DATA_TRANSFER       0x00
#define EFI_ATA_PASS_THRU_LENGTH_FEATURES               0x10
#define EFI_ATA_PASS_THRU_LENGTH_SECTOR_COUNT           0x20
#define EFI_ATA_PASS_THRU_LENGTH_TPSIU                  0x30

#define EFI_ATA_PASS_THRU_LENGTH_COUNT                  0x0F

typedef struct {
    EFI_ATA_STATUS_BLOCK                                *Asb;
    EFI_ATA_COMMAND_BLOCK                               *Acb;
    UINT64                                              Timeout;
    VOID                                                *InDataBuffer;
    VOID                                                *OutDataBuffer;
    UINT32                                              InTransferLength;
    UINT32                                              OutTransferLength;
    EFI_ATA_PASS_THRU_CMD_PROTOCOL                      Protocol;
    EFI_ATA_PASS_THRU_LENGTH                            Length;
} EFI_ATA_PASS_THRU_COMMAND_PACKET;



typedef EFI_STATUS (EFIAPI *EFI_ATA_PASS_THRU_PASSTHRU) (
    EFI_ATA_PASS_THRU_PROTOCOL                          *This,
    UINT16                                              Port,
    UINT16                                              PortMultiplierPort,
    EFI_ATA_PASS_THRU_COMMAND_PACKET                    *Packet,
    EFI_EVENT                                           Event
);

typedef EFI_STATUS (EFIAPI *EFI_ATA_PASS_THRU_GET_NEXT_PORT) (
    EFI_ATA_PASS_THRU_PROTOCOL                          *This,
    UINT16                                              *Port
);

typedef EFI_STATUS (EFIAPI *EFI_ATA_PASS_THRU_GET_NEXT_DEVICE) (
    EFI_ATA_PASS_THRU_PROTOCOL                          *This,
    UINT16                                              Port,
    UINT16                                              *PortMultiplierPort
);

typedef EFI_STATUS (EFIAPI *EFI_ATA_PASS_THRU_BUILD_DEVICE_PATH) (
    EFI_ATA_PASS_THRU_PROTOCOL                          *This,
    UINT16                                              Port,
    UINT16                                              PortMultiplierPort,
    EFI_DEVICE_PATH_PROTOCOL                            **DevicePath
);

typedef EFI_STATUS (EFIAPI *EFI_ATA_PASS_THRU_GET_DEVICE) (
    EFI_ATA_PASS_THRU_PROTOCOL                          *This,
    EFI_DEVICE_PATH_PROTOCOL                            *DevicePath,
    UINT16                                              *Port,
    UINT16                                              *PortMultiplierPort
);

typedef EFI_STATUS (EFIAPI *EFI_ATA_PASS_THRU_RESET_PORT) (
    EFI_ATA_PASS_THRU_PROTOCOL                          *This,
    UINT16                                              *Port
);

typedef EFI_STATUS (EFIAPI *EFI_ATA_PASS_THRU_RESET_DEVICE) (
    EFI_ATA_PASS_THRU_PROTOCOL                          *This,
    UINT16                                              Port,
    UINT16                                              PortMultiplierPort
);

typedef struct  _EFI_ATA_PASS_THRU_PROTOCOL {
    EFI_ATA_PASS_THRU_MODE                              *Mode;
    EFI_ATA_PASS_THRU_PASSTHRU                          PassThru;
    EFI_ATA_PASS_THRU_GET_NEXT_PORT                     GetNextPort;
    EFI_ATA_PASS_THRU_GET_NEXT_DEVICE                   GetNextDevice;
    EFI_ATA_PASS_THRU_BUILD_DEVICE_PATH                 BuildDevicePath;
    EFI_ATA_PASS_THRU_GET_DEVICE                        GetDevice;
    EFI_ATA_PASS_THRU_RESET_PORT                        ResetPort;
    EFI_ATA_PASS_THRU_RESET_DEVICE                      ResetDevice;
} EFI_ATA_PASS_THRU_PROTOCOL;



// Storage Security Command Protocol

typedef EFI_STATUS (EFIAPI *EFI_STORAGE_SECURITY_RECEIVE_DATA) (
    EFI_STORAGE_SECURITY_COMMAND_PROTOCOL               *This,
    UINT32                                              MediaID,
    UINT64                                              Timeout,
    UINT8                                               SecurityProtocolId,
    UINT16                                              SecurityProtocolSpecificData,
    UINTN                                               PayloadBufferSize,
    VOID                                                *PayloadBuffer,
    UINTN                                               *PayLoadTrnsferSize
);

typedef EFI_STATUS (EFIAPI *EFI_STORAGE_SECURITY_SEND_DATA) (
    EFI_STORAGE_SECURITY_COMMAND_PROTOCOL               *This,
    UINT32                                              MediaID,
    UINT64                                              Timeout,
    UINT8                                               SecurityProtocolId,
    UINT16                                              SecurityProtocolSpecificData,
    UINTN                                               PayloadBufferSize,
    VOID                                                *PayloadBuffer
);


typedef struct _EFI_STORAGE_SECURITY_COMMAND_PROTOCOL {
    EFI_STORAGE_SECURITY_RECEIVE_DATA                   ReceiveData;
    EFI_STORAGE_SECURITY_SEND_DATA                      SendData;
} EFI_STORAGE_SECURITY_COMMAND_PROTOCOL;


// NVM Express Pass Thru

typedef struct {
    UINT32                                              Attributes;
    UINT32                                              IoAlign;
    UINT32                                              NveVersion;
} EFI_NVM_EXPRESS_PASS_THRU_MODE;

#define EFI_NVM_EXPRESS_PASS_THRU_ATTRIBUTES_PHYSICAL    0x0001
#define EFI_NVM_EXPRESS_PASS_THRU_ATTRIBUTES_LOGICAL     0x0002
#define EFI_NVM_EXPRESS_PASS_THRU_ATTRIBUTES_NONBLOCKIO  0x0004
#define EFI_NVM_EXPRESS_PASS_THRU_ATTRIBUTES_CMD_SET_NVM 0x0008

typedef struct {
    UINT32                                              OpCode: 8;
    UINT32                                              FusedOperation: 2;
    UINT32                                              Reserved: 22;
} NVME_CDW0;

#define NORMAL_CMD          0x00
#define FUSED_FIRST_CMD     0x01
#define FUSED_SECOND_CMD    0x02

typedef struct {
    NVME_CDW0                                           Cdw0;
    UINT8                                               Flags;
    UINT32                                              Nsid;
    UINT32                                              Cdw2;
    UINT32                                              Cdw3;
    UINT32                                              Cdw10;
    UINT32                                              Cdw11;
    UINT32                                              Cdw12;
    UINT32                                              Cdw13;
    UINT32                                              Cdw14;
    UINT32                                              Cdw15;
} EFI_NVM_EXPRESS_COMMAND;

#define CDW2_VALID 0x01
#define CDW3_VALID 0x02
#define CDW10_VALID 0x04
#define CDW11_VALID 0x08
#define CDW12_VALID 0x10
#define CDW13_VALID 0x20
#define CDW14_VALID 0x40
#define CDW15_VALID 0x80

typedef struct {
    UINT32 DW0;
    UINT32 DW1;
    UINT32 DW2;
    UINT32 DW3;
} EFI_NVM_EXPRESS_COMPLETION;


typedef struct {
    UINT64                                              CommandTimeout;
    VOID                                                *TransferBuffer;
    UINT32                                              TransferLength;
    VOID                                                *MetaDataBuffer;
    UINT32                                              MetaDataLength;
    UINT8                                               QueueType;
    EFI_NVM_EXPRESS_COMMAND                             *NvmeCmd;
    EFI_NVM_EXPRESS_COMPLETION                          *NvmeCompletion;
} EFI_NVM_EXPRESS_PASS_THRU_COMMAND_PACKET;


typedef EFI_STATUS (EFIAPI *EFI_NVM_EXPRESS_PASS_THRU_PASSTHRU) (
    EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL                  *This,
    UINT32                                              NamespaceId,
    EFI_NVM_EXPRESS_PASS_THRU_COMMAND_PACKET            *Packet,
    EFI_EVENT                                           Event
);

typedef EFI_STATUS (EFIAPI *EFI_NVM_EXPRESS_PASS_THRU_GET_NEXT_NAMESPACE) (
    EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL                  *This,
    UINT32                                              *NamespaceId
);

typedef EFI_STATUS (EFIAPI *EFI_NVM_EXPRESS_PASS_THRU_BUILD_DEVICE_PATH) (
    EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL                  *This,
    UINT32                                              NamespaceId,
    EFI_DEVICE_PATH_PROTOCOL                            **DevicePath
);

typedef EFI_STATUS (EFIAPI *EFI_NVM_EXPRESS_PASS_THRU_GET_NAMESPACE) (
    EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL                  *This,
    EFI_DEVICE_PATH_PROTOCOL                            *DevicePath,
    UINT32                                              *NamespaceId
);




typedef struct _EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL {
    EFI_NVM_EXPRESS_PASS_THRU_MODE                      *Mode;
    EFI_NVM_EXPRESS_PASS_THRU_PASSTHRU                  PassThru;
    EFI_NVM_EXPRESS_PASS_THRU_GET_NEXT_NAMESPACE        GetNextNamespace;
    EFI_NVM_EXPRESS_PASS_THRU_BUILD_DEVICE_PATH         BuildDevicePath;
    EFI_NVM_EXPRESS_PASS_THRU_GET_NAMESPACE             GetNamespace;
} EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL;



// SD MMC Pass Thru


typedef struct {
    UINT16     CommandIndex;
    UINT32     CommandArgument;
    UINT32     CommandType;
    UINT32     ResponseType;
} EFI_SD_MMC_COMMAND_BLOCK;

 typedef struct {
    UINT32     Resp0;
    UINT32     Resp1;
    UINT32     Resp2;
    UINT32     Resp3;
 } EFI_SD_MMC_STATUS_BLOCK;

typedef enum {
    SdMmcCommandTypeBc,   
    SdMmcCommandTypeBcr,
    SdMmcCommandTypeAc,
    SdMmcCommandTypeAdtc
} EFI_SD_MMC_COMMAND_TYPE;

typedef enum {
    SdMmcResponceTypeR1,
    SdMmcResponceTypeR1b,
    SdMmcResponceTypeR2,
    SdMmcResponceTypeR3,
    SdMmcResponceTypeR4,
    SdMmcResponceTypeR5,
    SdMmcResponceTypeR5b,
    SdMmcResponceTypeR6,
    SdMmcResponceTypeR7
} EFI_SD_MMC_RESPONSE_TYPE;



typedef struct {
    EFI_SD_MMC_COMMAND_BLOCK                            *SdMmcCmdBlk;
    EFI_SD_MMC_STATUS_BLOCK                             *SdMmcStatusBlk;
    UINT64                                              Timeout;
    VOID                                                *InDataBuffer;
    VOID                                                *OutDataBuffer;
    UINT32                                              InTransferLength;
    UINT32                                              OutTransferLength;
    EFI_STATUS                                          TransactionStatus;
} EFI_SD_MMC_PASS_THRU_COMMAND_PACKET;



typedef EFI_STATUS (EFIAPI *EFI_SD_MMC_PASS_THRU_PASSTHRU) (
    EFI_SD_MMC_PASS_THRU_PROTOCOL                       *This,
    UINT8                                               Slot,
    EFI_SD_MMC_PASS_THRU_COMMAND_PACKET                 *Packet,
    EFI_EVENT                                           Event
);

typedef EFI_STATUS (EFIAPI *EFI_SD_MMC_PASS_THRU_GET_NEXT_SLOT) (
    EFI_SD_MMC_PASS_THRU_PROTOCOL                       *This,
    UINT8                                               *Slot
);

typedef EFI_STATUS (EFIAPI *EFI_SD_MMC_PASS_THRU_BUILD_DEVICE_PATH) (
    EFI_SD_MMC_PASS_THRU_PROTOCOL                       *This,
    UINT8                                               Slot,
    EFI_DEVICE_PATH_PROTOCOL                            **DevicePath
);

typedef EFI_STATUS (EFIAPI *EFI_SD_MMC_PASS_THRU_GET_SLOT_NUMBER) (
    EFI_SD_MMC_PASS_THRU_PROTOCOL                       *This,
    EFI_DEVICE_PATH_PROTOCOL                            *DevicePath,
    UINT8                                               *Slot
);

typedef EFI_STATUS (EFIAPI *EFI_SD_MMC_PASS_THRU_RESET_DEVICE) (
    EFI_SD_MMC_PASS_THRU_PROTOCOL                       *This,
    UINT8                                               Slot
);

typedef struct _EFI_SD_MMC_PASS_THRU_PROTOCOL {
    UINTN                                               IoAlign;
    EFI_SD_MMC_PASS_THRU_PASSTHRU                       PassThru;
    EFI_SD_MMC_PASS_THRU_GET_NEXT_SLOT                  GetNextSlot;
    EFI_SD_MMC_PASS_THRU_BUILD_DEVICE_PATH              BuildDevicePath;
    EFI_SD_MMC_PASS_THRU_GET_SLOT_NUMBER                GetSlotNumber;
    EFI_SD_MMC_PASS_THRU_RESET_DEVICE                   ResetDevice;
} EFI_SD_MMC_PASS_THRU_PROTOCOL;


// RAM Disk 

typedef EFI_STATUS (EFIAPI *EFI_RAM_DISK_REGISTER_RAMDISK) (
    UINT64                                              RamDiskBase,
    UINT64                                              RamDiskSize,
    EFI_GUID                                            *RamDiskType,
    EFI_DEVICE_PATH_PROTOCOL                            *ParentDevicePath,
    EFI_DEVICE_PATH_PROTOCOL                            **DevicePath
);

typedef EFI_STATUS (EFIAPI *EFI_RAM_DISK_UNREGISTER_RAMDISK) (
    EFI_DEVICE_PATH_PROTOCOL                            *DevicePath
);

typedef struct _EFI_RAM_DISK_PROTOCOL {
    EFI_RAM_DISK_REGISTER_RAMDISK                       Register;
    EFI_RAM_DISK_UNREGISTER_RAMDISK                     Unregister;
} EFI_RAM_DISK_PROTOCOL;


// NVDIMM Label

#define EFI_NVDIMM_LABEL_INDEX_SIG_LEN 16
#define EFI_NVDIMM_LABEL_INDEX_ALIGN 256

typedef struct {
    CHAR8  Sig[EFI_NVDIMM_LABEL_INDEX_SIG_LEN];
    UINT8  Flags[3];
    UINT8  LabelSize;
    UINT32  Seq;
    UINT64  MyOff;
    UINT64  MySize;
    UINT64  OtherOff;
    UINT64  LabelOff;
    UINT32  NSlot;
    UINT16  Major;
    UINT16  Minor;
    UINT64  Checksum;
    UINT8  Free[];
} EFI_NVDIMM_LABEL_INDEX_BLOCK;

#define EFI_NVDIMM_LABEL_NAME_LEN 64
#define EFI_NVDIMM_LABEL_FLAGS_ROLABEL         0x00000001
#define EFI_NVDIMM_LABEL_FLAGS_LOCAL           0x00000002
#define EFI_NVDIMM_LABEL_FLAGS_SPACOOKIE_BOUND 0x00000010


typedef struct {
    EFI_GUID      Uuid;
    CHAR8         Name[EFI_NVDIMM_LABEL_NAME_LEN];
    UINT32        Flags;
    UINT16        NLabel;
    UINT16        Position;
    UINT64        SetCookie;
    UINT64        LbaSize;
    UINT64        Dpa;
    UINT64        RawSize;
    UINT32        Slot;
    UINT8         Alignment;
    UINT8         Reserved[3];
    EFI_GUID      TypeGuid;
    EFI_GUID      AddressAbstractionGuid;
    UINT64        SPALocationCookie;
    UINT8         Reserved1[80];
    UINT64        Checksum;
} EFI_NVDIMM_LABEL;

typedef struct EFI_NVDIMM_LABEL_SET_COOKIE_INFO {
    typedef struct EFI_NVDIMM_LABEL_SET_COOKIE_MAP {
        UINT64 RegionOffset;
        UINT32 SerialNumber;
        UINT16 VendorId;
        UINT16 ManufacturingDate;
        UINT8 ManufacturingLocation;
        UINT8 Reserved[31];
    } Mapping[];
};



typedef EFI_STATUS (EFIAPI *EFI_NVDIMM_LABEL_STORAGE_INFORMATION) (
    EFI_NVDIMM_LABEL_PROTOCOL                           *This,
    UINT32                                              *SizeOfLabelStorageArea,
    UINT32                                              *MaxTransferLength
);

typedef EFI_STATUS (EFIAPI *EFI_NVDIMM_LABEL_STORAGE_READ) (
    const EFI_NVDIMM_LABEL_PROTOCOL                     *This,
    UINT32                                              Offset,
    UINT32                                              TransferLength,
    UINT8                                               *LabelData
);

typedef EFI_STATUS (EFIAPI *EFI_NVDIMM_LABEL_STORAGE_WRITE) (
    const EFI_NVDIMM_LABEL_PROTOCOL                     *This,
    UINT32                                              Offset,
    UINT32                                              TransferLength,
    UINT8                                               *LabelData
);

typedef struct _EFI_NVDIMM_LABEL_PROTOCOL {
    EFI_NVDIMM_LABEL_STORAGE_INFORMATION                LabelStorageInformation;
    EFI_NVDIMM_LABEL_STORAGE_READ                       LabelStorageRead;
    EFI_NVDIMM_LABEL_STORAGE_WRITE                      LabelStorageWrite;
} EFI_NVDIMM_LABEL_PROTOCOL;


// UFS Device Config

typedef EFI_STATUS (EFIAPI *EFI_UFS_DEVICE_CONFIG_RW_DESCRIPTOR) (
    EFI_UFS_DEVICE_CONFIG_PROTOCOL                      *This,
    BOOLEAN                                             Read,
    UINT8                                               DescId,
    UINT8                                               Index,
    UINT8                                               Selector,
    UINT8                                               Descriptor,
    UINT32                                              *DescSize
);

typedef EFI_STATUS (EFIAPI *EFI_UFS_DEVICE_CONFIG_RW_FLAG) (
    EFI_UFS_DEVICE_CONFIG_PROTOCOL                      *This,
    BOOLEAN                                             *Read,
    UINT8                                               FlagId,
    UINT8                                               *Flag
);

typedef EFI_STATUS (EFIAPI *EFI_UFS_DEVICE_CONFIG_RW_ATTRIBUTE) (
    EFI_UFS_DEVICE_CONFIG_PROTOCOL                      *This,
    BOOLEAN                                             Read,
    UINT8                                               AttrId,
    UINT8                                               Index,
    UINT8                                               Selector,
    UINT8                                               *Attribute,
    UINT32                                              *AttrSize
);


typedef struct _EFI_UFS_DEVICE_CONFIG_PROTOCOL {
    EFI_UFS_DEVICE_CONFIG_RW_DESCRIPTOR                 RwUfsDescriptor;
    EFI_UFS_DEVICE_CONFIG_RW_FLAG                       RwUfsFlag;
    EFI_UFS_DEVICE_CONFIG_RW_ATTRIBUTE                  RwUfsAttribute;
} EFI_UFS_DEVICE_CONFIG_PROTOCOL;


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
#define EFI_ATA_PASS_THRU_PROTOCOL_GUID                                     {0x1d3de7f0,0x0807,0x424f, {0xaa,0x69,0x11,0xa5,0x4e,0x19,0xa4,0x6f}}
#define EFI_STORAGE_SECURITY_COMMAND_PROTOCOL_GUID                          {0xc88b0b6d,0x0dfc,0x49a7, {0x9c,0xb4,0x49,0x07,0x4b,0x4c,0x3a,0x78}}
#define EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL_GUID                             {0x52c78312,0x8edc,0x4233, {0x98,0xf2,0x1a,0x1a,0xa5,0xe3,0x88,0xa5}}
#define EFI_SD_MMC_PASS_THRU_PROTOCOL_GUID                                  {0x716ef0d9,0xff83,0x4f69, {0x81,0xe9,0x51,0x8b,0xd3,0x9a,0x8e,0x70}}
#define EFI_RAM_DISK_PROTOCOL_GUID                                          {0xab38a0df,0x6873,0x44a9, {0x87,0xe6,0xd4,0xeb,0x56,0x14,0x84,0x49}}
#define EFI_PARTITION_INFO_PROTOCOL_GUID                                    {0x8cf2f62c,0xbc9b,0x4821, {0x80,0x8d,0xec,0x9e,0xc4,0x21,0xa1,0xa0}} // Not Implemented 
#define EFI_NVDIMM_LABEL_PROTOCOL_GUID                                      {0xd40b6b80,0x97d5,0x4282, {0xbb,0x1d,0x22,0x3a,0x16,0x91,0x80,0x58}}
#define EFI_UFS_DEVICE_CONFIG_GUID                                          {0xb81bfab0,0x0eb3,0x4cf9, {0x84,0x65,0x7f,0xa9,0x86,0x36,0x16,0x64}}

#endif