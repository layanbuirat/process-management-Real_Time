#include <stdio.h>
#include <omp.h>

// To compile, run:
// gcc -fopenmp -o omp_master_single omp_master_single.c

int main()
{
  int tid = omp_get_thread_num();
  printf("This prints first by thread %d, and there are %d thread at this time.\n", tid, omp_get_num_threads());
#pragma omp parallel num_threads(4)
  {
    int tid = omp_get_thread_num();
    int total = omp_get_num_threads();
    printf("Hello from thread %d out of %d threads\n", tid, total);
#pragma omp master
    //#pragma omp single
    printf("This task runs once, and my tid is %d\n", tid);
  }
  tid = omp_get_thread_num();
  printf("This prints last by thread %d, and there are %d thread at this time.\n", tid, omp_get_num_threads());
  return 0;  
}
       
