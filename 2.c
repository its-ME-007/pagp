// Build: gcc -O2 -fopenmp 2_matmul_omp.c -o matmul_omp
// Run:   ./matmul_omp
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <omp.h>

int main(void) {
    int DIM;

    printf("Enter matrix dimension n: ");
    scanf("%d", &DIM);
    long elements=DIM*DIM;
    int *A = malloc(elements * sizeof(*A));
    int *B = malloc(elements * sizeof(*B));
    int *C = malloc(elements * sizeof(*C));
    if (A == NULL || B == NULL || C == NULL) {
        fprintf(stderr, "Unable to allocate memory for the matrices.\n");
        free(A);
        free(B);
        free(C);
        return 1;
    }

    for (int i = 0; i < elements; i++) {
        A[i] = 1;
        B[i] = 2;
    }

    int threads[] = {1, 2, 4, 8};

    for (int t = 0; t < 4; t++) {
        for (int i = 0; i < elements; i++)
            C[i] = 0;

        double start = omp_get_wtime();

        #pragma omp parallel for num_threads(threads[t])
        for (int i = 0; i < DIM; i++) {
            for (int j = 0; j < DIM; j++) {
                for (int k = 0; k < DIM; k++) {
                    C[DIM * i + k] +=
                        A[DIM * i + j] * B[DIM * j + k];
                }
            }
        }

        double end = omp_get_wtime();

     printf("Threads: %d | Time: %f seconds \n",
         threads[t], end - start);
    }

    free(A);
    free(B);
    free(C);

    return 0;
}