# Object files required to build the kernel (add kmain.o here once you create kmain.c)
OBJECTS = loader.o src/kmain.o src/io.o src/serial.o

# Compiler and flags for bare-metal 32-bit C code
CC = gcc
CFLAGS = -m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector \
         -nostartfiles -nodefaultlibs -Wall -Wextra -Werror -c

# Linker flags (updated to match your 'linker.ld' filename)
LDFLAGS = -T linker.ld -melf_i386

# Assembler and flags for NASM
AS = nasm
ASFLAGS = -f elf

# Default target: running 'make' builds the bootable ISO
all: ZeroOS.iso

# Link object files into the final ELF kernel binary
kernel.elf: $(OBJECTS)
	ld $(LDFLAGS) $(OBJECTS) -o kernel.elf

# Copy the compiled kernel into your existing isodir structure and build the ISO
ZeroOS.iso: kernel.elf
	cp kernel.elf isodir/boot/kernel.elf
	grub-mkrescue -o ZeroOS.iso isodir

# Build the ISO and boot it inside QEMU
run: ZeroOS.iso
	qemu-system-i386 -cdrom ZeroOS.iso

# Pattern rule: compile any .c file into a .o file
%.o: %.c
	$(CC) $(CFLAGS) $< -o $@

# Pattern rule: assemble any .s file into a .o file
%.o: %.s
	$(AS) $(ASFLAGS) $< -o $@

# Remove generated build artifacts while keeping isodir/boot/grub/grub.cfg safe
clean:
	rm -rf *.o kernel.elf ZeroOS.iso isodir/boot/kernel.elf
