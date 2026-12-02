SortStats gnome_sort(int arr[], int n) {
    SortStats s = {0, 0};

    int i = 0;
    while (i < n) {
        if (i == 0) {
            i++;
        } else {
            s.comparisons++;
            if (arr[i - 1] <= arr[i]) {
                i++;
            } else {
                int t = arr[i];
                arr[i] = arr[i - 1];
                arr[i - 1] = t;
                s.swaps++;
                i--;
            }
        }
    }

    return s;
}