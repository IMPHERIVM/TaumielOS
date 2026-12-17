//Version: Pre-Alpha 0.0.0.1
#ifndef TIME_FLAG
#define TIME_FLAG
#include "boot.h"



EFI_STATUS TRuntimeInit(
    EFI_RUNTIME_SERVICES        *RuntimeServices
);

EFI_STATUS TauGetVar(
    CHAR16                      *VariableName,
    EFI_GUID                    *VendorGuid,
    UINT32                      *Attributes,
    UINTN                       *DataSize,
    VOID                        *Data
);

EFI_STATUS TauGetNextVar(
    UINTN                       *VariableNameSize,
    CHAR16                      *VariableName,
    EFI_GUID                    *VendorGuid
);

EFI_STATUS TauGetTime(
    EFI_TIME                    *Time
);

EFI_STATUS TauGetTimeEx(
    EFI_TIME                    *Time,
    EFI_TIME_CAPABILITIES       *Capabilities
);

EFI_STATUS TauSetTime(
    EFI_TIME                    *Time
);


#endif