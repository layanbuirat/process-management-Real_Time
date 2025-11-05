#include <stdio.h>
#include <omp.h>

#ifdef __explain__

#endif

// To compile, run:
// gcc -fopenmp -o omp_collapse_3 omp_collapse_3.c

int main()
{
  omp_set_num_threads(4);
  int N = 4, M = 4, i, j;

  //#pragma omp parallel for
#pragma omp parallel for collapse(2)
  for ( i = 0; i < N; i++ ) {
    for ( j = 0; j < M; j++ ) {
      printf("Performing iteration i = %d, j = %d by thread %d\n", i, j, omp_get_thread_num());
    }
  }
  return (0);
}
