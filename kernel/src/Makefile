CC = gcc
CFLAGS = -m32 -ffreestanding -fno-pie -fno-stack-protector -nostdlib
LD = ld
LDFLAGS = -m elf_i386 -T linker.ld

SRCS = kernel.c graphic.c keyboard.c
OBJS = kernel.o graphic.o keyboard.o

# 💡 ロック対策：出力するISOファイルの名前を「nagisinnra_os.iso」に新しく変更！
all: nagisinnra_os.iso

kernel.elf: $(OBJS)
	$(LD) $(LDFLAGS) -o kernel.elf kernel.o graphic.o keyboard.o

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

nagisinnra_os.iso: kernel.elf
	mkdir -p iso_root/boot/grub
	cp kernel.elf iso_root/boot/
	cp grub.cfg iso_root/boot/grub/
	grub-mkrescue -o nagisinnra_os.iso iso_root

run: nagisinnra_os.iso
	qemu-system-i386 -cdrom nagisinnra_os.iso

clean:
	rm -rf *.o kernel.elf nagisinnra_os.iso iso_root
