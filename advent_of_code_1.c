#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <stdint.h>

typedef struct Node {
    int key;
    int value;
    struct Node* next;
} Node;

typedef struct {
    Node** buckets;
    size_t capacity;
    size_t size;
} HashMap;

void hashMapInit(HashMap* hashMap, const size_t buckets);
void hashMapInsert(HashMap* hashMap, int key, int value);
int hashMapGet(const HashMap* hashMap, int number);
void hashMapRemove();
void hashMapSort();
void hashMapFree(HashMap* hashMap);
void hashMapTopThree(HashMap* hashMap);
void hashMapLeastThree(HashMap* hashMap);

static inline uint32_t hashFunction(void *key, int length) {
  uint8_t *bytes = (uint8_t *)key;
  uint32_t hash = 2166136261u;

  for (int i = 0; i < length; i++) {
    hash ^= bytes[i];
    hash *= 16777619;
  }
  return hash;
}

int hashMapGet(const HashMap* hashMap, int number) {
    if (hashMap != NULL && hashMap->capacity != 0 && hashMap->buckets != NULL) {
        size_t index = hashFunction(&number, sizeof(number)) % hashMap->capacity;
        const Node* currentNode = hashMap->buckets[index];
        while (currentNode != NULL) {
            if (currentNode->key == number) {
                return currentNode->value;
            }
            currentNode = currentNode->next;
        }
        return 0;
    }
}

void hashMapFree(HashMap* hashMap) {
    if (hashMap == NULL) {
        return;
    }

    for (size_t i = 0; i < hashMap->capacity; i++) {
        Node* currentNode = hashMap->buckets[i];

        while (currentNode != NULL) {
            Node* nextNode = currentNode->next;
            free(currentNode);
            currentNode = nextNode;
        }
    }

    free(hashMap->buckets);

    hashMap->buckets = NULL;
    hashMap->capacity = 0;
    hashMap->size = 0;
}

void hashMapInsert(HashMap* hashMap, int key, int value) {
    size_t index = hashFunction(&key, sizeof(key)) % hashMap->capacity;
    Node* currentNode = hashMap->buckets[index];
    while (currentNode != NULL) {
        if (currentNode->key == key) {
            currentNode->value += value;
            return;
        } 

        currentNode = currentNode->next;
    }

    Node* newNode = malloc(sizeof(Node));

    if (newNode == NULL) {
        return;
    }

    newNode->key = key;
    newNode->value = value;
    newNode->next = hashMap->buckets[index];

    hashMap->buckets[index] = newNode;
    hashMap->size++;
}

void hashMapInit(HashMap* hashMap, const size_t buckets) {
    hashMap->capacity = buckets;
    hashMap->size = 0;

    hashMap->buckets = malloc(buckets * sizeof(Node*));

    if (hashMap->buckets == NULL) {
        hashMap->capacity = 0;
        return;
    } 

    for (size_t i = 0; i < buckets; i++) {
        hashMap->buckets[i] = NULL;
    }
}

void hashMapTopThree(HashMap* hashMap) {
    Node* first = NULL;
    Node* second = NULL;
    Node* third = NULL;

    for (size_t i = 0; i < hashMap->capacity; i++) {
        Node* currentNode = hashMap->buckets[i];
        while(currentNode != NULL) {
            if (first == NULL || currentNode->value > first->value) {
                third = second;
                second = first;
                first = currentNode;
            } else if (second == NULL || currentNode->value > second->value) {
                third = second;
                second = currentNode;
            } else if (third == NULL || currentNode->value > third->value) {
                third = currentNode;
            }

            currentNode = currentNode->next;
        }
    }

    if (first != NULL) {
        printf("1. Key: %d, Value: %d \n", first->key, first->value);
    }

    if (second != NULL) {
        printf("2. Key: %d, Value: %d \n", second->key, second->value);
    }

    if (third != NULL) {
        printf("3. Key: %d, Value: %d \n", third->key, third->value);
    }

    printf("Multiplication: %d \n", first->key*second->key*third->key);
}

void hashMapLeastThree(HashMap* hashMap) {
    Node* first = NULL;
    Node* second = NULL;
    Node* third = NULL;

    for (size_t i = 0; i < hashMap->capacity; i++) {
        Node* currentNode = hashMap->buckets[i];
        while(currentNode != NULL) {
            if (first == NULL || currentNode->value < first->value) {
                third = second;
                second = first;
                first = currentNode;
            } else if (second == NULL || currentNode->value < second->value) {
                third = second;
                second = currentNode;
            } else if (third == NULL || currentNode->value < third->value) {
                third = currentNode;
            }

            currentNode = currentNode->next;
        }
    }

    if (first != NULL) {
        printf("1. Key: %d, Value: %d \n", first->key, first->value);
    }

    if (second != NULL) {
        printf("2. Key: %d, Value: %d \n", second->key, second->value);
    }

    if (third != NULL) {
        printf("3. Key: %d, Value: %d \n", third->key, third->value);
    }

    printf("Multiplication: %d \n", first->key*second->key*third->key);
}

int main() {

    HashMap hashMap = {};
    size_t size = 0;
    int number = 0;

    hashMapInit(&hashMap, 16);
    FILE* inputFile = fopen("input_one", "r");
    assert(inputFile);
    while (fscanf(inputFile, "%d", &number) == 1) {
        hashMapInsert(&hashMap, number, 1);
        size++;
    }

    hashMapLeastThree(&hashMap);

    fclose(inputFile);

    /* for (size_t i = 0; i < hashMap.capacity; i++) {
        Node* currentNode = hashMap.buckets[i];

        while (currentNode != NULL) {
            printf("Key: %d | Value: %d \n", currentNode->key, currentNode->value);

            currentNode = currentNode->next;
        }
    }*/
    hashMapFree(&hashMap);
}