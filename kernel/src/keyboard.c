#include "keyboard.h"
#include "graphic.h"

uint8_t get_key_code(void) {
    uint8_t code;
    __asm__ volatile ("inb $0x60, %0" : "=a"(code));
    return code;
}

int my_strcmp(const char *s1, const char *s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++; s2++;
    }
    return *(unsigned char *)s1 - *(unsigned char *)s2;
}

void on_key_press(char c) {
    if (login_state == 2) return;
    if (c == '\n') { 
        if (login_state == 0) {
            input_user[input_idx] = '\0';
            login_state = 1;
            input_idx = 0;
        } else if (login_state == 1) {
            input_pass[input_idx] = '\0';
            if (my_strcmp(input_user, "admin") == 0 && my_strcmp(input_pass, "admin") == 0) {
                login_state = 2; 
            } else {
                login_state = 0; 
                input_user[0] = '\0';
                input_pass[0] = '\0';
                input_idx = 0;
            }
        }
        return;
    }
    if (input_idx < 30) {
        if (login_state == 0) {
            input_user[input_idx++] = c;
            input_user[input_idx] = '\0';
        } else if (login_state == 1) {
            input_pass[input_idx++] = c;
            input_pass[input_idx] = '\0';
        }
    }
}

void keyboard_input_handle(void) {
    uint8_t key_code = get_key_code();
    if (key_code & 0x80) return; 
    char c = 0;
    switch (key_code) {
        case 0x02: c = '1'; break; case 0x03: c = '2'; break; case 0x04: c = '3'; break;
        case 0x05: c = '4'; break; case 0x06: c = '5'; break; case 0x07: c = '6'; break;
        case 0x08: c = '7'; break; case 0x09: c = '8'; break; case 0x0a: c = '9'; break;
        case 0x0b: c = '0'; break;
        case 0x10: c = 'q'; break; case 0x11: c = 'w'; break; case 0x12: c = 'e'; break;
        case 0x13: c = 'r'; break; case 0x14: c = 't'; break; case 0x15: c = 'y'; break;
        case 0x16: c = 'u'; break; case 0x17: c = 'i'; break; case 0x18: c = 'o'; break;
        case 0x19: c = 'p'; break;
        case 0x1e: c = 'a'; break; case 0x1f: c = 's'; break; case 0x20: c = 'd'; break;
        case 0x21: c = 'f'; break; case 0x22: c = 'g'; break; case 0x23: c = 'h'; break;
        case 0x24: c = 'j'; break; case 0x25: c = 'k'; break; case 0x26: c = 'l'; break;
        case 0x2c: c = 'z'; break; case 0x2d: c = 'x'; break; case 0x2e: c = 'c'; break; 
        case 0x2f: c = 'v'; break; case 0x30: c = 'b'; break; case 0x31: c = 'n'; break; 
        case 0x32: c = 'm'; break; case 0x39: c = ' ';  break; case 0x1c: c = '\n'; break; 
        case 0x0e: c = '\b'; break; 
    }
    if (c != 0) {
        if (c == '\b') {
            if (input_idx > 0) {
                input_idx--;
                if (login_state == 0) input_user[input_idx] = '\0';
                if (login_state == 1) input_pass[input_idx] = '\0';
            }
        } else {
            on_key_press(c);
        }
    }
}
