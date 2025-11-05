#include <stdio.h>
#include <omp.h>

#ifdef __explain__

#endif

// To compile, run:
// gcc -fopenmp -o omp_nowait_1 omp_nowait_1.c

int main()
{
#pragma omp parallel
  {
    int tid = omp_get_thread_num();
    
#pragma omp for nowait
    //#pragma omp for
    for (int i = 0; i < 10; i++) {
      printf("Thread %d processing iteration %d\n", tid, i);
    }
    
    // Without nowait on the for loop, this would wait for all threads
    // before executing this single region.
#pragma omp single
    {
      printf("Thread %d reached single region\n", tid);
    }
    // The parallel region has an implicit barrier here,
    // all threads wait before exiting.
  }
  return 0;
}
