CC=gcc
CFLAGS=-Wall -Wextra -std=c11

build:
	$(CC) $(CFLAGS) src/*.c -o bin/app

test:
	$(CC) $(CFLAGS) -DTEST src/*.c tests/test.c -o bin/test && ./bin/test

clean:
	rm -f bin/*
