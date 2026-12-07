CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic

.PHONY: all clean

all: microgrid

microgrid: microgrid.c
	$(CC) $(CFLAGS) -o $@ $< -lm

clean:
	rm -f microgrid
