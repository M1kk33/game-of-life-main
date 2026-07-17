#include "game_of_life.h"

#include <ncurses.h>
#include <stdio.h>

int main(void) {
    int field[FIELD_ROWS][FIELD_COLS];
    int status = 0;
    InitField(field);
    if (ReadField(field) != 0) {
        printf("n/a\n");
        status = 1;
    } else if (freopen("/dev/tty", "r", stdin) == NULL) {
        printf("n/a\n");
        status = 1;
    } else {
        RunGame(field); 
    }
    return status;
}

void InitField(int field[FIELD_ROWS][FIELD_COLS]) {
    for (int row = 0; row < FIELD_ROWS; row++) {
        for (int col = 0; col < FIELD_COLS; col++) {
            field[row][col] = 0;
        }
    }
}

int ReadField(int field[FIELD_ROWS][FIELD_COLS]) {
    int row = 0;
    int col = 0;
    int cells = 0;
    int ch = getchar();
    while (ch != EOF && row < FIELD_ROWS) {
        if (ch == '\n') {
            row++;
            col = 0;
        } else if ((ch == '0' || ch == '1') && col < FIELD_COLS) {
            field[row][col] = ch - '0';
            cells++;
            col++;
        }
        ch = getchar();
    }
    return cells == 0;
}

int CountNeighbors(int field[FIELD_ROWS][FIELD_COLS], int row, int col) {
    int count = 0;
    for (int dr = -1; dr <= 1; dr++){
        for (int dc = -1; dc <= 1; dc++) {
            if (dr != 0 || dc != 0) {
                int r = (row + dr + FIELD_ROWS) % FIELD_ROWS;
                int c = (col + dc + FIELD_COLS) % FIELD_COLS;
                count += field[r][c];
            }
        }
    }
    return count;
}

void NextGeneration(int field[FIELD_ROWS][FIELD_COLS]) {
    int next[FIELD_ROWS][FIELD_COLS];
    
    for (int row = 0; row < FIELD_ROWS; row++) {
        for (int col = 0; col < FIELD_COLS; col++) {
            int neighbors = CountNeighbors(field, row, col);
            
            if (field[row][col] == 1) {
                if (neighbors == 2 || neighbors == 3) {
                    next[row][col] = 1;
                } else {
                    next[row][col] = 0;
                }
            } else {
                if (neighbors == 3) {
                    next[row][col] = 1;
                } else {
                    next[row][col] = 0;
                }
            }
        }
    }

    for (int row = 0; row < FIELD_ROWS; row++){
        for (int col = 0; col < FIELD_COLS; col++) {
            field[row][col] = next[row][col];
        }
    }
}

void DrawRow(const int *line, int screen_row) {
    for (int col = 0; col < FIELD_COLS; col++) {
        char symbol;
        if (line[col] == 1) {
            symbol = 'o';
        } else {
            symbol = ' ';
        }
        mvaddch(screen_row, col, symbol);
    }
}

void draw_field(int field[FIELD_ROWS][FIELD_COLS], int delay) {
    for (int row = 0; row < FIELD_ROWS; row++) {
        DrawRow(field[row], row);
    }
    mvprintw(FIELD_ROWS, 0, "Delay: %4d ms   [A] faster   [Z] slower   [Space] quit", delay);
    refresh();
}

int Input(int *delay) {
    int running = 1;
    int ch = getch();
    while (ch != ERR && running) {
        if (ch == ' ') running = 0;
        if ((ch == 'a' || ch == 'A') && *delay > MIN_DELAY) {
            *delay -= DELAY_STEP;
        }
        if ((ch == 'z' || ch == 'Z') && *delay < MAX_DELAY) {
            *delay += DELAY_STEP;
        }
        ch = getch();
    }
    return running;
}

void RunGame(int field[FIELD_ROWS][FIELD_COLS]) {
    int delay = START_DELAY;
    int running = 1;
    initscr();
    noecho();
    curs_set(0);
    nodelay(stdscr, TRUE);
    while (running) {
        draw_field(field, delay);
        running = Input(&delay);
        if (running) {
            napms(delay);
            NextGeneration(field);
        }
    }
    endwin();
}
