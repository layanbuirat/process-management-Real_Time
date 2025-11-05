// OpenMP program to print Hello World
// using C language
// OpenMP header
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>

// To compile, run:
// gcc -fopenmp -o omp_hello_world omp_hello_world.c

// Use:
// export OMP_NUM_THREADS=2
// to limit the number of threads to just 2 instead of 4

int main(int argc, char* argv[])
{
  // Beginning of parallel region
#pragma omp parallel
  {
    printf("Hello World... from thread = %d\n",
	   omp_get_thread_num());
  }
  // Ending of parallel region
}
