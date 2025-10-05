# =========================
# Multiboot x86_64 Kernel
# =========================

# Compiler / Linker / Assembler
CC      := i686-elf-gcc
LD      := i686-elf-ld
AS      := i686-elf-as

# Source directories
KERNEL_DIR := src/kernel
ARCH_DIR   := src/arch/x86_64

# Include directories
INCLUDES := -I$(KERNEL_DIR)/include

# Build directory
BUILD := build
OBJS  := $(BUILD)/kernel.o $(BUILD)/vga_driver.o $(BUILD)/multiboot.o

# Output
KERNEL_ELF := kernel.elf
KERNEL_ISO := kernel.iso

# CFLAGS
CFLAGS := -ffreestanding -O2 -g -Wall -Wextra $(INCLUDES) -c

# Default target
all: $(BUILD) $(KERNEL_ELF) $(KERNEL_ISO)

# Build kernel ELF
$(KERNEL_ELF): $(OBJS)
	$(LD) -T $(ARCH_DIR)/linker.ld -o $@ $^

# Compile C kernel source
$(BUILD)/kernel.o: $(KERNEL_DIR)/kernel.c
	$(CC) $(CFLAGS) $< -o $@

$(BUILD)/vga_driver.o: $(ARCH_DIR)/vga_driver.c
	$(CC) $(CFLAGS) $< -o $@

# Assemble multiboot header
$(BUILD)/multiboot.o: $(ARCH_DIR)/multiboot.s
	$(AS) $< -o $@

# Create build directory if it doesn't exist
$(BUILD):
	mkdir -p $(BUILD)

# Iso
$(KERNEL_ISO): $(KERNEL_ELF)
	mkdir -p isodir/boot/grub
	cp $(KERNEL_ELF) isodir/boot/kernel.elf
	cp ./grub.cfg isodir/boot/grub/grub.cfg
	grub-mkrescue -o $(KERNEL_ISO) isodir
	rm -rf isodir

# Clean build
clean:
	rm -rf $(BUILD) $(KERNEL_ELF) $(KERNEL_ISO)

.PHONY: all clean
