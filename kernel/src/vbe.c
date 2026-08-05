#include "vbe.h"

unsigned int *vram = 0;
int screen_width = 0;
int screen_height = 0;
int screen_pitch = 0; // 1行あたりのバイト数

void init_vbe(struct multiboot_info *mbi) {
    // flagsの第12ビット(0x1000)が1なら、有効なフレームバッファ情報がある
    if (mbi->flags & (1 << 12)) {
        // 実機が用意したVRAMの物理アドレスを取得
        vram = (unsigned int *)(unsigned int)mbi->framebuffer_addr;
        
        // 画面サイズとピッチを動的に取得
        screen_width  = mbi->framebuffer_width;
        screen_height = mbi->framebuffer_height;
        
        // 実機では単純に width * 4 にならない場合がある（アライメントの関係）ので
        // ブートローダーが計算した実際のピッチ（バイト数）を4で割って「1行の画素数」にする
        screen_pitch  = mbi->framebuffer_pitch / 4; 
    }
}

void draw_pixel(int x, int y, unsigned int color) {
    // 画面外への誤書き込み（クラッシュ原因）を防ぐ安全弁
    if (x < 0 || x >= screen_width || y < 0 || y >= screen_height || vram == 0) {
        return;
    }
    
    // 実機のピッチを使って正しいメモリ位置に書き込む
    vram[y * screen_pitch + x] = color;
}
