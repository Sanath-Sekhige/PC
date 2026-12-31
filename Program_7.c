#include <stdio.h>
#include <mpi.h>
int main(int argc, char *argv[]) {
    int rank, m, total;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    m = (rank + 1) * 10;
    MPI_Reduce(&m, &total, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);
    if (rank == 0) printf("Total mangoes = %d\n", total);
    MPI_Finalize();
}