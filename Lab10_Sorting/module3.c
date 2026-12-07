#include "module3.h"
#include <stdlib.h>
#include <time.h>

static void swap(int *a, int *b)
{
  int temp = *a;
  *a = *b;
  *b = temp;
}

SortResult shell_sort(int *arr, int n)
{
  SortResult res = {"Шелла", 0, 0, 0.0};
  clock_t start = clock();

  for (int gap = n / 2; gap > 0; gap /= 2)
  {
    for (int i = gap; i < n; i++)
    {
      int temp = arr[i];
      int j = i;
      while (j >= gap)
      {
        res.comparisons++;
        if (arr[j - gap] > temp)
        {
          arr[j] = arr[j - gap];
          res.swaps++;
          j -= gap;
        }
        else
        {
          break;
        }
      }
      arr[j] = temp;
    }
  }

  res.time_ms = (double)(clock() - start) * 1000.0 / CLOCKS_PER_SEC;
  return res;
}

static void quick_sort_rec(int *arr, int low, int high, SortResult *res)
{
  if (low >= high)
    return;
  int pivot = arr[(low + high) / 2];
  int i = low, j = high;

  while (i <= j)
  {
    while (1)
    {
      res->comparisons++;
      if (arr[i] < pivot)
        i++;
      else
        break;
    }
    while (1)
    {
      res->comparisons++;
      if (arr[j] > pivot)
        j--;
      else
        break;
    }
    if (i <= j)
    {
      if (i != j)
      {
        swap(&arr[i], &arr[j]);
        res->swaps++;
      }
      i++;
      j--;
    }
  }
  if (low < j)
    quick_sort_rec(arr, low, j, res);
  if (i < high)
    quick_sort_rec(arr, i, high, res);
}

SortResult quick_sort(int *arr, int n)
{
  SortResult res = {"быстрая", 0, 0, 0.0};
  clock_t start = clock();
  if (n > 1)
    quick_sort_rec(arr, 0, n - 1, &res);
  res.time_ms = (double)(clock() - start) * 1000.0 / CLOCKS_PER_SEC;
  return res;
}

static void merge(int *arr, int *temp, int left, int mid, int right, SortResult *res)
{
  int i = left, j = mid + 1, k = left;
  while (i <= mid && j <= right)
  {
    res->comparisons++;
    if (arr[i] <= arr[j])
    {
      temp[k++] = arr[i++];
    }
    else
    {
      temp[k++] = arr[j++];
    }
    res->swaps++;
  }
  while (i <= mid)
  {
    temp[k++] = arr[i++];
    res->swaps++;
  }
  while (j <= right)
  {
    temp[k++] = arr[j++];
    res->swaps++;
  }
  for (i = left; i <= right; i++)
  {
    arr[i] = temp[i];
  }
}

static void merge_sort_rec(int *arr, int *temp, int left, int right, SortResult *res)
{
  if (left >= right)
    return;
  int mid = left + (right - left) / 2;
  merge_sort_rec(arr, temp, left, mid, res);
  merge_sort_rec(arr, temp, mid + 1, right, res);
  merge(arr, temp, left, mid, right, res);
}

SortResult merge_sort(int *arr, int n)
{
  SortResult res = {"слиянием", 0, 0, 0.0};
  if (n <= 1)
    return res;

  int *temp = (int *)malloc(n * sizeof(int));
  if (!temp)
    return res;

  clock_t start = clock();
  merge_sort_rec(arr, temp, 0, n - 1, &res);
  res.time_ms = (double)(clock() - start) * 1000.0 / CLOCKS_PER_SEC;

  free(temp);
  return res;
}
