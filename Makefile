# Compiler setup.
CC=gcc
CFLAGS=-Wall -Wextra -std=c99

TARGETS=window_join akari helicopters

build: $(TARGETS)

window_join: window_join.c
	$(CC) $(CFLAGS) window_join.c -o window_join

akari: akari.c
	$(CC) $(CFLAGS) akari.c -o akari

helicopters: helicopters.c
	$(CC) $(CFLAGS) helicopters.c -o helicopters

clean:
	rm -f $(TARGETS)

.PHONY: build clean
