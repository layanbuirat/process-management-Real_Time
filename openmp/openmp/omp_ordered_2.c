#include <stdio.h>
#include <omp.h>

#ifdef __explain__

#endif

// To compile, run:
// gcc -fopenmp -o omp_ordered_2 omp_ordered_2.c

#include <stdio.h>
#include <omp.h>
#include <unistd.h>

int main()
{
  const int N = 1e1;
  int i;
  double sum = 0.0;
  double start_serial, end_serial, end_ordered;

  omp_set_num_threads(10);
  
  // Serial
  start_serial = omp_get_wtime();

  for (int i = 0; i < N; i++) {
    sleep(1);
    sum += i * 0.000001;
  }

  end_serial = omp_get_wtime();
  
  printf("Serial time: %.4f s\n", end_serial - start_serial);
  // Parallel with ordered (not printing or modifying shared sum)
  double dummy = 0.0;
  double start_ordered = omp_get_wtime();
  
#pragma omp parallel for ordered
  for ( i = 0; i < N; i++ ) {
    double temp = i * 0.000001;
    sleep(1);
    
#pragma omp ordered
    {
      dummy += temp; // dummy shared variable, no mutex needed
    }
  }

  end_ordered = omp_get_wtime();
  printf("Parallel with ordered time: %.4f s\n", end_ordered - start_ordered);
  
  return(0);
}
