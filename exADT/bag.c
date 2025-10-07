#include <stdio.h>
#include <stdlib.h>

// Node structure
struct Node {
    int data;
    struct Node* next;
};

// Bag structure
struct Bag {
    struct Node* head;
};

// Initialize bag
void initBag(struct Bag* bag) {
    bag->head = NULL;
}

// Add element (allows duplicates)
void add(struct Bag* bag, int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->next = bag->head;
    bag->head = newNode;
}

// Count occurrences of an element
int count(struct Bag* bag, int data) {
    int cnt = 0;
    struct Node* temp = bag->head;
    while (temp != NULL) {
        if (temp->data == data) cnt++;
        temp = temp->next;
    }
    return cnt;
}

// Print bag (unordered)
void printBag(struct Bag* bag) {
    struct Node* temp = bag->head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    struct Bag bag;
    initBag(&bag);
    add(&bag, 10);
    add(&bag, 20);
    add(&bag, 10);
    printBag(&bag);  // e.g., 10 20 10 (order may vary)
    printf("Count of 10: %d\n", count(&bag, 10));  // 2
    return 0;
}
