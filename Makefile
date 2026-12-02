# Makefile

CC = clang
CFLAGS = -Wall -Wextra -g -pthread

all: count

count: count.c letter_count.c letter_count.h
	$(CC) $(CFLAGS) count.c letter_count.c -o $@

# Part 4: the same program, built with ThreadSanitizer to detect data races
tsan: count.c letter_count.c letter_count.h
	$(CC) $(CFLAGS) -O1 -fsanitize=thread count.c letter_count.c -o count_tsan

clean:
	/bin/rm -f count count_tsan
