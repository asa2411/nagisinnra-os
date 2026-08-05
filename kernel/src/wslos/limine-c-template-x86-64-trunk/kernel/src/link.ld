OUTPUT_FORMAT("elf32-i386")
OUTPUT_ARCH(i386)
ENTRY(_start)

SECTIONS
{
    . = 0x00100000; /* 実機が100%安心する1MBから配置 */

    .text : {
        KEEP(*(.multiboot)) /* マルチブートヘッダーを最先頭に強制固定 */
        *(.text)
    }
    .rodata : { *(.rodata) }
    .data   : { *(.data) }
    .bss    : { 
        *(.bss) 
        . = ALIGN(16);
        stack_bottom = .;
        . += 16384; /* 16KBの安全なスタック領域を確保 */
        stack_top = .;
    }
}
