#include <stdint.h>
#include <stddef.h>
#include "graphic.h"
#include "keyboard.h"

#define MULTIBOOT_MAGIC    0x1BADB002
#define MULTIBOOT_FLAGS    0x00000004
#define MULTIBOOT_CHECKSUM -(MULTIBOOT_MAGIC + MULTIBOOT_FLAGS)

// GRUBが最初に見つけるためのマルチブートヘッダ
__attribute__((section(".multiboot"))) 
const uint32_t multiboot_header[] = {
    MULTIBOOT_MAGIC,
    MULTIBOOT_FLAGS,
    MULTIBOOT_CHECKSUM,
    0, 0, 0, 0, 0,
    0,
    800,
    600,
    32
};

extern char stack_top;

// 💡 構造バグ修正：他ファイルと完全に共有させるグローバル変数の実体
int mouse_x = 100;
int mouse_y = 100;

uint32_t* vram = (uint32_t*)0xFD000000;
uint32_t width = 800;
uint32_t height = 600;
uint32_t pitch_pixels = 800;

int login_state = 0; 
char input_user[32] = {0};
char input_pass[32] = {0};
int input_idx = 0;

// ----------------------------------------------------
// メイン関数＆エントリーポイント（あなたのマルチブート添字を完全保持）
// ----------------------------------------------------
void kernel_main(uint32_t magic, void* mbi_raw) {
    uint32_t* mbi = (uint32_t*)mbi_raw;
    
    // あなたの書いた元の正しいマルチブート解析（添字を1文字も崩さず固定）
    if (magic == 0x2BADB002 && mbi != NULL) {
        uint32_t flags = mbi[0];
        if (flags & (1 << 12)) {
            vram         = (uint32_t*)(uintptr_t)mbi[22]; // framebuffer_addr
            pitch_pixels = mbi[24] / 4;                  // framebuffer_pitch / 4
            width        = mbi[25];                      // framebuffer_width
            height       = mbi[26];                      // framebuffer_height
        }
    }

    // 💡 爆速化修正：重たい背景描画は、ループに入る前に「最初に1回だけ」行う！
    draw_emerald_green_gradient();
    draw_taskbar();
    draw_login_screen(); 
    screen_update(); 

    while (1) {
        // 1. キーボードからの入力を監視（超軽量）
        keyboard_input_handle();
        
        // 2. マウスの点だけはリアルタイムに裏画面へ重ねる
        mouse_overlay_draw(mouse_x, mouse_y);
        
        // 3. 完成した1枚絵を一瞬で本物のVRAMへ転送（チラつき・遅さを完全抹殺）
        screen_update(); 
        
        // QEMUのCPU暴走を防ぐお休みタイマー
        for (volatile int i = 0; i < 50000; i++);
    }
}

void _start(void) {
    __asm__ volatile (
        "cli\n"
        "mov $stack_top, %%esp\n"
        "push %%ebx\n"
        "push %%eax\n"
        "call kernel_main\n"
        "hlt\n"
        : : : "esp"
    );
}
