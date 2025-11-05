#include <stdio.h>
#include <omp.h>

#ifdef __explain__

#endif

// To compile, run:
// gcc -fopenmp -o omp_race_condition_1 omp_race_condition_1.c

int main()
{
  int sum = 0, i;
  
#pragma omp parallel for 
  for ( i = 0; i <= 1000; i++ ) {
    sum += i; // Race condition: multiple threads write to 'sum'
  }
  printf("Sum = %d\n", sum);
  
  return 0;
}
