#include "module2.h"
#include <time.h>

// Вспомогательная функция для обмена элементов
static void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// 1. Шейкерная сортировка
SortResult shaker_sort(int *arr, int n) {
    SortResult res = {"шейкер", 0, 0, 0.0};
    clock_t start = clock();
    
    int left = 0;
    int right = n - 1;
    int swapped = 1;

    while (left < right && swapped) {
        swapped = 0;
        for (int i = left; i < right; i++) {
            res.comparisons++;
            if (arr[i] > arr[i + 1]) {
                swap(&arr[i], &arr[i + 1]);
                res.swaps++;
                swapped = 1;
            }
        }
        right--;

        for (int i = right; i > left; i--) {
            res.comparisons++;
            if (arr[i - 1] > arr[i]) {
                swap(&arr[i - 1], &arr[i]);
                res.swaps++;
                swapped = 1;
            }
        }
        left++;
    }

    res.time_ms = (double)(clock() - start) * 1000.0 / CLOCKS_PER_SEC;
    return res;
}

// 2. Гномья сортировка
SortResult gnome_sort(int *arr, int n) {
    SortResult res = {"гномья", 0, 0, 0.0};
    clock_t start = clock();
    
    int i = 0;
    while (i < n) {
        if (i == 0) {
            i++;
        } else {
            res.comparisons++;
            if (arr[i - 1] <= arr[i]) {
                i++;
            } else {
                swap(&arr[i - 1], &arr[i]);
                res.swaps++;
                i--;
            }
        }
    }

    res.time_ms = (double)(clock() - start) * 1000.0 / CLOCKS_PER_SEC;
    return res;
}

// 3. Сортировка расчёской
SortResult comb_sort(int *arr, int n) {
    SortResult res = {"расческой", 0, 0, 0.0}; // Исправлено имя!
    clock_t start = clock();
    
    int gap = n;
    int swapped = 1;

    while (gap > 1 || swapped) {
        gap = (gap * 10) / 13;
        if (gap == 0) gap = 1;
        
        swapped = 0;
        for (int i = 0; i + gap < n; i++) {
            res.comparisons++;
            if (arr[i] > arr[i + gap]) {
                swap(&arr[i], &arr[i + gap]);
                res.swaps++;
                swapped = 1;
            }
        }
    }

    res.time_ms = (double)(clock() - start) * 1000.0 / CLOCKS_PER_SEC;
    return res;
}