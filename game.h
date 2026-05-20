#ifndef GAME_H
#define GAME_H

#define ROWS 10
#define COLS 20

void initMap(char map[ROWS][COLS]);

void drawMap(char map[ROWS][COLS]);

void movePlayer(
    char map[ROWS][COLS],
    int *playerX,
    int *playerY,
    char move
);

#endif