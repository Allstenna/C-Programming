#ifdef _WIN32
#include <windows.h>
#endif

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "module1.h"
#include "module2.h"
#include "module3.h"
#include "module4.h"
#include "types.h"

/* Безопасный ввод целого числа (защита от букв, пустых строк и выхода за границы) */
static int read_int_safe(const char *prompt, int min_val, int max_val)
{
  char buf[128];
  while (1)
  {
    printf("%s", prompt);
    if (!fgets(buf, sizeof(buf), stdin))
    {
      return -1;
    }
    buf[strcspn(buf, "\r\n")] = '\0';
    if (buf[0] == '\0')
    {
      printf("[Ошибка] Пустой ввод. Введите число от %d до %d.\n", min_val, max_val);
      continue;
    }

    char *endptr;
    errno = 0;
    long val = strtol(buf, &endptr, 10);
    while (*endptr == ' ' || *endptr == '\t')
      endptr++;

    if (errno != 0 || *endptr != '\0' || val < min_val || val > max_val)
    {
      printf("[Ошибка] Введите корректное целое число от %d до %d.\n", min_val, max_val);
      continue;
    }
    return (int)val;
  }
}

/* Подсчет длины UTF-8 строки для ровного выравнивания кириллицы */
static int utf8_strlen(const char *s)
{
  int len = 0;
  while (*s)
  {
    if ((*s & 0xC0) != 0x80)
      len++;
    s++;
  }
  return len;
}

/* Вывод таблицы со столбиками в консоль (формат с фото 4) */
static void print_compact_stats(const SortResult *results, int count, int n)
{
  long long max_ops = 1;
  for (int i = 0; i < count; i++)
  {
    long long ops = results[i].comparisons + results[i].swaps;
    if (ops > max_ops)
      max_ops = ops;
  }

  printf("\nN=%d\n", n);
  printf("%-16s %12s %14s %10s   %s\n", "алгоритм", "сравнений", "перестановок", "время", "нагрузка");

  const int max_bar = 25;
  for (int i = 0; i < count; i++)
  {
    int pad = 16 - utf8_strlen(results[i].name);
    if (pad < 1)
      pad = 1;

    long long ops = results[i].comparisons + results[i].swaps;
    int bar_len = (int)((double)ops / max_ops * max_bar);
    if (bar_len == 0 && ops > 0)
      bar_len = 1;

    printf("%s%*s %12lld %14lld %7.1f мс   ",
           results[i].name, pad, "",
           results[i].comparisons,
           results[i].swaps,
           results[i].time_ms);

    for (int b = 0; b < max_bar; b++)
    {
      printf("%s", (b < bar_len) ? "█" : "░");
    }
    printf("\n");
  }
}

/* Тестирование всех 12 сортировок из module1–module4 на идентичных копиях массива */
static void run_all_sorts(const int *base_arr, int n)
{
  size_t bytes = (size_t)n * sizeof(int);
  int *work = (int *)malloc(bytes);
  if (!work)
  {
    printf("[Ошибка] Недостаточно оперативной памяти.\n");
    return;
  }

  SortResult results[12];
  int idx = 0;

  /* Модуль 1 */
  memcpy(work, base_arr, bytes);
  results[idx++] = bubble_sort(work, n);
  memcpy(work, base_arr, bytes);
  results[idx++] = selection_sort(work, n);
  memcpy(work, base_arr, bytes);
  results[idx++] = insertion_sort(work, n);

  /* Модуль 2 */
  memcpy(work, base_arr, bytes);
  results[idx++] = shaker_sort(work, n);
  memcpy(work, base_arr, bytes);
  results[idx++] = gnome_sort(work, n);
  memcpy(work, base_arr, bytes);
  results[idx++] = comb_sort(work, n);

  /* Модуль 3 */
  memcpy(work, base_arr, bytes);
  results[idx++] = shell_sort(work, n);
  memcpy(work, base_arr, bytes);
  results[idx++] = quick_sort(work, n);
  memcpy(work, base_arr, bytes);
  results[idx++] = merge_sort(work, n);

  /* Модуль 4 */
  memcpy(work, base_arr, bytes);
  results[idx++] = heap_sort(work, n);
  memcpy(work, base_arr, bytes);
  results[idx++] = counting_sort(work, n);
  memcpy(work, base_arr, bytes);
  results[idx++] = radix_sort(work, n);

  /* Вывод компактной таблицы со столбиками в консоль */
  print_compact_stats(results, idx, n);

  /* Сохранение полного отчета в report.txt (функция из module4.h) */
  save_report("report.txt", results, idx, n);

  free(work);
}

int main(void)
{
  #ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
  #endif

  srand((unsigned int)time(NULL));

  while (1)
  {
    printf("\n==============================================\n");
    printf("   СРАВНЕНИЕ 12 АЛГОРИТМОВ СОРТИРОВКИ         \n");
    printf("==============================================\n");
    printf("1. Случайный массив (сохранить в data.txt)\n");
    printf("2. Массив по убыванию (сохранить в data.txt)\n");
    printf("3. Почти отсортированный массив (в data.txt)\n");
    printf("4. Загрузить данные из файла data.txt\n");
    printf("0. Выход\n");
    printf("----------------------------------------------\n");

    int choice = read_int_safe("Выберите пункт меню: ", 0, 4);
    if (choice <= 0)
    {
      printf("Завершение работы.\n");
      break;
    }

    int *arr = NULL;
    int n = 0;

    if (choice >= 1 && choice <= 3)
    {
      n = read_int_safe("Введите размер массива N (от 10 до 100000): ", 10, 100000);
      if (n < 0)
        break;

      arr = (int *)malloc((size_t)n * sizeof(int));
      if (!arr)
      {
        printf("[Ошибка] Не удалось выделить память.\n");
        continue;
      }

      if (choice == 1)
        fill_random(arr, n);
      else if (choice == 2)
        fill_descending(arr, n);
      else if (choice == 3)
        fill_almost_sorted(arr, n);

      /* Запись в файл функцией из module1.h */
      if (save_to_data_txt("data.txt", arr, n))
      {
        printf("[OK] Массив размером %d сохранен в 'data.txt'.\n", n);
      }
      else
      {
        printf("[Предупреждение] Не удалось записать файл 'data.txt'.\n");
      }
    }
    else if (choice == 4)
    {
      /* Чтение файла функцией из module4.h */
      int raw_count = 0;
      int *raw = read_data_file("data.txt", &raw_count);
      if (!raw || raw_count <= 0)
      {
        free(raw);
        continue;
      }

      /* Проверка на отрицательные числа (для counting_sort и radix_sort) */
      int has_neg = 0;
      for (int i = 0; i < raw_count; i++)
      {
        if (raw[i] < 0)
        {
          has_neg = 1;
          break;
        }
      }
      if (has_neg)
      {
        printf("[Ошибка] В файле 'data.txt' есть отрицательные числа. "
               "Сортировки подсчетом и поразрядная работают только с числами >= 0.\n");
        free(raw);
        continue;
      }

      /* Учет формата save_to_data_txt, где первое число в файле — это размер N */
      if (raw_count > 1 && raw[0] == raw_count - 1)
      {
        n = raw[0];
        arr = (int *)malloc((size_t)n * sizeof(int));
        if (!arr)
        {
          free(raw);
          continue;
        }
        memcpy(arr, raw + 1, (size_t)n * sizeof(int));
        free(raw);
      }
      else
      {
        arr = raw;
        n = raw_count;
      }

      printf("[OK] Успешно загружено %d чисел из 'data.txt'.\n", n);
    }

    if (arr && n > 0)
    {
      run_all_sorts(arr, n);
      free(arr);
    }
  }

  return 0;
}
