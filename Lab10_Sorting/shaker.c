SortStats shaker_sort(int arr[], int n) {
    SortStats s = {0, 0};

    int left = 0;
    int right = n - 1;

    while (left < right) {
        int swapped = 0;

        for (int i = left; i < right; i++) {
            s.comparisons++;
            if (arr[i] > arr[i + 1]) {
                int t = arr[i];
                arr[i] = arr[i + 1];
                arr[i + 1] = t;
                s.swaps++;
                swapped = 1;
            }
        }
        right--;


        for (int i = right; i > left; i--) {
            s.comparisons++;
            if (arr[i - 1] > arr[i]) {
                int t = arr[i - 1];
                arr[i - 1] = arr[i];
                arr[i] = t;
                s.swaps++;
                swapped = 1;
            }
        }
        left++;

        if (!swapped) break;
    }

    return s;
}