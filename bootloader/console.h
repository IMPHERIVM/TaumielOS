//Version: Pre-Alpha 0.0.0.2
#ifndef BOOT_CONSOLE_FLAG
#define BOOT_CONSOLE_FLAG
#include "boot.h"


/*
Diagnóstico de Warnings o Errores,
Toma información como el StatusCode, El Archivo de
donde recibe el Code, la Función que lo retorna y
la Línea de código involucrada (o líneas).
*/

typedef struct {
    EFI_STATUS          CodeStatus;                     // Código
    const CHAR8         *File;                          //__FILE__
    const CHAR8         *Function;                      //__func__
    UINTN               Line;                           //__LINE__
    const CHAR8         *Reason;
    //Possible Implementations: CpuId, TimeStamp, Channel ("ConOut"/"StdErr"/"Serial")
}TAU_DIAGNOSTIC;

const TAU_DIAGNOSTIC *TauGetDiagnostic(VOID);
VOID TauClearDiagnostic(VOID);

EFI_STATUS TauInit(
    EFI_SYSTEM_TABLE *SystemTable
);

EFI_STATUS TauPrint(
    CHAR16      *String
);

EFI_STATUS TauWPrint(
    EFI_STATUS  WarningCode,
    CHAR16      *Message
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
