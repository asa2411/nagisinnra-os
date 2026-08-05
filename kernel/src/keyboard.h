#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <stdint.h>

// kernel.cやgraphic.cと共有するマウスの変数
extern int mouse_x;
extern int mouse_y;

// キーボード関数の宣言
uint8_t get_key_code(void);
int my_strcmp(const char *s1, const char *s2);
void on_key_press(char c);
void keyboard_input_handle(void);

#endif
