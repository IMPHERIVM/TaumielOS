CC				:= gcc
SRC				:= ../bootloader/boot.c 
CSTD			?= c11
CFLAGS			:= -std=$(CSTD) -Wall -Wextra -Wpedantic -ffreestanding -fshort-wchar -fno-short-enums -msoft-float -fno-stack-protector -mno-red-zone -fpic
EFI_LDFLAGS		:= -nostdlib -Wl,--subsystem,10 -Wl,--entry=efi_main -Wl,--enable-reloc-section
OBJ				:= $(SRC:.c=.o)
DEPS			:= $(OBJ:.o=.d)
EFI				:= $(SRC:.c=.efi)

.PHONY: all
all: $(OBJ) $(EFI)

%.o: %.c
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@
%.efi: %.o
	$(CC) $(EFI_LDFLAGS) $< -o $@

-include $(DEPS)