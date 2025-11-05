#include <stdio.h>
#include <omp.h>

#ifdef __explain__

#endif

// To compile, run:
// gcc -fopenmp -o omp_race_condition_2 omp_race_condition_2.c

int main()
{
  int x = 10;
  
#pragma omp parallel shared(x)
  {
    x += omp_get_thread_num(); // All threads modify same 'x'
  }
  printf("Shared x = %d\n", x); // Unpredictable result

  return(0);
}
