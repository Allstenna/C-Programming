#ifndef SORT_H
#define SORT_H

typedef struct {
    long comparisons;
    long swaps;
} SortStats;

SortStats bubble_sort(int arr[], int n);
SortStats gnome_sort(int arr[], int n);
SortStats shaker_sort(int arr[], int n);

#endif