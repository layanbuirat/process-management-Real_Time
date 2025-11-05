#include <stdio.h>
#include <omp.h>

#ifdef __explain__

#endif

// To compile, run:
// gcc -fopenmp -o omp_ordered_1 omp_ordered_1.c

int main()
{

#pragma omp parallel for ordered
  for (int i = 0; i < 8; i++) {
    // Some computation
    int tid = omp_get_thread_num();
    // Ordered section
#pragma omp ordered
    {
      printf("Thread %d prints i = %d\n", tid, i);
    }
  }
  
  return(0);
}
