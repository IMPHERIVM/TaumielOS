//Version: Pre-Alpha 0.0.0.6
#ifndef BOOT_CONSOLE_FLAG
#define BOOT_CONSOLE_FLAG
#include "boot.h"
#include <stdarg.h>

/*
Diagnóstico de Warnings o Errores,
Toma información como el StatusCode, El Archivo de
donde recibe el Code, la Función que lo retorna y
la Línea de código involucrada (o líneas).
*/


#define TAU_PRINT_BUFFER_CAPACITY 1024

//Diagnostic Stuffs

typedef struct {
    EFI_STATUS          CodeStatus;                     // Código
    const CHAR8         *File;                          //__FILE__
    const CHAR8         *Function;                      //__func__
    UINTN               Line;                           //__LINE__
    const CHAR8         *Reason;                        // A string specifying an error, a warning or something else
    //Possible Implementations: CpuId, TimeStamp, Channel ("ConOut"/"StdErr"/"Serial")
}TAU_DIAGNOSTIC;

const TAU_DIAGNOSTIC *TauGetDiagnostic(VOID);
VOID TauClearDiagnostic(VOID);



typedef struct {
    CHAR16      *Buf;
    UINTN       Cap;
    UINTN       Pos;
} TauFmtOut;

// Internal Functions

UINTN TauVsnprintf(
    CHAR16          *Out, 
    UINTN           Cap,
    const CHAR16    *Fmt,
    va_list         ap
);

UINTN StrLen(
    const CHAR16    *String
);


EFI_STATUS TConInit(
    EFI_SYSTEM_TABLE *SystemTable
);

// Test Function

EFI_STATUS TauTestString(
    CHAR16          *String
);


// Information Functions

EFI_STATUS TQueryMode(
    UINTN           ModeNumber,
    UINTN           *Columns,
    UINTN           *Rows
);

// Print Functions.

EFI_STATUS TauPrint(
    const CHAR16    *Format,
    ...
);

EFI_STATUS TauWPrint(
    EFI_STATUS      WarningCode,
    CHAR16          *Message
);

EFI_STATUS TauPrintError(
    EFI_STATUS      ErrorCode,
    CHAR16          *Message
);
EFI_STATUS TauPrintStatus(
    EFI_STATUS      StatusCode,
    CHAR16          *Message
);


// *** Adicial Print Functions

EFI_STATUS TauPrintEx(
    UINTN           Attribute,
    const CHAR16    *Format,
    ...   
);

// ***


// Reset Functions

EFI_STATUS TauResetOut(
    BOOLEAN     ExtendedVerification
);

EFI_STATUS TauResetIn(
    BOOLEAN     ExtendedVerification
);


// Attribute & Setter Functions

EFI_STATUS TauSetAttr(
    UINTN       Attribute
    
);

EFI_STATUS TauSetCursorPosition(
    UINTN       Column,
    UINTN       Row
);

EFI_STATUS TauSetMode(
    UINTN       ModeNumber
);

EFI_STATUS TauEnableCursor(
    BOOLEAN     Visible
);

EFI_STATUS TauClearScreen(VOID);
EFI_STATUS TauReadKey(EFI_INPUT_KEY *Key);
#endif
