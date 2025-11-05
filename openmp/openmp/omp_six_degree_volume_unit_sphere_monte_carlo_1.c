#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <time.h>
#include <math.h>

/*
  The Monte Carlo method is a statistical technique that uses random sampling to estimate numerical
  results, often for problems that are difficult or impossible to solve analytically. It is widely used
  for integration, optimization, and simulating physical systems. The method relies on the law of
  large numbers, meaning accuracy improves with more samples. It’s particularly powerful for high-
  dimensional problems where traditional methods become inefficient.
  
  Six degree volume unit sphere:
  This program estimates the volume of a 6-dimensional unit sphere using the Monte Carlo method.
  Such high-dimensional integrals are common in physics - for example, in phase space integrals
  combining 3D position and 3D momentum (R^6).
  Monte Carlo methods are particularly effective in high dimensions, where grid-based numerical
  integration becomes inefficient due to the curse of dimensionality.
  We generate random points uniformly in the 6D cube [-1, 1]^6 and count how many lie within the
  unit sphere defined by:
  x1^2 + x2^2 + x3^2 + x4^2 + x5^2 + x6^2 <= 1

  The ratio of points inside to total points, multiplied by the cube (2^6 = 64), approximates
  the volume of the 6D sphere.
  We compare:
  *) A serial implementation for baseline.
  *) A parallel version using OpenMP and reduction
  */

// To compile, run:
// gcc -fopenmp -o omp_six_degree_volume_unit_sphere_monte_carlo_1 omp_six_degree_volume_unit_sphere_monte_carlo_1.c

#define DIM 6

double rand_uniform(unsigned int *seed) {
  return 2.0 * rand_r(seed) / (double)RAND_MAX - 1.0;
}

int main()
{
  long long N = 1e9;
  long long inside_serial = 0;
  long long inside_parallel = 0;

  // Serial version
  double t1 = omp_get_wtime();
  for (long long i = 0; i < N; ++i) {
    double sum = 0.0;
    for (int d = 0; d < DIM; ++d) {
      double x = 2.0 * rand() / (double)RAND_MAX - 1.0;
      sum += x * x;
    }
    if (sum <= 1.0)
      inside_serial++;
  }
  double volume_serial = 64.0 * inside_serial / N;
  double t2 = omp_get_wtime();
  printf("Serial Volume %.10f\tTime = %.3f s\n", volume_serial, t2 - t1);

  // Parallel version
  double t3 = omp_get_wtime();
#pragma omp parallel reduction(+:inside_parallel)
  {
    unsigned int seed = time(NULL) ^ omp_get_thread_num();
#pragma omp for
    for (long long i = 0; i < N; ++i) {
      double sum = 0.0;
      for (int d = 0; d < DIM; ++d) {
	double x = rand_uniform(&seed);
	sum += x * x;
      }
      if (sum <= 1.0)
	inside_parallel++;
    }
  }
  double volume_parallel = 64.0 * inside_parallel / N;

  double t4 = omp_get_wtime();
  printf("Parallel Volume %.10f\tTime = %.3f s\n", volume_parallel, t4 - t3);
  return 0;
}

