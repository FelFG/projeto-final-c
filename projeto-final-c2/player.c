#include <stdlib.h>
#include "game.h"

void player_init(Player *p, Room *r) {
    (void)r;
    p->x = 2; p->y = 2;
    p->hp = 10; p->maxHp = 10;
    p->gold = 0; p->keys = 0; p->potions = 0;
    p->hasSword = 0;
    p->level = 1;
    p->damageFlash = 0;
}

static Enemy* enemyAt(Room *r, int x, int y) {
    for (int i = 0; i < r->enemyCount; i++)
        if (r->enemies[i].alive && r->enemies[i].x == x && r->enemies[i].y == y)
            return &r->enemies[i];
    return NULL;
}

static Item* itemAt(Room *r, int x, int y) {
    for (int i = 0; i < r->itemCount; i++)
        if (!r->items[i].taken && r->items[i].x == x && r->items[i].y == y)
            return &r->items[i];
    return NULL;
}

void player_try_move(Player *p, World *w, int dx, int dy) {
    Room *r = world_current(w);
    int nx = p->x + dx, ny = p->y + dy;

    /* Fronteiras -> troca de sala pela porta '+' */
    if (nx < 0 || nx >= MAP_COLS || ny < 0 || ny >= MAP_ROWS) return;

    char tile = r->tiles[ny][nx];

    /* Porta = ir para prox sala */
    if (tile == T_DOOR) {
        if (w->currentRoom < w->totalRooms - 1) {
            w->currentRoom++;
            p->level++;
            Room *nr = world_current(w);
            /* posicao de entrada: procurar '+' na borda oposta */
            if (nx == MAP_COLS - 1) { p->x = 1; }
            else if (nx == 0)       { p->x = MAP_COLS - 2; }
            if (ny == MAP_ROWS - 1) { p->y = 1; }
            else if (ny == 0)       { p->y = MAP_ROWS - 2; }
            /* garantir que a celula de destino seja piso */
            if (nr->tiles[p->y][p->x] == T_WALL) {
                for (int i = 1; i < MAP_ROWS - 1; i++) {
                    if (nr->tiles[i][p->x] != T_WALL) { p->y = i; break; }
                }
            }
            beep_short();
        }
        return;
    }

    /* Saida da dungeon */
    if (tile == T_EXIT) {
        if (p->keys > 0) {
            p->keys--;
            ui_victory(p);
            endwin();
            exit(0);
        } else {
            /* precisa de chave */
            mvprintw(MAP_ROWS, 0, "A porta esta trancada! Precisa de uma CHAVE.");
            beep();
            refresh();
            napms(600);
            return;
        }
    }

    /* Parede */
    if (tile == T_WALL) return;

    /* Inimigo -> ataca */
    Enemy *e = enemyAt(r, nx, ny);
    if (e) {
        int dmg = p->hasSword ? 3 : 1;
        e->hp -= dmg;
        e->blinkOn = 0;
        if (e->hp <= 0) {
            e->alive = 0;
            if (e->isBoss) {
                /* boss dropa chave */
                for (int i = 0; i < r->itemCount; i++) {
                    if (r->items[i].taken) {
                        r->items[i].taken = 0;
                        r->items[i].x = e->x; r->items[i].y = e->y;
                        r->items[i].type = T_KEY;
                        break;
                    }
                }
                if (r->itemCount < MAX_ITEMS) {
                    Item *it = &r->items[r->itemCount++];
                    it->x = e->x; it->y = e->y; it->type = T_KEY; it->taken = 0;
                }
            }
            beep_short();
        }
        return;
    }

    /* Item -> coletar */
    Item *it = itemAt(r, nx, ny);
    if (it) {
        switch (it->type) {
            case T_GOLD:   p->gold += 10; break;
            case T_KEY:    p->keys += 1; break;
            case T_POTION: p->potions += 1; break;
            case T_SWORD:  p->hasSword = 1; break;
        }
        it->taken = 1;
        beep_short();
    }

    p->x = nx; p->y = ny;
}
