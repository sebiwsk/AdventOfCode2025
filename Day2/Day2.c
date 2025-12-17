#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int countDigits(long long int num) {
    int count = 0;
    while (num > 0) {
        num /= 10;
        count++;
    }
    return count;
}

int main() {
    FILE* file = fopen("input.txt", "r");
    if (!file) {
        printf("File not found!\n");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    rewind(file);

    char* buffer = malloc(size + 1);
    if (!buffer) {
        fclose(file);
        return 1;
    }

    fread(buffer, 1, size, file);
    buffer[size] = '\0';
    fclose(file);

    char **ranges = NULL;
    int count = 0;

    char *token = strtok(buffer, ",");
    long long int sum = 0;

    while (token != NULL) {

        ranges = realloc(ranges, sizeof(char*) * (count + 1));
        if (!ranges) {
            printf("memory error!\n");
            return 1;
        }

        ranges[count++] = token;

        token = strtok(NULL, ",");
    }

    for (int i = 0; i < count; i++) {

        char *firstValue = strtok(ranges[i], "-");
        char *lastValue = strtok(NULL, "-");

        long long int firstInt = atoll(firstValue);
        long long int lastInt = atoll(lastValue);

        for (long long int i = firstInt; i <= lastInt; i++) {
            int count = countDigits(i);
        
            if (count % 2 == 0) {
                int k = count / 2;

                long long int firstHalf = i / (long long int)pow(10, k);
                long long int secondHalf = i % (long long int)pow(10, k);

                if(firstHalf == secondHalf) {
                    sum += i;
                }
            }
           
        }
    }
    printf("Day 2 - Part 1 solution : %lld\n", sum);
    free(ranges);

    return 0;
}