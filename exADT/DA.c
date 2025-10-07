#include <stdio.h>
#include <stdlib.h>

#define INITIAL_CAPACITY 4

// Dynamic array structure
struct DynamicArray {
    int* array;
    int size;
    int capacity;
};

// Initialize dynamic array
void initDynamicArray(struct DynamicArray* da) {
    da->array = (int*)malloc(INITIAL_CAPACITY * sizeof(int));
    da->size = 0;
    da->capacity = INITIAL_CAPACITY;
}

// Add element (resize if needed)
void add(struct DynamicArray* da, int data) {
    if (da->size == da->capacity) {
        da->capacity *= 2;
        da->array = (int*)realloc(da->array, da->capacity * sizeof(int));
    }
    da->array[da->size++] = data;
}

// Remove element at index
void removeAt(struct DynamicArray* da, int index) {
    if (index < 0 || index >= da->size) return;
    for (int i = index; i < da->size - 1; i++) {
        da->array[i] = da->array[i + 1];
    }
    da->size--;
}

// Print array
void printDynamicArray(struct DynamicArray* da) {
    for (int i = 0; i < da->size; i++) {
        printf("%d ", da->array[i]);
    }
    printf("\n");
}

int main() {
    struct DynamicArray da;
    initDynamicArray(&da);
    add(&da, 10);
    add(&da, 20);
    add(&da, 30);
    add(&da, 40);  // Resizes here
    printDynamicArray(&da);  // 10 20 30 40
    removeAt(&da, 1);
    printDynamicArray(&da);  // 10 30 40
    free(da.array);
    return 0;
}
