# LOG do Projeto

## Sessão 1 – 20/05/2026
### Implementado
- Estrutura inicial, GitHub, ncurses no MSYS2
- Mapa único, movimentação, cores básicas, saída da dungeon
- Organização em `main.c` / `game.c` / `game.h`

### Dificuldade
Configurar ncurses no Windows via MSYS2/UCRT64.

### Resolução
Usar terminal UCRT64 e `pacman -S mingw-w64-ucrt-x86_64-ncurses`.

### Linhas escritas
~250

---

## Sessão 2 – Refatoração + Gameplay completo
### Implementado
- **Menus**: tela inicial com logo ASCII, "Pressione ENTER", créditos, menu principal (Jogar/Créditos/Sair), menu de pausa (Continuar/Inventário/Sair)
- **HUD**: barra de HP com blocos, ouro, chaves, poções, nível, indicador de espada, linha de instruções
- **Múltiplas salas**: 4 salas conectadas por portas `+` (entrada, labirinto, sala aberta, boss room)
- **Inimigos**: `E` com IA de perseguição em raio, movimento automático, piscar por frame, colisão causa dano
- **Boss**: `B` com 10 HP, aggro global, dropa chave ao morrer
- **Itens**: ouro `$`, chave `k`, poção `!`, espada `/` (dano +2)
- **Inventário**: tecla `I`, usar poção com `H`
- **Vitória**: chave obrigatória para abrir a saída `X`; tela ASCII de vitória
- **Derrota**: HP zero → game over ASCII → reiniciar com `R`
- **Fog of war**: visão em raio circular (raio 5)
- **Efeitos**: `A_BLINK` na saída, flash de dano no jogador (COLOR_PAIR trocado + blink), inimigos alternando A_DIM
- **Sons**: `beep()` em coleta, dano, morte, vitória
- **Modularização**: separado em `main.c`, `rooms.c`, `player.c`, `enemies.c`, `ui.c`, `game.h`
- **Build**: `Makefile` com regras `all` e `clean`

### Dificuldade
Coordenar input não-bloqueante (`nodelay`) para animar inimigos sem travar o
jogador, e ao mesmo tempo ter menus modais que precisam de input bloqueante.

### Resolução
Alternar `nodelay(stdscr, TRUE/FALSE)` na entrada e saída dos menus. Inimigos
avançam a cada N ticks do loop principal para não ficarem rápidos demais.

### Próximo passo
- Save/load em arquivo `.sav`
- NPCs com diálogos
- Timer e ranking por tempo
- Mais salas / sala secreta

### Linhas escritas nesta sessão
~750
