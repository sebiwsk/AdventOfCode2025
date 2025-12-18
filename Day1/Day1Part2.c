#include<stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    char direction;
    int value;
} Command;

int main() {
    FILE *datei = fopen("input.txt", "r");
    if (!datei) {
        printf("File not found!\n");
        return 1;
    }

    int capacity = 10;
    int row = 0;
    Command *command = malloc(capacity * sizeof(Command));
    if (!command) {
        printf("Memory could not be reserved.!\n");
        return 1;
    }

    while (1) {
        char direction;
        int value;

        int ret = fscanf(datei, "%c%d\n", &direction, &value);
        if (ret != 2) break;

        if (row >= capacity) {
            capacity *= 2;
            command = realloc(command, capacity * sizeof(Command));
            if (!command) {
                printf("Memory could not be reserved.!\n");
                return 1;
            }
        }

        command[row].direction = direction;
        command[row].value = value;
        row++;
    }

    fclose(datei);

    int i;
    int start = 50;
    int max = 99;
    int min = 0;
    int count = 0;

    for(i=0; i<row; i++) {
        char direction = command[i].direction;
        int value = command[i].value;
        
        if (direction == 'L') {
            int j;
            for(j = value; j > 0; j--) {
                start = start - 1;
                if (start == -1) {
                    start = max;
                }
                if (start == 0) {
                    count++;
                }
            }
        }
        else {
            int j;
            for(j = value; j > 0; j--) {
                start = start + 1;
                if (start == 100) {
                    start = min;
                }
                if (start == 0) {
                    count++;
                }
            }
        }
    }

    printf("Day 1 - Part 2 solution: %d\n", count);

	return 0;
}
