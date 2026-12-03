#ifndef SORT_H
#define SORT_H

typedef struct {
    char name[20];
    long comparisons;
    long swaps;
    long time;
} SortStats;

SortStats bubble_sort(int arr[], int n);
SortStats gnome_sort(int arr[], int n);
SortStats shaker_sort(int arr[], int n);

#endif