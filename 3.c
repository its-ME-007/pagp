// Build: gcc -O2 -fopenmp 3_sieve_omp.c -o sieve_omp -lm
// Run:   ./sieve_omp
// Input: upper bound n.
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>

int strike(int comp[], int start, int step, int stop) {
    int i;

    for (i = start; i <= stop; i += step)
        comp[i] = 1;

    return i;
}

// Unfriendly Sieve
int unfriendlySieve(int n) {
    int m = sqrt(n);
    int *comp = calloc(n + 1, sizeof(int));

    double t = omp_get_wtime();

    int count = 0;

    for (int i = 2; i <= m; i++) {
        if (!comp[i]) {
            count++;
            strike(comp, 2 * i, i, n);
        }
    }

    for (int i = m + 1; i <= n; i++) {
        if (!comp[i])
            count++;
    }

    t = omp_get_wtime() - t;
    printf("Unfriendly Time: %f seconds\n", t);

    free(comp);
    return count;
}

// Friendly Sieve
int friendlySieve(int n) {
    int m = sqrt(n);

    int *comp = calloc(n + 1, sizeof(int));
    int *striker = malloc((m + 1) * sizeof(int));
    int *factor = malloc((m + 1) * sizeof(int));

    int fac_cnt = 0;

    double t = omp_get_wtime();

    int count = 0;

    for (int i = 2; i <= m; i++) {
        if (!comp[i]) {
            count++;

            factor[fac_cnt] = i;
            striker[fac_cnt] = strike(comp, 2 * i, i, m);

            fac_cnt++;
        }
    }

    for (int left = m + 1; left <= n; left += m) {
        int right = (left + m - 1 < n) ? left + m - 1 : n;

        for (int k = 0; k < fac_cnt; k++) {
            striker[k] = strike(comp, striker[k], factor[k], right);
        }

        for (int i = left; i <= right; i++) {
            if (!comp[i])
                count++;
        }
    }

    t = omp_get_wtime() - t;
    printf("Friendly Time: %f seconds\n", t);

    free(striker);
    free(factor);
    free(comp);

    return count;
}

// Parallel Sieve
int parallelySieve(int n, int num_threads) {
    int m = sqrt(n);

    int *comp = calloc(n + 1, sizeof(int));
    int *striker = malloc((m + 1) * sizeof(int));
    int *factor = malloc((m + 1) * sizeof(int));

    int fac_cnt = 0;

    double t = omp_get_wtime();

    int count = 0;

    for (int i = 2; i <= m; i++) {
        if (!comp[i]) {
            count++;

            factor[fac_cnt] = i;
            striker[fac_cnt] = strike(comp, 2 * i, i, m);

            fac_cnt++;
        }
    }

    for (int left = m + 1; left <= n; left += m) {
        int right = (left + m - 1 < n) ? left + m - 1 : n;

        #pragma omp parallel for num_threads(num_threads)
        for (int k = 0; k < fac_cnt; k++) {
            striker[k] = strike(comp, striker[k], factor[k], right);
        }

        #pragma omp parallel for reduction(+:count) num_threads(num_threads)
        for (int i = left; i <= right; i++) {
            if (!comp[i])
                count++;
        }
    }

    t = omp_get_wtime() - t;
    printf("Parallel Time (%d threads): %f seconds\n", num_threads, t);

    free(striker);
    free(factor);
    free(comp);

    return count;
}

int main() {
    int n;

    printf("Enter n: ");
    scanf("%d", &n);

    printf("\n");

    printf("Unfriendly Prime Count: %d\n", unfriendlySieve(n));

    printf("\nFriendly Prime Count: %d\n", friendlySieve(n));

    int threads[] = {1, 2, 4, 8};

    for (int i = 0; i < 4; i++) {
        int count = parallelySieve(n, threads[i]);

        printf("Threads: %d | Prime Count: %d\n",
               threads[i], count);
    }

    return 0;
}