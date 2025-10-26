#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>
#include <assert.h>

// Memory management
#define MALLOC(size) malloc(size)
#define CALLOC(count, size) calloc(count, size)
#define REALLOC(ptr, size) realloc(ptr, size)
#define FREE(ptr) free(ptr)

// Error handling
#define ERROR_MSG(msg) fprintf(stderr, "Error: %s (%s:%d)\n", msg, __FILE__, __LINE__)
#define WARNING_MSG(msg) fprintf(stderr, "Warning: %s (%s:%d)\n", msg, __FILE__, __LINE__)

// Math utilities
//returns minimum of two values
#define MIN(a, b) ((a) < (b) ? (a) : (b))  
// returns maximum of two values
#define MAX(a, b) ((a) > (b) ? (a) : (b)) 
//returns absoluter value
#define ABS(x) ((x) < 0 ? -(x) : (x))          

// Double comparison with tolerance
#define DOUBLE_EQ(a, b, tol) (fabs((a) - (b)) < (tol))

// Timing utilities
typedef struct timespec TimeSpec;

static inline void start_timer(TimeSpec* start) {    //start timing a code section
    clock_gettime(CLOCK_MONOTONIC, start);   // uses monotic clock (unaffected by system time changes)
}

static inline double end_timer(TimeSpec* start) {   //end timing and return duration in miliseconds
    TimeSpec end;
    clock_gettime(CLOCK_MONOTONIC, &end);  //get current time
    return (end.tv_sec - start->tv_sec) * 1000.0 +     //convert seconds to milliseconds
           (end.tv_nsec - start->tv_nsec) / 1000000.0; //convert nanoseconds to milliseconds
}

// Random number generation
void init_random();   // Seed random number generator (call once at startup)
int random_int(int min, int max);  // Generate random integer in range [min, max]
double random_double(double min, double max);   // Generate random double in range [min, max]

// Array utilities
void shuffle_array(int* array, int size);   // Randomly shuffle an integer array (Fisher-Yates)
int* generate_random_permutation(int size);   // Generate random permutation of [0, size-1]

// String utilities
char* string_duplicate(const char* str);   //create heap allocated copy of string
bool string_ends_with(const char* str, const char* suffix);  //check if string ends with given suffix

#endif             
