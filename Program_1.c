#include <stdio.h>

int main() {
  int n;
  scanf("%d", &n);
  double A[n][n], x[n], y[n];

  for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++)
      scanf("%lf", &A[i][j]);

  for (int i = 0; i < n; i++)
    scanf("%lf", &x[i]);

#pragma omp parallel for
  for (int i = 0; i < n; i++) {
    y[i] = 0;
    for (int j = 0; j < n; j++)
      y[i] += A[i][j] * x[j];
  }

  for (int i = 0; i < n; i++)
    printf("%.2lf ", y[i]);
  return 0;
}