CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11
LDLIBS = -lncurses

all: game_of_life

game_of_life: game_of_life.c game_of_life.h
	$(CC) $(CFLAGS) game_of_life.c -o game_of_life $(LDLIBS)

clean:
	rm -f game_of_life

.PHONY: all clean
