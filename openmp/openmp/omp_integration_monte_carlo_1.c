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
  
  Integration of f(x) = x^2:
  This program uses the Monte Carlo method to estimate the integral of f(x) = x^2 over the interval
  [0, 1]. It does this by sampling uniformly distributed random numbers in [0, 1], evaluating the
  function at those points, and computing the average value. The result converges to the integral as
  the number of samples increases.

  Two versions are implemented:
  a) A serial loop for baseline comparison.
  b) A parallel version using OpenMP and reduction
 */

// To compile, run:
// gcc -fopenmp -o omp_integration_monte_carlo_1 omp_integration_monte_carlo_1.c

// Function to integrate
double f(double x) {
  return x * x;
}

// Generate a random double in [0, 1)
double rand_double(unsigned int *seed) {
  return rand_r(seed) / (double)RAND_MAX;
}

int main()
{
  long long num_samples = 1000000000;
  double serial_sum = 0.0, parallel_sum = 0.0;

  // Serial version
  double start_serial = omp_get_wtime();
  for ( long long i = 0; i < num_samples; ++i ) {
    double x = rand() / (double)RAND_MAX;
    serial_sum += f(x);
  }
  
  double end_serial = omp_get_wtime();
  double serial_result = serial_sum / num_samples;

  // Parallel version
  double start_parallel = omp_get_wtime();
#pragma omp parallel reduction(+:parallel_sum)
  {
    unsigned int seed = time(NULL) ^ omp_get_thread_num();
#pragma omp for
    for ( long long i = 0; i < num_samples; ++i ) {
      double x = rand_double(&seed);
      parallel_sum += f(x);
    }
  }

  double end_parallel = omp_get_wtime();
  double parallel_result = parallel_sum / num_samples;

  // Output results
  printf("Serial result = %.10f, time = %.4f s\n", serial_result, end_serial - start_serial);
  printf("Parallel result = %.10f, time = %.4f s\n", parallel_result, end_parallel - start_parallel);
  printf("Exact value = %.10f\n", 1.0 / 3.0);
  return 0;
}

