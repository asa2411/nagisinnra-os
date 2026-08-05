#include "graphic.h"
#include "font.h"
#include <stddef.h>

// 裏画面用のメモリ部屋
static uint32_t back_buffer[800 * 600];

void draw_pixel(int x, int y, uint32_t color) {
    if (x < 0 || x >= (int)width || y < 0 || y >= (int)height) return;
    back_buffer[y * 800 + x] = color;
}

void screen_update(void) {
    if (vram == NULL) return;
    int total_pixels = (int)width * (int)height;
    for (int i = 0; i < total_pixels; i++) {
        vram[i] = back_buffer[i];
    }
}

void draw_char(int x, int y, unsigned char c, unsigned int color) {
    int idx = (int)c;
    if (idx < 0 || idx >= 128) return;

    for (int i = 0; i < 16; i++) {       
        uint8_t byte = os_real_font[idx][i];
        if (byte == 0 && idx != ' ') {
            byte = os_real_font['a'][i]; 
        }
        for (int j = 0; j < 8; j++) {    
            if ((byte << j) & 0x80) {
                draw_pixel(x + j, y + i, color); 
            }
        }
    }
}

void draw_string(int x, int y, const char *str, unsigned int color) {
    while (*str) {
        draw_char(x, y, *str, color);
        x += 8;  
        str++;   
    }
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

void draw_login_screen(void) {
    draw_string(100, 100, "Hello World! NagisinnraOS", 0xFFFFFF);
    draw_string(100, 150, "Username: ", 0xFFFFFF);
    draw_string(200, 150, input_user, 0xFFFFFF); 
    if (login_state == 0) draw_string(200 + (input_idx * 8), 150, "_", 0xFFFFFF); 

    draw_string(100, 200, "Password: ", 0xFFFFFF);
    for(int i = 0; input_pass[i] != '\0' && i < 32; i++) {
        draw_char(200 + (i * 8), 200, '*', 0xFFFFFF); 
    }
    if (login_state == 1) draw_string(200 + (input_idx * 8), 200, "_", 0xFFFFFF); 

    if (login_state == 2) {
        draw_string(100, 300, "Login Success! Welcome admin.", 0x00FF00); 
    }
}
