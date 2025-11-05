#include <stdio.h>
#include <omp.h>

#ifdef __explain__

#endif

// To compile, run:
// gcc -fopenmp -o omp_parallelism_overhead_1 omp_parallelism_overhead_1.c

int main()
{
  const int N = 100; // Small task count to exaggerate overhead
  int sum = 0 , i;
  double start_no_if, end_no_if;
  double start_with_if, end_with_if;
  
  // Parallel without if clause
  start_no_if = omp_get_wtime();
  
#pragma omp parallel for reduction(+:sum)
  for ( i = 0; i < N; i++ ) {
    sum += i;
  }
  
  end_no_if = omp_get_wtime();
  
  printf("[No if clause] Sum = %d, Time = %.6f ms\n", sum, (end_no_if - start_no_if) * 1000);
  sum = 0;

  // Parallel with if clause to disable parallelism for small N
  start_with_if = omp_get_wtime();
  
#pragma omp parallel for if(N > 1000) reduction(+:sum)
  for ( i = 0; i < N; i++ ) {
    sum += i;
  }
  
  end_with_if = omp_get_wtime();
  
  printf("[With if(N > 1000)] Sum = %d, Time = %.6f ms\n", sum, (end_with_if - start_with_if) * 1000);

  return 0;
}
