// Versión Pre-Alpha: 0.0.9
#include "boot.h"
#include "console.h"
#include "event.h"
#include "runtime.h"

// TauGetMap realiza la obtención del mapa de memoria y realiza un análisis de casos simple
EFI_STATUS TauGetMap(EFI_SYSTEM_TABLE *SystemTable, UINTN *MemoryMapSize, EFI_MEMORY_DESCRIPTOR *MemoryMap, UINTN *MapKey, UINTN *DescriptorSize, UINT32 *DescriptorVersion) {
    // En caso de que el puntero a GetMemoryMap sea nulo, retornamos EFI_INVALID_PARAMETER
    if (SystemTable->BootServices->GetMemoryMap == NULL) {
            return EFI_INVALID_PARAMETER;
        }
    //Realizamos la Solicitud del Mapa de Memoria
    EFI_STATUS Status = SystemTable->BootServices->GetMemoryMap(
        MemoryMapSize,
        MemoryMap,
        MapKey,
        DescriptorSize,
        DescriptorVersion
    );
    // Si tenemos un error distinto a EFI_BUFFER_TOO_SMALL, lo devolvemos
    if (Status != EFI_BUFFER_TOO_SMALL && Status != EFI_SUCCESS) {
        return Status;
    }
    // Si el Descriptor está vacío, se sobreborda o está corrupto, retornamos EFI_COMPROMISED_DATA
    if (*DescriptorSize < sizeof(EFI_MEMORY_DESCRIPTOR) || *DescriptorSize == 0 || *DescriptorSize > MAX_UINTN / 2) {
        return EFI_COMPROMISED_DATA;
    }
    
    //Todo salió aparentemente bien
    return EFI_SUCCESS;
}



/*
Función destinada a Inicializar los servicios que utilizará TauBoot. De acuerdo con la implementación actual, los servicios que se inicializan son:
- Servicios de Consola (Console Services con TConInit, implementación en console.h)
- Servicios de Eventos (Event Services con TEventInit, implementación en event.h)
- Servicios de Manejo de Tiempo (Time Management Services con TRuntimeInit, implementación en runtime.h)
*/

EFI_STATUS TauInitServices(EFI_SYSTEM_TABLE *SystemTable) {
    if (SystemTable == NULL || SystemTable->BootServices == NULL || SystemTable->RuntimeServices == NULL) {
        return EFI_INVALID_PARAMETER;
    }
    EFI_STATUS ConStatus    = TConInit(SystemTable);
    EFI_STATUS EVStatus     = TEventInit(SystemTable->BootServices);
    EFI_STATUS RTStatus     = TRuntimeInit(SystemTable->RuntimeServices);

    if (EFI_ERROR(ConStatus)) {
        return ConStatus;
    }
    if (EFI_ERROR(EVStatus)) {
        return EVStatus;
    }
    if (EFI_ERROR(RTStatus)) {
        return RTStatus;
    }
    
    if (EFI_WARNING(ConStatus)) {
        return ConStatus;
    }
    UINTN Color = EFI_TEXT_ATTR(EFI_GREEN, EFI_BLACK);
    TauPrint(u"[");
    TauPrintEx(Color, u"OK");
    TauPrint(u"] Simple String Services initiated correctly.\r\n");

    if (EFI_WARNING(EVStatus)) {
        return EVStatus;
    }

    TauPrint(u"[");
    TauPrintEx(Color, u"OK");
    TauPrint(u"] Event Services initiated correctly.\r\n");

    if (EFI_WARNING(RTStatus)) {
        return RTStatus;
    }
    TauPrint(u"[");
    TauPrintEx(Color, u"OK");
    TauPrint(u"] Time Management Services initiated correctly.\r\n");

    return EFI_SUCCESS;
}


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
    // Inicializamos un puntero a la estructura EFI_BOOT_SERVICES, para facilitar la escritura. 
    EFI_BOOT_SERVICES *BS = SystemTable->BootServices;

    /*
    Realizamos Primero una prueba de Texto Simple.
    Con ella revisamos si imprime en Pantalla y si se muestran caracteres.
    */
    EFI_STATUS Status;
    Status = TauInitServices(SystemTable);
    if (EFI_ERROR(Status)) return Status;
    
    TauPrint(u"Welcome to TauBoot, the official bootloader for Taumiel Operative System (Also known as TaumielOS)!\r\n");

    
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
    if (BS->AllocatePool == NULL ||
        BS->FreePool     == NULL) {
        TauPrintError(EFI_INVALID_PARAMETER, u"Pool related protocols currently not available.\r\n");
        return EFI_INVALID_PARAMETER;
    }

    // Primera Revisión del Mapa de Memoria
    Status = TauGetMap(SystemTable, &MemoryMapSize, MemoryMap, &MapKey, &DescriptorSize, &DescriptorVersion);

    // Si StatusCode no es el de EFI_BUFFER_TOO_SMALL retornamos el StatusCode
    if (Status == EFI_SUCCESS) {
        TauPrintError(EFI_COMPROMISED_DATA, NULL);
        return EFI_COMPROMISED_DATA;
    }
    if (Status != EFI_BUFFER_TOO_SMALL) {
        TauPrintError(Status, NULL);
        return Status;
    }
    // Declaramos el tamaño extra
    UINTN ExtraSize = 2*DescriptorSize;
    
    // En caso de desbordamiento
    if (MemoryMapSize > MAX_UINTN - ExtraSize) {
        TauPrintError(EFI_OUT_OF_RESOURCES, u"The RAM ran out of resources.\r\n");
        return EFI_OUT_OF_RESOURCES;
    }
    
    MemoryMapSize += ExtraSize;

    /* 
    Una vez la solicitud del Mapa de Memoria retorne el error EFI_BUFFER_TOO_SMALL,
    se conserva en MemoryMapSize el tamaño requerido para el Mapa de Memoria, para trabajar 
    con él, ampliamos su tamaño asignando un pool con el nuevo valor de MemoryMapSize.
    Una vez hecho el proceso, realizamos una nueva solicitud del Mapa de Memoria.
    */

    // Con el entorno preparado, asignamos memoria mediante AllocatePool
    VOID *MemoryMapBuffer = NULL;

    // Allocate some memory in MemoryMapBuffer, the size we allocate is the value of MemoryMapSize
    Status = BS->AllocatePool(
        EfiLoaderData,
        MemoryMapSize,
        &MemoryMapBuffer
    );

    //En caso de un error
    if (EFI_ERROR(Status)){
        TauPrintError(Status, NULL);
        return Status;
    }

    // En caso de que no retorne un error, pero el Buffer sea nulo, caso anómalo.
    if (MemoryMapBuffer== NULL) {
        TauPrintError(EFI_INVALID_PARAMETER, NULL);
        return EFI_INVALID_PARAMETER;
    }

    //Solicitamos nuevamente el Mapa de Memoria
    Status = TauGetMap(SystemTable, &MemoryMapSize, (EFI_MEMORY_DESCRIPTOR *)MemoryMapBuffer, &MapKey, &DescriptorSize, &DescriptorVersion);
    
    /*
    Luego de la segunda solicitud del Mapa de Memoria, una de tres cosas pueden pasar:
    1) En caso de que retorne la solicitud EFI_SUCCESS tenemos ya un tamaño del Mapa suficiente, y podemos avanzar.
    2) En caso de que retorne EFI_BUFFER_TOO_SMALL otra vez, entramos en un bucle, del cual solo se rompe una vez el Mapa 
    tenga un tamaño suficiente o que ocurra un error crítico, como EFI_OUT_OF_RESOURCES o EFI_INVALID_PARAMETER.
    3) En caso de que retorne un StatusCode distinto a los dos casos anteriores, liberamos, de poder, el pool previamente
    asignado y retornamos el StatusCode que nos devolvió el servicio GetMemoryMap()
    */
    
    EFI_STATUS FreeStatus;
    //En caso de que ocurra un error distinto a EFI_BUFFER_TOO_SMALL, solicitamos el código del error (Case 3)
    if (Status != EFI_BUFFER_TOO_SMALL && Status != EFI_SUCCESS) {
        FreeStatus = BS->FreePool(MemoryMapBuffer);
        if (EFI_ERROR(FreeStatus)) return FreeStatus;
        return Status;
    }

    //En caso de que sea insuficiente, iniciamos el bucle. (Case 2)
    if (Status == EFI_BUFFER_TOO_SMALL){
        ExtraSize = 2*DescriptorSize;
        if (MemoryMapSize > MAX_UINTN - ExtraSize) { 
            FreeStatus= BS->FreePool(MemoryMapBuffer);
            if (EFI_ERROR(FreeStatus)) return FreeStatus;
            return EFI_OUT_OF_RESOURCES;
        }
        MemoryMapSize += ExtraSize;
        Status = BS->FreePool(MemoryMapBuffer);
        if (EFI_ERROR(Status)) return Status;
        for (;;) {
            Status = BS->AllocatePool(EfiLoaderData, MemoryMapSize, &MemoryMapBuffer);
            if (EFI_ERROR(Status)) {
                return Status;
            }
            Status = TauGetMap(SystemTable, &MemoryMapSize, (EFI_MEMORY_DESCRIPTOR *)MemoryMapBuffer, &MapKey, &DescriptorSize, &DescriptorVersion);
            if (Status == EFI_SUCCESS) {                
                break;
            }
            if (Status != EFI_BUFFER_TOO_SMALL) {
                BS->FreePool(MemoryMapBuffer);
                return Status;
            }
            ExtraSize = 2*DescriptorSize;
            if (MemoryMapSize > MAX_UINTN - ExtraSize) {
                BS->FreePool(MemoryMapBuffer);
                TauPrintError(EFI_OUT_OF_RESOURCES, NULL);
                return EFI_OUT_OF_RESOURCES;
            }
            MemoryMapSize += ExtraSize;
            Status = BS->FreePool(MemoryMapBuffer);
            if (EFI_ERROR(Status)) return Status;
            MemoryMapBuffer = NULL;
        }
         
    }
    // En caso de que el Mapa de Memoria sea suficiente, empezamos el trabajo con los descriptores. (Caso 1)
    if (Status == EFI_SUCCESS) {
        MemoryMap = (EFI_MEMORY_DESCRIPTOR *)MemoryMapBuffer;
        // En caso de que la división no sea exacta, tenemos algún descriptor corrupto, liberamos y reportamos
        if (MemoryMapSize % DescriptorSize != 0) {
            Status = BS->FreePool(MemoryMapBuffer);
            if (EFI_ERROR(Status)) return Status;
            TauPrintError(EFI_COMPROMISED_DATA, NULL);
            return EFI_COMPROMISED_DATA;
        }
        // Aunque la división, por algún casual, es exacta, pero el tamaño de DescriptorSize no es el correcto, seguimos teniendo un problema
        if (DescriptorSize < sizeof(EFI_MEMORY_DESCRIPTOR)) {
            Status = BS->FreePool(MemoryMapBuffer);
            if (EFI_ERROR(Status)) return Status;  
            TauPrintError(EFI_COMPROMISED_DATA, NULL);
            return EFI_COMPROMISED_DATA;
        }

        UINTN NumEntries = MemoryMapSize / DescriptorSize;
        UINT8 *Cursor = (UINT8 *)MemoryMap;
        for (UINTN i = 0; i < NumEntries; i++, Cursor += DescriptorSize) {
            
            // --- Análisis del descriptor ---
            // Desc->Type           (ej. EfiConventionalMemory, EfiLoaderData, etc.)
            // Desc->PhysicalStart  (dirección física de inicio, en UEFI igual a la virtual)
            // Desc->NumberOfPages  (número de páginas de 4KB)
            // Desc->Attribute      (atributos de memoria) 
            EFI_MEMORY_DESCRIPTOR *ActualDesc = (EFI_MEMORY_DESCRIPTOR *)Cursor;
            TauPrint(u"Region no.%u\n", i);
            TauPrint(u"Region Type: %X", (UINTN)(ActualDesc->Type));
            if (ActualDesc->NumberOfPages == 0 || (ActualDesc->PhysicalStart & EFI_PAGE_MASK) != 0 || ActualDesc->NumberOfPages > (MAX_UINT64 - ActualDesc->PhysicalStart) / EFI_PAGE_SIZE) {
                TauPrintError(EFI_COMPROMISED_DATA, u"A Descriptor does not acomplished one or more of the following requirements: \r\n 1) Positive NumberOfPages\r\n 2) PhysicalStart is alligned with EFI_PAGE_SIZE\r\n 3) Can't overflow the UINT64 Data Type\r\n");
                return EFI_COMPROMISED_DATA;
            }
            UINT64 RegionSize = (ActualDesc->NumberOfPages) * EFI_PAGE_SIZE;
            UINT64 RegionEnd  = RegionSize + (ActualDesc->PhysicalStart); 
            
            TauPrint(u"Region Start: %X\n", (UINTN)ActualDesc->PhysicalStart);
            TauPrint(u"Region End: %X\n", (UINTN)RegionEnd);
            TauPrint(u"Region Pages: %u\n", (UINTN)ActualDesc->NumberOfPages);
            
            if (ActualDesc->Attribute & EFI_MEMORY_RUNTIME) {
                TauPrint(u"Region %u needs runtime memory's treatment\n", i);
            }
            

            
        }
        Status = BS->FreePool(MemoryMapBuffer);
        if (EFI_ERROR(Status)) return Status;
    }
    UINTN                   NewMapKey;
    UINTN                   NewMapSize;
    EFI_MEMORY_DESCRIPTOR   *NewMemoryMap;
    UINTN                   NewDescriptorSize;
    UINT32                  NewDescriptorVersion;
    VOID                    *NewMemoryBuffer;
    for (int retry = 0; retry < 2; retry++) {
        NewMapSize = 0;
        NewMemoryMap = NULL;
        NewMemoryBuffer = NULL;
        
        Status = TauGetMap(SystemTable, &NewMapSize, NewMemoryMap, &NewMapKey, &NewDescriptorSize, &NewDescriptorVersion);
        if (Status == EFI_SUCCESS) return EFI_COMPROMISED_DATA;
        if (Status == EFI_BUFFER_TOO_SMALL){
            ExtraSize = 2*NewDescriptorSize;
            if (NewMapSize > MAX_UINTN - ExtraSize) return EFI_OUT_OF_RESOURCES;
            NewMapSize += ExtraSize;
            for (;;) {
                Status = BS->AllocatePool(EfiLoaderData, NewMapSize, &NewMemoryBuffer);
                if (EFI_ERROR(Status)) {
                    TauPrintError(Status, NULL);
                    return Status;
                }
                Status = TauGetMap(SystemTable, &NewMapSize, (EFI_MEMORY_DESCRIPTOR *)NewMemoryBuffer, &NewMapKey, &NewDescriptorSize, &NewDescriptorVersion);
                if (Status == EFI_SUCCESS) {  
                    NewMemoryMap = (EFI_MEMORY_DESCRIPTOR *)NewMemoryBuffer;              
                    break;
                }
                if (Status != EFI_BUFFER_TOO_SMALL) {
                    BS->FreePool(NewMemoryBuffer);
                    TauPrint(Status, NULL);
                    return Status;
                }
                ExtraSize = 2*NewDescriptorSize;
                if (NewMapSize > MAX_UINTN - ExtraSize) {
                    BS->FreePool(NewMemoryBuffer);
                    return EFI_OUT_OF_RESOURCES;
                }
                NewMapSize += ExtraSize;
                Status = BS->FreePool(NewMemoryBuffer);
                if (EFI_ERROR(Status)) return Status;
                NewMemoryBuffer = NULL;
            }
        }
        if (Status != EFI_BUFFER_TOO_SMALL && Status != EFI_SUCCESS) return Status;
        EFI_STATUS ExitStatus = BS->ExitBootServices(ImageHandle, NewMapKey);
        
        if(!EFI_ERROR(ExitStatus)){
            break;
        }
        
        Status = BS->FreePool(NewMemoryBuffer);
        
        if(EFI_ERROR(Status)) return Status;

        Status = ExitStatus;

    }
    
    if (EFI_ERROR(Status)) return Status;
    return EFI_SUCCESS;
}

