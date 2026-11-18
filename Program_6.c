#include <omp.h>
#include <stdio.h>

#define N 1000

float A[N][N], B[N][N], C[N][N];

int main() {
  // Fill A and B
  for (int i = 0; i < N; i++)
    for (int j = 0; j < N; j++) {
      A[i][j] = 1;
      B[i][j] = 2;
    }

  // Sequential
  double start = omp_get_wtime();
  for (int i = 0; i < N; i++)
    for (int j = 0; j < N; j++) {
      C[i][j] = 0;
      for (int k = 0; k < N; k++)
        C[i][j] += A[i][k] * B[k][j];
    }
  double seq = omp_get_wtime() - start;

  // Parallel
  start = omp_get_wtime();
#pragma omp parallel for
  for (int i = 0; i < N; i++)
    for (int j = 0; j < N; j++) {
      C[i][j] = 0;
      for (int k = 0; k < N; k++)
        C[i][j] += A[i][k] * B[k][j];
    }
  double par = omp_get_wtime() - start;

  printf("Sequential time: %.2f seconds\n", seq);
  printf("Parallel time:   %.2f seconds\n", par);
  return 0;
}