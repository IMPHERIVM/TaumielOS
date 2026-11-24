// Versión Pre-Alpha: 0.0.0.3
#include "boot.h"
#include "console.h"

EFI_STATUS EFIAPI efi_main(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable) {
    /*  ImageHandle es el identificador de la imagen .EFI que está ejecutando el firmware
        SystemTable es la dirección de memoria de la tabla principal del sistema UEFI;
        SystemTable contiene los servicios proporcionados por el firmware, incluidos los
        boot services.
    */
    (VOID)ImageHandle; //No trabajamos todavía con ImageHandle, descartamos ImageHandle a propósito para no tener un error en la compilación
    // Comprobamos que la SystemTable y su puntero a los servicios de arranque existan.
    if (SystemTable == NULL || SystemTable->BootServices == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    /*
    Realizamos Primero una prueba de Texto Simple.
    Con ella revisamos si imprime en Pantalla y si se muestran caracteres.
    */

    if (SystemTable->ConOut == NULL || SystemTable->ConOut->OutputString == NULL) { // Caso especial, puntero nulo.
        return EFI_INVALID_PARAMETER;
    }
    EFI_STATUS Status = SystemTable->ConOut->OutputString(
        SystemTable->ConOut, u"Hello, World!\r\n Welcome to TauBoot, the official bootloader for Taumiel Operative System (Also known as TaumielOS)!\r\n"
    );
    

    if (EFI_ERROR(Status)) {
        return Status;
    }
    
    /* 
    Realizamos la primera comprobación del Mapa de Memoria.
    Comprobamos si existe el puntero GetMemoryMap,
    Como sabemos que el tamaño inicial no es suficiente, anticipamos un EFI_BUFFER_TOO_SMALL
    */

    UINTN MemoryMapSize = 0;
    EFI_MEMORY_DESCRIPTOR *MemoryMap = NULL;
    UINTN MapKey = 0;
    UINTN DescriptorSize = 0;
    UINT32 DescriptorVersion = 0;
    

    //Revisamos los Sistemas críticos para esta etapa.
    if (SystemTable->BootServices->GetMemoryMap == NULL || 
        SystemTable->BootServices->AllocatePool == NULL ||
        SystemTable->BootServices->FreePool     == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    // Primera Revisión del Mapa de Memoria
    Status = SystemTable->BootServices->GetMemoryMap(
        &MemoryMapSize,
        NULL,
        &MapKey,
        &DescriptorSize,
        &DescriptorVersion
    );

    // Si StatusCode no es el de EFI_BUFFER_TOO_SMALL retornamos el StatusCode
    if (Status != EFI_BUFFER_TOO_SMALL) {
        return Status;
    }

    //DescriptorSize contiene el tamaño requerido para trabajar, en caso de ser nulo o desbordarse, tenemos la información comprometida.
    if (DescriptorSize == 0 || DescriptorSize > MAX_UINTN /2 ) {
        return EFI_COMPROMISED_DATA;
    }
    UINTN ExtraSize = 2*DescriptorSize;
    
    if (MemoryMapSize > MAX_UINTN - ExtraSize) {
        return EFI_OUT_OF_RESOURCES;
    }
    MemoryMapSize += ExtraSize;
    // Con el entorno preparado, asignamos memoria mediante AllocatePool
    VOID *MemoryMapBuffer = NULL;

    // Allocate some memory in MemoryMapBuffer, the size we allocate is the value of MemoryMapSize
    Status = SystemTable->BootServices->AllocatePool(
        EfiLoaderData,
        MemoryMapSize,
        &MemoryMapBuffer
    );

    //En caso de un error
    if (EFI_ERROR(Status)){
        return Status;
    }

    // En caso de que no retorne un error, pero el Buffer sea nulo, caso anómalo.
    if (MemoryMapBuffer== NULL) {
        return EFI_INVALID_PARAMETER;
    }

    //Solicitamos nuevamente el Mapa de Memoria
    Status = SystemTable->BootServices->GetMemoryMap(
        &MemoryMapSize,
        (EFI_MEMORY_DESCRIPTOR *)MemoryMapBuffer,
        &MapKey,
        &DescriptorSize,
        &DescriptorVersion
    );

    //En caso de que sea suficiente
    return EFI_NOT_IMPLEMENTED;
    //En caso de que ocurra un error distinto a EFI_BUFFER_TOO_SMALL, solicitamos el código del error
    if (Status != EFI_BUFFER_TOO_SMALL && Status != EFI_SUCCESS) {
        return Status;
    }

    //En caso de que sea insuficiente, iniciamos el bucle.
    if (Status == EFI_BUFFER_TOO_SMALL){
        ExtraSize = 2*DescriptorSize;
        MemoryMapSize += ExtraSize;
        Status = SystemTable->BootServices->FreePool(MemoryMapBuffer);
        if (EFI_ERROR(Status)) {
            return Status;
        }
        for (;;) {
            Status = SystemTable->BootServices->AllocatePool(EfiLoaderData, MemoryMapSize, &MemoryMapBuffer);
            if (EFI_ERROR(Status)) {
                return Status;
            }
            Status = SystemTable->BootServices->GetMemoryMap(
                &MemoryMapSize,
                (EFI_MEMORY_DESCRIPTOR *)MemoryMapBuffer,
                &MapKey,
                &DescriptorSize,
                &DescriptorVersion);
            if (Status == EFI_SUCCESS) {                
                break;
            }
            if (Status != EFI_BUFFER_TOO_SMALL && Status != EFI_SUCCESS) {
                return Status;
            }
            //Falta aumentar en caso de EFI_BUFFER_TOO_SMALL.
            return EFI_NOT_IMPLEMENTED;
        }
         
    }
    // Todo lo que hay que hacer después.
    return EFI_NOT_IMPLEMENTED;
    
    //return EFI_SUCCESS;
}

