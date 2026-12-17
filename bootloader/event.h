// Versión: Pre-Alpha 0.0.0.1
#ifndef BOOT_EVENT_FLAG
#define BOOT_EVENT_FLAG
#include "boot.h"


// Event Services Initializer
EFI_STATUS TEventInit(EFI_BOOT_SERVICES *BootServices);


// Services
EFI_STATUS TWaitEvent(
    UINTN       NumberOfEvents,
    EFI_EVENT   *Events,
    UINTN       *Index
);

#endif