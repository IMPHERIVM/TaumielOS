// Version: Pre-Alpha 0.0.0.3
#include "boot.h"
#include "console.h"

// The main boot.c file operates the TauInit() function, then the TauCin and TauCout pointers initializes,
// In case of one of them (or both) were still nullptr, The TauInit() function does not initializes due to no
// function calling or due to some Internal Error with the Firmware or the Output/Input Device.
static EFI_SIMPLE_TEXT_INPUT_PROTOCOL *TauCin = NULL;
static EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *TauCout = NULL;
static TAU_DIAGNOSTIC TauLastDiag = { EFI_SUCCESS, NULL, NULL, 0, NULL};

static VOID TauRecordDiag(EFI_STATUS CodeStatus, const CHAR8 *File, const CHAR8 *Func, UINTN Line, const CHAR8 *Reason) {
    TauLastDiag.CodeStatus  = CodeStatus;
    TauLastDiag.File        = File;
    TauLastDiag.Func        = Func;
    TauLastDiag.Line        = Line;
    TauLastDiag.Reason      = Reason;
}

const TAU_DIAGNOSTIC *TauGetDiagnostic(VOID) {
    return &TauLastDiag;
}

VOID TauClearDiagnostic(VOID) {
    TauLastDiag.Status   = EFI_SUCCESS;
    TauLastDiag.File     = NULL;
    TauLastDiag.Function = NULL;
    TauLastDiag.Line     = 0;
    TauLastDiag.Reason   = NULL;
}





EFI_STATUS TauInit(EFI_SYSTEM_TABLE *SystemTable) {
    if (SystemTable == NULL) {
        TauRecordDiag(EFI_NOT_READY, __FILE__, __func__, __LINE__, "Console not initialized.");
        return EFI_INVALID_PARAMETER;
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
    return EFI_SUCCESS;
}

EFI_STATUS TauPrint(CHAR16 *String){
    if (TauCout == NULL) {
        TauRecordDiag(EFI_NOT_READY, __FILE__, __func__, __LINE__, "NotReady (Error): Console not initialized");
        return EFI_NOT_READY;
    }
    // Flag for a possible Nullptr receive in CHAR16 *String.
    BOOLEAN WasNull = FALSE;
    
    if (String == NULL) {
        //Convert the Nullptr into an empty unicode character array, and Flag on WasNull
        String = u"";
        WasNull = TRUE;
    }
    
    // Executing the OutputString Protocol inside SimpleTextOutputProtocol (ConOut), and tracking its Status Code.
    EFI_STATUS Status = TauCout->OutputString(TauCout, String);
    
    // List of possible errors acording to the UEFI spec.
    if (Status == EFI_DEVICE_ERROR) {
        TauRecordDiag(EFI_DEVICE_ERROR, __FILE__, __func__, __LINE__, "DeviceError (Error): OutputString fail to output the text");
        return Status;
    }
    if (Status == EFI_UNSUPPORTED) {
        TauRecordDiag(EFI_UNSUPPORTED, __FILE__, __func__, __LINE__, "Unsupported (Error): The Output device's mode is not currently in a defined text mode");
        return Status;
    }

    // In case of new errors or uknown ones, report the current error and its Status Code. 
    if (EFI_ERROR(Status)) {
        TauRecordDiag(Status, __FILE__, __func__, __LINE__, "Unknown Error due to OutputString");
        return Status;
    }

    //The only possible Warning acording to the UEFI spec
    if (Status == EFI_WARN_UNKNOWN_GLYPH) {
        TauRecordDiag(EFI_WARN_UNKNOWN_GLYPH, __FILE__, __func__, __LINE__, "UnknownGlyph (Warning): Some of the characters in the string could not be rendered and were skipped");
        return Status;
    }

    //In case of any other warning, report and tracking the Status Code.
    if (EFI_WARNING(Status)) {
        TauRecordDiag(Status, __FILE__, __func__, __LINE__, "Unknown Warning due to OutputString");
        return Status;
    }

    //If the *String is a nullptr, record a custom warning, and return its own Status Code.
    if (WasNull) {
        TauRecordDiag(EFI_WARN_NULL_POINTER, __FILE__, __func__, __LINE__, "NullPointerString (Warning): TauPrint() received a nullptr");
        return EFI_WARN_NULL_POINTER;
    }
    
    // Execution Clean
    return EFI_SUCCESS;
}

EFI_STATUS TauWPrint(EFI_STATUS WarningCode, CHAR16 *Message) {
    if (TauCout == NULL) {
        TauRecordDiag(EFI_NOT_READY, __FILE__, __func__, __LINE__, "NotReady (Error): Console not Initialized");
        return EFI_NOT_READY;
    }
    if (EFI_ERROR(WarningCode)) {
        return EFI_INVALID_PARAMETER;
    }
    if (EFI_WARNING(WarningCode)) {
        if (Message == NULL) {
            return TauCout->OutputString(TauCout, u"Warning!\r\n");
        }
        return TauCout->OutputString(TauCout, Message);
    }
    return EFI_INVALID_PARAMETER;
}

EFI_STATUS TauPrintError(EFI_STATUS ErrorCode, CHAR16 *Message) {
    if (TauCout == NULL) {
        return EFI_NOT_READY;
    }
    if (EFI_WARNING(ErrorCode)) {
        TauRecordDiag(EFI_INVALID_PARAMETER, __FILE__, __func__, __LINE__, "InvalidParameter (Error): TauPrintError() expected an ErrorCode, but a WarningCode were given instead");
        return EFI_INVALID_PARAMETER;
    }
    if (EFI_ERROR(ErrorCode)) {
        return EFI_NOT_IMPLEMENTED;
    }
    if (Message == NULL) {
        return EFI_NOT_IMPLEMENTED;
    }
    //...
    return EFI_INVALID_PARAMETER;
}

EFI_STATUS TauPrintStatus(EFI_STATUS StatusCode){
    return EFI_NOT_IMPLEMENTED;
}

EFI_STATUS TauClearScreen(VOID) {
    if (TauCout == NULL) {
        TauRecordDiag(EFI_NOT_READY, __FILE__, __func__, __LINE__, "NotReady (Error): Console not initialized");
        return EFI_NOT_READY;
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
        return EFI_INVALID_PARAMETER;
    }
    if (TauCin == NULL){
        return EFI_NOT_READY;
    }
    return TauCin->ReadKeyStroke(TauCin, Key);
}