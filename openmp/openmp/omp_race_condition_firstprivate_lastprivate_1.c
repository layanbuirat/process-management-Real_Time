#include <stdio.h>
#include <omp.h>

#ifdef __explain__

You may have noticed that the shared x in the previous example was not modified, nor the initial
value of private x was equal to the shared x. To solve this OpenMP provides several methods. We
look at one of them in this section.
  
firstprivate: Copies the initial value into each thread`s private copy.
lastprivate:  After the loop, updates the original variable with the last iteration`s value

#endif

// To compile, run:
// gcc -fopenmp -o omp_race_condition_firstprivate_lastprivate_1 omp_race_condition_firstprivate_lastprivate_1.c

int main()
{
  omp_set_num_threads(4);
  int x = 42, i;
  
#pragma omp parallel firstprivate(x)
  {
    printf("Thread %d: x = %d\n", omp_get_thread_num(), x); // All see 42
  }
#pragma omp parallel for lastprivate(x)
  for ( i = 0; i < 4; i++ ) {
    x = i;
  }
  printf("Lastprivate x = %d\n", x); // Should print 3 (last iteration)
  
  return(0);
}
