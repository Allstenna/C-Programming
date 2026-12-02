SortStats bubble_sort(int arr[], int n) {
    SortStats s = {0, 0};

    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;

        for (int j = 0; j < n - 1 - i; j++) {
            s.comparisons++;

            if (arr[j] > arr[j + 1]) {

                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                s.swaps++;
                swapped = 1;
            }
        }

        if (!swapped) {break;}
    }

    return s;
}