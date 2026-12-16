/*
 * bubble_sort.c
 * Sorts a large array using Bubble Sort.
 * Poor cache behaviour due to repeated full-array passes.
 * Good for showing high instruction count & branch mispredictions in Instruments.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 30000

int arr[N];

void initialize_array() {
    srand(42);
    for (int i = 0; i < N; i++)
        arr[i] = rand() % 1000000;
}

void bubble_sort() {
    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < N - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int tmp = arr[j];
                arr[j]     = arr[j + 1];
                arr[j + 1] = tmp;
            }
        }
    }
}

int main() {
    initialize_array();

    clock_t start = clock();
    bubble_sort();
    clock_t end = clock();

    double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Bubble Sort completed. N = %d\n", N);
    printf("First element: %d, Last element: %d\n", arr[0], arr[N - 1]);
    printf("Time elapsed: %.4f seconds\n", elapsed);
    return 0;
}
