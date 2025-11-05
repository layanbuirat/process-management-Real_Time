#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#ifdef __explain__

#endif

// To compile, run:
// gcc -fopenmp -o omp_dot_product omp_dot_product.c

int main()
{
  const int N = 5e8;
  double *a = malloc(N * sizeof(double));
  double *b = malloc(N * sizeof(double));

  if (a == NULL || b == NULL) {
    fprintf(stderr, "Memory allocation failed!\n");
    return 1;
  }
  
  for (int i = 0; i < N; i++) {
    a[i] = i * 0.5;
    b[i] = i * 2.0;
  }
  
  long double dot_serial = 0.0;
  
  double start_serial = omp_get_wtime();
  for (int i = 0; i < N; i++) {
    dot_serial += a[i] * b[i];
  }

  double end_serial = omp_get_wtime();
  
  long double dot_parallel = 0.0;

  double start_parallel = omp_get_wtime();

#pragma omp parallel for reduction(+:dot_parallel)
  for (int i = 0; i < N; i++) {
    dot_parallel += a[i] * b[i];
  }
  
  double end_parallel = omp_get_wtime();

  printf("Dot product (serial) = %Lf\n", dot_serial);
  printf("Time taken (serial) = %.6f ms\n", (end_serial - start_serial) * 1000);
  printf("Dot product (parallel) = %Lf\n", dot_parallel);
  printf("Time taken (parallel) = %.6f ms\n", (end_parallel - start_parallel) * 1000);
  free(a);
  free(b);

  return 0;
}
