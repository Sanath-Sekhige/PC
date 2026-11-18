#include <omp.h>
#include <stdio.h>

int main() {
  int n, count = 0;
  long long fib[90];

  printf("Enter number of terms (1 to 90): ");
  scanf("%d", &n);

#pragma omp parallel sections num_threads(2)
  {
#pragma omp section
    for (int i = 0; i < n; i++) {
      fib[i] = (i < 2) ? i : fib[i - 1] + fib[i - 2];
#pragma omp atomic write seq_cst
      count = i + 1;
    }

#pragma omp section
    for (int i = 0; i < n; i++) {
      int c;
      do {
#pragma omp atomic read seq_cst
        c = count;
      } while (c <= i);
      printf("%lld ", fib[i]);
    }
  }
  return 0;
}