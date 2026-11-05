// Exp 1a: OpenMP Monte-Carlo estimation of PI, benchmarked on 1,2,4,8 threads
// Build: gcc -O2 -fopenmp 1a_pi_omp.c -o pi_omp -lm
// Run  : ./pi_omp 100000000
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>

#define SEED 35791246u

int main(int argc, char *argv[]) {
    long niter = (argc > 1) ? atol(argv[1]) : 100000000L;
    int threads[] = {1, 2, 4, 8};
    double t1 = 0.0;

    printf("Iterations: %ld\n", niter);
    printf("%-8s %-14s %-10s %-12s %-10s\n", "Threads", "Time(s)", "Speedup", "PI", "Error");

    for (int t = 0; t < 4; t++) {
        long count = 0;
        double st = omp_get_wtime();

        #pragma omp parallel num_threads(threads[t]) reduction(+:count)
        {
            unsigned int seed = SEED + 7919u * omp_get_thread_num();  // private seed per thread
            #pragma omp for
            for (long i = 0; i < niter; i++) {
                double x = (double)rand_r(&seed) / RAND_MAX;
                double y = (double)rand_r(&seed) / RAND_MAX;
                if (x * x + y * y <= 1.0) count++;
            }
        }

        double el = omp_get_wtime() - st;
        double pi = 4.0 * (double)count / (double)niter;
        if (t == 0) t1 = el;
        printf("%-8d %-14f %-10.2f %-12.8f %-10.2e\n", threads[t], el, t1 / el, pi, fabs(pi - M_PI));
    }
    return 0;
}
