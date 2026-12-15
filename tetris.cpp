// Roll number: bscs26032
#include "picture.h"
#include "helper.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

Picture img;

const int ROWS = 20;
const int COLS = 10;
const int CELL_SIZE = 30;

int board[ROWS][COLS] = { 0 };

const int SHAPES[7][4][4] = {
    {
        {0, 0, 0, 0},
        {1, 1, 1, 1},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    },
    {
        {0, 0, 0, 0},
        {0, 2, 2, 0},
        {0, 2, 2, 0},
        {0, 0, 0, 0}
    },
    {
        {0, 0, 0, 0},
        {0, 3, 0, 0},
        {3, 3, 3, 0},
        {0, 0, 0, 0}
    },
    {
        {0, 0, 0, 0},
        {0, 4, 4, 0},
        {4, 4, 0, 0},
        {0, 0, 0, 0}
    },
    {
        {0, 0, 0, 0},
        {5, 5, 0, 0},
        {0, 5, 5, 0},
        {0, 0, 0, 0}
    },
    {
        {0, 0, 0, 0},
        {6, 0, 0, 0},
        {6, 6, 6, 0},
        {0, 0, 0, 0}
    },
    {
        {0, 0, 0, 0},
        {0, 0, 7, 0},
        {7, 7, 7, 0},
        {0, 0, 0, 0}
    }
};

const unsigned char COLORS[8][3] = {
    {18, 18, 26},
    {0, 240, 240},
    {240, 240, 0},
    {160, 0, 240},
    {0, 240, 0},
    {240, 0, 0},
    {40, 90, 240},
    {240, 160, 0}
};

int cur_piece[4][4];
int cur_type = 0;
int cur_x = 3;
int cur_y = 0;

void clear_screen(unsigned char r, unsigned char g, unsigned char b) {
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            img.pic[y][x][0] = r;
            img.pic[y][x][1] = g;
            img.pic[y][x][2] = b;
            x++;
        }
        y++;
    }
}

void draw_rect(int start_x, int start_y, int width, int height,
               unsigned char r, unsigned char g, unsigned char b) {
    int y = start_y;
    while (y < start_y + height) {
        int x = start_x;
        while (x < start_x + width) {
            if (x >= 0 && x < img.W && y >= 0 && y < img.H) {
                img.pic[y][x][0] = r;
                img.pic[y][x][1] = g;
                img.pic[y][x][2] = b;
            }
            x++;
        }
        y++;
    }
}

void draw_cell(int row, int col, int color_id) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) return;
    int px = col * CELL_SIZE;
    int py = row * CELL_SIZE;
    unsigned char r = COLORS[color_id][0];
    unsigned char g = COLORS[color_id][1];
    unsigned char b = COLORS[color_id][2];

    draw_rect(px + 1, py + 1, CELL_SIZE - 2, CELL_SIZE - 2, r, g, b);

    unsigned char hr = (r + 60 > 255) ? 255 : r + 60;
    unsigned char hg = (g + 60 > 255) ? 255 : g + 60;
    unsigned char hb = (b + 60 > 255) ? 255 : b + 60;
    draw_rect(px + 2, py + 2, CELL_SIZE - 6, 3, hr, hg, hb);
}

bool is_valid(int piece[4][4], int test_x, int test_y) {
    int r = 0;
    while (r < 4) {
        int c = 0;
        while (c < 4) {
            if (piece[r][c] != 0) {
                int bx = test_x + c;
                int by = test_y + r;
                if (bx < 0 || bx >= COLS || by >= ROWS) {
                    return false;
                }
                if (by >= 0 && board[by][bx] != 0) {
                    return false;
                }
            }
            c++;
        }
        r++;
    }
    return true;
}

void spawn_piece() {
    cur_type = rand() % 7;
    cur_x = 3;
    cur_y = 0;
    int r = 0;
    while (r < 4) {
        int c = 0;
        while (c < 4) {
            cur_piece[r][c] = SHAPES[cur_type][r][c];
            c++;
        }
        r++;
    }
}

void lock_piece() {
    int r = 0;
    while (r < 4) {
        int c = 0;
        while (c < 4) {
            if (cur_piece[r][c] != 0) {
                int bx = cur_x + c;
                int by = cur_y + r;
                if (by >= 0 && by < ROWS && bx >= 0 && bx < COLS) {
                    board[by][bx] = cur_piece[r][c];
                }
            }
            c++;
        }
        r++;
    }
}

void rotate_piece() {
    if (cur_type == 1) return;
    int temp[4][4];
    int r = 0;
    while (r < 4) {
        int c = 0;
        while (c < 4) {
            temp[c][3 - r] = cur_piece[r][c];
            c++;
        }
        r++;
    }

    if (is_valid(temp, cur_x, cur_y)) {
        r = 0;
        while (r < 4) {
            int c = 0;
            while (c < 4) {
                cur_piece[r][c] = temp[r][c];
                c++;
            }
            r++;
        }
    }
}

void draw_board() {
    clear_screen(20, 20, 30);
    draw_rect(COLS * CELL_SIZE, 0, 150, ROWS * CELL_SIZE, 35, 35, 50);

    int r = 0;
    while (r < ROWS) {
        int c = 0;
        while (c < COLS) {
            int px = c * CELL_SIZE;
            int py = r * CELL_SIZE;
            draw_rect(px, py, CELL_SIZE, CELL_SIZE, 45, 45, 60);
            draw_rect(px + 1, py + 1, CELL_SIZE - 2, CELL_SIZE - 2, 18, 18, 26);

            if (board[r][c] != 0) {
                draw_cell(r, c, board[r][c]);
            }
            c++;
        }
        r++;
    }

    r = 0;
    while (r < 4) {
        int c = 0;
        while (c < 4) {
            if (cur_piece[r][c] != 0) {
                draw_cell(cur_y + r, cur_x + c, cur_piece[r][c]);
            }
            c++;
        }
        r++;
    }
}

int main() {
    srand(static_cast<unsigned int>(time(0)));
    img.W = 450;
    img.H = 600;

    spawn_piece();
    double last_fall = get_time();
    double last_soft_drop = get_time();

    while (display(img, 60)) {
        double now = get_time();

        if (is_key_pressed('Q') || is_key_pressed(256)) {
            close_display();
        }
        if (is_key_pressed(263) || is_key_pressed('A')) { // Left
            if (is_valid(cur_piece, cur_x - 1, cur_y)) cur_x--;
        }
        if (is_key_pressed(262) || is_key_pressed('D')) { // Right
            if (is_valid(cur_piece, cur_x + 1, cur_y)) cur_x++;
        }
        if (is_key_pressed(265) || is_key_pressed('W')) { // Rotate
            rotate_piece();
        }
        if (is_key_down(264) || is_key_down('S')) { // Soft drop
            if (now - last_soft_drop >= 0.05) {
                if (is_valid(cur_piece, cur_x, cur_y + 1)) {
                    cur_y++;
                    last_fall = now;
                }
                last_soft_drop = now;
            }
        }
        if (is_key_pressed(32)) { // Space: Hard drop
            while (is_valid(cur_piece, cur_x, cur_y + 1)) {
                cur_y++;
            }
            lock_piece();
            spawn_piece();
            last_fall = now;
        }

        // Automatic gravity every 0.5 seconds
        if (now - last_fall >= 0.5) {
            if (is_valid(cur_piece, cur_x, cur_y + 1)) {
                cur_y++;
            } else {
                lock_piece();
                spawn_piece();
            }
            last_fall = now;
        }

        draw_board();
    }

    return 0;
}