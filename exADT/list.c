#include <stdio.h>
#include <stdlib.h>

// Node structure
struct Node {
    int data;
    struct Node* next;
};

// List structure
struct List {
    struct Node* head;
};

// Initialize list
void initList(struct List* list) {
    list->head = NULL;
}

// Add element to the end
void add(struct List* list, int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->next = NULL;
    if (list->head == NULL) {
        list->head = newNode;
    } else {
        struct Node* temp = list->head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

// Remove element by value
void removeElement(struct List* list, int data) {
    struct Node* temp = list->head;
    struct Node* prev = NULL;
    if (temp != NULL && temp->data == data) {
        list->head = temp->next;
        free(temp);
        return;
    }
    while (temp != NULL && temp->data != data) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) return;
    prev->next = temp->next;
    free(temp);
}

// Print list
void printList(struct List* list) {
    struct Node* temp = list->head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    struct List myList;
    initList(&myList);
    add(&myList, 10);
    add(&myList, 20);
    add(&myList, 30);
    printList(&myList);  // 10 -> 20 -> 30 -> NULL
    removeElement(&myList, 20);
    printList(&myList);  // 10 -> 30 -> NULL
    return 0;
}
