#ifndef QMP_SORTS_H
#define QMP_SORTS_H

#include "types.h"

SortStats quick_sort(int arr[], int n);
SortStats merge_sort(int arr[], int n);
SortStats heap_sort(int arr[], int n);

#endif
