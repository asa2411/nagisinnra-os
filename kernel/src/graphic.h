#ifndef GRAPHIC_H
#define GRAPHIC_H

#include <stdint.h>

// kernel.cと共有する画面の変数
extern uint32_t* vram;
extern uint32_t width;
extern uint32_t height;
extern uint32_t pitch_pixels;

// ログイン用の変数
extern int login_state;
extern char input_user[32];
extern char input_pass[32];
extern int input_idx;

// グラフィック関数の宣言
void draw_pixel(int x, int y, uint32_t color);
void screen_update(void);
void draw_char(int x, int y, unsigned char c, unsigned int color);
void draw_string(int x, int y, const char *str, unsigned int color);
void draw_emerald_green_gradient(void);
void draw_taskbar(void);
void mouse_overlay_draw(int mx, int my);
void draw_login_screen(void);

#endif
