CC ?= cc
CFLAGS ?= -O2 -Wall -Wextra -std=c99

all: feed-audit

feed-audit: src/main.c src/feedaudit.c src/feedaudit.h
	$(CC) $(CFLAGS) -o $@ src/main.c src/feedaudit.c

test: tests/test.c src/feedaudit.c src/feedaudit.h
	$(CC) $(CFLAGS) -o tests/run tests/test.c src/feedaudit.c -lm
	./tests/run

clean:
	rm -f feed-audit tests/run

.PHONY: all test clean
