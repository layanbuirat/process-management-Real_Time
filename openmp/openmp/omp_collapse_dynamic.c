#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define N 40000

#ifdef __explain__

#endif

// To compile, run:
// gcc -fopenmp -o omp_collapse_dynamic omp_collapse_dynamic.c

int main()
{
  int i, j;
  int *A, *B, *C;
  double start, end;

  A = malloc(sizeof(int) * N * N);
  B = malloc(sizeof(int) * N * N);
  C = malloc(sizeof(int) * N * N);
  
  // Initialize B and C
  for (int i = 0; i < N; i++)
    for (int j = 0; j < N; j++) {
      *(B + i * N + j) = i + j;
      *(C + i * N + j) = i * j;
    }
  
  start = omp_get_wtime();
  
#pragma omp parallel for private(j)
  for ( i = 0; i < N; i++ ) {
    for ( j = 0; j < N; j++ ) {
      *(A + i * N + j) = *(B + i * N + j) + *(C + i * N + j);
    }
  }
  
  end = omp_get_wtime();
  printf("After collapsing: Time = %.3f ms\n", (end - start) * 1000.0);
  
  // Print result
  //printf("Result matrix A:\n");
  //  for (int i = 0; i < N; i++) {
  //    for (int j = 0; j < N; j++)
  //      printf("%3d ", A[i][j]);
  //    printf("\n");
  //  }

  start = omp_get_wtime();
  
  for ( i = 0; i < N; i++ ) {
    for ( j = 0; j < N; j++ ) {
      *(A + i * N + j) = *(B + i * N + j) + *(C + i * N + j);
    }
  }

  end = omp_get_wtime();
  printf("single thread: Time = %.3f ms\n", (end - start) * 1000.0);
  
  return 0;
}
