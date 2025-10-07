#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 10

// Node for chained list
struct Node {
    char* key;
    int value;
    struct Node* next;
};

// Hash table structure
struct HashTable {
    struct Node* buckets[TABLE_SIZE];
};

// Simple hash function
unsigned int hash(const char* key) {
    unsigned int hashValue = 0;
    for (int i = 0; key[i] != '\0'; i++) {
        hashValue = hashValue * 31 + key[i];
    }
    return hashValue % TABLE_SIZE;
}

// Insert key-value pair
void insert(struct HashTable* ht, const char* key, int value) {
    unsigned int index = hash(key);
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->key = strdup(key);
    newNode->value = value;
    newNode->next = ht->buckets[index];
    ht->buckets[index] = newNode;
}

// Search for a key
int search(struct HashTable* ht, const char* key) {
    unsigned int index = hash(key);
    struct Node* temp = ht->buckets[index];
    while (temp != NULL) {
        if (strcmp(temp->key, key) == 0) return temp->value;
        temp = temp->next;
    }
    return -1;  // Not found
}

int main() {
    struct HashTable ht = {0};  // Initialize buckets to NULL
    insert(&ht, "apple", 100);
    insert(&ht, "banana", 200);
    int value = search(&ht, "apple");
    if (value != -1) printf("Value for 'apple': %d\n", value);
    return 0;
}