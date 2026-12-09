// Version: Pre-Alpha 0.0.1.0
#include "boot.h"
#include "console.h"
#include <stdarg.h>


//
// Diagnostic Section
//

/*  
The main boot.c file operates the TConInit() function, then the TauCin and TauCout pointers initializes,
In case of one of them (or both) were still nullptr, The TConInit() function does not initializes due to no
function calling or due to some Internal Error with the Firmware or the Output/Input Device. 
*/

static EFI_SIMPLE_TEXT_INPUT_PROTOCOL *TauCin = NULL;
static EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *TauCout = NULL;
static TAU_DIAGNOSTIC TauLastDiag = { EFI_SUCCESS, NULL, NULL, 0, NULL};

static CHAR16 TauPrintBuffer[TAU_PRINT_BUFFER_CAPACITY];

static VOID TauRecordDiag(EFI_STATUS CodeStatus, const CHAR8 *File, const CHAR8 *Func, UINTN Line, const CHAR8 *Reason) {
    TauLastDiag.CodeStatus  = CodeStatus;
    TauLastDiag.File        = File;
    TauLastDiag.Function    = Func;
    TauLastDiag.Line        = Line;
    TauLastDiag.Reason      = Reason;
}

const TAU_DIAGNOSTIC *TauGetDiagnostic(VOID) {
    return &TauLastDiag;
}

VOID TauClearDiagnostic(VOID) {
    TauLastDiag.CodeStatus  = EFI_SUCCESS;
    TauLastDiag.File        = NULL;
    TauLastDiag.Function    = NULL;
    TauLastDiag.Line        = 0;
    TauLastDiag.Reason      = NULL;
}





//
// Internal Functions
//


//Convierte un StatusCode en su versión en texto Unicode
static const CHAR16 *StatusToString(EFI_STATUS Status) {
    switch (Status) {
        case EFI_SUCCESS:                   {return u"EFI_SUCCESS";}
        //UEFI Errors
        case EFI_LOAD_ERROR:                {return u"EFI_LOAD_ERROR";}
        case EFI_INVALID_PARAMETER:         {return u"EFI_INVALID_PARAMETER";}
        case EFI_UNSUPPORTED:               {return u"EFI_UNSUPPORTED";}
        case EFI_BAD_BUFFER_SIZE:           {return u"EFI_BAD_BUFFER_SIZE";}
        case EFI_BUFFER_TOO_SMALL:          {return u"EFI_BUFFER_TOO_SMALL";}
        case EFI_NOT_READY:                 {return u"EFI_NOT_READY";}
        case EFI_DEVICE_ERROR:              {return u"EFI_DEVICE_ERROR";}
        case EFI_WRITE_PROTECTED:           {return u"EFI_WRITE_PROTECTED";}
        case EFI_OUT_OF_RESOURCES:          {return u"EFI_OUT_OF_RESOURCES";}
        case EFI_VOLUME_CORRUPTED:          {return u"EFI_VOLUME_CORRUPTED";}
        case EFI_VOLUME_FULL:               {return u"EFI_VOLUME_FULL";}
        case EFI_NO_MEDIA:                  {return u"EFI_NO_MEDIA";} 
        case EFI_MEDIA_CHANGED:             {return u"EFI_MEDIA_CHANGED";}
        case EFI_NOT_FOUND:                 {return u"EFI_NOT_FOUND";}
        case EFI_ACCESS_DENIED:             {return u"EFI_ACCESS_DENIED";}
        case EFI_NO_RESPONSE:               {return u"EFI_NO_RESPONSE";}
        case EFI_NO_MAPPING:                {return u"EFI_NO_MAPPING";}
        case EFI_TIMEOUT:                   {return u"EFI_TIMEOUT";}
        case EFI_NOT_STARTED:               {return u"EFI_NOT_STARTED";}
        case EFI_ALREADY_STARTED:           {return u"EFI_ALREADY_STARTED";}
        case EFI_ABORTED:                   {return u"EFI_ABORTED";}
        case EFI_ICMP_ERROR:                {return u"EFI_ICMP_ERROR";}
        case EFI_TFTP_ERROR:                {return u"EFI_TFTP_ERROR";}
        case EFI_PROTOCOL_ERROR:            {return u"EFI_PROTOCOL_ERROR";}
        case EFI_INCOMPATIBLE_VERSION:      {return u"EFI_INCOMPATIBLE_VERSION";}
        case EFI_SECURITY_VIOLATION:        {return u"EFI_SECURITY_VIOLATION";}
        case EFI_CRC_ERROR:                 {return u"EFI_CRC_ERROR";}
        case EFI_END_OF_MEDIA:              {return u"EFI_END_OF_MEDIA";}
        case EFI_END_OF_FILE:               {return u"EFI_END_OF_FILE";}
        case EFI_INVALID_LANGUAGE:          {return u"EFI_INVALID_LANGUAGE";}
        case EFI_COMPROMISED_DATA:          {return u"EFI_COMPROMISED_DATA";}
        case EFI_IP_ADDRESS_CONFLICT:       {return u"EFI_IP_ADDRESS_CONFLICT";}
        case EFI_HTTP_ERROR:                {return u"EFI_HTTP_ERROR";}
        
        //UEFI Warnings
        case EFI_WARN_UNKNOWN_GLYPH:        {return u"EFI_WARN_UNKNOWN_GLYPH";}
        case EFI_WARN_DELETE_FAILURE:       {return u"EFI_WARN_DELETE_FAILURE";}
        case EFI_WARN_WRITE_FAILURE:        {return u"EFI_WARN_WRITE_FAILURE";}
        case EFI_WARN_BUFFER_TOO_SMALL:     {return u"EFI_WARN_BUFFER_TOO_SMALL";}
        case EFI_WARN_STALE_DATA:           {return u"EFI_WARN_STALE_DATA";}
        case EFI_WARN_FILE_SYSTEM:          {return u"EFI_WARN_FILE_SYSTEM";}
        case EFI_WARN_RESET_REQUIRED:       {return u"EFI_WARN_RESET_REQUIRED";}

        //TaumielBase
        case TAU_CODE_BASE:                 {return u"TAU_CODE_BASE";}

        //Taumiel Custom Errors
        case EFI_NOT_IMPLEMENTED:           {return u"EFI_NOT_IMPLEMENTED";}

        //Taumiel CustomWarnings
        case EFI_WARN_NULL_POINTER:         {return u"EFI_WARN_NULL_POINTER";}
        case EFI_WARN_TESTER_UNAVAILABLE:   {return u"EFI_WARN_TESTER_UNAVAILABLE";}

        default:                            {return u"EFI_UNKNOWN";}
    }
}

static VOID TauFmtPut(TauFmtOut *O, CHAR16 Ch) {
    if (O->Cap > 0 && O->Pos < O->Cap - 1) {     // Revisa Pos dentro de O, y si su valor más uno es menor que el valor de Cap, entonces no ha terminado el string
        O->Buf[O->Pos] = Ch;
    }
    O->Pos++;
}

static VOID TauFmtStr(TauFmtOut *O, const CHAR16 *Str) {
    if (Str == NULL) Str = u"(null)";
    while (*Str != u'\0') {
        TauFmtPut(O, *Str);
        Str++;
    } 
}

static VOID TauFmtDec(TauFmtOut *O, UINT64 Value) {
    CHAR16 tmp[20];     // UINT64_MAX = 20 dígitos
    UINTN n = 0;

    do {
        tmp[n++] = u'0' + (CHAR16) (Value % 10);
        Value /= 10;
    } while (Value != 0);

    while (n > 0) {
        TauFmtPut(O, tmp[--n]);
    }
}

static VOID TauFmtHex(TauFmtOut *O, UINT64 Value, BOOLEAN upper, UINTN MinDigits) {
    static const CHAR16 Lwr[] = u"0123456789abcdef";
    static const CHAR16 Upr[] = u"0123456789ABCDEF";
    const CHAR16 *Digits = upper ? Upr : Lwr;

    CHAR16 tmp[16];
    UINTN n=0;

    do {
        tmp[n++] = Digits[Value & 0xF];
        Value >>= 4;
    } while (Value != 0);

    for (UINTN i = n; i < MinDigits; i++) {
        TauFmtPut(O, u'0');
    }
    while (n > 0) {
        TauFmtPut(O, tmp[--n]);
    }
}

static VOID TauFmtSigned(TauFmtOut *O, INT64 Value) {
    if (Value < 0) {
        TauFmtPut(O, u'-');
        UINT64 Mag = (UINT64)(-(Value + 1)) + 1;
        TauFmtDec(O, Mag);
    }
    else {
        TauFmtDec(O, (UINT64)Value);
    }
}

static VOID TauFmtStatus(TauFmtOut *O, EFI_STATUS Status) {
    TauFmtStr(O, StatusToString(Status));
    TauFmtStr(O, u" (0x");
    TauFmtHex(O, (UINTN)Status, TRUE, sizeof(UINTN) * 2);
    TauFmtPut(O, u')');
}

static EFI_STATUS TauVPrint(const CHAR16 *Format, va_list Args) {
    if (TauCout == NULL) {
        TauRecordDiag(EFI_NOT_READY, __FILE__, __func__, __LINE__, "NotReady (Error): Console not initialized");
        return EFI_NOT_READY;
    }

    if (TauCout->OutputString == NULL) {
        TauRecordDiag(EFI_UNSUPPORTED, __FILE__, __func__, __LINE__, "Unsupported (Error): OutputString protocol is unavailable");
        return EFI_UNSUPPORTED;
    }

    BOOLEAN WasNull = (Format == NULL);

    CHAR16 *String = TauPrintBuffer;

    UINTN Length = TauVsnprintf(TauPrintBuffer, TAU_PRINT_BUFFER_CAPACITY, Format, Args);

    // Checking whether TestString is available.
    BOOLEAN TesterAvailable = (TauCout->TestString != NULL);

    if (TesterAvailable) {
        EFI_STATUS TestStatus = TauTestString(String);

        // TestString is advisory: OutputString is still attempted.
        if (TestStatus != EFI_SUCCESS) {
            TauRecordDiag(TestStatus, __FILE__, __func__, __LINE__, "TestString could not fully validate the output string");
        }
    }

    // Executing OutputString.
    EFI_STATUS Status = TauCout->OutputString(TauCout, String);

    if (EFI_ERROR(Status)) {
        TauRecordDiag(Status, __FILE__, __func__, __LINE__, "Error returned by OutputString");
        return Status;
    }

    // Buffer truncation.
    if (Length >= TAU_PRINT_BUFFER_CAPACITY) {
        TauRecordDiag(EFI_WARN_BUFFER_TOO_SMALL, __FILE__, __func__, __LINE__, "The output string was truncated because the buffer was too small");
        return EFI_WARN_BUFFER_TOO_SMALL;
    }

    // Firmware could not render some characters.
    if (Status == EFI_WARN_UNKNOWN_GLYPH) {
        TauRecordDiag(EFI_WARN_UNKNOWN_GLYPH, __FILE__, __func__, __LINE__, "Some characters could not be rendered");
        return EFI_WARN_UNKNOWN_GLYPH;
    }

    if (EFI_WARNING(Status)) {
        TauRecordDiag( Status, __FILE__, __func__, __LINE__, "Warning returned by OutputString");
        return Status;
    }

    if (WasNull) {
        TauRecordDiag(EFI_WARN_NULL_POINTER, __FILE__, __func__, __LINE__, "TauVPrint received a NULL format pointer");
        return EFI_WARN_NULL_POINTER;
    }

    if (!TesterAvailable) {
        TauRecordDiag(EFI_WARN_TESTER_UNAVAILABLE, __FILE__, __func__, __LINE__, "TestString protocol is actually unavailable");
        return EFI_WARN_TESTER_UNAVAILABLE;
    }

    return EFI_SUCCESS;
}


//
//Initializer
//

EFI_STATUS TConInit(EFI_SYSTEM_TABLE *SystemTable) {
    if (SystemTable == NULL) {
        TauRecordDiag(EFI_NOT_READY, __FILE__, __func__, __LINE__, "Console not initialized.");
        return EFI_NOT_READY;
    }
    if (SystemTable->ConOut == NULL || SystemTable->ConIn == NULL) {
        return EFI_UNSUPPORTED;
    }
    if (SystemTable->ConOut->OutputString == NULL || 
        SystemTable->ConOut->ClearScreen == NULL  ||
        SystemTable->ConIn->ReadKeyStroke == NULL){
            return EFI_UNSUPPORTED;
    }
    TauCout = SystemTable->ConOut;
    TauCin = SystemTable->ConIn;

    /*
    To Be Extra Cautious, we check all the Output String services, with all the functions implemented by TauBoot.
    With that, we expect that the system is running properly and therefore we don't need to worry about returning
    error codes in the printing functions.
    If something in this stage is returning an error we return the following StatusCode, if this is a warning or 
    EFI_SUCCESS we simply return EFI_SUCCESS in TConInit, cause the possible warnings does not affect the general
    functionalities of the Printing Services.
    */

    EFI_STATUS Status = TauPrint(u"Checking string services...%u%d%r%x%X%c%s%%\r\n", (UINTN)(32), -2, EFI_NOT_IMPLEMENTED,(UINTN)EFI_BLUE, (UINTN)EFI_GREEN, u'h', u"Hola");
    if (Status != EFI_SUCCESS && !EFI_WARNING(Status)) {
        TauCin = NULL;
        TauCout = NULL;
        return Status;
    }
    Status = TauPrintEx(EFI_BLUE, u"Checking Colored string output\r\n");
    if (Status != EFI_SUCCESS && !EFI_WARNING(Status)) {
        TauCin = NULL;
        TauCout = NULL;
        return Status;
    }
    Status = TauPrintError(EFI_INVALID_PARAMETER, u"Checking Error printing\r\n");
    if (Status != EFI_SUCCESS && !EFI_WARNING(Status)) {
        TauCin = NULL;
        TauCout = NULL;
        return Status;
    }
    Status = TauWPrint(EFI_WARN_NULL_POINTER, u"Checking Warnings printing\r\n");
    if (Status != EFI_SUCCESS && !EFI_WARNING(Status)) {
        TauCin = NULL;
        TauCout = NULL;
        return Status;
    }
    Status = TauPrintStatus(EFI_SUCCESS, u"Checking StatusCode Printing\r\n");
    if (Status != EFI_SUCCESS && !EFI_WARNING(Status)) {
        TauCin = NULL;
        TauCout = NULL;
        return Status;
    }
    Status = TauClearScreen(); // Checking the final Protocol and cleaning the screen.
    if (Status != EFI_SUCCESS && !EFI_WARNING(Status)) {
        TauCin = NULL;
        TauCout = NULL;
        return Status;
    }
    return EFI_SUCCESS;
}



//
// Auxiliar Functions
//


UINTN StrLen(const CHAR16 *String) {
    if (String == NULL) return 0;
    UINTN len = 0;
    while (String[len] != u'\0') len++;
    return len;
}

UINTN TauVsnprintf(CHAR16 *Out, UINTN Cap, const CHAR16 *Fmt, va_list ap) {
    if (Out != NULL && Cap > 0) {
        Out[0] = u'\0';
    }

    if (Fmt == NULL || (Cap > 0 && Out == NULL)) {
        return 0;
    }

    TauFmtOut O = {
        .Buf = Out,
        .Cap = Cap,
        .Pos = 0
    };

    // Creamos una lista nueva de argumentos, para no modificar el valor de entrada
    
    va_list args;
    va_copy(args, ap);

    while (*Fmt != u'\0') {
        if (*Fmt != u'%') {
            TauFmtPut(&O, *Fmt++);
            continue;
        }

        Fmt++;

        // Format Specifier
        if(*Fmt == u'\0') {
            TauFmtPut(&O, u'%');
            break;
        }
        CHAR16 Spec = *Fmt++;

        switch (Spec) {
            case u'%': {
                TauFmtPut(&O, u'%');
                break;
            }
            case u'c': {
                int Character = va_arg(args, int);
                TauFmtPut(&O, (CHAR16)Character);
                break;
            }
            case u'd': {
                INT32 Value = va_arg(args, INT32);
                TauFmtSigned(&O, (INTN)Value);
                break;
            }
            case u's': {
                CHAR16 *String = va_arg(args, CHAR16 *);
                TauFmtStr(&O, String);
                break;
            }
            case u'x': {
                UINTN Value = va_arg(args, UINTN);
                TauFmtHex(&O, Value, FALSE, 0);
                break;
            }
            case u'X': {
                UINTN Value = va_arg(args, UINTN);
                TauFmtHex(&O, Value, TRUE, 0);
                break;
            }
            case u'r': { // UEFI
                EFI_STATUS Status = va_arg(args, EFI_STATUS);
                TauFmtStatus(&O, Status);
                break;
            }
            case u'u': {
                UINTN Value = va_arg(args, UINTN);
                TauFmtDec(&O, Value);
                break;
            }
            default: {
                // En caso de un Especificador no soportado (Unsupported Specifier), lo preserva de forma literal
                TauFmtPut(&O, u'%');
                TauFmtPut(&O, Spec);
            }
        }
    }

    if (Cap > 0) {
        UINTN TermPos = (O.Pos < Cap) ? O.Pos : Cap -1;
        Out[TermPos] = u'\0';
    }
    va_end(args);

    return O.Pos;
}


 
// 
// Public Functions
//

// Test Function

EFI_STATUS TauTestString(CHAR16 *String) {
    if (TauCout == NULL) {
        TauRecordDiag(EFI_NOT_READY, __FILE__, __func__, __LINE__, "NotReady (Error): Console not initialized");
        return EFI_NOT_READY;
    }

    if (String == NULL) {
        TauRecordDiag(EFI_INVALID_PARAMETER, __FILE__, __func__, __LINE__, "InvalidParameter(Error): TauTestString() requires a valid string pointer");
        return EFI_INVALID_PARAMETER;
    }

    if (TauCout->TestString == NULL) {
        TauRecordDiag(EFI_UNSUPPORTED, __FILE__, __func__, __LINE__, "Unsupported (Error): TestString protocol is actually unavailable");
        return EFI_UNSUPPORTED;
    }

    EFI_STATUS Status = TauCout->TestString(TauCout, String);

    if (Status == EFI_UNSUPPORTED) {
        TauRecordDiag(EFI_UNSUPPORTED, __FILE__, __func__, __LINE__, "Unsupported (Error): Some of the Characters in the string cannot be rendered by one or more of the output devices");
        return EFI_UNSUPPORTED;
    }

    if (EFI_ERROR(Status)) {
        TauRecordDiag(Status, __FILE__, __func__, __LINE__, "Unknown Error due to TestString");
        return Status;
    }
    if (EFI_WARNING(Status)) {
        TauRecordDiag(Status, __FILE__, __func__, __LINE__, "Unknown Warning due to TestString");
        return Status;
    }

    return EFI_SUCCESS;
}



//Information Functions

EFI_STATUS TQueryMode(UINTN ModeNumber, UINTN *Column, UINTN *Row) {
    if (TauCout == NULL) {
        TauRecordDiag(EFI_NOT_READY, __FILE__, __func__, __LINE__, "NotReady (Error): Console not initialized");
        return EFI_NOT_READY;
    }

    if (TauCout->QueryMode == NULL) {
        TauRecordDiag(EFI_UNSUPPORTED, __FILE__, __func__, __LINE__, "Unsupported (Error): QueryMode protocol is actually unavailable");
        return EFI_UNSUPPORTED;
    }

    if (Column == NULL || Row == NULL) {
        TauRecordDiag(EFI_INVALID_PARAMETER, __FILE__, __func__, __LINE__, "InvalidParameter (Error): TQueryMode() requires valid Column and Row pointers");
        return EFI_INVALID_PARAMETER;
    }

    EFI_STATUS Status = TauCout->QueryMode(TauCout, ModeNumber, Column, Row);

    if (Status == EFI_DEVICE_ERROR) {
        TauRecordDiag(EFI_DEVICE_ERROR, __FILE__, __func__, __LINE__, "DeviceError (Error): The device could'nt complete the request");
        return EFI_DEVICE_ERROR;
    }
    
    if (Status == EFI_UNSUPPORTED) {
        TauRecordDiag(EFI_UNSUPPORTED, __FILE__, __func__, __LINE__, "Unsupported (Error): The Mode Number was not a valid one");
        TauPrint(u"Unsupported (Error): The Mode Number was not a valid one (%X)", ModeNumber);
        return EFI_UNSUPPORTED;
    }

    if (EFI_ERROR(Status)) {
        TauRecordDiag(Status, __FILE__, __func__, __LINE__, "Unknown Error due to QueryMode");
        return Status;
    }
    if (EFI_WARNING(Status)) {
        TauRecordDiag(Status, __FILE__, __func__, __LINE__, "Unknown Warning due to QueryMode");
        return Status;
    }

    return EFI_SUCCESS;
}


//
// Print Functions
//

EFI_STATUS TauPrint(const CHAR16 *Format, ...){
    va_list args;

    va_start(args, Format);

    EFI_STATUS Status = TauVPrint(Format, args);

    va_end(args);
    
    return Status;
}



EFI_STATUS TauWPrint(EFI_STATUS WarningCode, CHAR16 *Message) {
    if (TauCout == NULL) {
        TauRecordDiag(EFI_NOT_READY, __FILE__, __func__, __LINE__, "NotReady (Error): Console not Initialized");
        return EFI_NOT_READY;
    }

    // In case of receiving an Invalid WarningCode, or the StatusCode is an ErrorCode or EFI_SUCCESS, we return EFI_INVALID_PARAMETER, for incompatibility reasons
    if (EFI_ERROR(WarningCode) || !EFI_WARNING(WarningCode)) {
        TauRecordDiag(EFI_INVALID_PARAMETER, __FILE__, __func__, __LINE__, "InvalidParameter (Error): TauWPrint() expected a WarningCode.");
        return EFI_INVALID_PARAMETER;
    }
    UINTN Color = EFI_TEXT_ATTR(EFI_RED, EFI_YELLOW);
    TauPrint(u"\n[");
    TauPrintEx(Color, u"WARNING");
    TauPrint(u"] ");
    if (Message == NULL) {
        return TauPrint(u"Warning! (%r)", WarningCode);
    }
    return TauPrint(u"Warning! (%r): %s", WarningCode, Message);
}

EFI_STATUS TauPrintError(EFI_STATUS ErrorCode, CHAR16 *Message) {
    if (TauCout == NULL) return EFI_NOT_READY;
    if (EFI_WARNING(ErrorCode) || !EFI_ERROR(ErrorCode)) {
        TauRecordDiag(EFI_INVALID_PARAMETER, __FILE__, __func__, __LINE__, "InvalidParameter (Error): TauPrintError() expected an ErrorCode.");
        return EFI_INVALID_PARAMETER;
    }
    UINTN Color = EFI_TEXT_ATTR(EFI_RED, EFI_BLACK);
    TauPrint(u"\n[");
    TauPrintEx(Color, u"Error");
    TauPrint(u"] ");
    if (Message == NULL) {
        return TauPrint(u"%r", ErrorCode);
    }
    return TauPrint(u"%r: %s", ErrorCode, Message);
}

EFI_STATUS TauPrintStatus(EFI_STATUS StatusCode, CHAR16 *Message) {
    if (TauCout == NULL) return EFI_NOT_READY;
    if (Message == NULL) return TauPrint(u"Status Code : %r", StatusCode);
    return TauPrint(u"Status Code (%r): %s", StatusCode, Message);
}

// *** Adtional Print Functions

EFI_STATUS TauPrintEx(UINTN Attribute, const CHAR16 *Format, ...) {
    if (TauCout == NULL) {
        TauRecordDiag(EFI_NOT_READY, __FILE__, __func__, __LINE__, "NotReady (Error): Console not initialized");
        return EFI_NOT_READY;
    }
    if (TauCout->Mode == NULL) {
        TauRecordDiag(EFI_UNSUPPORTED, __FILE__, __func__, __LINE__, "Unsupported (Error): TextMode is actually unavailable");
        return EFI_UNSUPPORTED;
    } 
    // Saving the current Attribute Mode
    INT32 CurrentAttr = TauCout->Mode->Attribute;
    
    // Set the Attribute into the new value
    EFI_STATUS AttributeStatus = TauSetAttr(Attribute);

    if (EFI_ERROR(AttributeStatus) || EFI_WARNING(AttributeStatus)) {
        return AttributeStatus;
    } 

    //Printing the message
    va_list args;
    va_start(args, Format);
    EFI_STATUS Status = TauVPrint(Format, args);
    va_end(args);

    // Retrieving the Previous Attribute Mode
    AttributeStatus = TauSetAttr((UINTN)CurrentAttr);

    if (EFI_ERROR(Status)) {    
        return Status;
    }
    if (EFI_ERROR(AttributeStatus)) {
        return AttributeStatus;
    }

    if (EFI_WARNING(Status)) {
        return Status;
    }

    if (EFI_WARNING(AttributeStatus)) {
        return AttributeStatus;
    }

    return EFI_SUCCESS;
}



// Reset Functions

EFI_STATUS TauResetOut(BOOLEAN ExtendedVerification) {
    if (TauCout == NULL) {
        TauRecordDiag(EFI_NOT_READY, __FILE__, __func__, __LINE__, "NotReady (Error): Console not initialized");
        return EFI_NOT_READY;
    }
    if (TauCout->Reset == NULL) {
        TauRecordDiag(EFI_UNSUPPORTED, __FILE__, __func__, __LINE__, "Unsupported (Error): ResetOutput protocol is actually unavailable");
        return EFI_UNSUPPORTED;
    }
    EFI_STATUS Status = TauCout->Reset(TauCout, ExtendedVerification);

    if (Status == EFI_DEVICE_ERROR) {
        TauRecordDiag(EFI_DEVICE_ERROR, __FILE__, __func__, __LINE__, "DeviceError (Error): The Device is not functioning correctly and could not be reset");
        return EFI_DEVICE_ERROR;
    }

    if (EFI_ERROR(Status)) {
        TauRecordDiag(Status, __FILE__, __func__, __LINE__, "Unknown Error due to ResetOutput");
        return Status;
    }
    if (EFI_WARNING(Status)) {
        TauRecordDiag(Status, __FILE__, __func__, __LINE__, "Unknown Warning due to ResetOutput");
        return Status;
    }

    return EFI_SUCCESS;

}

EFI_STATUS TauResetIn(BOOLEAN ExtendedVerification) {
    if (TauCin == NULL) {
        TauRecordDiag(EFI_NOT_READY, __FILE__, __func__, __LINE__, "NotReady (Error): Console not initialized");
        return EFI_NOT_READY;
    }
    if (TauCin->Reset == NULL) {
        TauRecordDiag(EFI_UNSUPPORTED, __FILE__, __func__, __LINE__, "Unsupported (Error): ResetInput protocol is actually unavailable");
        return EFI_UNSUPPORTED;
    }

    EFI_STATUS Status = TauCin->Reset(TauCin, ExtendedVerification);

    if (Status == EFI_DEVICE_ERROR) {
        TauRecordDiag(EFI_DEVICE_ERROR, __FILE__, __func__, __LINE__, "DeviceError (Error): The Device is not functioning correctly and could not be reset");
        return EFI_DEVICE_ERROR;
    }

    if (EFI_ERROR(Status)) {
        TauRecordDiag(Status, __FILE__, __func__, __LINE__, "Unknown Error due to ResetInput");
        return Status;
    }
    if (EFI_WARNING(Status)) {
        TauRecordDiag(Status, __FILE__, __func__, __LINE__, "Unknown Warning due to ResetInput");
        return Status;
    }

    return EFI_SUCCESS;
}


// Attribute & Setter Functions

EFI_STATUS TauSetAttr(UINTN Attribute) {
    if (TauCout == NULL) {
        TauRecordDiag(EFI_NOT_READY, __FILE__, __func__, __LINE__, "NotReady (Error): Console not initialized");
        return EFI_NOT_READY;
    }
    if (TauCout->SetAttribute == NULL) {
        TauRecordDiag(EFI_UNSUPPORTED, __FILE__, __func__, __LINE__, "Unsupported (Error): SetAttribute protocol is actually unavailable");
        return EFI_UNSUPPORTED;
    }

    if ((Attribute & ~(UINTN)0x7F) != 0) {
        TauRecordDiag(EFI_UNSUPPORTED, __FILE__, __func__, __LINE__, "Unsupported (Error): Invalid Text Attribute");
        TauPrint(u"Unsupported: %X is not a valid text attribute for TauSetAttr()", Attribute);
        return EFI_UNSUPPORTED;
    }

    EFI_STATUS Status = TauCout->SetAttribute(TauCout, Attribute);
    if (Status == EFI_DEVICE_ERROR) {
        TauRecordDiag(EFI_DEVICE_ERROR, __FILE__, __func__, __LINE__, "DeviceError (Error): The device could'nt complete the request");
        return EFI_DEVICE_ERROR;
    }
    if (EFI_ERROR(Status)) {
        TauRecordDiag(Status, __FILE__, __func__, __LINE__, "Unknown Error due to SetAttribute");
        return Status;
    }
    if (EFI_WARNING(Status)) {
        TauRecordDiag(Status, __FILE__, __func__, __LINE__, "Unknown Warning due to SetAttribute");
        return Status;
    }

    return EFI_SUCCESS;
}

EFI_STATUS TauSetMode(UINTN ModeNumber) {
    if (TauCout == NULL) {
        TauRecordDiag(EFI_NOT_READY, __FILE__, __func__, __LINE__, "NotReady (Error): Console not initialized");
        return EFI_NOT_READY;
    }

    if (TauCout->SetMode == NULL) {
        TauRecordDiag(EFI_UNSUPPORTED, __FILE__, __func__, __LINE__, "Unsupported (Error): SetMode protocol is actually unavailable");
        return EFI_UNSUPPORTED;
    }

    EFI_STATUS Status = TauCout->SetMode(TauCout, ModeNumber);

    if (Status == EFI_DEVICE_ERROR) {
        TauRecordDiag(EFI_DEVICE_ERROR, __FILE__, __func__, __LINE__, "DeviceError (Error): The device could'nt complete the request");
        return EFI_DEVICE_ERROR;
    }

    if (Status == EFI_UNSUPPORTED) {
        TauRecordDiag(EFI_UNSUPPORTED, __FILE__, __func__, __LINE__, "Unsupported (Error): The Mode Number was not valid");
        return EFI_UNSUPPORTED;
    }

    if (EFI_ERROR(Status)) {
        TauRecordDiag(Status, __FILE__, __func__, __LINE__, "Unknown Error due to SetMode");
        return Status;
    }

    if (EFI_WARNING(Status)) {
        TauRecordDiag(Status, __FILE__, __func__, __LINE__, "Unknown Warning due to SetMode");
        return Status;
    }



    return EFI_SUCCESS;
}

EFI_STATUS TauSetCursorPosition(UINTN Column, UINTN Row) {
    if (TauCout == NULL) {
        TauRecordDiag(EFI_NOT_READY, __FILE__, __func__, __LINE__, "NotReady (Error): Console not initialized");
        return EFI_NOT_READY;
    }

    if (TauCout->SetCursorPosition == NULL) {
        TauRecordDiag(EFI_UNSUPPORTED, __FILE__, __func__, __LINE__, "Unsupported (Error): SetCursorPosition protocol is actually unavailable");
        return EFI_UNSUPPORTED;
    }

    UINTN MaxColumn = 0;
    UINTN MaxRow = 0;


    //Checking if TauCout->Mode and TauCout->Mode->Mode are valid:
    if (TauCout->Mode == NULL) {
        TauRecordDiag(EFI_NOT_READY, __FILE__, __func__, __LINE__, "NotReady (Error): Console Mode Information is now unavailable");
        return EFI_NOT_READY;
    }

    if (TauCout->Mode->MaxMode    <= 0 ||
        TauCout->Mode->Mode       <  0 ||
        TauCout->Mode->Mode >= TauCout->Mode->MaxMode) {
        TauRecordDiag(EFI_UNSUPPORTED, __FILE__, __func__, __LINE__, "Unsupported (Error): The current console mode is invalid");
        return EFI_UNSUPPORTED;
    }


    UINTN ModeNumber = (UINTN)TauCout->Mode->Mode;

    EFI_STATUS QStatus = TQueryMode(ModeNumber, &MaxColumn, &MaxRow);
    if (EFI_ERROR(QStatus)) return QStatus;

    

    if (Column >= MaxColumn || Row >= MaxRow) {
        TauRecordDiag(EFI_UNSUPPORTED, __FILE__, __func__, __LINE__, "Unsupported (Error): The Column and Row Positions given points to an invalid state");
        TauPrint(u"Unsupported (Error): Received invalid cursor coordinates (%u; %u), when the console dimensions are (%u; %u)", Column, Row, MaxColumn, MaxRow);
        return EFI_UNSUPPORTED;
    }

    EFI_STATUS Status = TauCout->SetCursorPosition(TauCout, Column, Row);

    if (Status == EFI_DEVICE_ERROR) {
        TauRecordDiag(EFI_DEVICE_ERROR, __FILE__, __func__, __LINE__, "DeviceError (Error): The device could'nt complete the request");
        return EFI_DEVICE_ERROR;
    }

    if (Status == EFI_UNSUPPORTED) {
        TauRecordDiag(EFI_UNSUPPORTED, __FILE__, __func__, __LINE__, "Unsupported (Error): The cursor position in the current console mode is invalid");
        return EFI_UNSUPPORTED;
    }

    if (EFI_ERROR(Status)) {
        TauRecordDiag(Status, __FILE__, __func__, __LINE__, "Unknown Error due to SetCursorPosition");
        return Status;
    }
    if (EFI_WARNING(Status)) {
        TauRecordDiag(Status, __FILE__, __func__, __LINE__, "Unknown Warning due to SetCursorPosition");
        return Status;
    }

    return EFI_SUCCESS;
}

EFI_STATUS TauEnableCursor(BOOLEAN Visible) {
    if (TauCout == NULL) {
        TauRecordDiag(EFI_NOT_READY, __FILE__, __func__, __LINE__, "NotReady (Error): Console not initialized");
        return EFI_NOT_READY;
    }
    if (TauCout->EnableCursor == NULL) {
        TauRecordDiag(EFI_UNSUPPORTED, __FILE__, __func__, __LINE__, "Unsupported (Error): EnableCursor protocol is actually unavailable");
        return EFI_UNSUPPORTED;
    }
    EFI_STATUS Status =  TauCout->EnableCursor(TauCout, Visible);

    if (Status == EFI_UNSUPPORTED) {
        TauRecordDiag(EFI_UNSUPPORTED, __FILE__, __func__, __LINE__, "Unsupported (Error): The Device doesn't support visiblity control of the cursor");
        return EFI_UNSUPPORTED;
    }

    if (Status == EFI_DEVICE_ERROR) {
        TauRecordDiag(EFI_DEVICE_ERROR, __FILE__, __func__, __LINE__, "DeviceError (Error): The device could'nt complete the request or does not support charging the cursor visibility");
        return EFI_DEVICE_ERROR;
    }

    if (EFI_ERROR(Status)) {
        TauRecordDiag(Status, __FILE__, __func__, __LINE__, "Unknown Error due to EnableCursor");
        return Status;
    }
    if (EFI_WARNING(Status)) {
        TauRecordDiag(Status, __FILE__, __func__, __LINE__, "Unknown Warning due to EnableCursor");
        return Status;
    }

    return EFI_SUCCESS;
}

EFI_STATUS TauClearScreen(VOID) {
    if (TauCout == NULL) {
        TauRecordDiag(EFI_NOT_READY, __FILE__, __func__, __LINE__, "NotReady (Error): Console not initialized");
        return EFI_NOT_READY;
    }
    if (TauCout->ClearScreen == NULL) {
        TauRecordDiag(EFI_UNSUPPORTED, __FILE__, __func__, __LINE__, "Unsupported (Error): ClearScreen protocol is actually unavailable");
        return EFI_UNSUPPORTED;
    }
    EFI_STATUS Status = TauCout->ClearScreen(TauCout);
    if (Status == EFI_DEVICE_ERROR) {
        TauRecordDiag(EFI_DEVICE_ERROR, __FILE__, __func__, __LINE__, "DeviceError (Error): The Device had an error and could not complete the request");
        return EFI_DEVICE_ERROR;
    }
    if (Status == EFI_UNSUPPORTED) {
        TauRecordDiag(EFI_UNSUPPORTED, __FILE__, __func__, __LINE__, "Unsupported (Error): The output device is not in a valid text mode");
        return EFI_UNSUPPORTED;
    }
    if (EFI_ERROR(Status)) {
        TauRecordDiag(Status, __FILE__, __func__, __LINE__, "UnknownError: ClearScreen() returned an unknown ErrorCode");
        return Status;
    }
    if (EFI_WARNING(Status)) {
        TauRecordDiag(Status, __FILE__, __func__, __LINE__, "UnknownWarning: ClearScreen() returned an unknown WarningCode");
        return Status;
    }
    return EFI_SUCCESS;
}

EFI_STATUS TauReadKey(EFI_INPUT_KEY *Key) {
    if (Key == NULL) {
        TauRecordDiag(EFI_INVALID_PARAMETER, __FILE__, __func__, __LINE__, "InvalidParameter (Error): The TauReadKey() function expects an EFI_INPUT_KEY value, but a nullptr was given instead,");
        return EFI_INVALID_PARAMETER;
    }
    if (TauCin == NULL){
        TauRecordDiag(EFI_NOT_READY, __FILE__, __func__, __LINE__, "NotReady (Error): Console not initialized");
        return EFI_NOT_READY;
    }
    return TauCin->ReadKeyStroke(TauCin, Key);
}