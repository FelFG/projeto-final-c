# Dungeon Forge

Roguelike ASCII em C com **ncurses**. Projeto final de laboratório.

## Sobre o jogo
Você é `@`, aventureiro preso em uma dungeon de 4 salas. Colete ouro, poções e
uma espada, enfrente inimigos, derrote o **BOSS** para conseguir a chave, e
use-a para abrir a saída `X`.

## Controles
| Tecla        | Ação                    |
|--------------|-------------------------|
| `W A S D` / setas | Mover              |
| `I`          | Abrir inventário        |
| `H`          | Usar poção (+5 HP)      |
| `P` / `ESC`  | Menu de pausa           |
| `Q`          | Sair                    |

## HUD

```
HP: ████████-- 8/10   GOLD:150   KEYS:1   POT:2   LVL:3   [SWORD]
```

## Elementos
- `@` você  &nbsp; `E` inimigo  &nbsp; `B` boss
- `#` parede  &nbsp; `.` chão  &nbsp; `+` porta  &nbsp; `X` saída
- `$` ouro  &nbsp; `k` chave  &nbsp; `!` poção  &nbsp; `/` espada

## Recursos
- Menu inicial, créditos, pausa, inventário
- HUD completa com barra de HP
- 4 salas conectadas por portas (incluindo boss room)
- Inimigos com IA de perseguição, boss final
- Fog of war (visão limitada em raio)
- Sistema de cores, piscar de inimigos, flash de dano
- Beeps ao coletar item / receber dano / vencer / morrer
- Game over com reinício, tela de vitória

## Compilação

### Linux
```bash
sudo apt install libncurses-dev
make
./jogo
```

### Windows (MSYS2 UCRT64)
```bash
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-ncurses
make
./jogo
```

Sem `make`:
```bash
gcc -Wall -O2 main.c rooms.c player.c enemies.c ui.c -o jogo -lncurses
```

## Estrutura
```
main.c      loop principal, entrada
rooms.c     mapas, geracao, desenho + fog of war
player.c    movimento, colisao, coleta, combate
enemies.c   IA e ataques
ui.c        menus, HUD, telas
game.h      tipos e API compartilhados
```

## Screenshots
Adicione capturas em `screenshots/` depois de compilar.
