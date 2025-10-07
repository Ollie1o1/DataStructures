#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

// Heap structure
struct Heap {
    int* array;
    int size;
    int capacity;
};

// Create a new heap
struct Heap* createHeap(int capacity) {
    struct Heap* heap = (struct Heap*)malloc(sizeof(struct Heap));
    heap->array = (int*)malloc(capacity * sizeof(int));
    heap->size = 0;
    heap->capacity = capacity;
    return heap;
}

// Swap two elements
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Heapify down
void heapify(struct Heap* heap, int index) {
    int smallest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;
    if (left < heap->size && heap->array[left] < heap->array[smallest]) smallest = left;
    if (right < heap->size && heap->array[right] < heap->array[smallest]) smallest = right;
    if (smallest != index) {
        swap(&heap->array[index], &heap->array[smallest]);
        heapify(heap, smallest);
    }
}

// Insert into heap
void insert(struct Heap* heap, int value) {
    if (heap->size == heap->capacity) return;
    heap->array[heap->size] = value;
    int index = heap->size++;
    while (index != 0 && heap->array[(index - 1) / 2] > heap->array[index]) {
        swap(&heap->array[index], &heap->array[(index - 1) / 2]);
        index = (index - 1) / 2;
    }
}

// Extract min
int extractMin(struct Heap* heap) {
    if (heap->size <= 0) return -1;
    int root = heap->array[0];
    heap->array[0] = heap->array[--heap->size];
    heapify(heap, 0);
    return root;
}

int main() {
    struct Heap* heap = createHeap(MAX_SIZE);
    insert(heap, 30);
    insert(heap, 10);
    insert(heap, 20);
    printf("Min extracted: %d\n", extractMin(heap));  // 10
    return 0;
}