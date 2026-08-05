#include "font8x16.h"
#include <stdint.h>
#include <stddef.h>

#define MULTIBOOT_MAGIC    0x1BADB002
#define MULTIBOOT_FLAGS    0x00000004
#define MULTIBOOT_CHECKSUM -(MULTIBOOT_MAGIC + MULTIBOOT_FLAGS)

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

int mouse_x = 100;
int mouse_y = 100;
#define ESCAPE_KEY_CODE 0x01
#define UP_ARROW_KEY_CODE 0x48

// QEMU環境の標準値
uint32_t* vram = (uint32_t*)0xFD000000;
uint32_t width = 800;
uint32_t height = 600;
uint32_t pitch_pixels = 800;

void draw_pixel(int x, int y, uint32_t color) {
    if (vram == NULL) return;
    if (x < 0 || x >= (int)width || y < 0 || y >= (int)height) return;
    vram[y * pitch_pixels + x] = color;
}

void draw_emerald_green_gradient(void) {
    for (int y = 0; y < (int)height; y++) {
        for (int x = 0; x < (int)width; x++) {
            uint8_t r = 0;
            int calc_g = (int)(y * 135) / (int)height;
            int calc_b = (int)(y * 50) / (int)height;
            uint8_t g = (uint8_t)(120 + calc_g);
            uint8_t b = (uint8_t)(100 + calc_b);
            uint32_t color = (r << 16) | (g << 8) | b;
            draw_pixel(x, y, color);
        }
    }
}

void draw_taskbar(void) {
    int taskbar_height = 40;
    int taskbar_top = (int)height - taskbar_height;
    for (int y = taskbar_top; y < (int)height; y++) {
        for (int x = 0; x < (int)width; x++) {
            draw_pixel(x, y, 0x1A1A1A);
        }
    }
}

void mouse_overlay_draw(int mx, int my) {
    for (int y = 0; y < 5; y++) {
        for (int x = 0; x < 5; x++) {
            draw_pixel(mx + x, my + y, 0xFFFFFF);
        }
    }
}

uint8_t get_key_code(void) {
    uint8_t code;
    __asm__ volatile ("inb $0x60, %0" : "=a"(code));
    return code;
}

void keyboard_input_handle(void) {
    uint8_t key_code = get_key_code();
    if (key_code == ESCAPE_KEY_CODE) {
        draw_emerald_green_gradient();
    } else if (key_code == UP_ARROW_KEY_CODE) {
        mouse_y -= 5;
    }
}

void draw_char(int x, int y, unsigned char c, unsigned int color) {
    // 1文字あたり16バイトなので、c * 16 番目の位置からデータを読み出す
    const unsigned char *font_data = &font8x16[c * 16]; 

    for (int i = 0; i < 16; i++) {       // 縦16ピクセル
        for (int j = 0; j < 8; j++) {    // 横8ピクセル
            // 1になっているビットの部分だけにドットを打つ
            if ((font_data[i] << j) & 0x80) {
                draw_pixel(x + j, y + i, color);
            }
        }
    }
}

void draw_string(int x, int y, const char *str, unsigned int color) {
    while (*str) {
        draw_char(x, y, *str, color);
        x += 8;  // 次の文字のために右に8ピクセル進める
        str++;   // 次の文字へ進む
    }
}

// 入力状態を管理する変数
int login_state = 0; // 0: ユーザー名入力中, 1: パスワード入力中, 2: ログイン成功
char input_user[32] = {0};
char input_pass[32] = {0};
int input_idx = 0;

// ログイン画面の見た目を描画する関数
void draw_login_screen(void) {
    // 画面を一回クリア（背景をいつものエメラルドグリーン等にする）
    // ※ 既存の画面塗りつぶし処理をここに呼ぶ

    // タイトル表示
    draw_string(100, 50, "Hello World! NagisinnraOS", 0xFFFFFF);

    // ユーザー名入力欄の枠と文字
    draw_string(100, 150, "Username: ", 0xFFFFFF);
    draw_string(200, 150, input_user, 0xFFFFFF); // 入力中の文字を表示
    if (login_state == 0) draw_string(200 + (input_idx * 8), 150, "_", 0xFFFFFF); // カーソル

    // パスワード入力欄の枠と文字
    draw_string(100, 200, "Password: ", 0xFFFFFF);
    // パスワードは伏字（*）で表示する
    for(int i = 0; input_pass[i] != '\0'; i++) {
        draw_char(200 + (i * 8), 200, '*', 0xFFFFFF);
    }
    if (login_state == 1) draw_string(200 + (input_idx * 8), 200, "_", 0xFFFFFF); // カーソル

    // ログイン成否のメッセージ
    if (login_state == 2) {
        draw_string(100, 300, "Login Success! Welcome admin.", 0x00FF00); // 緑文字
    }
}

// 判定用の自作 strcmp (標準ライブラリがないため必要)
int my_strcmp(const char *s1, const char *s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++; s2++;
    }
    return *(unsigned char *)s1 - *(unsigned char *)s2;
}

// キーボードから1文字入ってきた時に呼ぶ関数（のちのちドライバと繋ぐ）
void on_key_press(char c) {
    if (login_state == 2) return; // すでにログインしてたら無視

    if (c == '\n') { // Enterキーが押されたら
        if (login_state == 0) {
            input_user[input_idx] = '\0';
            login_state = 1; // パスワード入力へ進む
            input_idx = 0;
        } else if (login_state == 1) {
            input_pass[input_idx] = '\0';
            // admin / admin かチェック
            if (my_strcmp(input_user, "admin") == 0 && my_strcmp(input_pass, "admin") == 0) {
                login_state = 2; // ログイン成功！
            } else {
                // 失敗したらリセットしてユーザー名入力に戻す
                login_state = 0;
                input_user[0] = '\0';
                input_pass[0] = '\0';
                input_idx = 0;
            }
        }
        draw_login_screen(); // 画面を更新
        return;
    }

    // 普通の文字入力（バッファに溜める）
    if (input_idx < 30) {
        if (login_state == 0) {
            input_user[input_idx++] = c;
            input_user[input_idx] = '\0';
        } else if (login_state == 1) {
            input_pass[input_idx++] = c;
            input_pass[input_idx] = '\0';
        }
        draw_login_screen(); // 画面を更新
    }
}

void kernel_main(uint32_t magic, void* mbi_raw) {
    uint32_t* mbi = (uint32_t*)mbi_raw;
    
    if (magic == 0x2BADB002 && mbi != NULL) {
        uint32_t flags = mbi[0];
        // 💡 マルチブート仕様に基づき、各情報のアドレス（配列のオフセット）を厳密に指すように修正
        if (flags & (1 << 12)) {
            vram         = (uint32_t*)(uintptr_t)mbi[22]; // framebuffer_addr (下位32bit)
            pitch_pixels = mbi[24] / 4;                  // framebuffer_pitch / 4
            width        = mbi[25];                      // framebuffer_width
            height       = mbi[26];                      // framebuffer_height
        }
    }

    draw_emerald_green_gradient();
    draw_taskbar();

    while (1) {
        keyboard_input_handle();
        draw_emerald_green_gradient();
        draw_taskbar();
        mouse_overlay_draw(mouse_x, mouse_y);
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
