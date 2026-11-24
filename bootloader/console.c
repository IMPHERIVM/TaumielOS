// Version: Pre-Alpha 0.0.0.1
#include "boot.h"
#include "console.h"


static EFI_SIMPLE_TEXT_INPUT_PROTOCOL *TauCin = NULL;
static EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *TauCout = NULL;


EFI_STATUS TauInit(EFI_SYSTEM_TABLE *SystemTable) {
    if (SystemTable == NULL) {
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
        return EFI_NOT_READY;
    }
    return TauCout->OutputString(TauCout, String);
}

EFI_STATUS TauPrintError(EFI_STATUS ErrorCode, CHAR16 *Message) {
    if (TauCout == NULL) {
        return EFI_NOT_READY;
    }
    if (Message != NULL) {
        // Need to check something
        return TauCout->OutputString(TauCout, NULL);
    }
    //Need to check something
    return TauCout->OutputString(TauCout, NULL);
}

EFI_STATUS TauClearScreen(VOID) {
    if (TauCout == NULL) {
        return EFI_NOT_READY;
    }
    return TauCout->ClearScreen(TauCout);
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