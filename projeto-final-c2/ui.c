#include <string.h>
#include <stdlib.h>
#include "game.h"

void ui_init_colors(void) {
    start_color();
    use_default_colors();
    init_pair(C_WALL,   COLOR_WHITE,   COLOR_BLACK);
    init_pair(C_FLOOR,  COLOR_BLACK,   COLOR_BLACK);
    init_pair(C_PLAYER, COLOR_GREEN,   COLOR_BLACK);
    init_pair(C_ENEMY,  COLOR_RED,     COLOR_BLACK);
    init_pair(C_BOSS,   COLOR_MAGENTA, COLOR_BLACK);
    init_pair(C_ITEM,   COLOR_YELLOW,  COLOR_BLACK);
    init_pair(C_EXIT,   COLOR_CYAN,    COLOR_BLACK);
    init_pair(C_HUD,    COLOR_WHITE,   COLOR_BLUE);
    init_pair(C_DANGER, COLOR_RED,     COLOR_BLACK);
    init_pair(C_TITLE,  COLOR_YELLOW,  COLOR_BLACK);
    init_pair(C_DOOR,   COLOR_YELLOW,  COLOR_BLACK);
    init_pair(C_FLOOR,  COLOR_WHITE,   COLOR_BLACK);
}

void beep_short(void) { beep(); }

void ui_draw_hud(Player *p, World *w) {
    int row = MAP_ROWS;
    attron(COLOR_PAIR(C_HUD));
    for (int j = 0; j < MAP_COLS; j++) mvaddch(row, j, ' ');
    for (int j = 0; j < MAP_COLS; j++) mvaddch(row + 1, j, ' ');

    /* Barra HP */
    mvprintw(row, 1, "HP: ");
    int bars = (p->hp * 10) / (p->maxHp > 0 ? p->maxHp : 1);
    if (bars < 0) bars = 0;
    for (int i = 0; i < 10; i++) {
        addch(i < bars ? ACS_CKBOARD : '-');
    }
    printw(" %d/%d", p->hp, p->maxHp);

    mvprintw(row, 25, "GOLD:%d", p->gold);
    mvprintw(row, 35, "KEYS:%d", p->keys);
    mvprintw(row, 43, "POT:%d",  p->potions);
    mvprintw(row, 51, "LVL:%d",  p->level);
    if (p->hasSword) mvprintw(row, MAP_COLS - 10, "[SWORD]");

    mvprintw(row + 1, 1,
        "WASD/setas mover  I inventario  P pausa  Q sair  H usar pocao");
    attroff(COLOR_PAIR(C_HUD));

    (void)w;
}

/* -------- Telas -------- */

static const char *LOGO[] = {
"  ____                                       _____                              ",
" |  _ \\ _   _ _ __   __ _  ___  ___  _ __   |  ___|__  _ __ __ _  ___          ",
" | | | | | | | '_ \\ / _` |/ _ \\/ _ \\| '_ \\  | |_ / _ \\| '__/ _` |/ _ \\    ",
" | |_| | |_| | | | | (_| |  __/ (_) | | | | |  _| (_) | | | (_| |  __/          ",
" |____/ \\__,_|_| |_|\\__, |\\___|\\___/|_| |_| |_|  \\___/|_|  \\__, |\\___|   ",
"                    |___/                                  |___/                "
};

void ui_title_screen(void) {
    clear();
    attron(COLOR_PAIR(C_TITLE) | A_BOLD);
    int rows = sizeof(LOGO) / sizeof(LOGO[0]);
    for (int i = 0; i < rows; i++) mvprintw(3 + i, 4, "%s", LOGO[i]);
    attroff(COLOR_PAIR(C_TITLE) | A_BOLD);

    attron(A_BLINK);
    mvprintw(14, 20, ">>> Pressione ENTER para comecar <<<");
    attroff(A_BLINK);
    refresh();
    int c;
    while ((c = getch()) != '\n' && c != KEY_ENTER && c != ' ') { }
}

void ui_credits_screen(void) {
    clear();
    attron(COLOR_PAIR(C_TITLE) | A_BOLD);
    mvprintw(2, 20, "=== CREDITOS ===");
    attroff(COLOR_PAIR(C_TITLE) | A_BOLD);
    mvprintw(5,  10, "Dungeon Forge - Projeto Final de Laboratorio de C");
    mvprintw(7,  10, "Programacao ...... Felipe Milagres");
    mvprintw(8,  10, "Engine ........... ncurses");
    mvprintw(9,  10, "Design ASCII ..... Inpirado em Adventure 1980");
    mvprintw(11, 10, "Agradecimentos ao professor Rúben.");
    mvprintw(14, 10, "Pressione qualquer tecla para voltar.");
    refresh();
    getch();
}

int ui_main_menu(void) {
    const char *items[] = { "Jogar", "Creditos", "Sair" };
    int n = 3, sel = 0;
    while (1) {
        clear();
        attron(COLOR_PAIR(C_TITLE) | A_BOLD);
        mvprintw(2, 20, "=== DUNGEON FORGE ===");
        attroff(COLOR_PAIR(C_TITLE) | A_BOLD);
        for (int i = 0; i < n; i++) {
            if (i == sel) attron(A_REVERSE);
            mvprintw(6 + i * 2, 24, " %s ", items[i]);
            if (i == sel) attroff(A_REVERSE);
        }
        mvprintw(14, 20, "Use setas + ENTER");
        refresh();
        int c = getch();
        if (c == KEY_UP || c == 'w')   sel = (sel - 1 + n) % n;
        if (c == KEY_DOWN || c == 's') sel = (sel + 1) % n;
        if (c == '\n' || c == KEY_ENTER || c == ' ') return sel;
        if (c == 'q') return 2;
    }
}

void ui_pause_menu(Player *p, int *quit) {
    const char *items[] = { "Continuar", "Inventario", "Sair" };
    int n = 3, sel = 0;
    while (1) {
        clear();
        attron(COLOR_PAIR(C_TITLE) | A_BOLD);
        mvprintw(2, 20, "== PAUSA ==");
        attroff(COLOR_PAIR(C_TITLE) | A_BOLD);
        for (int i = 0; i < n; i++) {
            if (i == sel) attron(A_REVERSE);
            mvprintw(5 + i * 2, 24, " %s ", items[i]);
            if (i == sel) attroff(A_REVERSE);
        }
        refresh();
        int c = getch();
        if (c == KEY_UP || c == 'w')   sel = (sel - 1 + n) % n;
        if (c == KEY_DOWN || c == 's') sel = (sel + 1) % n;
        if (c == '\n' || c == KEY_ENTER) {
            if (sel == 0) return;
            if (sel == 1) { ui_inventory(p); }
            if (sel == 2) { *quit = 1; return; }
        }
        if (c == 'p' || c == 27) return;
    }
}

void ui_inventory(Player *p) {
    clear();
    attron(COLOR_PAIR(C_TITLE) | A_BOLD);
    mvprintw(2, 20, "=== INVENTARIO ===");
    attroff(COLOR_PAIR(C_TITLE) | A_BOLD);
    mvprintw(5,  10, "Ouro ........ %d", p->gold);
    mvprintw(6,  10, "Chaves ...... %d", p->keys);
    mvprintw(7,  10, "Pocoes ...... %d", p->potions);
    mvprintw(8,  10, "Espada ...... %s", p->hasSword ? "SIM (+dano)" : "nao");
    mvprintw(9,  10, "HP .......... %d/%d", p->hp, p->maxHp);
    mvprintw(11, 10, "H = usar pocao (+5 HP)   qualquer tecla = voltar");
    refresh();
    int c = getch();
    if ((c == 'h' || c == 'H') && p->potions > 0 && p->hp < p->maxHp) {
        p->potions--;
        p->hp += 5;
        if (p->hp > p->maxHp) p->hp = p->maxHp;
        beep_short();
    }
}

void ui_game_over(void) {
    clear();
    attron(COLOR_PAIR(C_DANGER) | A_BOLD);
    const char *g[] = {
      "   ____                        ___                 ",
      "  / ___| __ _ _ __ ___   ___  / _ \\__   _____ _ __ ",
      " | |  _ / _` | '_ ` _ \\ / _ \\| | | \\ \\ / / _ \\ '__|",
      " | |_| | (_| | | | | | |  __/| |_| |\\ V /  __/ |   ",
      "  \\____|\\__,_|_| |_| |_|\\___(_)___/  \\_/ \\___|_|   "
    };
    for (int i = 0; i < 5; i++) mvprintw(4 + i, 6, "%s", g[i]);
    attroff(COLOR_PAIR(C_DANGER) | A_BOLD);
    mvprintw(12, 20, "Voce foi derrotado na dungeon.");
    mvprintw(14, 20, "Pressione R para reiniciar ou Q para sair.");
    beep();
    refresh();
    while (1) {
        int c = getch();
        if (c == 'r' || c == 'R') return;
        if (c == 'q' || c == 'Q') { endwin(); exit(0); }
    }
}

void ui_victory(Player *p) {
    clear();
    attron(COLOR_PAIR(C_EXIT) | A_BOLD);
    const char *v[] = {
      " __     __ ___   ____   ___    ____   ___    _    _ ",
      " \\ \\   / /|_ _| / ___| / _ \\  |  _ \\ |_ _|  / \\  | |",
      "  \\ \\ / /  | | | |    | | | | | |_) | | |  / _ \\ | |",
      "   \\ V /   | | | |___ | |_| | |  _ <  | | / ___ \\|_|",
      "    \\_/   |___| \\____| \\___/  |_| \\_\\|___/_/   \\_(_)"
    };
    for (int i = 0; i < 5; i++) mvprintw(3 + i, 4, "%s", v[i]);
    attroff(COLOR_PAIR(C_EXIT) | A_BOLD);
    mvprintw(11, 10, "Voce escapou da dungeon!");
    mvprintw(13, 10, "Ouro final : %d", p->gold);
    mvprintw(14, 10, "Nivel      : %d", p->level);
    mvprintw(16, 10, "Pressione qualquer tecla para sair.");
    beep(); napms(100); beep();
    refresh();
    getch();
}
