SOURCES_C := $(shell find src tests -type f -name '*.c')
SOURCES_ASM := $(shell find src -type f -name '*.s')

OBJECTS_C := \
	$(patsubst src/%.c,build/%.o,$(filter src/%.c, $(SOURCES_C))) \
	$(patsubst tests/%.c,build/tests/%.o,$(filter tests/%.c, $(SOURCES_C))) \

OBJECTS_ASM := $(patsubst src/%.s,build/%_asm.o,$(SOURCES_ASM))
OBJECTS := $(OBJECTS_C) $(OBJECTS_ASM)

CC= gcc
AS = nasm
LD = ld

CFLAGS= -g -DPUBLIC= -DPRIVATE=static -m32 \
				-nostdlib -nostdinc -fno-builtin \
				-fno-stack-protector -nostartfiles \
				-nodefaultlibs -Wall -Wextra -Werror \
				-Isrc

LDFLAGS= -T link.ld -melf_i386
ASFLAGS= -f elf

KERNEL = build/kernel.elf

.PHONY: all clean run serial debug

all: $(KERNEL)

$(KERNEL): $(OBJECTS)
	$(LD) $(LDFLAGS) $(OBJECTS) -o $@

build/%.o: src/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

build/tests/%.o: tests/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

build/%_asm.o: src/%.s
	mkdir -p $(dir $@)
	$(AS)	$(ASFLAGS) $< -o $@

little_os.iso: $(KERNEL)
	cp $(KERNEL) iso/boot/kernel.elf	
	genisoimage -R  \
		-b boot/grub/stage2_eltorito	\
		-no-emul-boot	\
		-boot-load-size 4	\
		-A little_os	\
		-input-charset utf8	\
		-quiet	\
		-boot-info-table	\
		-o $@	\
		iso

run: little_os.iso
	qemu-system-i386 -cdrom little_os.iso \
		-monitor stdio

serial: little_os.iso
	qemu-system-i386 -cdrom little_os.iso \
		-serial stdio

debug: little_os.iso
	qemu-system-i386 -s -S -cdrom little_os.iso \
		-serial stdio

clean:
	rm -rf build little_os.iso iso/boot/kernel.elf
