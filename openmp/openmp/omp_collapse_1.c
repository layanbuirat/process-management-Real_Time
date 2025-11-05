#include <stdio.h>
#include <omp.h>

#define N 4

#ifdef __explain__
The OpenMP pragma directive #pragma omp parallel for private(j) is used to parallelize a loop where multiple threads execute iterations concurrently. Here\'s what it means in detail:

#pragma omp parallel for creates a parallel region by spawning a team
 of threads and then divides the iterations of the following for loop
 among these threads.

The private(j) clause specifies that each thread gets its own private
copy of the variable j. This means the variable j is local to each
thread, preventing data races and unintended sharing of j among
threads.

Each thread initializes and uses its own j independently within the
loop iterations it executes.

This clause is important when j is used as a loop index or temporary
variable inside the parallel loop to avoid conflicts or incorrect
results.  

#endif

// To compile, run:
// gcc -fopenmp -o omp_collapse_1 omp_collapse_1.c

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
  
#pragma omp parallel for private(j)
  for ( i = 0; i < N; i++ ) {
    for ( j = 0; j < N; j++ ) {
      A[i][j] = B[i][j] + C[i][j];
    }
  }

  end = omp_get_wtime();
  printf("single thread: Time = %.3f ms\n", (end - start) * 1000.0);
  
  // Print result
  printf("Result matrix A:\n");
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++)
      printf("%3d ", A[i][j]);
    printf("\n");
  }
  
  return 0;
}
