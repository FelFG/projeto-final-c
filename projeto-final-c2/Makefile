CC     = gcc
# Tenta ncursesw (MSYS2 UCRT64 / Linux moderno); se falhar, tenta ncurses
PKG   := $(shell pkg-config --exists ncursesw && echo ncursesw || (pkg-config --exists ncurses && echo ncurses))

CFLAGS = -Wall -Wextra -O2 -std=c11 $(shell pkg-config --cflags $(PKG) 2>/dev/null)
LDLIBS = $(shell pkg-config --libs   $(PKG) 2>/dev/null)

# Fallback caso pkg-config nao ache nada (MSYS2 UCRT64)
ifeq ($(strip $(LDLIBS)),)
CFLAGS += -I/ucrt64/include/ncursesw -I/ucrt64/include/ncurses
LDLIBS  = -L/ucrt64/lib -lncursesw
endif

SRC = main.c rooms.c player.c enemies.c ui.c
OBJ = $(SRC:.c=.o)
BIN = jogo

all: $(BIN)

$(BIN): $(OBJ)
	$(CC) $(OBJ) -o $(BIN) $(LDLIBS)

%.o: %.c game.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(BIN) $(BIN).exe

.PHONY: all clean
