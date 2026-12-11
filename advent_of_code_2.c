#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void loadInput(char* input, const char* fileName);

typedef enum {
    RED = 0,
    ORANGE = 1,
    YELLOW = 2,
    GREEN = 3,
    BLUE = 4,
    VIOLET = 5
} COLORS;

COLORS getColor(char c) {
    switch (c) {
        case 'r': return RED;
        case 'o': return ORANGE;
        case 'y': return YELLOW;
        case 'g': return GREEN;
        case 'b': return BLUE;
        case 'v': return VIOLET;
        default: return -1;
    }
}

int main(int argc, char *argv[]) {
    size_t currentPos = 0;
    size_t totalDistance = 0;

    char pattern[120000] = {0};
    char input[120000] = {0};
    char buffer[256] = {0};

    int delta = 0;

    COLORS targetColor = getColor(input[0]);
    COLORS currentColor = getColor(pattern[0]);

    loadInput(input, "./inputs/input_2");
    strcat(pattern, "roygbv\0");
    strcat(pattern, "\0");

    for (size_t i = 0; i < strlen(input); i++) {
        if (input[i] == pattern[currentPos % 6]) {
            totalDistance += 6;
            currentPos += 6;
        } else {
            targetColor = getColor(input[i]);
            currentColor = getColor(pattern[currentPos % 6]);
            delta = (targetColor - currentColor + 6) % 6;
            totalDistance += delta;
            currentPos += delta;
        }
    }

    printf("Total Distance travelled: %zu \n", totalDistance);

    return 0;
}

void loadInput(char* input, const char* fileName) {
    FILE* file = fopen(fileName, "rt");
    char buffer[1024] = {0};
    while(feof(file) == 0) {
        fgets(buffer, sizeof(buffer), file);
    }
    strcpy(input, buffer);
    fclose(file);
}