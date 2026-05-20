#include <ncurses.h>
#include "game.h"

int main() {

    char map[ROWS][COLS];

    int playerX = 1;
    int playerY = 1;

    int ch;

    initMap(map);

    initscr();

    cbreak();

    noecho();

    keypad(stdscr, TRUE);

    curs_set(0);

    start_color();

    init_pair(1, COLOR_RED, COLOR_BLACK);

    init_pair(2, COLOR_GREEN, COLOR_BLACK);

    init_pair(3, COLOR_YELLOW, COLOR_BLACK);

    while(1) {

        clear();

        drawMap(map);

        mvprintw(12, 0, "Use WASD ou SETAS");

        ch = getch();

        switch(ch) {

            case 'w':
            case KEY_UP:

                movePlayer(
                    map,
                    &playerX,
                    &playerY,
                    'w'
                );

                break;

            case 's':
            case KEY_DOWN:

                movePlayer(
                    map,
                    &playerX,
                    &playerY,
                    's'
                );

                break;

            case 'a':
            case KEY_LEFT:

                movePlayer(
                    map,
                    &playerX,
                    &playerY,
                    'a'
                );

                break;

            case 'd':
            case KEY_RIGHT:

                movePlayer(
                    map,
                    &playerX,
                    &playerY,
                    'd'
                );

                break;
        }
    }

    endwin();

    return 0;
}