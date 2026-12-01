CC = gcc
CFLAGS = -std=c99 -Wall -Wextra

all: programa

programa: binary_tree.c main.c binary_tree.h
	$(CC) $(CFLAGS) binary_tree.c main.c -o programa

clean:
	rm -f programa
