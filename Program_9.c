#include <stdio.h>
#include <mpi.h>
int main(int argc, char *argv[]) {
    int rank, n, sq, sum;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    if (rank == 0) n = 10;
    MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);
    sq = (rank + n) * (rank + n);
    MPI_Reduce(&sq, &sum, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);
    if (rank == 0) printf("Sum of squares = %d\n", sum);
    MPI_Finalize();
}