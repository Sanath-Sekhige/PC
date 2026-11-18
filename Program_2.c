#include <stdio.h>

int main() {
  double clothing[] = {1200.5, 799.0, 450.0};
  double gaming[] = {3000.0, 1500.0};
  double grocery[] = {250.5, 130.75, 90.0, 60.25};
  double stationary[] = {45.5, 99.0};
  double c = 0, g = 0, gr = 0, s = 0;

#pragma omp parallel sections
  {
#pragma omp section
    for (int i = 0; i < 3; i++)
      c += clothing[i];

#pragma omp section
    for (int i = 0; i < 2; i++)
      g += gaming[i];

#pragma omp section
    for (int i = 0; i < 4; i++)
      gr += grocery[i];

#pragma omp section
    for (int i = 0; i < 2; i++)
      s += stationary[i];
  }

  printf("Clothing: %.2lf\nGaming: %.2lf\nGrocery: %.2lf\nStationary: %.2lf\n",
         c, g, gr, s);
  printf("Final Bill Amount: Rs. %.2lf\n", c + g + gr + s);
  return 0;
}