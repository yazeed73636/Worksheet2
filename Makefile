CC = gcc
LD = ld
NASM = nasm
QEMU = qemu-system-i386
GENISOIMAGE = genisoimage

CFLAGS = -m32 -std=c99 -ffreestanding -nostdinc -fno-builtin \
         -fno-stack-protector -fno-pie -fno-asynchronous-unwind-tables \
         -fno-unwind-tables -mno-sse -mno-mmx -msoft-float \
         -mpreferred-stack-boundary=2 -O1 -g -Wall -Wextra -Werror -I. -MMD -MP
ASFLAGS = -f elf32 -g -F dwarf
LDFLAGS = -melf_i386 -T source/link.ld -z noexecstack
GRUB_STAGE2 = /opt/os/stage2_eltorito
BOOTLOADER = iso/boot/grub/stage2_eltorito
BOOT_URL = https://littleosbook.github.io/files/stage2_eltorito
BOOT_SHA256 = 6ef07c7fc2552b63d3ceffa38a713e9ba9c88a54267fce2c93448966eaeeaff1

BASE = build/source/loader.o build/source/io.o build/source/functions.o \
       build/drivers/frame_buffer.o
INPUT = build/drivers/interrupt_asm.o build/drivers/interrupts.o \
        build/drivers/pic.o build/drivers/keyboard.o build/drivers/input.o \
        build/drivers/hardware_interrupt_enabler.o
QEMUFLAGS = -m 32 -boot d -no-reboot -no-shutdown -nic none
IMAGE = os.iso

all: os.iso

kernel.elf: $(BASE) $(INPUT) build/source/kmain.o build/source/terminal.o source/link.ld
	$(LD) $(LDFLAGS) $(filter %.o,$^) -o $@

task1.elf: build/source/loader_task1.o source/link.ld
	$(LD) $(LDFLAGS) $< -o $@

task2.elf: $(BASE) build/source/kmain_functions.o source/link.ld
	$(LD) $(LDFLAGS) $(filter %.o,$^) -o $@

part1.elf: $(BASE) build/source/kmain_framebuffer.o source/link.ld
	$(LD) $(LDFLAGS) $(filter %.o,$^) -o $@

keyboard.elf: $(BASE) $(INPUT) build/source/kmain_keyboard.o source/link.ld
	$(LD) $(LDFLAGS) $(filter %.o,$^) -o $@

$(BOOTLOADER):
	@mkdir -p iso/boot/grub
	@if [ -f "$(GRUB_STAGE2)" ]; then \
	    cp "$(GRUB_STAGE2)" "$@"; \
	else \
	    curl -fL "$(BOOT_URL)" -o "$@.download" && \
	    printf '%s  %s\n' "$(BOOT_SHA256)" "$@.download" | sha256sum -c - && \
	    mv "$@.download" "$@"; \
	fi

os.iso: kernel.elf $(BOOTLOADER) iso/boot/grub/menu.lst
	@mkdir -p build/iso-final/boot/grub
	cp kernel.elf build/iso-final/boot/kernel.elf
	cp $(BOOTLOADER) iso/boot/grub/menu.lst build/iso-final/boot/grub/
	$(GENISOIMAGE) -R -b boot/grub/stage2_eltorito -no-emul-boot \
	    -boot-load-size 4 -A tinyos -input-charset utf8 -quiet \
	    -boot-info-table -o $@ build/iso-final

task1.iso task2.iso part1.iso keyboard.iso: %.iso: %.elf $(BOOTLOADER) iso/boot/grub/menu.lst
	@mkdir -p build/iso-$*/boot/grub
	cp $< build/iso-$*/boot/kernel.elf
	cp $(BOOTLOADER) iso/boot/grub/menu.lst build/iso-$*/boot/grub/
	$(GENISOIMAGE) -R -b boot/grub/stage2_eltorito -no-emul-boot \
	    -boot-load-size 4 -A tinyos -input-charset utf8 -quiet \
	    -boot-info-table -o $@ build/iso-$*

demos: task1.iso task2.iso part1.iso keyboard.iso os.iso

run: os.iso
	$(QEMU) $(QEMUFLAGS) -cdrom $<

run-curses: $(IMAGE)
	$(QEMU) $(QEMUFLAGS) -display curses \
	    -monitor telnet:127.0.0.1:45454,server=on,wait=off -serial none -cdrom $<

run-task1: task1.iso
	@mkdir -p logs
	$(QEMU) $(QEMUFLAGS) -display none -monitor stdio -cdrom $< \
	    -d cpu -dfilter 0x100000..0x10ffff -D logs/task1.log

run-task2: task2.iso
	$(QEMU) $(QEMUFLAGS) -cdrom $<

run-part1: part1.iso
	$(QEMU) $(QEMUFLAGS) -cdrom $<

run-keyboard: keyboard.iso
	$(QEMU) $(QEMUFLAGS) -cdrom $<

build/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

build/%.o: %.asm
	@mkdir -p $(dir $@)
	$(NASM) $(ASFLAGS) $< -o $@

clean:
	rm -rf build *.elf *.iso logs

.PHONY: all demos run run-curses run-task1 run-task2 run-part1 run-keyboard clean
-include $(wildcard build/source/*.d build/drivers/*.d)
