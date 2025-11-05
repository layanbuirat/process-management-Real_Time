#include <stdio.h>
#include <omp.h>

#ifdef __explain__

#endif

// To compile, run:
// gcc -fopenmp -o omp_race_condition_3 omp_race_condition_3.c

int main()
{
  omp_set_num_threads(4);
  int x = 10;

#pragma omp parallel private(x)
  {
    printf("Thread %d: x = %d\n", omp_get_thread_num(), x);
    x = omp_get_thread_num() % 4; // Each thread has its own 'x'
    printf("Thread %d: x = %d\n", omp_get_thread_num(), x);
  }
  // As each thread modified its own x, the shared x was not modified
  printf("shared x = %d\n", x);
  
  return(0);
}
