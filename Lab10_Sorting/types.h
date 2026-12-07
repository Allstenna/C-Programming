#ifndef TYPES_H
#define TYPES_H

typedef struct {
  char name[50];
  long long comparisons;
  long long swaps;
  double time_ms;
} SortResult;
#endif