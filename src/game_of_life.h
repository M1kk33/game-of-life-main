#ifndef GAME_OF_LIFE_H
#define GAME_OF_LIFE_H

#define FIELD_ROWS 25
#define FIELD_COLS 80

#define MIN_DELAY 50
#define MAX_DELAY 1000
#define DELAY_STEP 50
#define START_DELAY 300

void InitField(int field[FIELD_ROWS][FIELD_COLS]);
int ReadField(int field[FIELD_ROWS][FIELD_COLS]);
int CountNeighbors(int field[FIELD_ROWS][FIELD_COLS], int row, int col);
void NextGeneration(int field[FIELD_ROWS][FIELD_COLS]);
void DrawRow(const int *line, int screen_row);
void DrawField(int field[FIELD_ROWS][FIELD_COLS], int delay);
int Input(int *delay);
void RunGame(int field[FIELD_ROWS][FIELD_COLS]);

#endif 
