#include <omp.h>
#include <stdio.h>

int main() {
  long n = 100000000;
  double step = 1.0 / n, s1 = 0, s2 = 0;
  double t = omp_get_wtime();

#pragma omp parallel sections
  {
#pragma omp section
    for (long i = 0; i < n / 2; i++) {
      double x = (i + 0.5) * step;
      s1 += 4.0 / (1 + x * x);
    }

#pragma omp section
    for (long i = n / 2; i < n; i++) {
      double x = (i + 0.5) * step;
      s2 += 4.0 / (1 + x * x);
    }
  }

  printf("Pi = %.15f\n", step * (s1 + s2));
  printf("Time = %f seconds\n", omp_get_wtime() - t);
  return 0;
}