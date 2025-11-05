#include <stdio.h>
#include <omp.h>

// To compile, run:
// gcc -fopenmp -o omp_parallelize_for_loop omp_parallelize_for_loop.c

int main()
{
  int i;
  int n = 10;
  int a[n];
  
  // Parallelize this for-loop
#pragma omp parallel for
  for (i = 0; i < n; i++) {
    a[i] = i * i;  // Each iteration computes square of i
    printf("Thread %d processed index %d\n", omp_get_thread_num(), i);
  }
  
  // Print results after the parallel loop
  printf("Squares:\n");
  for (i = 0; i < n; i++) {
    printf("%d ", a[i]);
  }
  printf("\n");
  
  return 0;
}
