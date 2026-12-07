#ifndef MODULE1_H
#define MODULE1_H

#include "types.h"

void fill_random(int *arr, int n);
void fill_descending(int *arr, int n);
void fill_almost_sorted(int *arr, int n);
int save_to_data_txt(const char *filename, const int *arr, int n);

SortResult bubble_sort(int *arr, int n);
SortResult selection_sort(int *arr, int n);
SortResult insertion_sort(int *arr, int n);

#endif
