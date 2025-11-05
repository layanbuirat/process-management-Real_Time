#include <stdio.h>
#include <omp.h>

// To compile, run:
// gcc -fopenmp -o omp_parallelize_for_loop_2 omp_parallelize_for_loop_2.c

int main()
{
  omp_set_num_threads(2);
#pragma omp parallel for
  for (int i = 0; i < 10; i++) {
    printf("Thread %d is processing i = %d\n", omp_get_thread_num(), i);
  }
  return 0;
}
