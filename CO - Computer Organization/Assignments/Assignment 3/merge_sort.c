/*
 * merge_sort.c
 * Sorts the same large array using Merge Sort.
 * Much better cache behaviour than bubble sort — sequential access patterns.
 * Use this alongside bubble_sort.c for a direct comparison in Instruments.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 30000

int arr[N];
int tmp[N];   /* temporary buffer for merging */

void initialize_array() {
    srand(42);   /* same seed as bubble_sort — identical input data */
    for (int i = 0; i < N; i++)
        arr[i] = rand() % 1000000;
}

void merge(int left, int mid, int right) {
    int i = left, j = mid + 1, k = left;
    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j])
            tmp[k++] = arr[i++];
        else
            tmp[k++] = arr[j++];
    }
    while (i <= mid)  tmp[k++] = arr[i++];
    while (j <= right) tmp[k++] = arr[j++];
    for (int x = left; x <= right; x++)
        arr[x] = tmp[x];
}

void merge_sort(int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    merge_sort(left, mid);
    merge_sort(mid + 1, right);
    merge(left, mid, right);
}

int main() {
    initialize_array();

    clock_t start = clock();
    merge_sort(0, N - 1);
    clock_t end = clock();

    double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Merge Sort completed. N = %d\n", N);
    printf("First element: %d, Last element: %d\n", arr[0], arr[N - 1]);
    printf("Time elapsed: %.4f seconds\n", elapsed);
    return 0;
}
