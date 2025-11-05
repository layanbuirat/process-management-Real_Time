#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#ifdef __explain__
When working with shared variables, multiple threads may attempt to read and write to the same
memory location simultaneously. This leads to race conditions, a problem we motivated earlier.
In many cases, we can avoid race conditions using private, firstprivate, or lastprivate variables, or
even eliminate them entirely with reduction for associative operations like summation.
However, when a shared variable must be updated directly, and the logic cannot be expressed using
reduction (e.g., conditional updates, counters, or flags), we need explicit synchronization.
OpenMP provides two key constructs to safely update shared variables: 1. #pragma omp atomic -
Ensures a single, uninterruptible update to a shared variable - avoiding race conditions in simple
operations.

  1) Much faster than using a lock (like critical), as it often compiles down to a single CPU
instruction.
  2) Only applicable to specific operations (expr must not reference x):
    - x += expr;
    - x -= expr;
    - x *= expr;
    - x /= expr;
    - x &= expr;
    - x |= expr;
    - x ^= expr;
    - x <<= expr;
    - x >>= expr;
    - read #pragma omp atomic read
    - write #pragma omp atomic write
    - increment/decrement + read #pragma omp atomic capture

    #pragma omp critical
      - Creates a mutex for the shared variable.
      - Much slower than atomic, and thus should be avoided when possible.
      - Applicable to all types of operation or multiple operations.
							       
#endif

// To compile, run:
// gcc -fopenmp -o omp_atomic_critical_1 omp_atomic_critical_1.c

int main()
{
  const int N = 1e6;
  int sum_atomic = 1, sum_critical = 1, i, sum_check = 1;
  double t1 = omp_get_wtime();
  double t2, t3, t4, t5, t6;

#pragma omp parallel for
  for ( i = 1; i < N; i++ ) {
#pragma omp atomic
    sum_atomic += i * i;
  }
  
  t2 = omp_get_wtime();
  t3 = omp_get_wtime();

#pragma omp parallel for
  for ( i = 1; i < N; i++ ) {
#pragma omp critical
    {
      sum_critical += i * i;
    }
  }
  t4 = omp_get_wtime();
  
  printf("Atomic sum = %d, time = %.4f ms\n", sum_atomic, (t2 - t1) * 1000.0);
  printf("Critical sum = %d, time = %.4f ms\n", sum_critical, (t4 - t3) * 1000.0);

  t5 = omp_get_wtime();
  
#pragma omp parallel for reduction(+:sum_check)
  for ( i = 1; i < N; i++ ) {
    sum_check += i * i;
  }

  t6 = omp_get_wtime();

  printf("Without Atomic or Critical sum = %d, time = %.4f ms\n", sum_check, (t6 - t5) * 1000.0);
  
  return 0;
}
