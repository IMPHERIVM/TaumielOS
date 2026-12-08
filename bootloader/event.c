// Versión: Pre-Alpha 0.0.0.1
#include "boot.h"
#include "event.h"

static EFI_BOOT_SERVICES *TEvent = NULL;

EFI_STATUS TEventInit(EFI_BOOT_SERVICES *BootServices) {
    if (BootServices == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    // Validate the Boot Services Table
    if (BootServices->Hdr.Signature != EFI_BOOT_SERVICES_SIGNATURE) {
        return EFI_COMPROMISED_DATA;
    }

    TEvent = BootServices;
    return EFI_SUCCESS;
}

EFI_STATUS TWaitEvent(UINTN NumberOfEvents, EFI_EVENT *Event, UINTN *Index) {
    if (TEvent == NULL) {
        return EFI_NOT_READY;
    }
    if (TEvent->WaitForEvent == NULL) {
        return EFI_UNSUPPORTED;
    }

    if (NumberOfEvents == 0) {
        return EFI_INVALID_PARAMETER;
    }

    if (Index == EVT_NOTIFY_SIGNAL) {
        return EFI_INVALID_PARAMETER;
    }

    EFI_STATUS Status = TEvent->WaitForEvent(NumberOfEvents, Event, Index);

    if (EFI_ERROR(Status)) {
        return Status;
    }

    if (EFI_WARNING(Status)) {
        return Status;
    }

    return EFI_SUCCESS;
}