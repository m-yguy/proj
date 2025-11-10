#include "proj4.h"
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <time.h>

// Structure to hold arguments for each thread
typedef struct {
    grid *input;
    grid *output;
    unsigned long targetSum;
    unsigned int startRow;
    unsigned int endRow;
} ThreadArgs;

// Function to initialize the grid from a file
void initializeGrid(grid *g, char *fileName) {
    FILE *file = fopen(fileName, "r");
    if (!file) {
        fprintf(stderr, "Error opening file %s\n", fileName);
        exit(EXIT_FAILURE);
    }

    unsigned int n = 0;
    char ch;
    while ((ch = fgetc(file)) != EOF) {
        if (ch == '\n') {
            n++;
        }
    }
    rewind(file);

    g->n = n;
    g->p = malloc(n * sizeof(unsigned char *));
    if (!g->p) {
        fprintf(stderr, "Memory allocation failed for grid rows.\n");
        fclose(file);
        exit(EXIT_FAILURE);
    }

    for (unsigned int i = 0; i < n; i++) {
        g->p[i] = malloc(n * sizeof(unsigned char));
        if (!g->p[i]) {
            fprintf(stderr, "Memory allocation failed for grid columns.\n");
            for (unsigned int j = 0; j < i; j++) {
                free(g->p[j]);
            }
            free(g->p);
            fclose(file);
            exit(EXIT_FAILURE);
        }
        for (unsigned int j = 0; j < n; j++) {
            int value = fgetc(file) - '0';
            if (value < 1 || value > 9) {
                fprintf(stderr, "Invalid character in grid at row %u, column %u.\n", i, j);
                for (unsigned int k = 0; k <= i; k++) {
                    free(g->p[k]);
                }
                free(g->p);
                fclose(file);
                exit(EXIT_FAILURE);
            }
            g->p[i][j] = (unsigned char)value;
        }
        fgetc(file); // Skip the newline character
    }

    fclose(file);
}

// Function executed by each thread to compute diagonal sums
void *computeDiagonalSums(void *args) {
    ThreadArgs *threadArgs = (ThreadArgs *)args;
    grid *input = threadArgs->input;
    grid *output = threadArgs->output;
    unsigned long targetSum = threadArgs->targetSum;
    unsigned int n = input->n;

    for (unsigned int i = threadArgs->startRow; i < threadArgs->endRow; i++) {
        for (unsigned int j = 0; j < n; j++) {
            unsigned long sum = 0;
            for (unsigned int k = 0; k + i < n && k + j < n; k++) {
                sum += input->p[i + k][j + k];
                if (sum == targetSum) {
                    for (unsigned int l = 0; l <= k; l++) {
                        output->p[i + l][j + l] = input->p[i + l][j + l];
                    }
                }
            }

            sum = 0;
            for (unsigned int k = 0; k + i < n && j >= k; k++) {
                sum += input->p[i + k][j - k];
                if (sum == targetSum) {
                    for (unsigned int l = 0; l <= k; l++) {
                        output->p[i + l][j - l] = input->p[i + l][j - l];
                    }
                }
            }
        }
    }

    return NULL;
}

// Function to compute diagonal sums using multiple threads
void diagonalSums(grid *input, unsigned long s, grid *output, int t) {
    unsigned int n = input->n;
    output->n = n;

    output->p = malloc(n * sizeof(unsigned char *));
    if (!output->p) {
        fprintf(stderr, "Memory allocation failed for output grid rows.\n");
        exit(EXIT_FAILURE);
    }

    for (unsigned int i = 0; i < n; i++) {
        output->p[i] = calloc(n, sizeof(unsigned char));
        if (!output->p[i]) {
            fprintf(stderr, "Memory allocation failed for output grid columns.\n");
            for (unsigned int j = 0; j < i; j++) {
                free(output->p[j]);
            }
            free(output->p);
            exit(EXIT_FAILURE);
        }
    }

    pthread_t threads[t];
    ThreadArgs threadArgs[t];
    unsigned int rowsPerThread = n / t;
    unsigned int remainingRows = n % t;

    unsigned int currentRow = 0;
    for (int i = 0; i < t; i++) {
        threadArgs[i].input = input;
        threadArgs[i].output = output;
        threadArgs[i].targetSum = s;
        threadArgs[i].startRow = currentRow;
        threadArgs[i].endRow = currentRow + rowsPerThread + (i < remainingRows ? 1 : 0);
        currentRow = threadArgs[i].endRow;

        if (pthread_create(&threads[i], NULL, computeDiagonalSums, &threadArgs[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < t; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            fprintf(stderr, "Error joining thread %d\n", i);
            exit(EXIT_FAILURE);
        }
    }
}

// Function to write the grid to a file
void writeGrid(grid *g, char *fileName) {
    FILE *file = fopen(fileName, "w");
    if (!file) {
        fprintf(stderr, "Error opening file %s for writing\n", fileName);
        exit(EXIT_FAILURE);
    }

    for (unsigned int i = 0; i < g->n; i++) {
        for (unsigned int j = 0; j < g->n; j++) {
            if (g->p[i][j] == 0) {
                fprintf(file, "0");
            } else {
                fprintf(file, "%c", g->p[i][j] + '0');
            }
        }
        fprintf(file, "\n");
    }

    fclose(file);
}

// Function to free the allocated memory for the grid
void freeGrid(grid *g) {
    for (unsigned int i = 0; i < g->n; i++) {
        free(g->p[i]);
    }
    free(g->p);
}
