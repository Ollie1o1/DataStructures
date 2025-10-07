#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

// Priority queue structure (min-heap)
struct PriorityQueue {
    int* array;
    int size;
    int capacity;
};

// Initialize PQ
void initPQ(struct PriorityQueue* pq, int capacity) {
    pq->array = (int*)malloc(capacity * sizeof(int));
    pq->size = 0;
    pq->capacity = capacity;
}

// Swap helper
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Heapify down
void heapify(struct PriorityQueue* pq, int index) {
    int smallest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;
    if (left < pq->size && pq->array[left] < pq->array[smallest]) smallest = left;
    if (right < pq->size && pq->array[right] < pq->array[smallest]) smallest = right;
    if (smallest != index) {
        swap(&pq->array[index], &pq->array[smallest]);
        heapify(pq, smallest);
    }
}

// Insert element
void insert(struct PriorityQueue* pq, int value) {
    if (pq->size == pq->capacity) return;
    pq->array[pq->size] = value;
    int index = pq->size++;
    while (index != 0 && pq->array[(index - 1) / 2] > pq->array[index]) {
        swap(&pq->array[index], &pq->array[(index - 1) / 2]);
        index = (index - 1) / 2;
    }
}

// Extract min
int extractMin(struct PriorityQueue* pq) {
    if (pq->size <= 0) return -1;
    int root = pq->array[0];
    pq->array[0] = pq->array[--pq->size];
    heapify(pq, 0);
    return root;
}

int main() {
    struct PriorityQueue pq;
    initPQ(&pq, MAX_SIZE);
    insert(&pq, 30);
    insert(&pq, 10);
    insert(&pq, 20);
    printf("Extract Min: %d\n", extractMin(&pq));  // 10
    printf("Extract Min: %d\n", extractMin(&pq));  // 20
    free(pq.array);
    return 0;
}
