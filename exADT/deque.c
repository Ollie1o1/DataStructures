#include <stdio.h>
#include <stdlib.h>

// Node structure (doubly linked)
struct Node {
    int data;
    struct Node* prev;
    struct Node* next;
};

// Deque structure
struct Deque {
    struct Node* front;
    struct Node* rear;
};

// Initialize deque
void initDeque(struct Deque* deque) {
    deque->front = deque->rear = NULL;
}

// Add to front
void addFront(struct Deque* deque, int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->prev = NULL;
    newNode->next = deque->front;
    if (deque->front != NULL) deque->front->prev = newNode;
    deque->front = newNode;
    if (deque->rear == NULL) deque->rear = newNode;
}

// Add to rear
void addRear(struct Deque* deque, int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->next = NULL;
    newNode->prev = deque->rear;
    if (deque->rear != NULL) deque->rear->next = newNode;
    deque->rear = newNode;
    if (deque->front == NULL) deque->front = newNode;
}

// Remove from front
int removeFront(struct Deque* deque) {
    if (deque->front == NULL) return -1;
    struct Node* temp = deque->front;
    int data = temp->data;
    deque->front = deque->front->next;
    if (deque->front != NULL) deque->front->prev = NULL;
    if (deque->front == NULL) deque->rear = NULL;
    free(temp);
    return data;
}

// Remove from rear
int removeRear(struct Deque* deque) {
    if (deque->rear == NULL) return -1;
    struct Node* temp = deque->rear;
    int data = temp->data;
    deque->rear = deque->rear->prev;
    if (deque->rear != NULL) deque->rear->next = NULL;
    if (deque->rear == NULL) deque->front = NULL;
    free(temp);
    return data;
}

int main() {
    struct Deque deque;
    initDeque(&deque);
    addFront(&deque, 10);
    addRear(&deque, 20);
    addFront(&deque, 5);
    printf("Remove Front: %d\n", removeFront(&deque));  // 5
    printf("Remove Rear: %d\n", removeRear(&deque));   // 20
    return 0;
}
