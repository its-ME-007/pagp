// Exp 1b: MPI Monte-Carlo estimation of PI
// Build: mpicc -O2 1b_pi_mpi.c -o pi_mpi -lm
// Run  : mpirun -np 1 ./pi_mpi 100000000   (repeat for -np 2, 4, 8)
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <mpi.h>

#define SEED 35791246u

int main(int argc, char *argv[]) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    long niter = (argc > 1) ? atol(argv[1]) : 100000000L;
    long local_n = niter / size + (rank < niter % size ? 1 : 0);   // split work
    unsigned int seed = SEED + 7919u * rank;

    MPI_Barrier(MPI_COMM_WORLD);
    double st = MPI_Wtime();

    long local_count = 0;
    for (long i = 0; i < local_n; i++) {
        double x = (double)rand_r(&seed) / RAND_MAX;
        double y = (double)rand_r(&seed) / RAND_MAX;
        if (x * x + y * y <= 1.0) local_count++;
    }

    long total = 0;
    MPI_Reduce(&local_count, &total, 1, MPI_LONG, MPI_SUM, 0, MPI_COMM_WORLD);

    double local_t = MPI_Wtime() - st, max_t;
    MPI_Reduce(&local_t, &max_t, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        double pi = 4.0 * (double)total / (double)niter;
        printf("Processes: %2d | Time: %f s | PI = %.8f | Error = %.2e\n",
               size, max_t, pi, fabs(pi - M_PI));
    }
    MPI_Finalize();
    return 0;
}
