#include "module4.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Вспомогательная функция обмена
static void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Проверка на отсутствие отрицательных чисел
static int has_negative(const int *arr, int n) {
    for (int i = 0; i < n; i++) {
        if (arr[i] < 0) return 1;
    }
    return 0;
}

// Вспомогательная функция просеивания для пирамидальной сортировки
static void heapify(int *arr, int n, int i, SortResult *res) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n) {
        res->comparisons++;
        if (arr[left] > arr[largest]) {
            largest = left;
        }
    }

    if (right < n) {
        res->comparisons++;
        if (arr[right] > arr[largest]) {
            largest = right;
        }
    }

    if (largest != i) {
        swap(&arr[i], &arr[largest]);
        res->swaps++;
        heapify(arr, n, largest, res);
    }
}

// 1. Пирамидальная сортировка (Heap Sort)
SortResult heap_sort(int *arr, int n) {
    SortResult res = {"пирамидальная", 0, 0, 0.0};
    if (n <= 1) return res;

    clock_t start = clock();

    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(arr, n, i, &res);
    }

    for (int i = n - 1; i > 0; i--) {
        swap(&arr[0], &arr[i]);
        res.swaps++;
        heapify(arr, i, 0, &res);
    }

    res.time_ms = (double)(clock() - start) * 1000.0 / CLOCKS_PER_SEC;
    return res;
}

// 2. Сортировка подсчётом (только для целых без минусов)
SortResult counting_sort(int *arr, int n) {
    SortResult res = {"подсчетом", 0, 0, 0.0};
    if (n <= 1) return res;

    if (has_negative(arr, n)) {
        snprintf(res.name, sizeof(res.name), "подсчетом (ошибка: есть < 0)");
        return res;
    }

    clock_t start = clock();

    int max_val = arr[0];
    for (int i = 1; i < n; i++) {
        res.comparisons++;
        if (arr[i] > max_val) {
            max_val = arr[i];
        }
    }

    int *count = (int *)calloc(max_val + 1, sizeof(int));
    if (!count) {
        snprintf(res.name, sizeof(res.name), "подсчетом (ошибка памяти)");
        return res;
    }

    for (int i = 0; i < n; i++) {
        count[arr[i]]++;
    }

    int idx = 0;
    for (int i = 0; i <= max_val; i++) {
        while (count[i] > 0) {
            arr[idx++] = i;
            res.swaps++; // Учитываем перезапись элемента как перестановку/перемещение
            count[i]--;
        }
    }

    free(count);
    res.time_ms = (double)(clock() - start) * 1000.0 / CLOCKS_PER_SEC;
    return res;
}

// 3. Поразрядная сортировка (только для целых без минусов)
SortResult radix_sort(int *arr, int n) {
    SortResult res = {"поразрядная", 0, 0, 0.0};
    if (n <= 1) return res;

    if (has_negative(arr, n)) {
        snprintf(res.name, sizeof(res.name), "поразрядная (ошибка: есть < 0)");
        return res;
    }

    clock_t start = clock();

    int max_val = arr[0];
    for (int i = 1; i < n; i++) {
        res.comparisons++;
        if (arr[i] > max_val) {
            max_val = arr[i];
        }
    }

    int *output = (int *)malloc(n * sizeof(int));
    if (!output) {
        snprintf(res.name, sizeof(res.name), "поразрядная (ошибка памяти)");
        return res;
    }

    for (int exp = 1; max_val / exp > 0; exp *= 10) {
        int count[10] = {0};

        for (int i = 0; i < n; i++) {
            count[(arr[i] / exp) % 10]++;
        }

        for (int i = 1; i < 10; i++) {
            count[i] += count[i - 1];
        }

        for (int i = n - 1; i >= 0; i--) {
            int digit = (arr[i] / exp) % 10;
            output[count[digit] - 1] = arr[i];
            count[digit]--;
            res.swaps++; // Учитываем перемещение в выходной буфер
        }

        memcpy(arr, output, n * sizeof(int));
    }

    free(output);
    res.time_ms = (double)(clock() - start) * 1000.0 / CLOCKS_PER_SEC;
    return res;
}

// Чтение массива из файла data.txt
int* read_data_file(const char *filename, int *n) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Ошибка открытия файла");
        *n = 0;
        return NULL;
    }

    int capacity = 100;
    int count = 0;
    int *arr = (int *)malloc(capacity * sizeof(int));
    if (!arr) {
        fclose(file);
        *n = 0;
        return NULL;
    }

    char token[128];
    while (fscanf(file, "%127s", token) == 1) {
        char *endptr;
        long val = strtol(token, &endptr, 10);
        if (*endptr != '\0') {
            printf("Ошибка: В файле '%s' найдены недопустимые символы: \"%s\"\n", filename, token);
            free(arr);
            fclose(file);
            *n = 0;
            return NULL;
        }
        if (count >= capacity) {
            capacity *= 2;
            int *temp = (int *)realloc(arr, capacity * sizeof(int));
            if (!temp) {
                free(arr);
                fclose(file);
                *n = 0;
                return NULL;
            }
            arr = temp;
        }
        arr[count++] = (int)val;
    }

    fclose(file);

    if (count == 0) {
        printf("Ошибка: Файл '%s' пуст.\n", filename);
        free(arr);
        *n = 0;
        return NULL;
    }

    *n = count;
    return arr;
}


// Вывод таблицы результатов в консоль
void print_results_table(const SortResult *results, int count) {
    printf("\n+----------------------------------+---------------+---------------+-------------+\n");
    printf("| %-32s | %-13s | %-13s | %-11s |\n", "Алгоритм", "Сравнения", "Перестановки", "Время (мс)");
    printf("+----------------------------------+---------------+---------------+-------------+\n");
    for (int i = 0; i < count; i++) {
        printf("| %-32s | %-13lld | %-13lld | %-11.4f |\n",
               results[i].name, results[i].comparisons, results[i].swaps, results[i].time_ms);
    }
    printf("+----------------------------------+---------------+---------------+-------------+\n");
}

// Вывод гистограммы ("столбиков") по времени выполнения
void print_bar_chart(const SortResult *results, int count) {
    double max_time = 0.0;
    for (int i = 0; i < count; i++) {
        if (results[i].time_ms > max_time) {
            max_time = results[i].time_ms;
        }
    }

    printf("\nВизуализация времени выполнения (столбики):\n");
    const int max_bar_width = 40;

    for (int i = 0; i < count; i++) {
        int bar_len = (max_time > 0) ? (int)((results[i].time_ms / max_time) * max_bar_width) : 0;
        if (bar_len == 0 && results[i].time_ms > 0) bar_len = 1;

        printf("%-20s | ", results[i].name);
        for (int j = 0; j < bar_len; j++) {
            printf("#");
        }
        printf(" (%.4f мс)\n", results[i].time_ms);
    }
}

// Сохранение полного отчета в report.txt
void save_report(const char *filename, const SortResult *results, int count, int array_size) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Ошибка создания файла отчета");
        return;
    }

    fprintf(file, "ОТЧЕТ О ТЕСТИРОВАНИИ АЛГОРИТМОВ СОРТИРОВКИ\n");
    fprintf(file, "Размер входного массива: %d элементов\n\n", array_size);

    fprintf(file, "+----------------------------------+---------------+---------------+-------------+\n");
    fprintf(file, "| %-32s | %-13s | %-13s | %-11s |\n", "Алгоритм", "Сравнения", "Перестановки", "Время (мс)");
    fprintf(file, "+----------------------------------+---------------+---------------+-------------+\n");
    for (int i = 0; i < count; i++) {
        fprintf(file, "| %-32s | %-13lld | %-13lld | %-11.4f |\n",
                results[i].name, results[i].comparisons, results[i].swaps, results[i].time_ms);
    }
    fprintf(file, "+----------------------------------+---------------+---------------+-------------+\n\n");

    double max_time = 0.0;
    for (int i = 0; i < count; i++) {
        if (results[i].time_ms > max_time) max_time = results[i].time_ms;
    }

    fprintf(file, "СТОЛБИКИ (ВРЕМЯ ВЫПОЛНЕНИЯ):\n");
    const int max_bar_width = 40;
    for (int i = 0; i < count; i++) {
        int bar_len = (max_time > 0) ? (int)((results[i].time_ms / max_time) * max_bar_width) : 0;
        if (bar_len == 0 && results[i].time_ms > 0) bar_len = 1;

        fprintf(file, "%-20s | ", results[i].name);
        for (int j = 0; j < bar_len; j++) fprintf(file, "#");
        fprintf(file, " (%.4f мс)\n", results[i].time_ms);
    }

    fclose(file);
    printf("\nОтчет успешно сохранен в файл '%s'.\n", filename);
}
