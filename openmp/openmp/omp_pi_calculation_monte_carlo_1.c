#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <time.h>

/*
  The Monte Carlo method is a statistical technique that uses random sampling to estimate numerical
  results, often for problems that are difficult or impossible to solve analytically. It is widely used
  for integration, optimization, and simulating physical systems. The method relies on the law of
  large numbers, meaning accuracy improves with more samples. It’s particularly powerful for high-
  dimensional problems where traditional methods become inefficient.
  
  Calculation of PI:
  This Monte Carlo method estimates by sampling random points in the square [0, 1], [0, 1]. Each
  point (x, y) is checked whether it lies inside the unit quarter-circle centered at the origin by verifying
  x^2 + y^2 = 1. The ratio of points inside the circle to the total number of samples approximates pi/4,
  so multiplying the result by 4 gives an estimate of pi. OpenMP is used to parallelize the sampling
  process across threads.
 */

// To compile, run:
// gcc -fopenmp -o omp_pi_calculation_monte_carlo_1 omp_pi_calculation_monte_carlo_1.c

int main()
{
  long long total_points = 1e9;
  long long count_inside_serial = 0;
  long long count_inside_parallel = 0;

  // Serial Version
  double start_serial = omp_get_wtime();

  for (long long i = 0; i < total_points; ++i) {
    double x = rand() / (double)RAND_MAX;
    double y = rand() / (double)RAND_MAX;
    if ( x * x + y * y <= 1.0 )
      count_inside_serial++;
  }
  double end_serial = omp_get_wtime();
  double pi_serial = 4.0 * count_inside_serial / total_points;
  printf("Serial %.10f\tTime = %.3f s\n", pi_serial, end_serial - start_serial);
  
  // Parallel Version
  double start_parallel = omp_get_wtime();
#pragma omp parallel reduction(+:count_inside_parallel)
  {
    unsigned int seed = time(NULL) ^ omp_get_thread_num();
#pragma omp for
    for (long long i = 0; i < total_points; ++i) {
      double x = rand_r(&seed) / (double)RAND_MAX;
      double y = rand_r(&seed) / (double)RAND_MAX;
      if (x * x + y * y <= 1.0)
	count_inside_parallel++;
    }
  }
  
  double end_parallel = omp_get_wtime();
  double pi_parallel = 4.0 * count_inside_parallel / total_points;
  printf("Parallel %.10f\tTime = %.3f s\n", pi_parallel, end_parallel - start_parallel);
  return 0;
}
