#ifndef LETTER_COUNT_H
#define LETTER_COUNT_H

#include <pthread.h>

/** What one thread needs to count its part of the input */
typedef struct {
    int *counts;            // shared by all threads: counts[0] is 'a', ..., counts[25] is 'z'
    char *letters;          // shared by all threads
    int start, end;         // this thread counts letters[start] up to, but not including, letters[end]
    pthread_mutex_t *lock;  // shared by all threads; protects counts (Part 2)
} tally_arg;

/** Counts the letters in letters[0..num_chars-1] into counts, with no threads */
void count_letters_unthreaded(int *counts, char *letters, int num_chars);

/** Counts the letters in letters[0..num_chars-1] into counts, using num_threads threads */
void count_letters_threaded(int *counts, char *letters, int num_chars, int num_threads);

/** The function each thread runs; argument is a tally_arg * */
void *threaded_tally(void *argument);

#endif
