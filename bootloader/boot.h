//Versión Pre-Alpha 0.0.1.3 Todavía le falta pero ya es algo. PD: decidan ustedes que nombre le damos a este OS, para crear un repo en git
#ifndef BOOT_FLAG //garantiza que boot.h solo se compile una sola vez (Al parecer se puede compilar varias veces el mismo archivo)
#define BOOT_FLAG 
#include <stdint.h> //Librería con tipos de datos de tamaño fijo
#include <uchar.h>  //Librería con tipos de datos relacionados a los caracteres
#include <stddef.h> //Librería para la verificación estática del tamaño de campos de datos

//typos de datos
typedef uint8_t                 UINT8;
typedef uint16_t                UINT16;
typedef uint32_t                UINT32;
typedef uint64_t                UINT64;
typedef uintptr_t               UINTN; //dependiente de la arquitectura
typedef int8_t                  INT8;
typedef int16_t                 INT16;
typedef int32_t                 INT32;
typedef int64_t                 INT64;
typedef intptr_t                INTN; //también depende de la arquitectura
typedef char                    CHAR8;
typedef char16_t                CHAR16;
typedef UINT8                   BOOLEAN;
#define VOID void
#ifndef NULL
#define NULL ((VOID *) 0)
#endif

_Static_assert(sizeof(UINTN) == 8, "UINTN must be 64 bits on X86_64");
_Static_assert(sizeof(CHAR16)== 2, "CHAR16 must be exactly 16 bits");


//macros Genéricos
#define FALSE ((UINT8) 0)
#define TRUE ((UINT8) 1)
#define MAX_BIT ((UINTN) 1 << (sizeof(UINTN)*8 - 1))
#define MAX_UINT8 ((UINT8)-1)
#define MAX_UINT16 ((UINT16)-1)
#define MAX_UINT32 ((UINT32)-1)
#define MAX_UINT64 ((UINT64)-1)
#define MAX_UINTN ((UINTN)-1)
// Tipos esenciales para el estándar:
typedef VOID *EFI_HANDLE;
typedef UINTN RETURN_STATUS;
typedef RETURN_STATUS EFI_STATUS;

//macros para el EFI
#define RETURN_SUCCESS 0
#define EFI_SUCCESS RETURN_SUCCESS
#define ENCODE_ERROR(StatusCode) ((RETURN_STATUS)(MAX_BIT | (StatusCode)))
#define ENCODE_WARNING(StatusCode) ((RETURN_STATUS)(StatusCode))
#define RETURN_ERROR(Status) ((INTN)(Status) < 0)
//#define RETURN_WARNING(Status) ((INTN)(Status) > 0)
#define EFI_ERROR(A) (RETURN_ERROR(A))
//#define EFI_WARNING(A) (RETURN_WARNING(A))


// Advertencias del Sistema
#define EFI_WARN_UNKNOWN_GLYPH      ENCODE_WARNING(1)
#define EFI_WARN_DELETE_FAILURE     ENCODE_WARNING(2)
#define EFI_WARN_WRITE_FAILURE      ENCODE_WARNING(3)
#define EFI_WARN_BUFFER_TOO_SMALL   ENCODE_WARNING(4)
#define EFI_WARN_STALE_DATA         ENCODE_WARNING(5)
#define EFI_WARN_FILE_SYSTEM        ENCODE_WARNING(6)
#define EFI_WARN_RESET_REQUIRED     ENCODE_WARNING(7)

//Errores del sistema
#define EFI_LOAD_ERROR              ENCODE_ERROR(1)
#define EFI_INVALID_PARAMETER       ENCODE_ERROR(2)
#define EFI_UNSUPPORTED             ENCODE_ERROR(3)
#define EFI_BAD_BUFFER_SIZE         ENCODE_ERROR(4)
#define EFI_BUFFER_TOO_SMALL        ENCODE_ERROR(5)
#define EFI_NOT_READY               ENCODE_ERROR(6)
#define EFI_DEVICE_ERROR            ENCODE_ERROR(7)
#define EFI_WRITE_PROTECTED         ENCODE_ERROR(8)
#define EFI_OUT_OF_RESOURCES        ENCODE_ERROR(9)
#define EFI_VOLUME_CORRUPTED        ENCODE_ERROR(10)
#define EFI_VOLUME_FULL             ENCODE_ERROR(11)
#define EFI_NO_MEDIA                ENCODE_ERROR(12)
#define EFI_MEDIA_CHANGED           ENCODE_ERROR(13)
#define EFI_NOT_FOUND               ENCODE_ERROR(14)
#define EFI_ACCESS_DENIED           ENCODE_ERROR(15)
#define EFI_NO_RESPONSE             ENCODE_ERROR(16)
#define EFI_NO_MAPPING              ENCODE_ERROR(17)
#define EFI_TIMEOUT                 ENCODE_ERROR(18)
#define EFI_NOT_STARTED             ENCODE_ERROR(19)
#define EFI_ALREADY_STARTED         ENCODE_ERROR(20)
#define EFI_ABORTED                 ENCODE_ERROR(21)
#define EFI_ICMP_ERROR              ENCODE_ERROR(22)
#define EFI_TFTP_ERROR              ENCODE_ERROR(23)
#define EFI_PROTOCOL_ERROR          ENCODE_ERROR(24)
#define EFI_INCOMPATIBLE_VERSION    ENCODE_ERROR(25)
#define EFI_SECURITY_VIOLATION      ENCODE_ERROR(26)
#define EFI_CRC_ERROR               ENCODE_ERROR(27)
#define EFI_END_OF_MEDIA            ENCODE_ERROR(28)
#define EFI_END_OF_FILE             ENCODE_ERROR(31)
#define EFI_INVALID_LANGUAGE        ENCODE_ERROR(32)
#define EFI_COMPROMISED_DATA        ENCODE_ERROR(33)
#define EFI_IP_ADDRESS_CONFLICT     ENCODE_ERROR(34)
#define EFI_HTTP_ERROR              ENCODE_ERROR(35)

// TaumielOS Special Errors
#define EFI_NOT_IMPLEMENTED EFI_UNSUPPORTED

//Tipos de Dirección de Memoria
typedef UINT64 EFI_PHYSICAL_ADDRESS;//dirección de memoria
typedef UINT64 EFI_VIRTUAL_ADDRESS; //equivalente al de arriba por el identity mapping, pero el firmware lo pide
typedef UINT64 EFI_LBA;             //En esencia, cada disco duro está subdividido en bloques, y este registra la posición del mismo.




//estructuras:
#pragma pack(push, 1)//Creamos un stack interno con la config del padding actual y se establece el padding nuevo a 1
typedef struct {
    UINT32 Data1;//Data1 al Data3 deben estar en little-endian (Ejemplo: 0x12345678 se almacena como 78 56 34 12; big-endian sería 12 34 56 78)
    UINT16 Data2;
    UINT16 Data3;
    UINT8  Data4[8];//Data4 es un array de 8 bytes en orden natural sin swap.
}EFI_GUID; //Globally Unique Identifier.
#pragma pack(pop)//Sacamos del stack el ultimo elemento AKA:la config del padding, luego regresamos al config del padding por default

_Static_assert(sizeof(EFI_GUID) == 16, "Invalid EFI_GUID size (Impossible!)");

// Table Things

typedef struct {
    EFI_GUID    VendorGuid; // Un valor GUID de 128-bit que identifica la tabla de config. del sistema
    VOID        *VendorTable; // A generic pointer to the table associated with VendorGuid.
} EFI_CONFIGURATION_TABLE;

typedef struct {
    UINT64 Signature;
    UINT32 Revision;
    UINT32 HeaderSize; //Total de Bytes que ocupan en total los campos (desconozco si le afecta el padding al conteo. Revisaré eso después)
    UINT32 CRC32;
    UINT32 Reserved;
}EFI_TABLE_HEADER;


_Static_assert(sizeof(EFI_CONFIGURATION_TABLE) == 24, "Invalid EFI_CONFIGURATION_TABLE size");
_Static_assert(sizeof(EFI_TABLE_HEADER) == 24, "Invalid EFI_TABLE_HEADER size");

//EFIAPI, un poco molesto por su dependencia de la arquitectura y el tipo de compilador. Compilamos únicamente con GCC
// EFIAPI para x86
#if defined(__x86_64__) || defined(_M_X64)
    // x86_64
    #define EFIAPI __attribute__((ms_abi))
#elif defined(__i386__) || defined(_M_IX86)
    // x86 32 bits
    #define EFIAPI __attribute__((cdecl)) //explícito por claridad, aunque innecesario si todo funciona bien
#else
    #error "EFIAPI: Unsupported Architecture or Unsupported Compiler."
#endif


typedef EFI_STATUS (EFIAPI *EFI_INSTALL_CONFIGURATION_TABLE) (
    EFI_GUID        *Guid,
    VOID            *Table
);


//Task Priority Services (TPS)
typedef UINTN EFI_TPL;
#define TPL_APPLICATION 4
#define TPL_CALLBACK    8
#define TPL_NOTIFY      16
#define TPL_HIGH_LEVEL  31


typedef EFI_TPL (EFIAPI *EFI_RAISE_TPL) (
    EFI_TPL     NewTpl
);
typedef VOID (EFIAPI *EFI_RESTORE_TPL) (
    EFI_TPL     OldTpl
);


//Event Management

typedef VOID *EFI_EVENT;

#define EVT_TIMER               0x80000000
#define EVT_RUNTIME             0x40000000
#define EVT_NOTIFY_WAIT         0x00000100
#define EVT_NOTIFY_SIGNAL       0x00000200

#define EVT_SIGNAL_EXIT_BOOT_SERVICES       0x00000201
#define EVT_SIGNAL_VIRTUAL_ADDRESS_CHANGE   0x60000202

typedef VOID (EFIAPI *EFI_EVENT_NOTIFY) (
    EFI_EVENT   Event,
    VOID        *Context
);

typedef EFI_STATUS (EFIAPI *EFI_CREATE_EVENT) (
    UINT32              Type,
    EFI_TPL             NotifyTpl,
    EFI_EVENT_NOTIFY    NotifyFunction,
    VOID                *NotifyContext,
    EFI_EVENT           *Event
);

typedef EFI_STATUS (EFIAPI *EFI_CREATE_EVENT_EX) (
    UINT32              Type,
    EFI_TPL             NotifyTpl,
    EFI_EVENT_NOTIFY    NotifyFunction,
    const VOID          *NotifyContext,
    const EFI_GUID      *EventGroup,
    EFI_EVENT           *Event
);

// EFI event Groups,
#define EFI_EVENT_GROUP_EXIT_BOOT_SERVICES              {0x27abf055, 0xb1b8, 0x4c26, {0x80, 0x48, 0x74, 0x8f, 0x37, 0xba, 0xa2, 0xdf}}
#define EFI_EVENT_GROUP_BEFORE_EXIT_BOOT_SERVICES       {0x8be0e274, 0x3970, 0x4b44, {0x80, 0xc5, 0x1a, 0xb9, 0x50, 0x2f, 0x3b, 0xfc}}
#define EFI_EVENT_GROUP_MEMORY_MAP_CHANGE               {0x78bee926, 0x692f, 0x48fd, {0x9e, 0xdb, 0x01, 0x42, 0x2e, 0xf0, 0xd7, 0xab}}
#define EFI_EVENT_GROUP_READY_TO_BOOT                   {0x7ce88fb3, 0x4bd7, 0x4679, {0x87, 0xa8, 0xa8, 0xd8, 0xde, 0xe5, 0x0d, 0x2b}}
#define EFI_EVENT_GROUP_AFTER_READY_TO_BOOT             {0x3a2a00ad, 0x98b9, 0x4cdf, {0xa4, 0x78, 0x70, 0x27, 0x77, 0xf1, 0xc1, 0x0b}}
#define EFI_EVENT_GROUP_RESET_SYSTEM                    {0x62da6a56, 0x13fb, 0x485a, {0xa8, 0xda, 0xa3, 0xdd, 0x79, 0x12, 0xcb, 0x6b}}
#define EFI_EVENT_GROUP_VIRTUAL_ADDRESS_CHANGE          {0x13fa7698, 0xc831, 0x49c7, {0x87, 0xea, 0x8f, 0x43, 0xfc, 0xc2, 0x51, 0x96}}

typedef EFI_STATUS (EFIAPI *EFI_CLOSE_EVENT) (
    EFI_EVENT   Event
);

typedef EFI_STATUS (EFIAPI *EFI_SIGNAL_EVENT) (
    EFI_EVENT   Event
);

typedef EFI_STATUS (EFIAPI *EFI_WAIT_FOR_EVENT) (
    UINTN       NumberOfEvent,
    EFI_EVENT   *Event,
    UINTN       *Index
);

typedef EFI_STATUS (EFIAPI *EFI_CHECK_EVENT) (
    EFI_EVENT   Event
);


//Timer Management
typedef enum {
    TimerCancel,
    TimerPeriodic,
    TimerRelative
}EFI_TIMER_DELAY;

typedef EFI_STATUS (EFIAPI *EFI_SET_TIMER) (
    EFI_EVENT           Event,      //sizeof(EFI_EVENT) = 8
    EFI_TIMER_DELAY     Type,       //sizeof(EFI_TIMER_DELAY) = 4
    UINT64              TriggerTime 
);


// Protocols

typedef enum {
    EFI_NATIVE_INTERFACE
} EFI_INTERFACE_TYPE;

_Static_assert(sizeof(EFI_TIMER_DELAY) == 4, "EFI_TIMER_DELAY must be 32 bits");
_Static_assert(sizeof(EFI_INTERFACE_TYPE)==4, "EFI_INTERFACE_TYPE must be 32 bits");

typedef EFI_STATUS (EFIAPI *EFI_INSTALL_PROTOCOL_INTERFACE) (
    EFI_HANDLE              *Handle,
    EFI_GUID                *Protocol,
    EFI_INTERFACE_TYPE      InterfaceType,
    VOID                    *Interface
);

typedef EFI_STATUS (EFIAPI *EFI_UNINSTALL_PROTOCOL_INTERFACE) (
    EFI_HANDLE  Handle,
    EFI_GUID    *Protocol,
    VOID        *Interface
);
typedef EFI_STATUS (EFIAPI *EFI_REINSTALL_PROTOCOL_INTERFACE) (
    EFI_HANDLE  Handle,
    EFI_GUID    *Protocol,
    VOID        *OldInterface,
    VOID        *NewInterface
);
typedef EFI_STATUS (EFIAPI *EFI_REGISTER_PROTOCOL_NOTIFY) (
    EFI_GUID    *Protocol,
    EFI_EVENT   Event,
    VOID        **Registration
);

//Search Type for Locate Handle:
typedef enum {
    AllHandles,
    ByRegisterNotify,
    ByProtocol
} EFI_LOCATE_SEARCH_TYPE;

_Static_assert(sizeof(EFI_LOCATE_SEARCH_TYPE) == 4, "EFI_LOCATE_SEARCH_TYPE must be 32 bits");

typedef EFI_STATUS (EFIAPI *EFI_LOCATE_HANDLE) (
    EFI_LOCATE_SEARCH_TYPE      SearchType,
    EFI_GUID                    *Protocol, // Pasar a NULL
    VOID                        *SearchKey, // Pasar a NULL
    UINTN                       *BufferSize,
    EFI_HANDLE                  *Buffer
);

typedef EFI_STATUS (EFIAPI *EFI_HANDLE_PROTOCOL) (
    EFI_HANDLE          Handle,
    EFI_GUID            *Protocol,
    VOID                **Interface
);
//Paths
typedef EFI_STATUS (EFIAPI *EFI_OPEN_PROTOCOL) (
    EFI_HANDLE          Handle,
    EFI_GUID            *Protocol,
    VOID                **Interface,
    EFI_HANDLE          AgentHandle,
    EFI_HANDLE          ControllerHandle,
    UINT32              Attributes
);

//definition related to OpenProtocol:
#define EFI_OPEN_PROTOCOL_BY_HANDLE_PROTOCOL       0x00000001
#define EFI_OPEN_PROTOCOL_GET_PROTOCOL             0x00000002
#define EFI_OPEN_PROTOCOL_TEST_PROTOCOL            0x00000004
#define EFI_OPEN_PROTOCOL_BY_CHILD_CONTROLLER      0x00000008
#define EFI_OPEN_PROTOCOL_BY_DRIVER                0x00000010
#define EFI_OPEN_PROTOCOL_EXCLUSIVE                0x00000020
//close protocol

typedef EFI_STATUS (EFIAPI *EFI_CLOSE_PROTOCOL) (
    EFI_HANDLE      Handle,
    EFI_GUID        *Protocol,
    EFI_HANDLE      AgentHandle,
    EFI_HANDLE      ControllerHandle
);

typedef struct {
    EFI_HANDLE      AgentHandle;
    EFI_HANDLE      ControllerHandle;
    UINT32          Attributes;
    UINT32          OpenCount;
} EFI_OPEN_PROTOCOL_INFORMATION_ENTRY;

typedef EFI_STATUS (EFIAPI *EFI_OPEN_PROTOCOL_INFORMATION) (
    EFI_HANDLE                              Handle,
    EFI_GUID                                *Protocol,
    EFI_OPEN_PROTOCOL_INFORMATION_ENTRY     **EntryBuffer,
    UINTN                                   *EntryCount
);

typedef struct{
    UINT8   Type;
    UINT8   SubType;
    UINT8   Length[2];
} EFI_DEVICE_PATH_PROTOCOL;


typedef EFI_STATUS (EFIAPI *EFI_LOCATE_DEVICE_PATH) (
    EFI_GUID                    *Protocol,
    EFI_DEVICE_PATH_PROTOCOL    **DevicePath,
    EFI_HANDLE                  *Device
);

typedef EFI_STATUS (EFIAPI *EFI_CONNECT_CONTROLLER) (
    EFI_HANDLE                  ControllerHandle,
    EFI_HANDLE                  *DriverImageHandle, //OPTIONAL, Driver List terminated in NULL
    EFI_DEVICE_PATH_PROTOCOL    *RemainingDevicePath, //OPTIONAL
    BOOLEAN                     Recursive
);

typedef EFI_STATUS (EFIAPI *EFI_DISCONNECT_CONTROLLER) (
    EFI_HANDLE          ControllerHandle,
    EFI_HANDLE          DriverImageHandle,
    EFI_HANDLE          ChildHandle
);

typedef EFI_STATUS (EFIAPI *EFI_PROTOCOLS_PER_HANDLE) (
    EFI_HANDLE          Handle,
    EFI_GUID            ***ProtocolBuffer,
    UINTN               *ProtocolBufferCount
);

typedef EFI_STATUS (EFIAPI *EFI_LOCATE_HANDLE_BUFFER) (
    EFI_LOCATE_SEARCH_TYPE      SearchType,
    EFI_GUID                    *Protocol,
    VOID                        *SearchKey,
    UINTN                       *NoHandles,
    EFI_HANDLE                  **Buffer
);
typedef EFI_STATUS  (EFIAPI *EFI_LOCATE_PROTOCOL) (
    EFI_GUID        *Protocol,
    VOID            *Registration,
    VOID            **Interface
);

typedef EFI_STATUS (EFIAPI *EFI_INSTALL_MULTIPLE_PROTOCOL_INTERFACES) (
    EFI_HANDLE      *Handle,
    ...
);
typedef EFI_STATUS (EFIAPI *EFI_UNINSTALL_MULTIPLE_PROTOCOL_INTERFACES) (
    EFI_HANDLE      Handle,
    ...
);

//Image Handling
typedef EFI_STATUS (EFIAPI *EFI_IMAGE_LOAD) (
    BOOLEAN                         BootPolicy,
    EFI_HANDLE                      ParentImageHandle,
    EFI_DEVICE_PATH_PROTOCOL        *DevicePath,
    VOID                            *SourceBuffer,
    UINTN                           SourceSize,
    EFI_HANDLE                      *ImageHandle
);

#define EFI_HII_PACKAGE_LIST_PROTOCOL_GUID {0x6a1ee763, 0xd47a, 0x43b4, {0xaa, 0xbe, 0xef, 0x1d, 0xe2, 0xab, 0x56, 0xfc}}
//typedef EFI_HII_PACKAGE_LIST_HEADER *EFI_HII_PACKAGE_LIST_PROTOCOL; //Pendientes los Package Lists y Package Headers.

typedef EFI_STATUS (EFIAPI *EFI_IMAGE_START) (
    EFI_HANDLE              ImageHandle,
    UINTN                   *ExitDataSize,
    CHAR16                  **ExitData
);

typedef EFI_STATUS (EFIAPI *EFI_IMAGE_UNLOAD) (
    EFI_HANDLE          ImageHandle
);




//Bloque de memoria



// Pages
// Constantes
#define EFI_PAGE_SIZE 4096
// #define EFI_LARGE_PAGE_SIZE 
// #define EFI_HUGE_PAGE_SIZE
#define EFI_PAGE_SHIFT 12
// #define EFI_LARGE_PAGE_SHIFT
// #define EFI_HUGE_PAGE_SHIFT
#define EFI_PAGE_MASK 0xFFF
//Funciones a punteros. 
#define EFI_PAGES_TO_SIZE(Pages) ((Pages) << EFI_PAGE_SHIFT) 
#define EFI_SIZE_TO_PAGES(Size) (((Size)+EFI_PAGE_SIZE -1)>> EFI_PAGE_SHIFT)




typedef enum {          //el esntándar UEFI recoge el enum, por lo que no-problem
    AllocateAnyPages,   //La dirección que más le gusta a la Cuántica
    AllocateMaxAddress, // Cualquiera por debajo de 80 años
    AllocateAddress,    // Dirección específica
    MaxAllocateType,    //Un Guardia, más alla de aquí se ignora
}EFI_ALLOCATE_TYPE;
typedef enum {
    /*Por lo que estoy viendo, definimos, excepto para EfiReservedMemoryType, una estructura asi:
    Efi(MEMORY_TYPE)Code,
    Efi(MEMORY_Type)Data,
    Code para el código propiamente dicho y Data para todo lo no ejecutable
    */
    EfiReservedMemoryType,      // Memoria Reservada por el firmware
    EfiLoaderCode,              // Boot Sector loaded on memory
    EfiLoaderData,              // Datos del bootloader: buffers, estructuras, variables globales
    EfiBootServicesCode,        // Habría que revisar más tarde cuales son los Boot Services para UEFI.
    EfiBootServicesData, 
    EfiRuntimeServicesCode,     // Esta memoria no se libera
    EfiRuntimeServicesData,     // Por razones razonables esta tampoco
    EfiConventionalMemory,      // Memoria usable
    EfiUnusableMemory,          // Memoria asignada a errores del hardware
    EfiACPIReclaimMemory,       // No tengo claro que son las tablas ACPI, pero ya lo veré después
    EfiACPIMemoryNVS,           // Al parecer, parte de la memoria asignada a ACPI es volátil, pero parte de ella no. Interesante
    EfiMemoryMappedIO,          // Habría que ver después si puede hacer compatibilidad nativa con Arduino u otros artefactos. Va más allá del plan, pero en cualquier momento nos podemos ampliar.
    EfiMemoryMappedIOPortSpace, // Los puertos, no sé si va en Virtual o se tira directamente con las direcciones reales.
    EfiPalCode,                 // Processor Abstraction Layer. Rara vez la usaré, pero tiene que estar, y ahí está
    EfiPersistentMemory,        // Otra memoria no volátil, esta vez para servidores.
    EfiUnacceptedMemoryType,
    EfiMaxMemoryType,           // Un Guardia, marca el límite de EFI_MEMORY_TYPE, más alla de aquí no se asocia a nada real, ergo se ignora
}EFI_MEMORY_TYPE;

_Static_assert(sizeof(EFI_ALLOCATE_TYPE)== 4, "EFI_ALLOCATE_TYPE must be 32 bits");
_Static_assert(sizeof(EFI_MEMORY_TYPE)== 4, "EFI_MEMORY_TYPE must be 32 bits");

typedef struct {
    UINT32                  Type;           //Tipo de Memoria
    UINT32                  Pad;            //Padding para alinear a 8 bytes
    EFI_PHYSICAL_ADDRESS    PhysicalStart;
    EFI_VIRTUAL_ADDRESS     VirtualStart;
    UINT64                  NumberOfPages;  //marca cuantas paginas de 4KB ocupa, luego no requiere de un VirtualEnd, por ejemplo
    UINT64                  Attribute;      //Bit Masks asociados a los permisos y capacidades de una región de la memoria concreta, que no tienen porqué ser los permisos actuales de dicha región
}EFI_MEMORY_DESCRIPTOR;


_Static_assert(sizeof(EFI_MEMORY_DESCRIPTOR) == 40, "Unexpected EFI_MEMORY_DESCRIPTOR size");
_Static_assert(offsetof(EFI_MEMORY_DESCRIPTOR, PhysicalStart) == 8, "Invalid PhysiscalStart offset (EFI_MEMORY_DESCRIPTOR.PhysicalStart)");
_Static_assert(offsetof(EFI_MEMORY_DESCRIPTOR, VirtualStart) == 16, "Invalid VirtualStart offset (EFI_MEMORY_DESCRIPTOR.VirtualStart)");
_Static_assert(offsetof(EFI_MEMORY_DESCRIPTOR, NumberOfPages) == 24, "Invalid NumberOfPages offset (EFI_MEMORY_DESCRIPTOR.NumberOfPages)");
_Static_assert(offsetof(EFI_MEMORY_DESCRIPTOR, Attribute) == 32, "Invalid Attribute offset (EFI_MEMORY_DESCRIPTOR.Attribute)");


// Memory Descriptor Version
#define EFI_MEMORY_DESCRIPTOR_VERSION 1

// Memory Attribute Definitions
#define EFI_MEMORY_UC              0x0000000000000001
#define EFI_MEMORY_WC              0x0000000000000002
#define EFI_MEMORY_WT              0x0000000000000004
#define EFI_MEMORY_WB              0x0000000000000008
#define EFI_MEMORY_UCE             0x0000000000000010
#define EFI_MEMORY_WP              0x0000000000001000
#define EFI_MEMORY_RP              0x0000000000002000
#define EFI_MEMORY_XP              0x0000000000004000
#define EFI_MEMORY_NV              0x0000000000008000
#define EFI_MEMORY_MORE_RELIABLE   0x0000000000010000
#define EFI_MEMORY_RO              0x0000000000020000 // Write-Protected Physical Memory protection attribute for UEFI 2.5+
#define EFI_MEMORY_SP              0x0000000000040000
#define EFI_MEMORY_CPU_CRYPTO      0x0000000000080000
#define EFI_MEMORY_RUNTIME         0x8000000000000000
#define EFI_MEMORY_ISA_VALID       0x4000000000000000
#define EFI_MEMORY_ISA_MASK        0x0FFFF00000000000

typedef EFI_STATUS (EFIAPI *EFI_ALLOCATE_PAGES) ( //Asignar Memoria de forma arbitraria
    EFI_ALLOCATE_TYPE       Type,
    EFI_MEMORY_TYPE         MemoryType,
    UINTN                   Pages,
    EFI_PHYSICAL_ADDRESS    *Memory
);

typedef EFI_STATUS (EFIAPI *EFI_FREE_PAGES) ( //Liberar número arbitrario de Espacio de Memoria
    EFI_PHYSICAL_ADDRESS    Memory,
    UINTN                   Pages
);

typedef EFI_STATUS (EFIAPI *EFI_GET_MEMORY_MAP) ( //Mapa de asignación de memoria en la RAM
    UINTN                   *MemoryMapSize, //Tamaño del Mapa de Memoria
    EFI_MEMORY_DESCRIPTOR   *MemoryMap, 
    UINTN                   *MapKey,
    UINTN                   *DescriptorSize,
    UINT32                  *DescriptorVersion
);

typedef EFI_STATUS (EFIAPI *EFI_ALLOCATE_POOL) ( //Alocar X bytes de memoria a un Pool
    EFI_MEMORY_TYPE     PoolType,
    UINTN               Size,
    VOID                **Buffer
);

typedef EFI_STATUS (EFIAPI *EFI_FREE_POOL) ( //Liberar el Pool 
    VOID    *Buffer
);





// Text Management
typedef struct _EFI_SIMPLE_TEXT_INPUT_PROTOCOL EFI_SIMPLE_TEXT_INPUT_PROTOCOL;
typedef struct _EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL;
typedef struct _EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL;

typedef struct {
    UINT16      ScanCode;
    CHAR16      UnicodeChar;
}EFI_INPUT_KEY;

//Input services
typedef EFI_STATUS (EFIAPI *EFI_INPUT_RESET) (
    EFI_SIMPLE_TEXT_INPUT_PROTOCOL      *This,
    BOOLEAN                             ExtendedVerification
);
typedef EFI_STATUS (EFIAPI *EFI_INPUT_READ_KEY) (
    EFI_SIMPLE_TEXT_INPUT_PROTOCOL      *This,
    EFI_INPUT_KEY                       *Key
);


// Output & Others
typedef EFI_STATUS (EFIAPI *EFI_TEXT_RESET) (
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL     *This,
    BOOLEAN                             ExtendedVerification
);
typedef EFI_STATUS (EFIAPI *EFI_TEXT_STRING) (
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL     *This,
    CHAR16                              *String
);
typedef EFI_STATUS (EFIAPI *EFI_TEXT_TEST_STRING) (
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL     *This,
    CHAR16                              *String
);
typedef EFI_STATUS (EFIAPI *EFI_TEXT_QUERY_MODE) (
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL     *This,
    UINTN                               ModelNumber,
    UINTN                               *Columns,
    UINTN                               *Rows
);
typedef EFI_STATUS (EFIAPI *EFI_TEXT_SET_MODE) (
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL     *This,
    UINTN                               ModeNumber
);
typedef EFI_STATUS (EFIAPI *EFI_TEXT_SET_ATTRIBUTE) (
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL     *This,
    UINTN                               Attribute
);



//Unicode Drawing Characters

#define BOXDRAW_HORIZONTAL             0x2500
#define BOXDRAW_VERTICAL               0x2502
#define BOXDRAW_DOWN_RIGHT             0x250c
#define BOXDRAW_DOWN_LEFT              0x2510
#define BOXDRAW_UP_RIGHT               0x2514
#define BOXDRAW_UP_LEFT                0x2518
#define BOXDRAW_VERTICAL_RIGHT         0x251c
#define BOXDRAW_VERTICAL_LEFT          0x2524
#define BOXDRAW_DOWN_HORIZONTAL        0x252c
#define BOXDRAW_UP_HORIZONTAL          0x2534
#define BOXDRAW_VERTICAL_HORIZONTAL    0x253c

#define BOXDRAW_DOUBLE_HORIZONTAL      0x2550
#define BOXDRAW_DOUBLE_VERTICAL        0x2551
#define BOXDRAW_DOWN_RIGHT_DOUBLE      0x2552
#define BOXDRAW_DOWN_DOUBLE_RIGHT      0x2553
#define BOXDRAW_DOUBLE_DOWN_RIGHT      0x2554
#define BOXDRAW_DOWN_LEFT_DOUBLE       0x2555
#define BOXDRAW_DOWN_DOUBLE_LEFT       0x2556
#define BOXDRAW_DOUBLE_DOWN_LEFT       0x2557

#define BOXDRAW_UP_RIGHT_DOUBLE        0x2558
#define BOXDRAW_UP_DOUBLE_RIGHT        0x2559
#define BOXDRAW_DOUBLE_UP_RIGHT        0x255a
#define BOXDRAW_UP_LEFT_DOUBLE         0x255b
#define BOXDRAW_UP_DOUBLE_LEFT         0x255c
#define BOXDRAW_DOUBLE_UP_LEFT         0x255d

#define BOXDRAW_VERTICAL_RIGHT_DOUBLE  0x255e
#define BOXDRAW_VERTICAL_DOUBLE_RIGHT  0x255f
#define BOXDRAW_DOUBLE_VERTICAL_RIGHT  0x2560

#define BOXDRAW_VERTICAL_LEFT_DOUBLE   0x2561
#define BOXDRAW_VERTICAL_DOUBLE_LEFT   0x2562
#define BOXDRAW_DOUBLE_VERTICAL_LEFT   0x2563

#define BOXDRAW_DOWN_HORIZONTAL_DOUBLE 0x2564
#define BOXDRAW_DOWN_DOUBLE_HORIZONTAL 0x2565
#define BOXDRAW_DOUBLE_DOWN_HORIZONTAL 0x2566

#define BOXDRAW_UP_HORIZONTAL_DOUBLE   0x2567
#define BOXDRAW_UP_DOUBLE_HORIZONTAL   0x2568
#define BOXDRAW_DOUBLE_UP_HORIZONTAL   0x2569

#define BOXDRAW_VERTICAL_HORIZONTAL_DOUBLE 0x256a
#define BOXDRAW_VERTICAL_DOUBLE_HORIZONTAL 0x256b
#define BOXDRAW_DOUBLE_VERTICAL_HORIZONTAL 0x256c

//******************************************************
// EFI Required Block Elements Code Chart
//******************************************************

#define BLOCKELEMENT_FULL_BLOCK        0x2588
#define BLOCKELEMENT_LIGHT_SHADE       0x2591

//******************************************************
// EFI Required Geometric Shapes Code Chart
//******************************************************

#define GEOMETRICSHAPE_UP_TRIANGLE     0x25b2
#define GEOMETRICSHAPE_RIGHT_TRIANGLE  0x25ba
#define GEOMETRICSHAPE_DOWN_TRIANGLE   0x25bc
#define GEOMETRICSHAPE_LEFT_TRIANGLE   0x25c4

//******************************************************
// EFI Required Arrow shapes
//******************************************************

#define ARROW_UP                       0x2191
#define ARROW_DOWN                     0x2193

// Colors

#define EFI_BLACK                               0x00
#define EFI_BLUE                                0x01
#define EFI_GREEN                               0x02
#define EFI_CYAN                                0x03
#define EFI_RED                                 0x04
#define EFI_MAGENTA                             0x05
#define EFI_BROWN                               0x06
#define EFI_LIGHTGRAY                           0x07
#define EFI_BRIGHT                              0x08
#define EFI_DARKGRAY                            (EFI_BLACK | EFI_BRIGHT)
#define EFI_LIGHTBLUE                           0x09
#define EFI_LIGHTGREEN                          0x0A
#define EFI_LIGHTCYAN                           0x0B
#define EFI_LIGHTRED                            0x0C
#define EFI_LIGHTMAGENTA                        0x0D
#define EFI_YELLOW                              0x0E
#define EFI_WHITE                               0x0F 

#define EFI_BACKGROUND_BLACK                    0x00 
#define EFI_BACKGROUND_BLUE                     0x10
#define EFI_BACKGROUND_GREEN                    0x20
#define EFI_BACKGROUND_CYAN                     0x30
#define EFI_BACKGROUND_RED                      0x40
#define EFI_BACKGROUND_MAGENTA                  0x50
#define EFI_BACKGROUND_BROWN                    0x60
#define EFI_BACKGROUND_LIGHTGRAY                0x70

#define EFI_TEXT_ATTR(Foreground, Background) ((Foreground) | ((Background) << 4))

typedef EFI_STATUS (EFIAPI *EFI_TEXT_CLEAR_SCREEN) (
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL     *This
);
typedef EFI_STATUS  (EFIAPI *EFI_TEXT_SET_CURSOR_POSITION) (
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL     *This,
    UINTN                               Column,
    UINTN                               Row
);
typedef EFI_STATUS (EFIAPI *EFI_TEXT_ENABLE_CURSOR) (
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL     *This,
    BOOLEAN                             Visible
);

typedef struct {
    INT32           MaxMode;
    INT32           Mode;
    INT32           Attribute;
    INT32           CursorColumn;
    INT32           CursorRow;
    BOOLEAN         CursorVisible;
} SIMPLE_TEXT_OUTPUT_MODE;

typedef struct _EFI_SIMPLE_TEXT_INPUT_PROTOCOL {
    EFI_INPUT_RESET         Reset;
    EFI_INPUT_READ_KEY      ReadKeyStroke;
    EFI_EVENT               WaitForKey;
} EFI_SIMPLE_TEXT_INPUT_PROTOCOL;
typedef struct _EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL{
    EFI_TEXT_RESET                      Reset;
    EFI_TEXT_STRING                     OutputString;
    EFI_TEXT_TEST_STRING                TestString;
    EFI_TEXT_QUERY_MODE                 QueryMode;
    EFI_TEXT_SET_MODE                   SetMode;
    EFI_TEXT_SET_ATTRIBUTE              SetAttribute;
    EFI_TEXT_CLEAR_SCREEN               ClearScreen;
    EFI_TEXT_SET_CURSOR_POSITION        SetCursorPosition;
    EFI_TEXT_ENABLE_CURSOR              EnableCursor;
    SIMPLE_TEXT_OUTPUT_MODE             *Mode;
} EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL;

//Simple Extended Input & Output Protocol

typedef UINT8 EFI_KEY_TOGGLE_STATE;

typedef EFI_STATUS (EFIAPI *EFI_INPUT_RESET_EX) (
    EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL   *This,
    BOOLEAN                             ExtendedVerification
);


typedef struct {
    UINT32                      KeyShiftState;
    EFI_KEY_TOGGLE_STATE        KeyToggleState;    
} EFI_KEY_STATE;

#define EFI_SHIFT_STATE_VALID       0x80000000
#define EFI_RIGHT_SHIFT_PRESSED     0x00000001
#define EFI_LEFT_SHIFT_PRESSED      0x00000002
#define EFI_RIGHT_CONTROL_PRESSED   0x00000004
#define EFI_LEFT_CONTROL_PRESSED    0x00000008
#define EFI_RIGHT_ALT_PRESSED       0x00000010
#define EFI_LEFT_ALT_PRESSED        0x00000020
#define EFI_RIGHT_LOGO_PRESSED      0x00000040
#define EFI_LEFT_LOGO_PRESSED       0x00000080
#define EFI_MENU_KEY_PRESSED        0x00000100
#define EFI_SYS_REQ_PRESSED         0x00000200

#define EFI_TOGGLE_STATE_VALID      0x80
#define EFI_KEY_STATE_EXPOSED       0x40
#define EFI_SCROLL_LOCK_ACTIVE      0x01
#define EFI_NUM_LOCK_ACTIVE         0x02
#define EFI_CAPS_LOCK_ACTIVE        0x04

typedef struct {
    EFI_INPUT_KEY   Key;
    EFI_KEY_STATE   KeyState;
} EFI_KEY_DATA;

typedef EFI_STATUS (EFIAPI *EFI_INPUT_READ_KEY_EX) (
    EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL   *This,
    EFI_KEY_DATA                        *KeyData
);

typedef EFI_STATUS (EFIAPI *EFI_SET_STATE) (
    EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL   *This,
    EFI_KEY_TOGGLE_STATE                *KeyToggleState
);

typedef EFI_STATUS (EFIAPI *EFI_KEY_NOTIFY_FUNCTION) (
    EFI_KEY_DATA                        *KeyData
);


typedef EFI_STATUS (EFIAPI *EFI_REGISTER_KEYSTROKE_NOTIFY) (
    EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL   *This,
    EFI_KEY_DATA                        *KeyData,
    EFI_KEY_NOTIFY_FUNCTION             KeyNotificationFunction,
    VOID                                **NotifyHandle
);

typedef EFI_STATUS (EFIAPI *EFI_UNREGISTER_KEYSTROKE_NOTIFY) (
    EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL   *This,
    VOID                                *NotificationHandle
);

typedef struct _EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL {
    EFI_INPUT_RESET_EX                  Reset;
    EFI_INPUT_READ_KEY_EX               ReadKeyStrokeEx;
    EFI_EVENT                           WaitForKeyEx;
    EFI_SET_STATE                       SetState;
    EFI_REGISTER_KEYSTROKE_NOTIFY       RegisterKeyNotify;
    EFI_UNREGISTER_KEYSTROKE_NOTIFY     UnregisterKeyNotify;
} EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL;


#define EFI_SIMPLE_TEXT_INPUT_PROTOCOL_GUID     {0x387477c1,0x69c7,0x11d2, {0x8e,0x39,0x00,0xa0,0xc9,0x69,0x72,0x3b}}
#define EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL_GUID    {0x387477c2,0x69c7,0x11d2, {0x8e,0x39,0x00,0xa0,0xc9,0x69,0x72,0x3b}}
#define EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL_GUID  {0xdd9e7534,0x7762,0x4698, {0x8c,0x14,0xf5,0x85,0x17,0xa6,0x25,0xaa}}

//Scan codes for EFI_SIMPLE_TEXT_INPUT_PROTOCOL
#define SCAN_NULL           0x00
#define SCAN_UP_ARROW       0x01
#define SCAN_DOWN_ARROW     0x02
#define SCAN_RIGHT_ARROW    0x03
#define SCAN_LEFT_ARROW     0x04
#define SCAN_HOME           0x05
#define SCAN_END            0x06
#define SCAN_INSERT         0x07
#define SCAN_DELETE         0x08
#define SCAN_PAGE_UP        0x09
#define SCAN_PAGE_DOWN      0x0a
#define SCAN_FUNC_1         0x0b
#define SCAN_FUNC_2         0x0c
#define SCAN_FUNC_3         0x0d
#define SCAN_FUNC_4         0x0e
#define SCAN_FUNC_5         0x0f
#define SCAN_FUNC_6         0x10
#define SCAN_FUNC_7         0x11
#define SCAN_FUNC_8         0x12
#define SCAN_FUNC_9         0x13
#define SCAN_FUNC_10        0x14
#define SCAN_ESCAPE         0x17

//Scan Codes for EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL
#define SCAN_FUNC_11        0x15
#define SCAN_FUNC_12        0x16
#define SCAN_PAUSE          0x48
#define SCAN_FUNC_13        0x68
#define SCAN_FUNC_14        0x69
#define SCAN_FUNC_15        0x6a
#define SCAN_FUNC_16        0x6b
#define SCAN_FUNC_17        0x6c
#define SCAN_FUNC_18        0x6d
#define SCAN_FUNC_19        0x6e
#define SCAN_FUNC_20        0x6f
#define SCAN_FUNC_21        0x70
#define SCAN_FUNC_22        0x71
#define SCAN_FUNC_23        0x72
#define SCAN_FUNC_24        0x73
#define SCAN_MUTE           0x7f
#define SCAN_VOLUME_UP      0x80
#define SCAN_VOLUME_DOWN    0x81
#define SCAN_BRIGHT_UP      0x100
#define SCAN_BRIGHT_DOWN    0x101
#define SCAN_SUSPEND        0x102
#define SCAN_HIBERNATE      0x103
#define SCAN_TOGGLE_DISP    0x104
#define SCAN_RECOVERY       0x105
#define SCAN_EJECT          0x106   

// Pointer Protocols

typedef struct _EFI_SIMPLE_POINTER_PROTOCOL EFI_SIMPLE_POINTER_PROTOCOL;
typedef struct _EFI_ABSOLUTE_POINTER_PROTOCOL EFI_ABSOLUTE_POINTER_PROTOCOL;

typedef struct {
    UINT64              ResolutionX;
    UINT64              ResolutionY;
    UINT64              ResolutionZ;
    BOOLEAN             LeftButton;
    BOOLEAN             RightButton;
} EFI_SIMPLE_POINTER_MODE;

typedef EFI_STATUS (EFIAPI *EFI_SIMPLE_POINTER_RESET) (
    EFI_SIMPLE_POINTER_PROTOCOL     *This,
    BOOLEAN                         ExtendedVerification
);

typedef struct {
    INT32               RelativeMovementX;
    INT32               RelativeMovementY;
    INT32               RelativeMovementZ;
    BOOLEAN             LeftButton;
    BOOLEAN             RightButton;
} EFI_SIMPLE_POINTER_STATE;

typedef EFI_STATUS (EFIAPI *EFI_SIMPLE_POINTER_GET_STATE) (
    EFI_SIMPLE_POINTER_PROTOCOL     *This,
    EFI_SIMPLE_POINTER_STATE        *State
);


typedef struct _EFI_SIMPLE_POINTER_PROTOCOL {
    EFI_SIMPLE_POINTER_RESET            Reset;
    EFI_SIMPLE_POINTER_GET_STATE        GetState;
    EFI_EVENT                           WaitForInput;
    EFI_SIMPLE_POINTER_MODE             *Mode;
} EFI_SIMPLE_POINTER_PROTOCOL;

typedef struct {
    UINT64          AbsoluteMinX;
    UINT64          AbsoluteMinY;
    UINT64          AbsoluteMinZ;
    UINT64          AbsoluteMaxX;
    UINT64          AbsoluteMaxY;
    UINT64          AbsoluteMaxZ;
    UINT32          Attributes;
} EFI_ABSOLUTE_POINTER_MODE;

#define EFI_ABSP_SupportsAltActive     0x00000001
#define EFI_ABSP_SupportsPressureAsZ   0x00000002

typedef EFI_STATUS (EFIAPI *EFI_ABSOLUTE_POINTER_RESET) (
    EFI_ABSOLUTE_POINTER_PROTOCOL       *This,
    BOOLEAN                             ExtendedVerification
);

typedef struct {
    UINT64          CurrentX;
    UINT64          CurrentY;
    UINT64          CurrentZ;
    UINT32          ActiveButtons;
} EFI_ABSOLUTE_POINTER_STATE;

#define EFI_ABSP_TouchActive     0x00000001
#define EFI_ABS_AltActive        0x00000002

typedef EFI_STATUS (EFIAPI *EFI_ABSOLUTE_POINTER_GET_STATE) (
    EFI_ABSOLUTE_POINTER_PROTOCOL       *This,
    EFI_ABSOLUTE_POINTER_STATE          *State
);

typedef struct _EFI_ABSOLUTE_POINTER_PROTOCOL {
    EFI_ABSOLUTE_POINTER_RESET          Reset;
    EFI_ABSOLUTE_POINTER_GET_STATE      GetState;
    EFI_EVENT                           WaitForInput;
    EFI_ABSOLUTE_POINTER_MODE           *Mode;
} EFI_ABSOLUTE_POINTER_PROTOCOL;

#define EFI_SIMPLE_POINTER_PROTOCOL_GUID        {0x31878c87,0xb75,0x11d5, {0x9a,0x4f,0x00,0x90,0x27,0x3f,0xc1,0x4d}}
#define EFI_ABSOLUTE_POINTER_PROTOCOL_GUID      {0x8D59D32B,0xC655,0x4AE9,{0x9B,0x15,0xF2,0x59,0x04,0x99,0x2A,0x43}}

//Serial IO Protocols

typedef struct _EFI_SERIAL_IO_PROTOCOL EFI_SERIAL_IO_PROTOCOL;


typedef struct {
    UINT32      ControlMask;
    // current Attributes
    UINT32      TimeOut;
    UINT64      BaudRate;
    UINT32      ReceiveFifoDepth;
    UINT32      DataBits;
    UINT32      Parity;
    UINT32      StopBits;
} SERIAL_IO_MODE;

typedef enum {
    DefaultParity,
    NoParity,
    EvenParity,
    OddParity,
    MarkParity,
    SpaceParity
} EFI_PARITY_TYPE;

typedef enum {
    DefaultStopBits,
    OneStopBit,         //1 stop bit
    OneFiveStopBits,    //1.5 stop bits
    TwoStopBits         //2 stop bits
} EFI_STOP_BITS_TYPE;

typedef EFI_STATUS (EFIAPI *EFI_SERIAL_RESET) (
    EFI_SERIAL_IO_PROTOCOL          *This
);

typedef EFI_STATUS (EFIAPI *EFI_SERIAL_SET_ATTRIBUTES) (
    EFI_SERIAL_IO_PROTOCOL          *This,
    UINT64                          BaudRate,
    UINT32                          ReceiveFifoDepth,
    UINT32                          TimeOut,
    EFI_PARITY_TYPE                 Parity,
    UINT8                           DataBits,
    EFI_STOP_BITS_TYPE              StopBits
);

typedef EFI_STATUS (EFIAPI *EFI_SERIAL_SET_CONTROL_BITS) (
    EFI_SERIAL_IO_PROTOCOL          *This,
    UINT32                          Control
);


// Control Bits

#define EFI_SERIAL_CLEAR_TO_SEND                0x0010
#define EFI_SERIAL_DATA_SET_READY               0x0020
#define EFI_SERIAL_RING_INDICATE                0x0040
#define EFI_SERIAL_CARRIER_DETECT               0x0080
#define EFI_SERIAL_REQUEST_TO_SEND              0x0002
#define EFI_SERIAL_DATA_TERMINAL_READY          0x0001
#define EFI_SERIAL_INPUT_BUFFER_EMPTY           0x0100
#define EFI_SERIAL_OUTPUT_BUFFER_EMPTY          0x0200
#define EFI_SERIAL_HARDWARE_LOOPBACK_ENABLE     0x1000
#define EFI_SERIAL_SOFTWARE_LOOPBACK_ENABLE     0x2000
#define EFI_SERIAL_HARDWARE_FLOW_CONTROL_ENABLE 0x4000

typedef EFI_STATUS (EFIAPI *EFI_SERIAL_GET_CONTROL_BITS) (
    EFI_SERIAL_IO_PROTOCOL          *This,
    UINT32                          *Control
);

typedef EFI_STATUS (EFIAPI *EFI_SERIAL_WRITE) (
    EFI_SERIAL_IO_PROTOCOL          *This,
    UINTN                           *BufferSize,
    VOID                            *Buffer
);

typedef EFI_STATUS (EFIAPI *EFI_SERIAL_READ) (
    EFI_SERIAL_IO_PROTOCOL          *This,
    UINTN                           *BufferSize,
    VOID                            *Buffer
);

typedef struct _EFI_SERIAL_IO_PROTOCOL {
    UINT32                          Revision;
    EFI_SERIAL_RESET                Reset;
    EFI_SERIAL_SET_ATTRIBUTES       SetAttributes;
    EFI_SERIAL_SET_CONTROL_BITS     SetControl;
    EFI_SERIAL_GET_CONTROL_BITS     GetControl;
    EFI_SERIAL_WRITE                Write;
    EFI_SERIAL_READ                 Read;
    SERIAL_IO_MODE                  *Mode;
    const EFI_GUID                  *DeviceTypeGuid;
} EFI_SERIAL_IO_PROTOCOL;


#define EFI_SERIAL_IO_PROTOCOL_GUID             {0xBB25CF6F,0xF1D4,0x11D2, {0x9a,0x0c,0x00,0x90,0x27,0x3f,0xc1,0xfd}}
#define EFI_SERIAL_TERMINAL_DEVICE_TYPE_GUID    {0x6ad9a60f,0x5815,0x4c7c, {0x8a,0x10,0x50,0x53,0xd2,0xbf,0x7a,0x1b}}

#define EFI_SERIAL_IO_PROTOCOL_REVISION      0x00010000
#define EFI_SERIAL_IO_PROTOCOL_REVISION1p1   0x00010001

_Static_assert(sizeof(SERIAL_IO_MODE) == 32, "Invalid Data Size: SERIAL_IO_MODE");
_Static_assert(sizeof(EFI_SERIAL_IO_PROTOCOL) == 72, "Invalid Data Size: EFI_SERIAL_IO_PROTOCOL");


//
//USB HC Protocol & USB I/O
//

typedef struct _EFI_USB2_HC_PROTOCOL EFI_USB2_HC_PROTOCOL;
typedef struct _EFI_USB_IO_PROTOCOL EFI_USB_IO_PROTOCOL;


typedef EFI_STATUS (EFIAPI *EFI_USB2_HC_PROTOCOL_GET_CAPABILITY) (
    EFI_USB2_HC_PROTOCOL                    *This,
    UINT8                                   *MaxSpeed,
    UINT8                                   *PortNumber,
    UINT8                                   *Is64BitCapable
);

#define EFI_USB_SPEED_FULL    0x0000
#define EFI_USB_SPEED_LOW     0x0001
#define EFI_USB_SPEED_HIGH    0x0002
#define EFI_USB_SPEED_SUPER   0x0003

typedef EFI_STATUS (EFIAPI *EFI_USB2_HC_PROTOCOL_RESET) (
    EFI_USB2_HC_PROTOCOL                    *This,
    UINT16                                  Attributes
);

#define EFI_USB_HC_RESET_GLOBAL              0x0001
#define EFI_USB_HC_RESET_HOST_CONTROLLER     0x0002
#define EFI_USB_HC_RESET_GLOBAL_WITH_DEBUG   0x0004
#define EFI_USB_HC_RESET_HOST_WITH_DEBUG     0x0008

typedef enum {
    EfiUsbHcStateHalt,
    EfiUsbHcStateOperational,
    EfiUsbHcStateSuspend,
    EfiUsbHcStateMaximum
} EFI_USB_HC_STATE;

typedef EFI_STATUS (EFIAPI *EFI_USB2_HC_PROTOCOL_GET_STATE) (
    EFI_USB2_HC_PROTOCOL                    *This,
    EFI_USB_HC_STATE                        *State
);

typedef EFI_STATUS (EFIAPI *EFI_USB2_HC_PROTOCOL_SET_STATE) (
    EFI_USB2_HC_PROTOCOL                    *This,
    EFI_USB_HC_STATE                        State
);


typedef struct {
  UINT8                    TranslatorHubAddress;
  UINT8                    TranslatorPortNumber;
 } EFI_USB2_HC_TRANSACTION_TRANSLATOR;

typedef enum {
    EfiUsbDataIn,
    EfiUsbDataOut,
    EfiUsbNoData
} EFI_USB_DATA_DIRECTION;

// Error code for USB transfer Results

#define EFI_USB_NOERROR                     0x0000
#define EFI_USB_ERR_NOTEXECUTE              0x0001
#define EFI_USB_ERR_STALL                   0x0002
#define EFI_USB_ERR_BUFFER                  0x0004
#define EFI_USB_ERR_BABBLE                  0x0008
#define EFI_USB_ERR_NAK                     0x0010
#define EFI_USB_ERR_CRC                     0x0020
#define EFI_USB_ERR_TIMEOUT                 0x0040
#define EFI_USB_ERR_BITSTUFF                0x0080
#define EFI_USB_ERR_SYSTEM                  0x0100

typedef struct {
    UINT8                                   RequestType;
    UINT8                                   Request;
    UINT16                                  Value;
    UINT16                                  Index;
    UINT16                                  Length;
} EFI_USB_DEVICE_REQUEST;

typedef EFI_STATUS (EFIAPI *EFI_USB2_HC_PROTOCOL_CONTROL_TRANSFER) (
    EFI_USB2_HC_PROTOCOL                    *This,
    UINT8                                   DeviceAddress,
    UINT8                                   DeviceSpeed,
    UINT8                                   MaximumPacketLength,
    EFI_USB_DEVICE_REQUEST                  *Request,
    EFI_USB_DATA_DIRECTION                  TransferDirection,
    VOID                                    *Data,
    UINTN                                   *DataLength,
    UINTN                                   TimeOut,
    EFI_USB2_HC_TRANSACTION_TRANSLATOR      *Translator,
    UINT32                                  *TransferResult
);

typedef EFI_STATUS (EFIAPI *EFI_USB2_HC_PROTOCOL_BULK_TRANSFER) (
    EFI_USB2_HC_PROTOCOL                    *This,
    UINT8                                   DeviceAddress,
    UINT8                                   EndPointAddress,
    UINT8                                   DeviceSpeed,
    UINTN                                   MaximumPacketLength,
    UINT8                                   DataBuffersNumber,
    VOID                                    *Data[EFI_USB_MAX_BULK_BUFFER_NUM],
    UINTN                                   *DataLength,
    UINT8                                   *DataToggle,
    UINTN                                   TimeOut,
    EFI_USB2_HC_TRANSACTION_TRANSLATOR      *Translator,
    UINT32                                  *TransferResult
);

typedef EFI_STATUS (EFIAPI *EFI_USB2_HC_PROTOCOL_ASYNC_INTERRUPT_TRANSFER) (
    EFI_USB2_HC_PROTOCOL                    *This,
    UINT8                                   DeviceAddress,
    UINT8                                   EndPointAddress,
    UINT8                                   DeviceSpeed,
    UINTN                                   MaximumPacketLength,
    BOOLEAN                                 IsNewTransfer,
    UINT8                                   *DataToggle,
    UINTN                                   PollingInterval,
    UINTN                                   DataLength,
    EFI_USB2_HC_TRANSACTION_TRANSLATOR      *Translator,
    EFI_ASYNC_USB_TRANSFER_CALLBACK         CallBackFunction,
    VOID                                    *Context
);

typedef EFI_STATUS (EFIAPI *EFI_USB2_HC_PROTOCOL_SYNC_INTERRUPT_TRANSFER) (
    EFI_USB2_HC_PROTOCOL                    *This,
    UINT8                                   DeviceAddress,
    UINT8                                   EndPointAddress,
    UINT8                                   DeviceSpeed,
    UINTN                                   MaximumPacketLength,
    VOID                                    *Data,
    UINTN                                   *DataLength,
    UINT8                                   *DataToggle,
    UINTN                                   TimeOut,
    EFI_USB2_HC_TRANSACTION_TRANSLATOR      *Translator,
    UINT32                                  *TransferResult
);

#define EFI_USB_MAX_ISO_BUFFER_NUM 7
#define EFI_USB_MAX_ISO_BUFFER_NUM1 2

typedef EFI_STATUS (EFIAPI *EFI_USB2_HC_PROTOCOL_ISOCHRONOUS_TRANSFER) (
    EFI_USB2_HC_PROTOCOL                    *This,
    UINT8                                   DeviceAddress,
    UINT8                                   EndPointAddress,
    UINT8                                   DeviceSpeed,
    UINTN                                   MaximumPacketLength,
    UINT8                                   DataBuffersNumber,
    VOID                                    *Data[EFI_USB_MAX_ISO_BUFFER_NUM],
    UINTN                                   DataLength,
    EFI_USB2_HC_TRANSACTION_TRANSLATOR      *Translator,
    UINT32                                  *TransferResult
);

typedef EFI_STATUS (EFIAPI *EFI_ASYNC_USB_TRANSFER_CALLBACK) (
    VOID                                    *Data,
    UINTN                                   DataLength,
    VOID                                    *Context,
    UINT32                                  Status
);


typedef EFI_STATUS (EFIAPI *EFI_USB2_HC_PROTOCOL_ASYNC_ISOCHRONOUS_TRANSFER) (
    EFI_USB2_HC_PROTOCOL                    *This,
    UINT8                                   DeviceAddress,
    UINT8                                   EndPointAddress,
    UINT8                                   DeviceSpeed,
    UINTN                                   MaximumPacketLength,
    UINT8                                   DataBuffersNumber,
    VOID                                    *Data[EFI_USB_MAX_ISO_BUFFER_NUM],
    UINTN                                   DataLength,
    EFI_USB2_HC_TRANSACTION_TRANSLATOR      *Translator,
    EFI_ASYNC_USB_TRANSFER_CALLBACK         IsochronousCallBack,
    VOID                                    *Context
);


typedef struct {
    UINT16                                  PortStatus;
    UINT16                                  PortChangeStatus;
} EFI_USB_PORT_STATUS;

// PortStatus Bit Definition

#define USB_PORT_STAT_CONNECTION            0x0001
#define USB_PORT_STAT_ENABLE                0x0002
#define USB_PORT_STAT_SUSPEND               0x0004
#define USB_PORT_STAT_OVERCURRENT           0x0008
#define USB_PORT_STAT_RESET                 0x0010
#define USB_PORT_STAT_POWER                 0x0100
#define USB_PORT_STAT_LOW_SPEED             0x0200
#define USB_PORT_STAT_HIGH_SPEED            0x0400
#define USB_PORT_STAT_SUPER_SPEED           0x0800
#define USB_PORT_STAT_OWNER                 0x2000

//PortChangeStatus Bit Definition

#define USB_PORT_STAT_C_CONNECTION          0x0001
#define USB_PORT_STAT_C_ENABLE              0x0002
#define USB_PORT_STAT_C_SUSPEND             0x0004
#define USB_PORT_STAT_C_OVERCURRENT         0x0008
#define USB_PORT_STAT_C_RESET               0x0010


typedef EFI_STATUS (EFIAPI *EFI_USB2_HC_PROTOCOL_GET_ROOTHUB_PORT_STATUS) (
    EFI_USB2_HC_PROTOCOL                    *This,
    UINT8                                   PortNumber,
    EFI_USB_PORT_STATUS                     *PortStatus
);

typedef enum {
    EfiUsbPortEnable                        = 1,
    EfiUsbPortSuspend                       = 2,
    EfiUsbPortReset                         = 4,
    EfiUsbPortPower                         = 8,
    EfiUsbPortOwner                         = 13,
    EfiUsbPortConnectChange                 = 16,
    EfiUsbPortEnableChange                  = 17,
    EfiUsbPortSuspendChange                 = 18,
    EfiUsbPortOverCurrentChange             = 19,
    EfiUsbPortResetChange                   = 20                        
} EFI_USB_PORT_FEATURE;


typedef EFI_STATUS (EFIAPI *EFI_USB2_HC_PROTOCOL_GET_ROOTHUB_PORT_FEATURE) (
    EFI_USB2_HC_PROTOCOL                    *This,
    UINT8                                   PortNumber,
    EFI_USB2_PORT_FEATURE                   PortFeature
);

typedef EFI_STATUS (EFIAPI *EFI_USB2_HC_PROTOCOL_CLEAR_ROOTHUB_PORT_FEATURE) (
    EFI_USB2_HC_PROTOCOL                    *This,
    UINT8                                   PortNumber,
    EFI_USB_PORT_FEATURE                    PortFeature
);


typedef struct _EFI_USB2_HC_PROTOCOL {
    EFI_USB2_HC_PROTOCOL_GET_CAPABILITY                     GetCapability;
    EFI_USB2_HC_PROTOCOL_RESET                              Reset;
    EFI_USB2_HC_PROTOCOL_GET_STATE                          GetState;
    EFI_USB2_HC_PROTOCOL_SET_STATE                          SetState;
    EFI_USB2_HC_PROTOCOL_CONTROL_TRANSFER                   ControlTransfer;
    EFI_USB2_HC_PROTOCOL_BULK_TRANSFER                      BulkTransfer;
    EFI_USB2_HC_PROTOCOL_ASYNC_INTERRUPT_TRANSFER           AsyncInterruptTransfer;
    EFI_USB2_HC_PROTOCOL_SYNC_INTERRUPT_TRANSFER            SyncInterruptTransfer;
    EFI_USB2_HC_PROTOCOL_ISOCHRONOUS_TRANSFER               IsochronousTransfer;
    EFI_USB2_HC_PROTOCOL_ASYNC_ISOCHRONOUS_TRANSFER         AsyncIsochronousTransfer;
    EFI_USB2_HC_PROTOCOL_GET_ROOTHUB_PORT_STATUS            GetRootHubPortStatus;
    EFI_USB2_HC_PROTOCOL_SET_ROOTHUB_PORT_FEATURE           SetRootHubPortFeature;
    EFI_USB2_HC_PROTOCOL_CLEAR_ROOTHUB_PORT_FEATURE         ClearRootHubPortFeature;
    UINT16                                                  MajorRevision;
    UINT16                                                  MinorRevision;
} EFI_USB2_HC_PROTOCOL;


// USB I/O

typedef EFI_STATUS (EFIAPI *EFI_USB_IO_CONTROL_TRANSFER) (
    EFI_USB_IO_PROTOCOL                                     *This,
    EFI_USB_DEVICE_REQUEST                                  *Request,
    EFI_USB_DATA_DIRECTION                                  Direction,
    UINT32                                                  TimeOut,
    VOID                                                    *Data,
    UINTN                                                   DataLength,
    UINT32                                                  *Status
);

typedef EFI_STATUS (EFIAPI *EFI_USB_IO_BULK_TRANSFER) (
    EFI_USB_IO_PROTOCOL                                     *This,
    UINT8                                                   DeviceEndPoint,
    VOID                                                    *Data,
    UINTN                                                   *DataLength,
    UINTN                                                   TimeOut,
    UINT32                                                  *Status 
);

typedef EFI_STATUS (EFIAPI *EFI_USB_IO_ASYNC_INTERRUPT_TRANSFER) (
    EFI_USB_IO_PROTOCOL                                     *This,
    UINT8                                                   DeviceEndPoint,
    BOOLEAN                                                 IsNewTransfer,
    UINTN                                                   PollingInterval,
    UINTN                                                   DataLength,
    EFI_ASYNC_USB_TRANSFER_CALLBACK                         InterruptCallBack,
    VOID                                                    *Context
);

typedef EFI_STATUS (EFIAPI *EFI_USB_IO_SYNC_INTERRUPT_TRANSFER) (
    EFI_USB_IO_PROTOCOL                                     *This,
    UINT8                                                   DeviceEndPoint,
    VOID                                                    *Data,
    UINTN                                                   *DataLength,
    UINTN                                                   Timeout,
    UINT32                                                  *Status
);

typedef EFI_STATUS (EFIAPI *EFI_USB_IO_ISOCHRONOUS_TRANSFER) (
    EFI_USB_IO_PROTOCOL                                     *This,
    UINT8                                                   DeviceEndPoint,
    VOID                                                    *Data,
    UINTN                                                   DataLength,
    UINT32                                                  *Status
);

typedef EFI_STATUS (EFIAPI *EFI_USB_IO_ASYNC_ISOCHRONOUS_TRANSFER) (
    EFI_USB_IO_PROTOCOL                                     *This,
    UINT8                                                   DeviceEndPoint,
    VOID                                                    *Data,
    UINTN                                                   DataLength,
    EFI_ASYNC_USB_TRANSFER_CALLBACK                         IsochronousCallBack,
    VOID                                                    *Context
);

typedef struct {
    UINT8       Length;
    UINT8       DescriptorType;
    UINT16      BcdUSB;
    UINT8       DeviceClass;
    UINT8       DeviceSubClass;
    UINT8       DeviceProtocol;
    UINT8       MaxPacketSize0;
    UINT16      IdVendor;
    UINT16      IdProduct;
    UINT16      BcdDevice;
    UINT8       StrManufacturer;
    UINT8       StrProduct;
    UINT8       StrSerialNumber;
    UINT8       NumConfigurations;
} EFI_USB_DEVICE_DESCRIPTOR;

typedef struct {
    UINT8       Length;
    UINT8       DescriptorType;
    UINT16      TotalLength;
    UINT8       NumInterfaces;
    UINT8       ConfigurationValue;
    UINT8       Configuration;
    UINT8       Attributes;
    UINT8       MaxPower;
} EFI_USB_CONFIG_DESCRIPTOR;

typedef struct {
    UINT8       Length;
    UINT8       DescriptorType;
    UINT8       InterfaceNumber;
    UINT8       AlternateSetting;
    UINT8       NumEndPoints;
    UINT8       InterfaceClass;
    UINT8       InterfaceSubClass;
    UINT8       InterfaceProtocol;
    UINT8       Interface;
} EFI_USB_INTERFACE_DESCRIPTOR;

typedef struct {
    UINT8       Length;
    UINT8       DescriptorType;
    UINT8       EndPointAddress;
    UINT8       Attributes;
    UINT16      MaxPacketSize;
    UINT8       Interval;
} EFI_USB_ENDPOINT_DESCRIPTOR;

typedef EFI_STATUS (EFIAPI *EFI_USB_IO_GET_DEVICE_DESCRIPTOR) (
    EFI_USB_IO_PROTOCOL                                     *This,
    EFI_USB_DEVICE_DESCRIPTOR                               *DeviceDescriptor
);

typedef EFI_STATUS (EFIAPI *EFI_USB_IO_GET_CONFIG_DESCRIPTOR) (
    EFI_USB_IO_PROTOCOL                                     *This,
    EFI_USB_CONFIG_DESCRIPTOR                               *ConfigurationDescriptor
);

typedef EFI_STATUS (EFIAPI *EFI_USB_IO_GET_INTERFACE_DESCRIPTOR) (
    EFI_USB_IO_PROTOCOL                                     *This,
    EFI_USB_INTERFACE_DESCRIPTOR                            *InterfaceDescriptor
);

typedef EFI_STATUS (EFIAPI *EFI_USB_IO_GET_ENDPOINT_DESCRIPTOR) (
    EFI_USB_IO_PROTOCOL                                     *This,
    UINT8                                                   EndPointIndex,
    EFI_USB_ENDPOINT_DESCRIPTOR                             *EndPointDescriptor
);

typedef EFI_STATUS (EFIAPI *EFI_USB_IO_GET_STRING_DESCRIPTOR) (
    EFI_USB_IO_PROTOCOL                                     *This,
    UINT16                                                  LangID,
    UINT8                                                   StringID,
    CHAR16                                                  **String
);

typedef EFI_STATUS (EFIAPI *EFI_USB_IO_GET_SUPPORTED_LANGUAGES) (
    EFI_USB_IO_PROTOCOL                                     *This,
    UINT16                                                  **LangIDTable,
    UINT16                                                  *TableSize   
);

typedef struct _EFI_USB_IO_PROTOCOL {
    EFI_USB_IO_CONTROL_TRANSFER                             UsbControlTransfer;
    EFI_USB_IO_BULK_TRANSFER                                UsbBulkTransfer;
    EFI_USB_IO_ASYNC_INTERRUPT_TRANSFER                     UsbAsyncInterruptTransfer;
    EFI_USB_IO_SYNC_INTERRUPT_TRANSFER                      UsbSyncInterruptTransfer;
    EFI_USB_IO_ISOCHRONOUS_TRANSFER                         UsbIsochronousTransfer;
    EFI_USB_IO_ASYNC_ISOCHRONOUS_TRANSFER                   UsbAsyncIsochronousTransfer;
    EFI_USB_IO_GET_DEVICE_DESCRIPTOR                        UsbGetDeviceDescriptor;
    EFI_USB_IO_GET_CONFIG_DESCRIPTOR                        UsbGetConfigDescriptor;
    EFI_USB_IO_GET_INTERFACE_DESCRIPTOR                     UsbGetInterfaceDescriptor;
    EFI_USB_IO_GET_ENDPOINT_DESCRIPTOR                      UsbGetEndpoitDescriptor;
    EFI_USB_IO_GET_STRING_DESCRIPTOR                        UsbGetStringDescriptor;
    EFI_USB_IO_GET_SUPPORTED_LANGUAGES                      UsbGetSupportedLanguages;
    EFI_USB_IO_PORT_RESET                                   UsbPortReset;
} EFI_USB_IO_PROTOCOL;




#define EFI_USB2_HC_PROTOCOL_GUID {0x3e745226,0x9818,0x45b6, {0xa2,0xac,0xd7,0xcd,0x0e,0x8b,0xa2,0xbc}}
#define EFI_USB_IO_PROTOCOL_GUID  {0x2B2F68D6,0x0CD2,0x44cf, {0x8E,0x8B,0xBB,0xA2,0x0B,0x1B,0x5B,0x75}}


//
// Graphics Output Protocol
//


typedef struct _EFI_GRAPHICS_OUTPUT_PROTOCOL EFI_GRAPHICS_OUTPUT_PROTOCOL;
typedef struct _EFI_EDID_OVERRIDE_PROTOCOL EFI_EDID_OVERRIDE_PROTOCOL;

typedef struct {
    UINT32      RedMask;
    UINT32      GreenMask;
    UINT32      BlueMask;
    UINT32      ReservedMask;
} EFI_PIXEL_BITMASK;

typedef enum {
    PixelRedGreenBlueReserved8BitPerColor,
    PixelBlueGreenRedReserved8BitPerColor,
    PixelBitMask,
    PixelBltOnly,
    PixelFormatMax
} EFI_GRAPHICS_PIXEL_FORMAT;

typedef struct {
    UINT32                                      Version;
    UINT32                                      HorizontalResolution;
    UINT32                                      VerticalResolution;
    EFI_GRAPHICS_PIXEL_FORMAT                   PixelFormat;
    EFI_PIXEL_BITMASK                           PixelInformation;
    UINT32                                      PixelsPerScanLine;
} EFI_GRAPHICS_OUTPUT_MODE_INFORMATION;

typedef struct {
    UINT32                                      MaxMode;
    UINT32                                      Mode;
    EFI_GRAPHICS_OUTPUT_MODE_INFORMATION        *Info;
    UINTN                                       SizeOfInfo;
    EFI_PHYSICAL_ADDRESS                        FrameBufferBase;
    UINTN                                       FrameBufferSize;
} EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE;

typedef EFI_STATUS (EFIAPI *EFI_GRAPHICS_OUTPUT_PROTOCOL_QUERY_MODE) (
    EFI_GRAPHICS_OUTPUT_PROTOCOL                *This,
    UINT32                                      ModeNumber,
    UINTN                                       *SizeOfInfo,
    EFI_GRAPHICS_OUTPUT_MODE_INFORMATION        **Info
);

typedef EFI_STATUS (EFIAPI *EFI_GRAPHICS_OUTPUT_PROTOCOL_SET_MODE) (
    EFI_GRAPHICS_OUTPUT_PROTOCOL                *This,
    UINT32                                      ModeNumber
);

typedef struct {
    UINT8               Blue;
    UINT8               Green;
    UINT8               Red;
    UINT8               Reserved;
} EFI_GRAPHICS_OUTPUT_BLT_PIXEL;

typedef enum {
    EfiBltVideoFill,
    EfiBltVideoToBltBuffer,
    EfiBltBufferToVideo,
    EfiBltVideoToVideo,
    EfiGraphicsOutputBltOperationMax
} EFI_GRAPHICS_OUTPUT_BLT_OPERATION;

typedef EFI_STATUS (EFIAPI *EFI_GRAPHICS_OUTPUT_PROTOCOL_BLT) (
    EFI_GRAPHICS_OUTPUT_PROTOCOL                    *This,
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL                   *BltBuffer,
    EFI_GRAPHICS_OUTPUT_BLT_OPERATION               BitOperation,
    UINTN                                           SourceX,
    UINTN                                           SourceY,
    UINTN                                           DestinationX,
    UINTN                                           DestinationY,
    UINTN                                           Width,
    UINTN                                           Height,
    UINTN                                           Delta
);

typedef struct _EFI_GRAPHICS_OUTPUT_PROTOCOL {
    EFI_GRAPHICS_OUTPUT_PROTOCOL_QUERY_MODE             QueryMode;
    EFI_GRAPHICS_OUTPUT_PROTOCOL_SET_MODE               SetMode;
    EFI_GRAPHICS_OUTPUT_PROTOCOL_BLT                    Blt;
    EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE                   *Mode;
} EFI_GRAPHICS_OUTPUT_PROTOCOL;

_Static_assert(sizeof(EFI_PIXEL_BITMASK) == 16, "Invalid Data Size: EFI_PIXEL_BITMASK");
_Static_assert(sizeof(EFI_GRAPHICS_OUTPUT_MODE_INFORMATION) == 36, "Invalid Data Size: EFI_GRAPHICS_OUTPUT_MODE_INFORMATION");
_Static_assert(sizeof(EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE) == 40, "Invalid Data Size: EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE");
_Static_assert(sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) == 4, "Invalid Data Size: EFI_GRAPHICS_OUTPUT_BLT_PIXEL");
_Static_assert(sizeof(EFI_GRAPHICS_OUTPUT_PROTOCOL) == 32, "Invalid Data Size: EFI_GRAPHICS_OUTPUT_PROTOCOL");

//EDID

typedef struct {
    UINT32                  SizeOfEdid;
    UINT8                   *Edid;
} EFI_EDID_DISCOVERED_PROTOCOL;

typedef struct {
    UINT32                  SizeOfEdid;
    UINT8                   *Edid;
} EFI_EDID_ACTIVE_PROTOCOL;

typedef EFI_STATUS (EFIAPI *EFI_EDID_OVERRIDE_PROTOCOL_GET_EDID) (
    EFI_EDID_OVERRIDE_PROTOCOL          *This,
    EFI_HANDLE                          *ChildHandle,
    UINT32                              *Attributes,
    UINTN                               *EdidSize,
    UINT8                               **Edid
);

#define EFI_EDID_OVERRIDE_DONT_OVERRIDE     0x01
#define EFI_EDID_OVERRIDE_ENABLE_HOT_PLUG   0x02

typedef struct _EFI_EDID_OVERRIDE_PROTOCOL {
    EFI_EDID_OVERRIDE_PROTOCOL_GET_EDID     GetEdid;
} EFI_EDID_OVERRIDE_PROTOCOL;



#define EFI_GRAPHICS_OUTPUT_PROTOCOL_GUID   {0x9042a9de,0x23dc,0x4a38, {0x96,0xfb,0x7a,0xde,0xd0,0x80,0x51,0x6a}}
#define EFI_EDID_DISCOVERED_PROTOCOL_GUID   {0x1c0c34f6,0xd380,0x41fa, {0xa0,0x49,0x8a,0xd0,0x6c,0x1a,0x66,0xaa}}
#define EFI_EDID_ACTIVE_PROTOCOL_GUID       {0xbd8c1056,0x9f36,0x44ec, {0x92,0xa8,0xa6,0x33,0x7f,0x81,0x79,0x86}}
#define EFI_EDID_OVERRIDE_PROTOCOL_GUID     {0x48ecb431,0xfb72,0x45c0, {0xa9,0x22,0xf4,0x58,0xfe,0x04,0x0b,0xd5}}

_Static_assert(sizeof(EFI_EDID_DISCOVERED_PROTOCOL) == 16, "Invalid Data Size: EFI_EDID_DISCOVERED_PROTOCOL");
_Static_assert(sizeof(EFI_EDID_ACTIVE_PROTOCOL) == 16, "Invalid Data Size: EFI_EDID_ACTIVE_PROTOCOL");
_Static_assert(sizeof(EFI_EDID_OVERRIDE_PROTOCOL) == 8, "Invalid Data Size: EFI_EDID_OVERRIDE_PROTOCOL");

// Enums Static Size Revisions

_Static_assert(sizeof(EFI_PARITY_TYPE) == 4, "Invalid EFI_PARITY_TYPE size");
_Static_assert(sizeof(EFI_STOP_BITS_TYPE) == 4, "Invalid EFI_STOP_BITS_TYPE size");
_Static_assert(sizeof(EFI_GRAPHICS_PIXEL_FORMAT) == 4, "Invalid EFI_GRAPHICS_PIXEL_FORMAT size");
_Static_assert(sizeof(EFI_GRAPHICS_OUTPUT_BLT_OPERATION) == 4, "Invalid EFI_GRAPHICS_OUTPUT_BLT_OPERATION size");




//Exit Services


typedef EFI_STATUS (EFIAPI *EFI_EXIT) (
    EFI_HANDLE          ImageHandle,
    EFI_STATUS          ExitStatus,
    UINTN               ExitDataSize,
    CHAR16              *ExitData //OPTIONAL
);


typedef EFI_STATUS (EFIAPI *EFI_EXIT_BOOT_SERVICES) ( 
    EFI_HANDLE      ImageHandle,
    UINTN           MapKey
);


//
//Runtime Services
//

//Time Services
typedef struct {
    UINT16          Year;       //1900-9999
    UINT8           Month;      //1-12
    UINT8           Day;        //1-31
    UINT8           Hour;       //0-23
    UINT8           Minute;     //0-59
    UINT8           Second;     //0-59
    UINT8           Pad1;
    UINT32          Nanosecond; //0-999.999.999
    INT16           TimeZone;   //-1440 to 1440 or 2047
    UINT8           Daylight;
    UINT8           Pad2;
} EFI_TIME;
typedef struct {
    UINT32          Resolution;
    UINT32          Accuracy;
    BOOLEAN         SetsToZero;
} EFI_TIME_CAPABILITIES;

#define EFI_TIME_ADJUST_DAYLIGHT   0x01
#define EFI_TIME_IN_DAYLIGHT       0x02
#define EFI_UNSPECIFIED_TIMEZONE   0x07FF

typedef EFI_STATUS (EFIAPI *EFI_GET_TIME) (
    EFI_TIME                *Time,
    EFI_TIME_CAPABILITIES   *Capabilities //OPTIONAL
);
typedef EFI_STATUS (EFIAPI *EFI_SET_TIME) (
    EFI_TIME                *Time
);
typedef EFI_STATUS (EFIAPI *EFI_GET_WAKEUP_TIME) (
    BOOLEAN                 *Enabled,
    BOOLEAN                 *Pending,
    EFI_TIME                *Time
);
typedef EFI_STATUS (EFIAPI *EFI_SET_WAKEUP_TIME) (
    BOOLEAN                 Enable,
    EFI_TIME                *Time
);

//Virtual Memory Services
typedef EFI_STATUS (EFIAPI *EFI_SET_VIRTUAL_ADDRESS_MAP) (
    UINTN                       MemoryMapSize,
    UINTN                       DescriptorSize,
    UINT32                      DescriptorVersion,
    EFI_MEMORY_DESCRIPTOR       *VirtualMap
);

typedef EFI_STATUS (EFIAPI *EFI_CONVERT_POINTER) (
    UINTN                       DebugDisposition,
    VOID                        **Address
);

#define EFI_OPTIONAL_PTR            0x00000001

//Variable Services
typedef EFI_STATUS (EFIAPI *EFI_GET_VARIABLE) (
    CHAR16      *VariableName,
    EFI_GUID    *VendorGuid,
    UINT32      *Attributes, //OPTIONAL
    UINTN       *DataSize,
    VOID        *Data //OPTIONAL
);
//Variable definitions
#define EFI_VARIABLE_NON_VOLATILE                           0x00000001
#define EFI_VARIABLE_BOOTSERVICE_ACCESS                     0x00000002
#define EFI_VARIABLE_RUNTIME_ACCESS                         0x00000004
#define EFI_VARIABLE_HARDWARE_ERROR_RECORD                  0x00000008
#define EFI_VARIABLE_AUTHENTICATED_WRITE_ACCESS             0x00000010
#define EFI_VARIABLE_TIME_BASED_AUTHENTICATED_WRITE_ACCESS  0x00000020
#define EFI_VARIABLE_APPEND_WRITE                           0x00000040
#define EFI_VARIABLE_ENHANCED_AUTHENTICATED_ACCESS          0x00000080

typedef EFI_STATUS (EFIAPI *EFI_GET_NEXT_VARIABLE_NAME) (
    UINTN       *VariableNameSize,
    CHAR16      *VariableName,
    EFI_GUID    *VendorGuid
);
typedef EFI_STATUS (EFIAPI *EFI_SET_VARIABLE) (
    CHAR16      *VariableName,
    EFI_GUID    *VendorGuid,
    UINT32      Attributes,
    UINTN       DataSize,
    VOID        *Data
);
typedef EFI_STATUS (EFIAPI *EFI_QUERY_VARIABLE_INFO) (
    UINT32              Attributes,
    UINT64              *MaximumVariableStorageSize,
    UINT64              *RemainingVariableStorageSize,
    UINT64              *MaximumVariableSize
);


//Miscelaneous Runtime Services
typedef enum {
    EfiResetCold,
    EfiResetWarm,
    EfiResetShutdown,
    EfiResetPlatformSpecific
} EFI_RESET_TYPE;

_Static_assert(sizeof(EFI_RESET_TYPE) == 4, "EFI_RESET_TYPE must be 32 bits");

typedef VOID (EFIAPI *EFI_RESET_SYSTEM) (
    EFI_RESET_TYPE          ResetType,
    EFI_STATUS              ResetStatus,
    UINTN                   DataSize,
    VOID                    *ResetData
);
typedef EFI_STATUS (EFIAPI *EFI_GET_NEXT_HIGH_MONO_COUNT) (
    UINT32                  *HighCount
);

//Capsule Services
typedef struct {
    EFI_GUID        CapsuleGuid;
    UINT32          HeaderSize;
    UINT32          Flags;
    UINT32          CapsuleImageSize;
} EFI_CAPSULE_HEADER;

typedef EFI_STATUS (EFIAPI *EFI_UPDATE_CAPSULE) (
    EFI_CAPSULE_HEADER      **CapsuleHeaderArray,
    UINTN                   CapsuleCount,
    EFI_PHYSICAL_ADDRESS    ScatterGatherList
);
typedef struct {
    UINT64                      Length;
    union {
        EFI_PHYSICAL_ADDRESS    DataBlock;
        EFI_PHYSICAL_ADDRESS    ContinuationPointer;
    }Union;
} EFI_CAPSULE_BLOCK_DESCRIPTOR;
typedef struct {
    UINT32                      CapsuleArrayNumber;
    VOID                        *CapsulePtr[1];
} EFI_CAPSULE_TABLE;
typedef struct {
    EFI_PHYSICAL_ADDRESS        Address;
    UINT64                      Length;
} EFI_MEMORY_RANGE;
typedef struct {
    EFI_CAPSULE_HEADER          Header;
    UINT32                      OsRequestedMemoryType;
    UINT64                      NumberOfMemoryPages;
    EFI_MEMORY_RANGE            MemoryRanges[];
} EFI_MEMORY_RANGE_CAPSULE;
typedef struct {
    UINT64                      FirmwareMemoryRequirements;
    UINT64                      FirmwareMemoryRanges;
} EFI_MEMORY_RANGE_CAPSULE_RESULT;

typedef EFI_STATUS (EFIAPI *EFI_QUERY_CAPSULE_CAPABILITIES) (
    EFI_CAPSULE_HEADER          **CapsuleHeaderArray,
    UINTN                       CapsuleCount,
    UINT64                      *MaximumCapsuleSize,
    EFI_RESET_TYPE              *ResetType
);

typedef struct {
    UINT32                      VariableTotalSize;
    UINT32                      Reserved;
    EFI_GUID                    CapsuleGuid;
    EFI_TIME                    CapsuleProcessed;
    EFI_STATUS                  CapsuleStatus;
} EFI_CAPSULE_RESULT_VARIABLE_HEADER;
typedef struct {
    UINT16                      Version;
    UINT8                       PayloadIndex;
    UINT8                       UpdateImageIndex;
    EFI_GUID                    UpdateImageTypeId;
    //CapsuleFileName y CapsuleTarget siguen a esta estructura.
} EFI_CAPSULE_RESULT_VARIABLE_FMP;


//Miscelaneous

typedef EFI_STATUS (EFIAPI *EFI_STALL) (
    UINTN           Microseconds
);

typedef EFI_STATUS (EFIAPI *EFI_SET_WATCHDOG_TIMER) (
    UINTN           Timeout,
    UINT64          WatchdogCode,
    UINTN           DataSize,
    CHAR16          *WatchDogData
);
typedef EFI_STATUS (EFIAPI *EFI_CALCULATE_CRC32) (
    VOID            *Data,
    UINTN           DataSize,
    UINT32          *Crc32
);
typedef VOID (EFIAPI *EFI_COPY_MEM) (
    VOID            *Destination,
    VOID            *Source,
    UINTN           Length
);
typedef VOID (EFIAPI *EFI_SET_MEM) (
    VOID            *Buffer,
    UINTN           Size,
    UINT8           Value
);
typedef EFI_STATUS (EFIAPI *EFI_GET_NEXT_MONOTONIC_COUNT) (
    UINT64          *Count
);

// Boot Services
typedef struct {
    EFI_TABLE_HEADER                                Hdr;

    // TPS
    EFI_RAISE_TPL                                   RaiseTPL;
    EFI_RESTORE_TPL                                 RestoreTPL;
    
    //Pages & Pools
    EFI_ALLOCATE_PAGES                              AllocatePages;
    EFI_FREE_PAGES                                  FreePages;
    EFI_GET_MEMORY_MAP                              GetMemoryMap;
    EFI_ALLOCATE_POOL                               AllocatePool;
    EFI_FREE_POOL                                   FreePool;

    //Event & Timer Services
    EFI_CREATE_EVENT                                CreateEvent;
    EFI_SET_TIMER                                   SetTimer;
    EFI_WAIT_FOR_EVENT                              WaitForEvent;
    EFI_SIGNAL_EVENT                                SignalEvent;
    EFI_CLOSE_EVENT                                 CloseEvent;
    EFI_CHECK_EVENT                                 CheckEvent;

    //Protocols
    EFI_INSTALL_PROTOCOL_INTERFACE                  InstallProtocolInterface;
    EFI_REINSTALL_PROTOCOL_INTERFACE                ReinstallProtocolInterface;
    EFI_UNINSTALL_PROTOCOL_INTERFACE                UninstallProtocolInterface;
    EFI_HANDLE_PROTOCOL                             HandleProtocol;
    VOID                                            *Reserved;
    EFI_REGISTER_PROTOCOL_NOTIFY                    RegisterProtocolNotify;
    EFI_LOCATE_HANDLE                               LocateHandle;
    EFI_LOCATE_DEVICE_PATH                          LocateDevicePath;
    EFI_INSTALL_CONFIGURATION_TABLE                 InstallConfigurationTable;


    //Image Handle Services

    EFI_IMAGE_LOAD                                  LoadImage;
    EFI_IMAGE_START                                 StartImage;
    EFI_EXIT                                        Exit;
    EFI_IMAGE_UNLOAD                                UnloadImage;
    EFI_EXIT_BOOT_SERVICES                          ExitBootServices;

    EFI_GET_NEXT_MONOTONIC_COUNT                    GetNextMonotonicCount;
    EFI_STALL                                       Stall;
    EFI_SET_WATCHDOG_TIMER                          SetWatchdogTimer;

    EFI_CONNECT_CONTROLLER                          ConnectController;
    EFI_DISCONNECT_CONTROLLER                       DisconnectController;

    EFI_OPEN_PROTOCOL                               OpenProtocol;
    EFI_CLOSE_PROTOCOL                              CloseProtocol;
    EFI_OPEN_PROTOCOL_INFORMATION                   OpenProtocolInformation;
    EFI_PROTOCOLS_PER_HANDLE                        ProtocolsPerHandle;
    EFI_LOCATE_HANDLE_BUFFER                        LocateHandleBuffer;
    EFI_LOCATE_PROTOCOL                             LocateProtocol;
    EFI_INSTALL_MULTIPLE_PROTOCOL_INTERFACES        InstallMultipleProtocolInterfaces;
    EFI_UNINSTALL_MULTIPLE_PROTOCOL_INTERFACES      UninstallMultipleProtocolInterfaces;
    EFI_CALCULATE_CRC32                             CalculateCrc32;
    EFI_COPY_MEM                                    CopyMem;
    EFI_SET_MEM                                     SetMem;
    EFI_CREATE_EVENT_EX                             CreateEventEx;
}EFI_BOOT_SERVICES;


// Static Verifications:

_Static_assert(sizeof(VOID *) == 8, "Pointers must be 64 bits");
_Static_assert(sizeof(EFI_TABLE_HEADER) == 24, "Invalid EFI_TABLE_HEADER size");
_Static_assert(sizeof(EFI_BOOT_SERVICES) == 376, "Invalid EFI_BOOT_SERVICES size"); // Catastrophic
#define EFI_ASSERT_BOOT_OFFSET(Field, Expected) _Static_assert(offsetof(EFI_BOOT_SERVICES, Field) == Expected, "Invalid EFI_BOOT_SERVICES offset from member: " #Field)

EFI_ASSERT_BOOT_OFFSET(Hdr, 0);
EFI_ASSERT_BOOT_OFFSET(RaiseTPL, 24);
EFI_ASSERT_BOOT_OFFSET(RestoreTPL, 32);
EFI_ASSERT_BOOT_OFFSET(AllocatePages, 40);
EFI_ASSERT_BOOT_OFFSET(FreePages, 48);
EFI_ASSERT_BOOT_OFFSET(GetMemoryMap, 56);
EFI_ASSERT_BOOT_OFFSET(AllocatePool, 64);
EFI_ASSERT_BOOT_OFFSET(FreePool, 72);
EFI_ASSERT_BOOT_OFFSET(CreateEvent, 80);
EFI_ASSERT_BOOT_OFFSET(SetTimer, 88);
EFI_ASSERT_BOOT_OFFSET(WaitForEvent, 96);
EFI_ASSERT_BOOT_OFFSET(SignalEvent, 104);
EFI_ASSERT_BOOT_OFFSET(CloseEvent, 112);
EFI_ASSERT_BOOT_OFFSET(CheckEvent, 120);
EFI_ASSERT_BOOT_OFFSET(InstallProtocolInterface, 128);
EFI_ASSERT_BOOT_OFFSET(ReinstallProtocolInterface, 136);
EFI_ASSERT_BOOT_OFFSET(UninstallProtocolInterface, 144);
EFI_ASSERT_BOOT_OFFSET(HandleProtocol, 152);
EFI_ASSERT_BOOT_OFFSET(Reserved, 160);
EFI_ASSERT_BOOT_OFFSET(RegisterProtocolNotify, 168);
EFI_ASSERT_BOOT_OFFSET(LocateHandle, 176);
EFI_ASSERT_BOOT_OFFSET(LocateDevicePath, 184);
EFI_ASSERT_BOOT_OFFSET(InstallConfigurationTable, 192);
EFI_ASSERT_BOOT_OFFSET(LoadImage, 200);
EFI_ASSERT_BOOT_OFFSET(StartImage, 208);
EFI_ASSERT_BOOT_OFFSET(Exit, 216);
EFI_ASSERT_BOOT_OFFSET(UnloadImage, 224);
EFI_ASSERT_BOOT_OFFSET(ExitBootServices, 232);
EFI_ASSERT_BOOT_OFFSET(GetNextMonotonicCount, 240);
EFI_ASSERT_BOOT_OFFSET(Stall, 248);
EFI_ASSERT_BOOT_OFFSET(SetWatchdogTimer, 256);
EFI_ASSERT_BOOT_OFFSET(ConnectController, 264);
EFI_ASSERT_BOOT_OFFSET(DisconnectController, 272);
EFI_ASSERT_BOOT_OFFSET(OpenProtocol, 280);
EFI_ASSERT_BOOT_OFFSET(CloseProtocol, 288);
EFI_ASSERT_BOOT_OFFSET(OpenProtocolInformation, 296);
EFI_ASSERT_BOOT_OFFSET(ProtocolsPerHandle, 304);
EFI_ASSERT_BOOT_OFFSET(LocateHandleBuffer, 312);
EFI_ASSERT_BOOT_OFFSET(LocateProtocol, 320);
EFI_ASSERT_BOOT_OFFSET(InstallMultipleProtocolInterfaces, 328);
EFI_ASSERT_BOOT_OFFSET(UninstallMultipleProtocolInterfaces, 336);
EFI_ASSERT_BOOT_OFFSET(CalculateCrc32, 344);
EFI_ASSERT_BOOT_OFFSET(CopyMem, 352);
EFI_ASSERT_BOOT_OFFSET(SetMem, 360);
EFI_ASSERT_BOOT_OFFSET(CreateEventEx, 368);

typedef struct {
    EFI_TABLE_HEADER                    Hdr; 

    //Time Services

    EFI_GET_TIME                        GetTime;
    EFI_SET_TIME                        SetTime;
    EFI_GET_WAKEUP_TIME                 GetWakeupTime;
    EFI_SET_WAKEUP_TIME                 SetWakeupTime;

    //Virtual Memory Services

    EFI_SET_VIRTUAL_ADDRESS_MAP         SetVirtualAddressMap;
    EFI_CONVERT_POINTER                 ConvertPointer;

    //Variable Services

    EFI_GET_VARIABLE                    GetVariable;
    EFI_GET_NEXT_VARIABLE_NAME          GetNextVariableName;
    EFI_SET_VARIABLE                    SetVariable;

    //Miscelaneous Services

    EFI_GET_NEXT_HIGH_MONO_COUNT        GetNextHighMonotonicCount;
    EFI_RESET_SYSTEM                    ResetSystem;

    //UEFI 2.0 Capsule Services

    EFI_UPDATE_CAPSULE                  UpdateCapsule;
    EFI_QUERY_CAPSULE_CAPABILITIES      QueryCapsuleCapabilities;

    //Miscellaneous 2.0 Services

    EFI_QUERY_VARIABLE_INFO             QueryVariableInfo;
} EFI_RUNTIME_SERVICES;

_Static_assert(sizeof(EFI_RUNTIME_SERVICES) == 136, "Invalid EFI_RUNTIME_SERVICES size");

#define EFI_ASSERT_RUNTIME_OFFSET(Field, Expected) _Static_assert(offsetof(EFI_RUNTIME_SERVICES, Field) == Expected, "Invalid EFI_RUNTIME_SERVICES offset from member: " #Field)

EFI_ASSERT_RUNTIME_OFFSET(Hdr, 0);
EFI_ASSERT_RUNTIME_OFFSET(GetTime, 24);
EFI_ASSERT_RUNTIME_OFFSET(SetTime, 32);
EFI_ASSERT_RUNTIME_OFFSET(GetWakeupTime, 40);
EFI_ASSERT_RUNTIME_OFFSET(SetWakeupTime, 48);
EFI_ASSERT_RUNTIME_OFFSET(SetVirtualAddressMap, 56);
EFI_ASSERT_RUNTIME_OFFSET(ConvertPointer, 64);
EFI_ASSERT_RUNTIME_OFFSET(GetVariable, 72);
EFI_ASSERT_RUNTIME_OFFSET(GetNextVariableName, 80);
EFI_ASSERT_RUNTIME_OFFSET(SetVariable, 88);
EFI_ASSERT_RUNTIME_OFFSET(GetNextHighMonotonicCount, 96);
EFI_ASSERT_RUNTIME_OFFSET(ResetSystem, 104);
EFI_ASSERT_RUNTIME_OFFSET(UpdateCapsule, 112);
EFI_ASSERT_RUNTIME_OFFSET(QueryCapsuleCapabilities, 120);
EFI_ASSERT_RUNTIME_OFFSET(QueryVariableInfo, 128);

typedef struct {
    EFI_TABLE_HEADER                    Hdr;
    CHAR16                              *FirmwareVendor;
    UINT32                              FirmwareRevision;
    EFI_HANDLE                          ConsoleInHandle;
    EFI_SIMPLE_TEXT_INPUT_PROTOCOL      *ConIn;
    EFI_HANDLE                          ConsoleOutHandle;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL     *ConOut; 
    EFI_HANDLE                          StandardErrorHandle;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL     *StdErr;            
    EFI_RUNTIME_SERVICES                *RuntimeServices;   
    EFI_BOOT_SERVICES                   *BootServices;
    UINTN                               NumberOfTableEntries;
    EFI_CONFIGURATION_TABLE             *ConfigurationTable;
}EFI_SYSTEM_TABLE;

_Static_assert(sizeof(EFI_SYSTEM_TABLE) == 120, "Invalid EFI_SYSTEM_TABLE size");
#define EFI_ASSERT_SYSTEM_OFFSET(Field, Expected) _Static_assert(offsetof(EFI_SYSTEM_TABLE, Field) == Expected, "Invalid EFI_SYSTEM_TABLE offset: " #Field)

EFI_ASSERT_SYSTEM_OFFSET(Hdr, 0);
EFI_ASSERT_SYSTEM_OFFSET(FirmwareVendor, 24);
EFI_ASSERT_SYSTEM_OFFSET(FirmwareRevision, 32);
EFI_ASSERT_SYSTEM_OFFSET(ConsoleInHandle, 40);
EFI_ASSERT_SYSTEM_OFFSET(ConIn, 48);
EFI_ASSERT_SYSTEM_OFFSET(ConsoleOutHandle, 56);
EFI_ASSERT_SYSTEM_OFFSET(ConOut, 64);
EFI_ASSERT_SYSTEM_OFFSET(StandardErrorHandle, 72);
EFI_ASSERT_SYSTEM_OFFSET(StdErr, 80);
EFI_ASSERT_SYSTEM_OFFSET(RuntimeServices, 88);
EFI_ASSERT_SYSTEM_OFFSET(BootServices, 96);
EFI_ASSERT_SYSTEM_OFFSET(NumberOfTableEntries, 104);
EFI_ASSERT_SYSTEM_OFFSET(ConfigurationTable, 112);

#define EFI_BOOT_SERVICES_SIGNATURE     0x56524553544F4F42
#define EFI_SYSTEM_TABLE_SIGNATURE      0x5453595320494249
#define EFI_RUNTIME_SERVICES_SIGNATURE  0x56524553544e5552

#define EFI_SYSTEM_TABLE_REVISION  ((2<<16) | (100))

#define EFI_SPECIFICATION_VERSION       EFI_SYSTEM_TABLE_REVISION
#define EFI_BOOT_SERVICES_REVISION      EFI_SPECIFICATION_VERSION
#define EFI_RUNTIME_SERVICES_REVISION   EFI_SPECIFICATION_VERSION

typedef EFI_STATUS (EFIAPI *EFI_IMAGE_ENTRY_POINT) (
    EFI_HANDLE              ImageHandle,
    EFI_SYSTEM_TABLE        *SystemTable
);

#endif