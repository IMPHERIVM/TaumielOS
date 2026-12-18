//Version: Pre-Alpha 0.0.0.1
#include "boot.h"
#include "runtime.h"
#include "console.h"
#include "event.h"


static EFI_RUNTIME_SERVICES *TRuntime = NULL; 

EFI_STATUS TRuntimeInit(EFI_RUNTIME_SERVICES *RuntimeServices) {
    if (RuntimeServices == NULL) {
        return EFI_NOT_READY;
    }
    if (RuntimeServices->GetTime == NULL || RuntimeServices->SetTime == NULL || RuntimeServices->GetWakeupTime == NULL || RuntimeServices->SetWakeupTime == NULL) {
        return EFI_UNSUPPORTED;
    }
    TRuntime = RuntimeServices;
    return EFI_SUCCESS;

}


// Time Services

EFI_STATUS TauGetTime(EFI_TIME *Time) {
    if (TRuntime == NULL) {
        return EFI_NOT_READY;
    }
    if (TRuntime->GetTime == NULL) {
        return EFI_UNSUPPORTED;
    }
    if (Time == NULL) {
        return EFI_INVALID_PARAMETER;
    }
    EFI_STATUS Status =  TRuntime->GetTime(Time, NULL);
    if (Status == EFI_DEVICE_ERROR) {
        TauPrintError(EFI_DEVICE_ERROR, u"The could not be retrieved due to a hardware error");
        return EFI_DEVICE_ERROR;
    }
    if (EFI_ERROR(Status)) {
        TauPrintError(Status, u"Unknown error due to GetTime Protocol");
        return Status;
    }
    if (EFI_WARNING(Status)) {
        TauWPrint(Status, u"Unknown Warning due to GetTime Protocol");
        return Status;
    }

    return EFI_SUCCESS;
}

EFI_STATUS TauGetTimeEx(EFI_TIME *Time, EFI_TIME_CAPABILITIES *Capabilities) {
    if (Capabilities == NULL) {
        return TauGetTime(Time);
    }
    if (TRuntime == NULL) {
        return EFI_NOT_READY;
    }
    if (TRuntime->GetTime == NULL) {
        return EFI_UNSUPPORTED;
    }
    if (Time == NULL) {
        return EFI_INVALID_PARAMETER;
    }
    EFI_STATUS Status = TRuntime->GetTime(Time, Capabilities);
    if (Status == EFI_DEVICE_ERROR) {
        return EFI_DEVICE_ERROR;
    }
    if (Status == EFI_UNSUPPORTED) {
        return EFI_UNSUPPORTED;
    }
    if (EFI_ERROR(Status)) {
        return Status;
    }
    if (EFI_WARNING(Status)) {
        return Status;
    }
    return EFI_SUCCESS;
}




// Variable Services

EFI_STATUS TauGetVar(CHAR16 *VariableName, EFI_GUID *VendorGuid, UINT32 *Attributes, UINTN *DataSize, VOID *Data) {
    if (TRuntime == NULL) {
        return EFI_NOT_READY;
    }
    if (TRuntime->GetVariable == NULL) {
        return EFI_UNSUPPORTED;
    }
    if (VariableName == NULL || VendorGuid == NULL || DataSize == NULL) {
        return EFI_INVALID_PARAMETER;
    }
    if (*DataSize != 0 && Data == NULL) {
        return EFI_INVALID_PARAMETER;
    }
    EFI_STATUS Status = TRuntime->GetVariable(VariableName, VendorGuid, Attributes, DataSize, Data);
    if (Status == EFI_BUFFER_TOO_SMALL) {
        return EFI_BUFFER_TOO_SMALL;
    }
    if (Status == EFI_DEVICE_ERROR) {
        return EFI_DEVICE_ERROR;
    }
    if (Status == EFI_SECURITY_VIOLATION) {
        return EFI_SECURITY_VIOLATION;
    }
    if (Status == EFI_UNSUPPORTED) {
        return EFI_UNSUPPORTED;
    }
    if (EFI_ERROR(Status)) {
        return Status;
    }
    if (EFI_WARNING(Status)) {
        return Status;
    }
    return EFI_SUCCESS;
}

EFI_STATUS TauGetNextVar(UINTN *VariableNameSize, CHAR16 *VariableName, EFI_GUID *VendorGuid) {
    if (TRuntime == NULL) {
        return EFI_NOT_READY;
    }
    if (TRuntime->GetNextVariableName == NULL) {
        return EFI_UNSUPPORTED;
    }
    if (VariableNameSize == NULL || VariableName == NULL || VendorGuid == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    EFI_STATUS Status = TRuntime->GetNextVariableName(VariableNameSize, VariableName, VendorGuid);
    if (Status == EFI_BUFFER_TOO_SMALL) {
        return EFI_BUFFER_TOO_SMALL;
    }
    if (Status == EFI_DEVICE_ERROR) {
        return EFI_DEVICE_ERROR;
    }
    if (EFI_ERROR(Status)) {
        return Status;
    }
    if (EFI_WARNING(Status)) {
        return Status;
    }
    return EFI_SUCCESS;
}