#include <curses.h>
#include <stdlib.h>
#include "game.h"

void initMap(char map[ROWS][COLS]) {

    char initialMap[ROWS][COLS] = {

        "###################",
        "#P.......#.......#",
        "#.#####..#..##...#",
        "#........#.......#",
        "#..######....##..#",
        "#...............E#",
        "#..#######..###..#",
        "#.................",
        "#.................",
        "###################"
    };

    for(int i = 0; i < ROWS; i++) {

        for(int j = 0; j < COLS; j++) {

            map[i][j] = initialMap[i][j];
        }
    }
}

void drawMap(char map[ROWS][COLS]) {

    for(int i = 0; i < ROWS; i++) {

        for(int j = 0; j < COLS; j++) {

            char current = map[i][j];

            switch(current) {

                case '#':

                    attron(COLOR_PAIR(1));

                    mvprintw(i, j, "%c", current);

                    attroff(COLOR_PAIR(1));

                    break;

                case 'P':

                    attron(COLOR_PAIR(2));

                    mvprintw(i, j, "%c", current);

                    attroff(COLOR_PAIR(2));

                    break;

                case 'E':

                    attron(COLOR_PAIR(3));

                    mvprintw(i, j, "%c", current);

                    attroff(COLOR_PAIR(3));

                    break;

                default:

                    mvprintw(i, j, "%c", current);
            }
        }
    }

    refresh();
}

void movePlayer(
    char map[ROWS][COLS],
    int *playerX,
    int *playerY,
    char move
) {

    int newX = *playerX;
    int newY = *playerY;

    switch(move) {

        case 'w':
            newX--;
            break;

        case 's':
            newX++;
            break;

        case 'a':
            newY--;
            break;

        case 'd':
            newY++;
            break;
    }

    if(map[newX][newY] != '#') {

        if(map[newX][newY] == 'E') {

            clear();

            mvprintw(10, 10, "VOCE ESCAPOU DA DUNGEON!");

            refresh();

            getch();

            endwin();

            exit(0);
        }

        map[*playerX][*playerY] = '.';

        *playerX = newX;
        *playerY = newY;

        map[*playerX][*playerY] = 'P';
    }
}