#ifndef GAME_H
#define GAME_H

#include <ncurses.h>

/* ================= CONSTANTES ================= */
#define MAP_ROWS 20
#define MAP_COLS 60

#define MAX_ENEMIES 10
#define MAX_ITEMS   20
#define MAX_ROOMS   4

#define FOG_RADIUS  5

/* Tiles */
#define T_WALL   '#'
#define T_FLOOR  '.'
#define T_DOOR   '+'
#define T_EXIT   'X'
#define T_KEY    'k'
#define T_GOLD   '$'
#define T_POTION '!'
#define T_SWORD  '/'
#define T_PLAYER '@'

/* Pares de cor */
enum {
    C_WALL = 1,
    C_FLOOR,
    C_PLAYER,
    C_ENEMY,
    C_BOSS,
    C_ITEM,
    C_EXIT,
    C_HUD,
    C_DANGER,
    C_TITLE,
    C_DOOR
};

/* ================= ESTRUTURAS ================= */
typedef struct {
    int x, y;
    int hp, maxHp;
    int gold;
    int keys;
    int potions;
    int hasSword;
    int level;
    int damageFlash;   /* frames restantes de flash de dano */
} Player;

typedef struct {
    int x, y;
    int hp;
    int alive;
    int isBoss;
    int blinkOn;
} Enemy;

typedef struct {
    int x, y;
    char type;   /* T_GOLD, T_KEY, T_POTION, T_SWORD */
    int taken;
} Item;

typedef struct {
    char tiles[MAP_ROWS][MAP_COLS];
    Enemy enemies[MAX_ENEMIES];
    int enemyCount;
    Item items[MAX_ITEMS];
    int itemCount;
    int hasExit;
    int exitX, exitY;
} Room;

typedef struct {
    Room rooms[MAX_ROOMS];
    int currentRoom;
    int totalRooms;
} World;

/* ================= API ================= */
/* rooms.c */
void world_init(World *w);
Room* world_current(World *w);
void room_draw(Room *r, Player *p);

/* player.c */
void player_init(Player *p, Room *r);
void player_try_move(Player *p, World *w, int dx, int dy);

/* enemies.c */
void enemies_update(Room *r, Player *p);
void enemy_hit(Enemy *e, Player *p);

/* ui.c */
void ui_init_colors(void);
void ui_draw_hud(Player *p, World *w);
void ui_title_screen(void);
void ui_credits_screen(void);
void ui_pause_menu(Player *p, int *quit);
void ui_inventory(Player *p);
void ui_game_over(void);
void ui_victory(Player *p);
int  ui_main_menu(void);  /* retorna 0=jogar, 1=créditos, 2=sair */

/* util */
void beep_short(void);

#endif
