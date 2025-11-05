#include <stdio.h>
#include <omp.h>

// To compile, run:
// gcc -fopenmp -o omp_set_nested omp_set_nested.c

int main()
{
  omp_set_nested(1);
#pragma omp parallel num_threads(2)
  {
    printf("Outer thread %d\n", omp_get_thread_num());
#pragma omp parallel num_threads(2)
    {
      printf(" Middle thread %d; Outer thread %d\n", omp_get_thread_num(), omp_get_ancestor_thread_num(1));
#pragma omp parallel num_threads(2)
      {
	printf(" Inner thread %d; Middle thread %d; Outer thread %d\n", omp_get_thread_num(), omp_get_ancestor_thread_num(1), omp_get_ancestor_thread_num(2));
      }
    }
  }
  return 0;
}
