#include <stdio.h>
#include <stdlib.h>

// Общая вспомогательная функция обмена элементов
static void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// ==========================================
// 1. БЫСТРАЯ СОРТИРОВКА (Quick Sort)
// ==========================================

static int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

static void quick_sort_rec(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quick_sort_rec(arr, low, pi - 1);
        quick_sort_rec(arr, pi + 1, high);
    }
}

void quick_sort(int arr[], size_t n) {
    if (n <= 1) return;
    quick_sort_rec(arr, 0, (int)n - 1);
}

// ==========================================
// 2. СОРТИРОВКА СЛИЯНИЕМ (Merge Sort)
// ==========================================

static void merge(int arr[], int temp[], int left, int mid, int right) {
    int i = left;      // Индекс левого подмассива
    int j = mid + 1;   // Индекс правого подмассива
    int k = left;      // Индекс во временном массиве

    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
        }
    }

    while (i <= mid) {
        temp[k++] = arr[i++];
    }

    while (j <= right) {
        temp[k++] = arr[j++];
    }

    for (i = left; i <= right; i++) {
        arr[i] = temp[i];
    }
}

static void merge_sort_rec(int arr[], int temp[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        merge_sort_rec(arr, temp, left, mid);
        merge_sort_rec(arr, temp, mid + 1, right);
        merge(arr, temp, left, mid, right);
    }
}

void merge_sort(int arr[], size_t n) {
    if (n <= 1) return;
    
    // Выделяем буфер один раз на всю сортировку
    int *temp = (int *)malloc(n * sizeof(int));
    if (!temp) return;

    merge_sort_rec(arr, temp, 0, (int)n - 1);
    free(temp);
}

// ==========================================
// 3. ПИРАМИДАЛЬНАЯ СОРТИРОВКА (Heap Sort)
// ==========================================

static void heapify(int arr[], int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest]) {
        largest = left;
    }

    if (right < n && arr[right] > arr[largest]) {
        largest = right;
    }

    if (largest != i) {
        swap(&arr[i], &arr[largest]);
        heapify(arr, n, largest);
    }
}

void heap_sort(int arr[], size_t n) {
    if (n <= 1) return;
    int size = (int)n;

    // Построение max-heap (перегруппировка массива)
    for (int i = size / 2 - 1; i >= 0; i--) {
        heapify(arr, size, i);
    }

    // Извлечение элементов из кучи по одному
    for (int i = size - 1; i > 0; i--) {
        swap(&arr[0], &arr[i]);
        heapify(arr, i, 0);
    }
}

