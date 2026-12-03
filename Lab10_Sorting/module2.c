#include <stdio.h>
#include <stdlib.h>
#include "types.h" // Подключаем вашу общую структуру SortResult

// Вспомогательная функция для обмена (static, чтобы не конфликтовать с другими файлами)
static void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// 1. Шейкерная сортировка
SortResult shaker_sort(int *arr, int n) {
    SortResult res = {"шейкер", 0, 0};
    
    int left = 0;
    int right = n - 1;
    int swapped = 1;

    while (left < right && swapped) {
        swapped = 0;
        // Проход слева направо
        for (int i = left; i < right; i++) {
            res.comparisons++;
            if (arr[i] > arr[i + 1]) {
                swap(&arr[i], &arr[i + 1]);
                res.swaps++;
                swapped = 1;
            }
        }
        right--;

        // Проход справа налево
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

    return res;
}

// 2. Гномья сортировка
SortResult gnome_sort(int *arr, int n) {
    SortResult res = {"гномья", 0, 0};
    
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

    return res;
}

// 3. Сортировка расчёской
SortResult comb_sort(int *arr, int n) {
    SortResult res = {"расческа", 0, 0};
    
    int gap = n;
    int swapped = 1;

    while (gap > 1 || swapped) {
        // Уменьшаем шаг (фактор 1.3)
        gap = (gap * 10) / 13;
        if (gap == 0) gap = 1; // Шаг не может быть 0
        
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

    return res;
}