CC ?= cc
CFLAGS ?= -std=c99 -O2 -Wall -Wextra -pedantic

2048: 2048.c
	$(CC) $(CFLAGS) -o $@ 2048.c

test: tests/test_2048
	./tests/test_2048
	./tests/play_test.sh ./2048

tests/test_2048: tests/test_2048.c 2048.c 2048
	$(CC) $(CFLAGS) -o $@ tests/test_2048.c

clean:
	rm -f 2048 2048.exe tests/test_2048

.PHONY: test clean
