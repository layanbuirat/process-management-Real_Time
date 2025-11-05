#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#ifdef __explain__
Although we are now able to initialize the private variables with the shared variable, and get the
value fo the last iteration back. This is not very useful as the values from all other iterations were
not used at all. One may think
Suppose we want to compute a dot product. We have two arrays (vectors), and want to multiply
them elementwise, then sum (reduce) the resulting array elements to get the answer.
With the tools that we have now, we`d need to allocate a new array, perform the parallel multipli-
cation. Then perform a serial addition over the result array, and return the answer. Most of the
benefit of parallelism was destroyed by the serial operation.
Therefore, OpenMP provides a reduction(operator : variable_name) capability. The sup-
ported operations are:
  1) + : Sum reduction
       - Initial value: 0
       - Operation: omp_out += omp_in
	   
  2) - : Subtraction reduction
       - Initial value: 0
       - Operation: omp_out -= omp_in

  3) * : Product reduction
       - Initial value: 1
       - Operation: omp_out *= omp_in

  4) & : Bitwise AND reduction
       - Initial value: ~0 (all bits set)
       - Operation: omp_out &= omp_in

  5) | : Bitwise OR reduction
       - Initial value: 0
       - Operation: omp_out |= omp_in

  6) ^ : Bitwise XOR reduction
       - Initial value: 0
       - Operation: omp_out ^= omp_in

  7) && : Logical AND reduction
       - Initial value: 1 (true)
       - Operation: omp_out = omp_out && omp_in

  8) || : Logical OR reduction
       - Initial value: 0 (false)
       - Operation: omp_out = omp_out || omp_in
    
  9) max : Maximum value
       - Initial value: Least representable number for the type
       - Operation: omp_out = omp_in > omp_out ? omp_in : omp_out

  10) min : Minimum value
       - Initial value: Largest representable number for the type
       - Operation: omp_out = omp_in < omp_out ? omp_in : omp_out
							       
#endif

// To compile, run:
// gcc -fopenmp -o omp_reduction_1 omp_reduction_1.c

int main()
{
  const int N = 5e8;
  int i;
  double dot_serial, dot_parallel;
  double start_serial, end_serial;
  double start_parallel, end_parallel;
  double *a = malloc(N * sizeof(double));
  double *b = malloc(N * sizeof(double));

  if (a == NULL || b == NULL) {
    fprintf(stderr, "Memory allocation failed!\n");
    return 1;
  }

  for ( i = 0; i < N; i++ ) {
    a[i] = i * 0.5;
    b[i] = i * 2.0;
  }

  dot_serial = 0.0;
  start_serial = omp_get_wtime();

  for ( i = 0; i < N; i++ ) {
    dot_serial += a[i] * b[i];
  }
  
  end_serial = omp_get_wtime();
  dot_parallel = 0.0;

  start_parallel = omp_get_wtime();

#pragma omp parallel for reduction(+:dot_parallel)
  for ( i = 0; i < N; i++ ) {
    dot_parallel += a[i] * b[i];
  }
  
  end_parallel = omp_get_wtime();
  
  printf("Dot product (serial) = %f\n", dot_serial);
  printf("Time taken (serial) = %.6f ms\n", (end_serial - start_serial) * 1000);
  printf("Dot product (parallel) = %f\n", dot_parallel);
  printf("Time taken (parallel) = %.6f ms\n", (end_parallel - start_parallel) * 1000);

  free(a);
  free(b);

  return 0;
}
