//Version: Pre-Alpha 0.0.0.1
#ifndef BOOT_CONSOLE_FLAG
#define BOOT_CONSOLE_FLAG
#include "boot.h"


VOID *TauInit(
    EFI_SYSTEM_TABLE *SystemTable
);

EFI_STATUS TauPrint(
    CHAR16      *String
);
EFI_STATUS TauPrintError(
    EFI_STATUS  ErrorCode,
    CHAR16      *Message
);
EFI_STATUS TauPrintStatus(
    EFI_STATUS  StatusCode
);
EFI_STATUS TauClearScreen(VOID);
EFI_STATUS TauReadKey(EFI_INPUT_KEY *Key);
#endif
