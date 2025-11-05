#include <stdio.h>
#include <omp.h>

// To compile, run:
// gcc -fopenmp -o omp_collapse omp_collapse.c

int main()
{
  omp_set_num_threads(4);
  int N = 4, M = 4;

#pragma omp parallel for collapse(2)
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < M; j++) {
      printf("Performing iteration i = %d, j = %d by thread %d\n", i, j, omp_get_thread_num());
    }
  }
  return 0;
}
