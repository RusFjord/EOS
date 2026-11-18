BUILD_DIR=./build
CC=/usr/bin/gcc
CC_FLAGS=-m32 -c -ffreestanding -fno-pie -fno-stack-protector \
         -mgeneral-regs-only -fno-asynchronous-unwind-tables -Wall -Wextra
export CC CC_FLAGS
ASM=/usr/bin/nasm
ASM_FLAGS=-f elf32
LD=/usr/bin/ld
MKDIR=mkdir -p
RM=rm -f -r
OBJECTS=$(wildcard $(BUILD_DIR)/*.o)

project_structure:
	${MKDIR} ${BUILD_DIR}
library: boot
	make -C ./lib
drivers: library 
	make -C ./drivers
boot: project_structure boot/boot.asm
	${ASM} ${ASM_FLAGS} boot/boot.asm -o ${BUILD_DIR}/boot.o
kernel: project_structure
	make -C ./kernel
link: boot kernel library drivers link.ld
	${LD} -m elf_i386 -T link.ld -o ${BUILD_DIR}/kernel.bin $(OBJECTS)
iso: link
	${MKDIR} ${BUILD_DIR}/isofiles/boot/grub
	cp boot/grub.cfg ${BUILD_DIR}/isofiles/boot/grub
	cp ${BUILD_DIR}/kernel.bin ${BUILD_DIR}/isofiles/boot
	grub-mkrescue -o ${BUILD_DIR}/eos.iso ${BUILD_DIR}/isofiles
qemu: iso
	qemu-system-i386 -display sdl build/eos.iso
qemu_cd: iso
	qemu-system-i386 -display sdl -cdrom build/eos.iso
clean:
	${RM} ${BUILD_DIR}/*