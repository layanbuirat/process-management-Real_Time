#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <time.h>
#include <math.h>

// To compile, run:
// gcc -fopenmp -O3 -march=native -ffast-math -funroll-loops -o omp_matrix_multiplication_1 omp_matrix_multiplication_1.c && ./omp_matrix_multiplication_1 1000 1000 1000

// Function to initialize matrix with random values (flat array representation)
void initialize_matrix(double* matrix, int rows, int cols) {
  int i, j;
  
  for ( i = 0; i < rows; i++ ) {
    for ( j = 0; j < cols; j++ ) {
      matrix[i * cols + j] = (double)rand() / RAND_MAX;
    }
  }
}

// Function to multiply matrices using OpenMP (parallel) with flat arrays
void multiply_matrices_openmp(const double* A, const double* B, double* C,
			      int A_rows, int A_cols, int B_cols) {
  int i, j, k;
  double sum;

#pragma omp parallel for
  for ( i = 0; i < A_rows; i++ ) {
    for ( j = 0; j < B_cols; j++ ) {
      sum = 0.0;
      
      for ( k = 0; k < A_cols; k++ ) {
	sum += A[i * A_cols + k] * B[k * B_cols + j];
      }
      C[i * B_cols + j] = sum;
    }
  }
}

// Function to multiply matrices sequentially with flat arrays
void multiply_matrices_sequential(const double* A, const double* B, double* C,
				  int A_rows, int A_cols, int B_cols) {
  int i, j, k;
  double sum;
  
  for ( i = 0; i < A_rows; i++ ) {
    for ( j = 0; j < B_cols; j++ ) {
      sum = 0.0;
      
      for ( k = 0; k < A_cols; k++ ) {
	sum += A[i * A_cols + k] * B[k * B_cols + j];
      }
      C[i * B_cols + j] = sum;
    }
  }
}

// Optimized version with loop tiling for better cache utilization
void multiply_matrices_tiled_openmp(const double* A, const double* B, double* C,
				    int A_rows, int A_cols, int B_cols) {
  const int BLOCK_SIZE = 32; // Tune this based on your cache size
  int i0, j0, k0, i, j, k;
  double sum;
  
#pragma omp parallel for collapse (2)
  for ( i0 = 0; i0 < A_rows; i0 += BLOCK_SIZE ) {
    for ( j0 = 0; j0 < B_cols; j0 += BLOCK_SIZE ) {
      for ( k0 = 0; k0 < A_cols; k0 += BLOCK_SIZE ) {
	// Process a block
	for ( i = i0; i < fmin(i0 + BLOCK_SIZE, A_rows); i++ ) {
	  for ( j = j0; j < fmin(j0 + BLOCK_SIZE, B_cols); j++ ) {
	    sum = 0.0;
	    
	    for ( k = k0; k < fmin(k0 + BLOCK_SIZE, A_cols); k++ ) {
	      sum += A[i * A_cols + k] * B[k * B_cols + j];
	    }

	    // Accumulate result
	    if (k0 == 0) {
	      C[i * B_cols + j] = sum;
	    } else {
	      C[i * B_cols + j] += sum;
	    }
	  }
	}
      }
    }
  }
}

// Function to verify if two matrices are equal (for validation)
int matrices_equal(const double* A, const double* B, int rows, int cols) {
  int i, j;
  
  for ( i = 0; i < rows; i++ ) {
    for ( j = 0; j < cols; j++ ) {
      // Check for floating point equality with small epsilon
      if ( fabs(A[i * cols + j] - B[i * cols + j]) > 1e-10 ) {
	return 0; // Not equal
      }
    }
  }
  return 1; // Equal
}

// Function to print a matrix (flat array representation)
void print_matrix(const double* matrix, int rows, int cols) {
  int i, j;
  
  for ( i = 0; i < rows; i++ ) {
    for ( j = 0; j < cols; j++ ) {
      printf("%.2f\t", matrix[i * cols + j]);
    }
    printf("\n");
  }
}

int main(int argc, char* argv[]) {
  // Set default matrix dimensions
  int A_rows = 1000;
  int A_cols = 1000;
  int B_rows = A_cols; // Must be equal to A_cols for matrix multiplication
  int B_cols = 1000;
  int i, j;
  
  // Parse command line arguments if provided
  if (argc == 4) {
    A_rows = atoi(argv[1]);
    A_cols = atoi(argv[2]);
    B_rows = A_cols;
    B_cols = atoi(argv[3]);
  }
  printf("Matrix dimensions: A[%d][%d] * B[%d][%d] = C[%d][%d]\n",
	 A_rows, A_cols, B_rows, B_cols, A_rows, B_cols);
  // Seed the random number generator
  srand(time(NULL));
  // Allocate memory for matrices using flat arrays
  double* A = (double*)malloc(A_rows * A_cols * sizeof(double));
  double* B = (double*)malloc(B_rows * B_cols * sizeof(double));
  double* C_sequential = (double*)malloc(A_rows * B_cols * sizeof(double));
  double* C_openmp = (double*)malloc(A_rows * B_cols * sizeof(double));
  double* C_tiled = (double*)malloc(A_rows * B_cols * sizeof(double));
  
  if ( !A || !B || !C_sequential || !C_openmp || !C_tiled ) {
    printf("Memory allocation failed!\n");
    return -1;
  }
  
  // Initialize matrices with random values
  initialize_matrix(A, A_rows, A_cols);
  initialize_matrix(B, B_rows, B_cols);
  // Get number of available threads
  int max_threads;
#pragma omp parallel
  {
#pragma omp master
    max_threads = omp_get_num_threads();
  }
  printf("Running with %d OpenMP threads\n", max_threads);

  // Perform sequential matrix multiplication and measure time
  printf("\n--- Sequential Implementation ---\n");
  double seq_start_time = omp_get_wtime();
  multiply_matrices_sequential(A, B, C_sequential, A_rows, A_cols, B_cols);
  double seq_end_time = omp_get_wtime();
  double seq_time = seq_end_time - seq_start_time;

  printf("Sequential multiplication completed in %.6f ms\n", seq_time * 1000.0);

  // Perform parallel matrix multiplication with OpenMP and measure time
  printf("\n--- OpenMP Parallel Implementation ---\n");
  
  double par_start_time = omp_get_wtime();
  multiply_matrices_openmp(A, B, C_openmp, A_rows, A_cols, B_cols);
  double par_end_time = omp_get_wtime();
  double par_time = par_end_time - par_start_time;
  printf("OpenMP multiplication completed in %.6f ms\n", par_time*1000.0);

  // Perform tiled matrix multiplication with OpenMP and measure time
  printf("\n--- OpenMP Tiled Implementation ---\n");
  double tiled_start_time = omp_get_wtime();
  multiply_matrices_tiled_openmp(A, B, C_tiled, A_rows, A_cols, B_cols);
  double tiled_end_time = omp_get_wtime();
  double tiled_time = tiled_end_time - tiled_start_time;
  printf("Tiled OpenMP multiplication completed in %.6f ms\n", tiled_time * 1000.0);

  // Calculate and print speedups
  printf("\n--- Performance Comparison ---\n");
  double basic_speedup = seq_time / par_time;
  printf("Basic OpenMP Speedup: %.2fx\n", basic_speedup);
  printf("Basic OpenMP Efficiency: %.2f%%\n", (basic_speedup / max_threads) * 100);

  double tiled_speedup = seq_time / tiled_time;
  printf("Tiled OpenMP Speedup: %.2fx\n", tiled_speedup);
  printf("Tiled OpenMP Efficiency: %.2f%%\n", (tiled_speedup / max_threads) * 100);

  // Verify results are the same
  if (matrices_equal(C_sequential, C_openmp, A_rows, B_cols)) {
    printf("Basic OpenMP Verification: PASSED\n");
  } else {
    printf("Basic OpenMP Verification: FAILED - Results differ\n");
  }
  if (matrices_equal(C_sequential, C_tiled, A_rows, B_cols)) {
    printf("Tiled OpenMP Verification: PASSED\n");
  } else {
    printf("Tiled OpenMP Verification: FAILED - Results differ\n");
  }

  // Print small sample of result for verification (if matrices are small)
  if (A_rows <= 10 && B_cols <= 10) {
    printf("\nMatrix A:\n");
    print_matrix(A, A_rows, A_cols);
    printf("\nMatrix B:\n");
    print_matrix(B, B_rows, B_cols);
    printf("\nResult Matrix C (A*B):\n");
    print_matrix(C_openmp, A_rows, B_cols);
  } else {
    // For larger matrices, just print a small sample
    printf("\nSample of result matrix C (top-left corner):\n");
    for ( i = 0; i < 3 && i < A_rows; i++ ) {
      for ( j = 0; j < 3 && j < B_cols; j++ ) {
	printf("%.2f\t", C_openmp[i * B_cols + j]);
      }
      printf("\n");
    }
  }

  // Free allocated memory
  free(A);
  free(B);
  free(C_sequential);
  free(C_openmp);
  free(C_tiled);
  return 0;
}
