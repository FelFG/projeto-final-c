#include <stdlib.h>
#include "game.h"

/* IA simples: caminha em direcao ao jogador se estiver perto, senao aleatorio */
static int sign(int v) { return (v > 0) - (v < 0); }

void enemies_update(Room *r, Player *p) {
    for (int i = 0; i < r->enemyCount; i++) {
        Enemy *e = &r->enemies[i];
        if (!e->alive) continue;
        e->blinkOn = !e->blinkOn;

        int dx = 0, dy = 0;
        int dist = abs(e->x - p->x) + abs(e->y - p->y);
        int aggro = e->isBoss ? 30 : 8;

        if (dist <= aggro) {
            if (abs(p->x - e->x) > abs(p->y - e->y)) dx = sign(p->x - e->x);
            else dy = sign(p->y - e->y);
        } else {
            int d = rand() % 5;
            if (d == 0) dx = -1;
            else if (d == 1) dx = 1;
            else if (d == 2) dy = -1;
            else if (d == 3) dy = 1;
        }

        int nx = e->x + dx, ny = e->y + dy;
        if (nx <= 0 || nx >= MAP_COLS - 1 || ny <= 0 || ny >= MAP_ROWS - 1) continue;
        char t = r->tiles[ny][nx];
        if (t == T_WALL || t == T_DOOR || t == T_EXIT) continue;

        /* Colisao com jogador -> dano */
        if (nx == p->x && ny == p->y) {
            int dmg = e->isBoss ? 2 : 1;
            p->hp -= dmg;
            p->damageFlash = 3;
            beep();
            continue;
        }

        /* nao empilhar em outro inimigo */
        int blocked = 0;
        for (int j = 0; j < r->enemyCount; j++) {
            if (i == j || !r->enemies[j].alive) continue;
            if (r->enemies[j].x == nx && r->enemies[j].y == ny) { blocked = 1; break; }
        }
        if (blocked) continue;

        e->x = nx; e->y = ny;
    }
}
