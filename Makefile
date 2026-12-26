# Object files required to build the kernel
OBJECTS = loader.o src/kmain.o src/io.o src/fb.o src/serial.o src/gdt.o src/gdt_flush.o

# Compiler and flags for bare-metal 32-bit C code
CC = gcc
LD = ld
AS = nasm
CFLAGS = -m32 -Iinclude -nostdlib -nostdinc -fno-builtin -fno-stack-protector \
         -nostartfiles -nodefaultlibs -Wall -Wextra -Werror -c

# Linker flags
LDFLAGS = -T linker.ld -melf_i386 -z noexecstack

# Assembler and flags for NASM
AS = nasm
ASFLAGS = -f elf

.PHONY: all run clean

# Default target: running 'make' builds the bootable ISO
all: ZeroOS.iso

# Link object files into the final ELF kernel binary
kernel.elf: $(OBJECTS)
	$(LD) $(LDFLAGS) $(OBJECTS) -o kernel.elf

# Copy the compiled kernel into isodir and build the GRUB2 ISO
ZeroOS.iso: kernel.elf
	mkdir -p isodir/boot
	cp kernel.elf isodir/boot/kernel.elf
	grub-mkrescue -o ZeroOS.iso isodir

# Build the ISO and boot it inside QEMU with COM1 routed to stdout
run: ZeroOS.iso
	qemu-system-i386 -cdrom ZeroOS.iso -serial stdio

# Pattern rule: compile any .c file into a .o file
%.o: %.c
	$(CC) $(CFLAGS) $< -o $@

# Pattern rule: assemble any .s file into a .o file
%.o: %.s
	$(AS) $(ASFLAGS) $< -o $@

# Remove generated build artifacts while keeping isodir/boot/grub/grub.cfg intact
clean:
	rm -rf *.o src/*.o kernel.elf ZeroOS.iso isodir/boot/kernel.elf