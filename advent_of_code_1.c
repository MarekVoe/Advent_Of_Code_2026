#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <stdint.h>

typedef struct {
    int key;
    int value;
    struct Node* next;
} Node;

typedef struct {
    Node** buckets;
    size_t capacity;
    size_t size;
} HashMap;

static inline uint32_t hashFunction(void *key, int length) {
  uint8_t *bytes = (uint8_t *)key;
  uint32_t hash = 2166136261u;

  for (int i = 0; i < length; i++) {
    hash ^= bytes[i];
    hash *= 16777619;
  }
  return hash;
}

int main() {
    size_t size = 0;
    int number = 0;
    FILE* inputFile = fopen("input_one", "r");
    assert(inputFile);
    while(fscanf(inputFile, "%d", &number) == 1) {
        size++;
    }
    printf("Number of digits: %zu\n", size);
}