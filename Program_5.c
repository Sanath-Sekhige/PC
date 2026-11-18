#include <stdio.h>

struct Student {
  char name[50];
  float cgpa;
};

int main() {
  int n, best = 0;
  printf("Enter number of students: ");
  scanf("%d", &n);
  struct Student s[n];

  for (int i = 0; i < n; i++) {
    printf("Enter name and CGPA of student %d: ", i + 1);
    scanf("%s %f", s[i].name, &s[i].cgpa);
  }

#pragma omp parallel
  {
    int local = 0;
#pragma omp for nowait
    for (int i = 0; i < n; i++)
      if (s[i].cgpa > s[local].cgpa)
        local = i;

#pragma omp critical
    if (s[local].cgpa > s[best].cgpa)
      best = local;
  }

  printf("\nGold Medalist: %s with CGPA %.2f\n", s[best].name, s[best].cgpa);
  return 0;
}