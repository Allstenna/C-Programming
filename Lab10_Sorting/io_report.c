#include "io_report.h"
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

int* read_data_from_file(const char *filename, int *n) {
    *n = 0;
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Ошибка: не удалось открыть файл %s\n", filename);
        return NULL;
    }

    int capacity = 100;
    int *arr = (int *)malloc(capacity * sizeof(int));
    if (!arr) {
        fclose(file);
        return NULL;
    }

    int value;
    char extra;
    while (1) {
        int res = fscanf(file, "%d", &value);
        if (res == EOF) {
            break; 
        }
        if (res == 0) {
            // Встретились буквы или спецсимволы вместо числа
            fprintf(stderr, "Ошибка: в файле %s обнаружены некорректные символы!\n", filename);
            free(arr);
            fclose(file);
            return NULL;
        }

        // Проверяем, нет ли сразу за числом приклеенных букв (например "123abc")
        int next_ch = fgetc(file);
        if (next_ch != EOF && !isspace(next_ch)) {
            fprintf(stderr, "Ошибка: битая запись в файле %s!\n", filename);
            free(arr);
            fclose(file);
            return NULL;
        }

        if (*n >= capacity) {
            capacity *= 2;
            int *temp = (int *)realloc(arr, capacity * sizeof(int));
            if (!temp) {
                free(arr);
                fclose(file);
                return NULL;
            }
            arr = temp;
        }
        arr[(*n)++] = value;
    }

    fclose(file);

    if (*n == 0) {
        fprintf(stderr, "Ошибка: файл %s пуст!\n", filename);
        free(arr);
        return NULL;
    }

    return arr;
}

// Вспомогательная функция для отрисовки столбца из символов '#'
static void print_bar(FILE *out, double time_val, double max_time, int max_width) {
    int bar_len = 0;
    if (max_time > 0.0) {
        bar_len = (int)((time_val / max_time) * max_width);
    }
    if (bar_len == 0 && time_val > 0.0) {
        bar_len = 1; // Чтобы быстрые алгоритмы тоже имели минимальный столбик
    }

    for (int i = 0; i < bar_len; i++) {
        fputc('#', out); // Можно заменить на "█" для консоли, но '#' надёжнее для report.txt
    }
}

// Вывод в консоль и запись в report.txt одновременно
static void write_table(FILE *out, int n, const SortStats results[], int count) {
    double max_time = 0.0;
    for (int i = 0; i < count; i++) {
        if ((double)results[i].time > max_time) {
            max_time = (double)results[i].time;
        }
    }

    fprintf(out, "N=%d\n", n);
    fprintf(out, "%-16s %12s %14s %10s   %s\n", "алгоритм", "сравнений", "перестановок", "время", "график");
    fprintf(out, "--------------------------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        fprintf(out, "%-16s %12ld %14ld %7.2f мс   ",
                results[i].name,
                results[i].comparisons,
                results[i].swaps,
                (double)results[i].time); // Приведение на случай, если в types.h пока остался long
        print_bar(out, (double)results[i].time, max_time, 25);
        fprintf(out, "\n");
    }
}

void print_and_save_report(const char *report_filename, int n, const SortStats results[], int count) {
    // 1. Вывод в терминал
    write_table(stdout, n, results, count);

    // 2. Запись в файл report.txt
    FILE *report = fopen(report_filename, "w");
    if (!report) {
        fprintf(stderr, "Ошибка: не удалось создать файл отчёта %s\n", report_filename);
        return;
    }
    write_table(report, n, results, count);
    fclose(report);
    printf("\nОтчёт успешно сохранён в %s\n", report_filename);
}
