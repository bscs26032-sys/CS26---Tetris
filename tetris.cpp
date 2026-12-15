// Roll number: bscs26032
#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

Picture img;

const int ROWS = 20;
const int COLS = 10;
const int CELL_SIZE = 30;

int board[ROWS][COLS] = { 0 };

void clear_screen(unsigned char r, unsigned char g, unsigned char b) {
    for (int y = 0; y < img.H; y++) {
        for (int x = 0; x < img.W; x++) {
            img.pic[y][x][0] = r;
            img.pic[y][x][1] = g;
            img.pic[y][x][2] = b;
        }
    }
}

void draw_rect(int start_x, int start_y, int width, int height,
               unsigned char r, unsigned char g, unsigned char b) {
    for (int y = start_y; y < start_y + height; y++) {
        for (int x = start_x; x < start_x + width; x++) {
            if (x >= 0 && x < img.W && y >= 0 && y < img.H) {
                img.pic[y][x][0] = r;
                img.pic[y][x][1] = g;
                img.pic[y][x][2] = b;
            }
        }
    }
}

void draw_board() {
    clear_screen(20, 20, 30);

    draw_rect(COLS * CELL_SIZE, 0, 150, ROWS * CELL_SIZE, 35, 35, 50);

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            int px = c * CELL_SIZE;
            int py = r * CELL_SIZE;
            draw_rect(px, py, CELL_SIZE, CELL_SIZE, 45, 45, 60);
            draw_rect(px + 1, py + 1, CELL_SIZE - 2, CELL_SIZE - 2, 18, 18, 26);
        }
    }
}

int main() {
    img.W = 450;
    img.H = 600;

    cout << "Q: quit\n";

    while (display(img, 60)) {
        if (is_key_pressed('Q') || is_key_pressed(256)) {
            close_display();
        }

        draw_board();
    }

    return 0;
}