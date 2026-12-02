/*
 * count.c - checks and times your count_letters_threaded
 *
 * Usage: ./count NUM_THREADS NUM_CHARS
 *
 * Makes NUM_CHARS random lowercase letters, counts them without threads and
 * then with NUM_THREADS threads, checks that the two counts match, and
 * prints how long each took. For example:
 *
 *     $ ./count 4 20000000
 *     Counting 20000000 letters with 4 thread(s)
 *     Correct: the threaded counts match the unthreaded counts
 *     Unthreaded time: 0.055 s
 *     Threaded time:   0.022 s (2.50x the speed of unthreaded)
 *
 * You don't need to change this file; you only edit and submit
 * letter_count.c. The autograder uses its own version of this program.
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "letter_count.h"

/**
 * Fills letters[0..n-1] with random lowercase letters.
 *
 * srand sets where rand's sequence of "random" numbers starts. Using the same
 * starting point (16) every time gives the same letters on every run, so if
 * the counts change from one run to the next, the threads are the reason.
 *
 * Note that letters is not a C string: there is no '\0' at the end, so the
 * counting functions are told how many letters there are.
 */
static void make_random_letters(char *letters, int n) {
    srand(16);
    for (int i = 0; i < n; i++) {
        letters[i] = 'a' + rand() % 26;    // rand() % 26 is 0..25, so 'a'..'z'
    }
}

/**
 * Compares the threaded counts (actual) with the unthreaded counts
 * (expected), which are correct because only one thread made them.
 *
 * Prints a line for each letter whose counts differ, and returns how far off
 * the counts are, added up over all 26 letters (0 means they all match).
 */
static long compare_counts(int *expected, int *actual) {
    long total_off = 0;
    for (int i = 0; i < 26; i++) {
        int off = abs(actual[i] - expected[i]);
        if (off != 0) {
            // 'a' + i is the letter for index i: 'a' + 0 is 'a', 'a' + 1 is 'b', ...
            printf("%c: expected %d, got %d (off by %d)\n", 'a' + i, expected[i], actual[i], off);
        }
        total_off += off;
    }
    return total_off;
}

/**
 * Returns the seconds that have passed since start, which must be a time
 * from clock_gettime(CLOCK_MONOTONIC, ...).
 *
 * A struct timespec splits a time into whole seconds (tv_sec) and the
 * nanoseconds after that (tv_nsec, 0 to 999,999,999). One second is 1e9
 * nanoseconds.
 */
static double seconds_since(struct timespec start) {
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    return (now.tv_sec - start.tv_sec) + (now.tv_nsec - start.tv_nsec) / 1e9;
}

int main(int argc, char **argv) {
    // Read the two numbers from the command line
    if (argc != 3) {
        printf("Usage: ./count NUM_THREADS NUM_CHARS\n");
        return 1;
    }
    int num_threads = atoi(argv[1]);
    int num_chars = atoi(argv[2]);
    if (num_threads < 1 || num_chars < 1) {
        printf("NUM_THREADS and NUM_CHARS must be at least 1\n");
        return 1;
    }

    // One byte per letter; 20 million letters is about 20 MB
    char *letters = malloc(num_chars);
    if (letters == NULL) {
        printf("Not enough memory for %d letters\n", num_chars);
        return 1;
    }
    make_random_letters(letters, num_chars);
    printf("Counting %d letters with %d thread(s)\n", num_chars, num_threads);

    // To time something, read the clock before and after it.
    // CLOCK_MONOTONIC measures elapsed time and never jumps if the system
    // clock is changed (for example, when the computer syncs its clock).
    struct timespec start;

    // First count without threads: this is the correct answer
    int unthreaded_counts[26] = {0};
    clock_gettime(CLOCK_MONOTONIC, &start);
    count_letters_unthreaded(unthreaded_counts, letters, num_chars);
    double unthreaded_time = seconds_since(start);

    // Then count with threads, using your count_letters_threaded
    int threaded_counts[26] = {0};
    clock_gettime(CLOCK_MONOTONIC, &start);
    count_letters_threaded(threaded_counts, letters, num_chars, num_threads);
    double threaded_time = seconds_since(start);

    // Check the threaded counts against the correct ones
    long total_off = compare_counts(unthreaded_counts, threaded_counts);
    if (total_off == 0) {
        printf("Correct: the threaded counts match the unthreaded counts\n");
    } else {
        printf("WRONG: the counts are off by %ld in total\n", total_off);
    }

    // Speed relative to unthreaded: 2.00x means the threaded version took half
    // as long; 0.50x means it took twice as long
    printf("Unthreaded time: %.3f s\n", unthreaded_time);
    printf("Threaded time:   %.3f s (%.2fx the speed of unthreaded)\n",
           threaded_time, unthreaded_time / threaded_time);

    free(letters);
    return 0;
}
