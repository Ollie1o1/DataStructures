#include <stdio.h>

int main() {
    // Declare and initialize an array of integers
    int arr[5] = {10, 20, 30, 40, 50};

    // Access and modify an element
    arr[2] = 35;

    // Traverse and print the array
    printf("Array elements: ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}