# コンパイル対象のC言語ファイル
SRCS = kernel.c

# 生成されるバイナリとISOの名前
TARGET = kernel.elf
ISO_OUT = my_real_os.iso

CC = gcc
CFLAGS = -m32 -ffreestanding -fno-stack-protector -nostdlib -no-pie

LD = ld
# 💡 OUTPUT_FORMATを強制指定するフラグをLDFLAGSの先頭に追加
LDFLAGS = -m elf_i386 --oformat=elf32-i386 -T link.ld

all: $(ISO_OUT)
	@echo "🟢 ビルド成功！ [$(ISO_OUT)] が作られました。"

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET): $(SRCS:.c=.o)
	$(LD) $(LDFLAGS) $^ -o $@

$(ISO_OUT): $(TARGET)
	@mkdir -p iso_root/boot/grub
	cp $(TARGET) iso_root/boot/$(TARGET)
	@printf 'set timeout=5\nset default=0\n\nmenuentry "My OS" {\n  multiboot /boot/%s\n  boot\n}\n' "$(TARGET)" > iso_root/boot/grub/grub.cfg
	grub-mkrescue -o $(ISO_OUT) iso_root

run: $(ISO_OUT)
	qemu-system-i386 -cdrom $(ISO_OUT) -vga std

clean:
	rm -rf *.o $(TARGET) $(ISO_OUT) iso_root
