/*
 * linked_list_traversal.c
 * Builds a large linked list with RANDOMISED node order, then traverses it.
 *
 * Why this is interesting for profiling:
 *   - Each node access is a pointer dereference to a random heap address
 *   - The CPU cannot predict the next address → maximum cache misses
 *   - This is called "pointer chasing" — classic cache-unfriendly workload
 *   - Compare its cache miss rate to merge_sort or bubble_sort in Instruments
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_NODES 500000

typedef struct Node {
    int value;
    struct Node *next;
} Node;

/* Fisher-Yates shuffle to randomise node pointer order */
void shuffle(Node **arr, int n) {
    srand(99);
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Node *tmp = arr[i];
        arr[i] = arr[j];
        arr[j] = tmp;
    }
}

int main() {
    /* Allocate all nodes */
    Node *pool = (Node *)malloc(NUM_NODES * sizeof(Node));
    if (!pool) { fprintf(stderr, "malloc failed\n"); return 1; }

    Node **order = (Node **)malloc(NUM_NODES * sizeof(Node *));
    if (!order) { fprintf(stderr, "malloc failed\n"); return 1; }

    for (int i = 0; i < NUM_NODES; i++) {
        pool[i].value = i;
        order[i] = &pool[i];
    }

    /* Randomise traversal order — defeats hardware prefetcher */
    shuffle(order, NUM_NODES);

    /* Link nodes in random order */
    for (int i = 0; i < NUM_NODES - 1; i++)
        order[i]->next = order[i + 1];
    order[NUM_NODES - 1]->next = NULL;

    Node *head = order[0];
    free(order);

    /* Traverse — this is the hot loop that Instruments will highlight */
    clock_t start = clock();
    long long sum = 0;
    Node *cur = head;
    while (cur) {
        sum += cur->value;
        cur = cur->next;
    }
    clock_t end = clock();

    double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Linked list traversal completed. Nodes = %d\n", NUM_NODES);
    printf("Sum = %lld\n", sum);
    printf("Time elapsed: %.4f seconds\n", elapsed);

    free(pool);
    return 0;
}
