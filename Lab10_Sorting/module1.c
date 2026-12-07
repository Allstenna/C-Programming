#include "module1.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
static void swap_int(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}
void fill_random(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 10000;
    }
}
void fill_descending(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = n - i;
    }
}
void fill_almost_sorted(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = i + 1;
    }
    int swaps_count = n / 20;
    for (int i = 0; i < swaps_count; i++) {
        int idx1 = rand() % n;
        int idx2 = rand() % n;
        swap_int(&arr[idx1], &arr[idx2]);
    }
}
int save_to_data_txt(const char *filename, const int *arr, int n) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        return 0; // Ошибка открытия файла
    }
    fprintf(file, "%d\n", n); // Первой строкой записываем размер N
    for (int i = 0; i < n; i++) {
        fprintf(file, "%d ", arr[i]);
    }
    fclose(file);
    return 1; // Успех
}
SortResult bubble_sort(int *arr, int n) {
    SortResult res = {"", 0, 0, 0.0};
    snprintf(res.name, sizeof(res.name), "пузырек");
    clock_t start = clock();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            res.comparisons++;
            if (arr[j] > arr[j + 1]) {
                swap_int(&arr[j], &arr[j + 1]);
                res.swaps++;
            }
        }
    }
    clock_t end = clock();
    res.time_ms = ((double)(end - start) / CLOCKS_PER_SEC) * 1000.0;
    return res;
}
SortResult selection_sort(int *arr, int n) {
    SortResult res = {"", 0, 0, 0.0};
    snprintf(res.name, sizeof(res.name), "выбор");
    clock_t start = clock();
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            res.comparisons++;
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            swap_int(&arr[i], &arr[min_idx]);
            res.swaps++;
        }
    }
    clock_t end = clock();
    res.time_ms = ((double)(end - start) / CLOCKS_PER_SEC) * 1000.0;
    return res;
}
SortResult insertion_sort(int *arr, int n) {
    SortResult res = {"", 0, 0, 0.0};
    snprintf(res.name, sizeof(res.name), "вставками");
    clock_t start = clock();
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0) {
            res.comparisons++;
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                res.swaps++;
                j--;
            } else {
                break;
            }
        }
        arr[j + 1] = key;
    }
    clock_t end = clock();
    res.time_ms = ((double)(end - start) / CLOCKS_PER_SEC) * 1000.0;
    return res;
}
