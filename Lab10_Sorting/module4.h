#ifndef MODULE4_H
#define MODULE4_H

#include <stddef.h>

typedef struct {
    const char *name;
    long long comparisons;
    long long swaps;
    double time_ms;
} SortResult;

SortResult heap_sort(int *arr, int n);
SortResult counting_sort(int *arr, int n);
SortResult radix_sort(int *arr, int n);

int* read_data_file(const char *filename, int *n);
void print_results_table(const SortResult *results, int count);
void print_bar_chart(const SortResult *results, int count);
void save_report(const char *filename, const SortResult *results, int count, int array_size);

#endif // MODULE4_H
