/*
 * DUNGEON FORGE - Projeto Final Laboratorio de C
 * Roguelike ASCII com ncurses.
 *
 * Controles:
 *   WASD ou setas  - mover
 *   I              - inventario
 *   H              - usar pocao (+5 HP)
 *   P / ESC        - pausar
 *   Q              - sair
 */
#include <stdlib.h>
#include <time.h>
#include <ncurses.h>
#include "game.h"

static void run_game(void) {
    World world;
    Player player;

restart:
    world_init(&world);
    player_init(&player, world_current(&world));

    nodelay(stdscr, TRUE);   /* input nao bloqueante para animar inimigos */
    int tick = 0;

    while (1) {
        Room *r = world_current(&world);

        erase();
        room_draw(r, &player);
        ui_draw_hud(&player, &world);
        refresh();

        int c = getch();
        int moved = 0;
        switch (c) {
            case 'w': case KEY_UP:    player_try_move(&player, &world,  0, -1); moved = 1; break;
            case 's': case KEY_DOWN:  player_try_move(&player, &world,  0,  1); moved = 1; break;
            case 'a': case KEY_LEFT:  player_try_move(&player, &world, -1,  0); moved = 1; break;
            case 'd': case KEY_RIGHT: player_try_move(&player, &world,  1,  0); moved = 1; break;
            case 'i': case 'I': ui_inventory(&player); break;
            case 'h': case 'H':
                if (player.potions > 0 && player.hp < player.maxHp) {
                    player.potions--;
                    player.hp += 5;
                    if (player.hp > player.maxHp) player.hp = player.maxHp;
                    beep_short();
                }
                break;
            case 'p': case 27: {
                int quit = 0;
                nodelay(stdscr, FALSE);
                ui_pause_menu(&player, &quit);
                nodelay(stdscr, TRUE);
                if (quit) { endwin(); exit(0); }
                break;
            }
            case 'q': case 'Q': endwin(); exit(0);
        }

        /* Inimigos se movem em ticks (bem mais lento que o jogador) */
        tick++;
        if (tick % 8 == 0) {
            enemies_update(r, &player);
        }

        if (player.hp <= 0) {
            nodelay(stdscr, FALSE);
            ui_game_over();
            goto restart;
        }

        napms(60);
    }
}

int main(void) {
    srand((unsigned)time(NULL));

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    ui_init_colors();

    ui_title_screen();

    while (1) {
        nodelay(stdscr, FALSE);
        int choice = ui_main_menu();
        if (choice == 0) run_game();
        else if (choice == 1) ui_credits_screen();
        else break;
    }

    endwin();
    return 0;
}
