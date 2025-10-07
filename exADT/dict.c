#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 100

// Node for key-value pair
struct MapNode {
    char* key;
    int value;
    struct MapNode* next;
};

// Map structure
struct Map {
    struct MapNode* buckets[TABLE_SIZE];
};

// Hash function
unsigned int hash(const char* key) {
    unsigned int hashValue = 0;
    for (int i = 0; key[i] != '\0'; i++) {
        hashValue = hashValue * 31 + key[i];
    }
    return hashValue % TABLE_SIZE;
}

// Initialize map
void initMap(struct Map* map) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        map->buckets[i] = NULL;
    }
}

// Insert or update key-value
void insert(struct Map* map, const char* key, int value) {
    unsigned int index = hash(key);
    struct MapNode* temp = map->buckets[index];
    while (temp != NULL) {
        if (strcmp(temp->key, key) == 0) {
            temp->value = value;  // Update
            return;
        }
        temp = temp->next;
    }
    struct MapNode* newNode = (struct MapNode*)malloc(sizeof(struct MapNode));
    newNode->key = strdup(key);
    newNode->value = value;
    newNode->next = map->buckets[index];
    map->buckets[index] = newNode;
}

// Get value by key
int get(struct Map* map, const char* key) {
    unsigned int index = hash(key);
    struct MapNode* temp = map->buckets[index];
    while (temp != NULL) {
        if (strcmp(temp->key, key) == 0) return temp->value;
        temp = temp->next;
    }
    return -1;  // Not found
}

// Remove key
void removeKey(struct Map* map, const char* key) {
    unsigned int index = hash(key);
    struct MapNode* temp = map->buckets[index];
    struct MapNode* prev = NULL;
    while (temp != NULL) {
        if (strcmp(temp->key, key) == 0) {
            if (prev == NULL) map->buckets[index] = temp->next;
            else prev->next = temp->next;
            free(temp->key);
            free(temp);
            return;
        }
        prev = temp;
        temp = temp->next;
    }
}

int main() {
    struct Map map;
    initMap(&map);
    insert(&map, "apple", 100);
    insert(&map, "banana", 200);
    printf("Value for 'apple': %d\n", get(&map, "apple"));  // 100
    removeKey(&map, "apple");
    printf("Value for 'apple': %d\n", get(&map, "apple"));  // -1
    return 0;
}
