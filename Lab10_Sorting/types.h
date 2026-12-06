#ifndef TYPES_H
#define TYPES_H

typedef struct {
    char name[50];
    long comparisons;
    long swaps;
    double time_ms;
} SortResult;

#endif