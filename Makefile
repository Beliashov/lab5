CC = gcc
CFLAGS = -Wall -Wextra -std=c99

lab5: main.c catalog.c catalog.h
	$(CC) $(CFLAGS) main.c catalog.c -o lab5

clean:
	rm -f lab5

.PHONY: clean

