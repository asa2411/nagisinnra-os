#ifndef VBE_H
#define VBE_H

// Multiboot 1 の構造体定義（VBE関連のみ抽出）
struct multiboot_info {
    unsigned int flags;
    unsigned int mem_lower;
    unsigned int mem_upper;
    unsigned int boot_device;
    unsigned int cmdline;
    unsigned int mods_count;
    unsigned int mods_addr;
    unsigned int syms[4];
    unsigned int mmap_length;
    unsigned int mmap_addr;
    unsigned int drives_length;
    unsigned int drives_addr;
    unsigned int config_table;
    unsigned int boot_loader_name;
    unsigned int apm_table;
    
    // VBE制御用の重要なフィールド
    unsigned int vbe_control_info;
    unsigned int vbe_mode_info;
    unsigned short vbe_mode;
    unsigned short vbe_interface_seg;
    unsigned short vbe_interface_off;
    unsigned short vbe_interface_len;
    
    // 拡張グラフィックスフィールド（これが実機の鍵です）
    unsigned long long framebuffer_addr;
    unsigned int framebuffer_pitch;
    unsigned int framebuffer_width;
    unsigned int framebuffer_height;
    unsigned char framebuffer_bpp;
    unsigned char framebuffer_type;
};

// グローバル変数として実機のアドレスを保持
extern unsigned int *vram;
extern int screen_width;
extern int screen_height;
extern int screen_pitch;

void init_vbe(struct multiboot_info *mbi);
void draw_pixel(int x, int y, unsigned int color);

#endif
