#include <stdio.h>
#include <omp.h>

#define N 500

#ifdef __explain__

#endif

// To compile, run:
// gcc -fopenmp -o omp_collapse_2 omp_collapse_2.c

int main()
{
  int i, j;
  int A[N][N], B[N][N], C[N][N];
  double start, end;

  // Initialize B and C
  for (int i = 0; i < N; i++)
    for (int j = 0; j < N; j++) {
      B[i][j] = i + j;
      C[i][j] = i * j;
    }
  
  start = omp_get_wtime();
  
#pragma omp parallel for collapse(2)
  for ( i = 0; i < N; i++ ) {
    for ( j = 0; j < N; j++ ) {
      A[i][j] = B[i][j] * C[i][j];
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
      A[i][j] = B[i][j] * C[i][j];
    }
  }

  end = omp_get_wtime();
  printf("single thread: Time = %.3f ms\n", (end - start) * 1000.0);
  
  return 0;
}
