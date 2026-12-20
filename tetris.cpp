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

// 5x3 bitmaps for digits 0-9
const int DIGITS[10][5][3] = {
    {{1,1,1},{1,0,1},{1,0,1},{1,0,1},{1,1,1}}, // 0
    {{0,1,0},{1,1,0},{0,1,0},{0,1,0},{1,1,1}}, // 1
    {{1,1,1},{0,0,1},{1,1,1},{1,0,0},{1,1,1}}, // 2
    {{1,1,1},{0,0,1},{1,1,1},{0,0,1},{1,1,1}}, // 3
    {{1,0,1},{1,0,1},{1,1,1},{0,0,1},{0,0,1}}, // 4
    {{1,1,1},{1,0,0},{1,1,1},{0,0,1},{1,1,1}}, // 5
    {{1,1,1},{1,0,0},{1,1,1},{1,0,1},{1,1,1}}, // 6
    {{1,1,1},{0,0,1},{0,0,1},{0,0,1},{0,0,1}}, // 7
    {{1,1,1},{1,0,1},{1,1,1},{1,0,1},{1,1,1}}, // 8
    {{1,1,1},{1,0,1},{1,1,1},{0,0,1},{1,1,1}}  // 9
};

int cur_piece[4][4];
int cur_type = 0;
int next_type = 0;
int cur_x = 3;
int cur_y = 0;

int score = 0;
int lines_cleared = 0;
int level = 1;
bool paused = false;
bool game_over = false;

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

void draw_block_at_px(int px, int py, int size, int color_id) {
    unsigned char r = COLORS[color_id][0];
    unsigned char g = COLORS[color_id][1];
    unsigned char b = COLORS[color_id][2];

    draw_rect(px + 1, py + 1, size - 2, size - 2, r, g, b);

    unsigned char hr = (r + 60 > 255) ? 255 : r + 60;
    unsigned char hg = (g + 60 > 255) ? 255 : g + 60;
    unsigned char hb = (b + 60 > 255) ? 255 : b + 60;
    draw_rect(px + 2, py + 2, size - 6, 3, hr, hg, hb);
}

void draw_ghost_cell(int row, int col, int color_id) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) return;
    int px = col * CELL_SIZE;
    int py = row * CELL_SIZE;
    unsigned char r = COLORS[color_id][0] / 3;
    unsigned char g = COLORS[color_id][1] / 3;
    unsigned char b = COLORS[color_id][2] / 3;
    draw_rect(px + 2, py + 2, CELL_SIZE - 4, CELL_SIZE - 4, r, g, b);
    draw_rect(px + 5, py + 5, CELL_SIZE - 10, CELL_SIZE - 10, 18, 18, 26);
}

void draw_cell(int row, int col, int color_id) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) return;
    draw_block_at_px(col * CELL_SIZE, row * CELL_SIZE, CELL_SIZE, color_id);
}

void draw_digit(int d, int x, int y, int scale, unsigned char r, unsigned char g, unsigned char b) {
    if (d < 0 || d > 9) return;
    int row = 0;
    while (row < 5) {
        int col = 0;
        while (col < 3) {
            if (DIGITS[d][row][col] == 1) {
                draw_rect(x + col * scale, y + row * scale, scale, scale, r, g, b);
            }
            col++;
        }
        row++;
    }
}

void draw_number(int num, int x, int y, int scale, unsigned char r, unsigned char g, unsigned char b) {
    if (num == 0) {
        draw_digit(0, x, y, scale, r, g, b);
        return;
    }
    int temp = num;
    int count = 0;
    while (temp > 0) {
        count++;
        temp /= 10;
    }
    int pos = count - 1;
    temp = num;
    while (temp > 0) {
        int d = temp % 10;
        draw_digit(d, x + pos * (4 * scale), y, scale, r, g, b);
        temp /= 10;
        pos--;
    }
}

void draw_side_labels() {
    int sx = 320;
    unsigned char lr = 180, lg = 190, lb = 220;

    // NEXT (y = 25)
    draw_rect(sx, 25, 3, 15, lr, lg, lb);
    draw_rect(sx + 3, 28, 3, 4, lr, lg, lb);
    draw_rect(sx + 6, 32, 3, 4, lr, lg, lb);
    draw_rect(sx + 9, 25, 3, 15, lr, lg, lb);

    draw_rect(sx + 16, 25, 3, 15, lr, lg, lb);
    draw_rect(sx + 16, 25, 10, 3, lr, lg, lb);
    draw_rect(sx + 16, 31, 8, 3, lr, lg, lb);
    draw_rect(sx + 16, 37, 10, 3, lr, lg, lb);

    draw_rect(sx + 30, 25, 3, 5, lr, lg, lb);
    draw_rect(sx + 39, 25, 3, 5, lr, lg, lb);
    draw_rect(sx + 33, 30, 6, 5, lr, lg, lb);
    draw_rect(sx + 30, 35, 3, 5, lr, lg, lb);
    draw_rect(sx + 39, 35, 3, 5, lr, lg, lb);

    draw_rect(sx + 46, 25, 12, 3, lr, lg, lb);
    draw_rect(sx + 50, 25, 4, 15, lr, lg, lb);

    draw_rect(318, 50, 114, 100, 22, 22, 34);
    int r = 0;
    while (r < 4) {
        int c = 0;
        while (c < 4) {
            if (SHAPES[next_type][r][c] != 0) {
                draw_block_at_px(328 + c * 24, 58 + r * 24, 24, SHAPES[next_type][r][c]);
            }
            c++;
        }
        r++;
    }

    // SCORE (y = 185)
    draw_rect(sx, 185, 10, 3, lr, lg, lb);
    draw_rect(sx, 185, 3, 8, lr, lg, lb);
    draw_rect(sx, 191, 10, 3, lr, lg, lb);
    draw_rect(sx + 7, 191, 3, 9, lr, lg, lb);
    draw_rect(sx, 197, 10, 3, lr, lg, lb);

    draw_rect(sx + 14, 185, 10, 3, lr, lg, lb);
    draw_rect(sx + 14, 185, 3, 15, lr, lg, lb);
    draw_rect(sx + 14, 197, 10, 3, lr, lg, lb);

    draw_rect(sx + 28, 185, 10, 3, lr, lg, lb);
    draw_rect(sx + 28, 185, 3, 15, lr, lg, lb);
    draw_rect(sx + 35, 185, 3, 15, lr, lg, lb);
    draw_rect(sx + 28, 197, 10, 3, lr, lg, lb);

    draw_rect(sx + 42, 185, 10, 3, lr, lg, lb);
    draw_rect(sx + 42, 185, 3, 15, lr, lg, lb);
    draw_rect(sx + 49, 185, 3, 8, lr, lg, lb);
    draw_rect(sx + 42, 191, 10, 3, lr, lg, lb);
    draw_rect(sx + 47, 194, 4, 6, lr, lg, lb);

    draw_rect(sx + 56, 185, 10, 3, lr, lg, lb);
    draw_rect(sx + 56, 185, 3, 15, lr, lg, lb);
    draw_rect(sx + 56, 191, 8, 3, lr, lg, lb);
    draw_rect(sx + 56, 197, 10, 3, lr, lg, lb);

    draw_number(score, sx, 210, 4, 240, 240, 80);

    // LEVEL (y = 270)
    draw_rect(sx, 270, 3, 15, lr, lg, lb);
    draw_rect(sx, 282, 10, 3, lr, lg, lb);

    draw_rect(sx + 14, 270, 10, 3, lr, lg, lb);
    draw_rect(sx + 14, 270, 3, 15, lr, lg, lb);
    draw_rect(sx + 14, 276, 8, 3, lr, lg, lb);
    draw_rect(sx + 14, 282, 10, 3, lr, lg, lb);

    draw_rect(sx + 28, 270, 3, 11, lr, lg, lb);
    draw_rect(sx + 35, 270, 3, 11, lr, lg, lb);
    draw_rect(sx + 31, 281, 4, 4, lr, lg, lb);

    draw_rect(sx + 42, 270, 10, 3, lr, lg, lb);
    draw_rect(sx + 42, 270, 3, 15, lr, lg, lb);
    draw_rect(sx + 42, 276, 8, 3, lr, lg, lb);
    draw_rect(sx + 42, 282, 10, 3, lr, lg, lb);

    draw_rect(sx + 56, 270, 3, 15, lr, lg, lb);
    draw_rect(sx + 56, 282, 10, 3, lr, lg, lb);

    draw_number(level, sx, 295, 4, 80, 240, 160);

    // Status indicators
    if (paused) {
        draw_rect(sx, 380, 105, 36, 200, 160, 40);
        draw_rect(sx + 3, 383, 99, 30, 35, 35, 50);
        draw_rect(sx + 42, 390, 6, 16, 240, 220, 80);
        draw_rect(sx + 56, 390, 6, 16, 240, 220, 80);
    }
    if (game_over) {
        draw_rect(sx, 380, 105, 36, 220, 50, 50);
        draw_rect(sx + 3, 383, 99, 30, 45, 18, 22);
        draw_rect(sx + 42, 390, 6, 6, 255, 90, 90);
        draw_rect(sx + 54, 390, 6, 6, 255, 90, 90);
        draw_rect(sx + 48, 396, 6, 6, 255, 90, 90);
        draw_rect(sx + 42, 402, 6, 6, 255, 90, 90);
        draw_rect(sx + 54, 402, 6, 6, 255, 90, 90);
    }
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
    cur_type = next_type;
    next_type = rand() % 7;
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
    if (!is_valid(cur_piece, cur_x, cur_y)) {
        game_over = true;
    }
}

void reset_game() {
    int r = 0;
    while (r < ROWS) {
        int c = 0;
        while (c < COLS) {
            board[r][c] = 0;
            c++;
        }
        r++;
    }
    score = 0;
    lines_cleared = 0;
    level = 1;
    paused = false;
    game_over = false;
    next_type = rand() % 7;
    spawn_piece();
}

void clear_lines() {
    int cleared_now = 0;
    int r = ROWS - 1;
    while (r >= 0) {
        bool full = true;
        int c = 0;
        while (c < COLS) {
            if (board[r][c] == 0) {
                full = false;
            }
            c++;
        }

        if (full) {
            cleared_now++;
            int move_r = r;
            while (move_r > 0) {
                int mc = 0;
                while (mc < COLS) {
                    board[move_r][mc] = board[move_r - 1][mc];
                    mc++;
                }
                move_r--;
            }
            int tc = 0;
            while (tc < COLS) {
                board[0][tc] = 0;
                tc++;
            }
        } else {
            r--;
        }
    }

    if (cleared_now > 0) {
        int pts = 0;
        if (cleared_now == 1) pts = 100;
        else if (cleared_now == 2) pts = 300;
        else if (cleared_now == 3) pts = 500;
        else pts = 800;

        score += pts * level;
        lines_cleared += cleared_now;
        level = 1 + (lines_cleared / 5);
    }
}

void lock_piece() {
    score += 10; // Har piece lock hone par +10 score!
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
    clear_lines();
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

int get_ghost_y() {
    int gy = cur_y;
    while (is_valid(cur_piece, cur_x, gy + 1)) {
        gy++;
    }
    return gy;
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

    if (!game_over) {
        int gy = get_ghost_y();
        r = 0;
        while (r < 4) {
            int c = 0;
            while (c < 4) {
                if (cur_piece[r][c] != 0) {
                    draw_ghost_cell(gy + r, cur_x + c, cur_piece[r][c]);
                }
                c++;
            }
            r++;
        }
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

    draw_side_labels();
}

int main() {
    srand(static_cast<unsigned int>(time(0)));
    img.W = 450;
    img.H = 600;

    next_type = rand() % 7;
    spawn_piece();
    double last_fall = get_time();
    double last_soft_drop = get_time();

    while (display(img, 60)) {
        double now = get_time();

        if (is_key_pressed('Q') || is_key_pressed(256)) {
            close_display();
        }
        if (is_key_pressed('R')) {
            reset_game();
            last_fall = now;
        }
        if (is_key_pressed('P') && !game_over) {
            paused = !paused;
            last_fall = now;
        }

        if (!paused && !game_over) {
            if (is_key_pressed(263) || is_key_pressed('A')) {
                if (is_valid(cur_piece, cur_x - 1, cur_y)) cur_x--;
            }
            if (is_key_pressed(262) || is_key_pressed('D')) {
                if (is_valid(cur_piece, cur_x + 1, cur_y)) cur_x++;
            }
            if (is_key_pressed(265) || is_key_pressed('W')) {
                rotate_piece();
            }
            if (is_key_down(264) || is_key_down('S')) {
                if (now - last_soft_drop >= 0.05) {
                    if (is_valid(cur_piece, cur_x, cur_y + 1)) {
                        cur_y++;
                        last_fall = now;
                    }
                    last_soft_drop = now;
                }
            }
            if (is_key_pressed(32)) {
                while (is_valid(cur_piece, cur_x, cur_y + 1)) {
                    cur_y++;
                }
                lock_piece();
                spawn_piece();
                last_fall = now;
            }

            double fall_delay = 0.5 - (level - 1) * 0.05;
            if (fall_delay < 0.1) fall_delay = 0.1;

            if (now - last_fall >= fall_delay) {
                if (is_valid(cur_piece, cur_x, cur_y + 1)) {
                    cur_y++;
                } else {
                    lock_piece();
                    spawn_piece();
                }
                last_fall = now;
            }
        }

        draw_board();
    }

    return 0;
}