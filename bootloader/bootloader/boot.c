// Versión Pre-Alpha: 0.0.0.1
#include "boot.h"

EFI_STATUS EFIAPI efi_main(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable) {
    /*  ImageHandle es el identificador de la imagen .EFI que está ejecutando el firmware
        SystemTable es la dirección de memoria de la tabla principal del sistema UEFI;
        SystemTable contiene los servicios proporcionados por el firmware, incluidos los
        boot services.
    */
    (VOID)ImageHandle; //No trabajamos todavía con ImageHandle, descartamos ImageHandle a propósito para no tener un error en la compilación
    // Comprobamos que la SystemTable y la consola de salida existan.
    if (SystemTable == NULL || SystemTable->ConOut == NULL) {
        return EFI_INVALID_PARAMETER;
    }
    EFI_STATUS Status = SystemTable->ConOut->OutputString(SystemTable->ConOut, u"Hello World!\r\n");
    
    if (EFI_ERROR(Status)) {
        return Status;
    }
    
    // Should not return
    return EFI_SUCCESS;
}
