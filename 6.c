// Build: gcc -O2 -fopenmp 6_word_search_omp.c -o word_search_omp
// Run:   ./word_search_omp
// Needs words.txt in the current directory.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <omp.h>

#define SIZE 5
#define FILE_NAME "words.txt"

char words[SIZE][20] = {"lorem", "ipsum", "dolo", "sit", "amet"};
int counts[SIZE] = {0};

void lower(char *str) {
    for (int i = 0; str[i]; i++)
        str[i] = tolower((unsigned char)str[i]);
}

int getCount(char *fileName, char *key) {

    char word[100];
    int count = 0;

    FILE *file = fopen(fileName, "r");

    if (file == NULL) {
        printf("Error opening file\n");
        return 0;
    }

    char temp[100];
    strcpy(temp, key);
    lower(temp);

    while (fscanf(file, "%99s", word) == 1) {
        lower(word);

        if (strcmp(temp, word) == 0)
            count++;
    }

    fclose(file);

    return count;
}

int main() {

    int threads[] = {1, 2, 4, 8};

    for (int t = 0; t < 4; t++) {

        for (int i = 0; i < SIZE; i++)
            counts[i] = 0;

        double start = omp_get_wtime();

        #pragma omp parallel for num_threads(threads[t])
        for (int i = 0; i < SIZE; i++) {
            counts[i] = getCount(FILE_NAME, words[i]);
        }

        double end = omp_get_wtime();

        printf("\nThreads: %d\n", threads[t]);
        printf("Time: %f seconds\n", end - start);

        for (int i = 0; i < SIZE; i++) {
            printf("%s %d\n", words[i], counts[i]);
        }
    }

    return 0;
}