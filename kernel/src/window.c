#include "graphic.h"
#include "window.h"

// あなたのOSの画面の横幅と縦幅（環境に合わせて数字を変えてね）
#define SCREEN_WIDTH  320
#define SCREEN_HEIGHT 200

// ウィンドウシステム全体の初期化（背景とタスクバーを描く）
void init_window_system(unsigned char *vram) {
    // 1. 背景を塗る（例：画面全体を青色[色番号4]に）
    // draw_box関数（四角を塗る関数）の名前は、あなたのgraphic.cに合わせてね！
    draw_box(vram, 0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, 4);

    // 2. タスクバーを描く（例：画面の下側20ピクセルをグレー[色番号7]に）
    draw_box(vram, 0, SCREEN_HEIGHT - 20, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, 7);
}
