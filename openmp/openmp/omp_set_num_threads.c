#include <stdio.h>
#include <omp.h>

// To compile, run:
// gcc -fopenmp -o omp_set_num_threads omp_set_num_threads.c

int main()
{
  // The line below is the only change
  omp_set_num_threads(8);

  int tid = omp_get_thread_num();
  printf("This prints first by thread %d, and there are %d thread at this time.\n", tid, omp_get_num_threads());
#pragma omp parallel
  {
    int tid = omp_get_thread_num();
    int total = omp_get_num_threads();
    printf("Hello from thread %d out of %d threads\n", tid, total);
    if (tid == 0) {
      printf("Number of threads = %d\n", total);
    }
  }
  tid = omp_get_thread_num();
  printf("This prints last by thread %d, and there are %d thread at this time.\n", tid, omp_get_num_threads());
  return 0;
}
       
