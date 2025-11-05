#include <stdio.h>
#include <omp.h>

// To compile, run:
// gcc -fopenmp -o omp_parallel_region omp_parallel_region.c

int main() {
  int tid = omp_get_thread_num();
  printf("This is guaranteed to be printed first by thread %d thread as OpenMP didn't enter the parallel region.\n", tid);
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
  printf("This is guaranteed to be printed last by thread %d thread as OpenMP will wait for all the threads to finish the parallel region.\n", tid);
  return 0;
}
