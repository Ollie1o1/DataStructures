#include <stdio.h>
#include <stdlib.h>

#define TABLE_SIZE 100

// Set structure (hash table with chaining, keys only)
struct SetNode {
    int key;
    struct SetNode* next;
};

struct Set {
    struct SetNode* buckets[TABLE_SIZE];
};

// Simple hash function
unsigned int hash(int key) {
    return (unsigned int)key % TABLE_SIZE;
}

// Initialize set
void initSet(struct Set* set) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        set->buckets[i] = NULL;
    }
}

// Add element (if not present)
void add(struct Set* set, int key) {
    unsigned int index = hash(key);
    struct SetNode* temp = set->buckets[index];
    while (temp != NULL) {
        if (temp->key == key) return;  // Already exists
        temp = temp->next;
    }
    struct SetNode* newNode = (struct SetNode*)malloc(sizeof(struct SetNode));
    newNode->key = key;
    newNode->next = set->buckets[index];
    set->buckets[index] = newNode;
}

// Remove element
void removeElement(struct Set* set, int key) {
    unsigned int index = hash(key);
    struct SetNode* temp = set->buckets[index];
    struct SetNode* prev = NULL;
    while (temp != NULL) {
        if (temp->key == key) {
            if (prev == NULL) set->buckets[index] = temp->next;
            else prev->next = temp->next;
            free(temp);
            return;
        }
        prev = temp;
        temp = temp->next;
    }
}

// Check if contains
int contains(struct Set* set, int key) {
    unsigned int index = hash(key);
    struct SetNode* temp = set->buckets[index];
    while (temp != NULL) {
        if (temp->key == key) return 1;
        temp = temp->next;
    }
    return 0;
}

int main() {
    struct Set set;
    initSet(&set);
    add(&set, 10);
    add(&set, 20);
    add(&set, 10);  // Ignored
    printf("Contains 10: %d\n", contains(&set, 10));  // 1
    removeElement(&set, 10);
    printf("Contains 10: %d\n", contains(&set, 10));  // 0
    return 0;
}
