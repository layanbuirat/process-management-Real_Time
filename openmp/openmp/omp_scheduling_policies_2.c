#include <stdio.h>
#include <omp.h>

#ifdef __explain__
static: iterations are divided into equal-sized chunks and assigned to threads before execution

dynamic: iterations are assigned to threads dynamically in chunks as threads finish their assigned work

guided: similar to dynamic but chunk sizes decrease exponentially to balance load better

runtime: scheduling policy is determined at runtime based on environment variables

auto: scheduling policy is left to the compiler/runtime to decide
#endif

// To compile, run:
// gcc -fopenmp -o omp_scheduling_policies_2 omp_scheduling_policies_2.c

int main() {
  const int N = 1e8;
  double sum;
  double start, end;
  
  // Single thread
  sum = 0.0;
  start = omp_get_wtime();
  for (int i = 0; i < N; i++) {
    sum += i * i;
  }
  end = omp_get_wtime();
  printf("single thread: Sum = %.0f, Time = %.3f ms\n", sum, (end - start) * 1000.0);
  
  // Static schedule
  sum = 0.0;
  start = omp_get_wtime();
#pragma omp parallel for reduction(+:sum) schedule(static)
  for (int i = 0; i < N; i++) {
    sum += i * i;
  }
  end = omp_get_wtime();
  printf("static schedule: Sum = %.0f, Time = %.3f ms\n", sum, (end - start) * 1000.0);
  
  // Dynamic schedule
  sum = 0.0;
  start = omp_get_wtime();
#pragma omp parallel for reduction(+:sum) schedule(dynamic, 100)
  for (int i = 0; i < N; i++) {
    sum += i * i;
  }
  end = omp_get_wtime();
  printf("dynamic schedule: Sum = %.0f, Time = %.3f ms\n", sum, (end - start) * 1000.0);
  
  // Guided schedule
  sum = 0.0;
  start = omp_get_wtime();
#pragma omp parallel for reduction(+:sum) schedule(guided)
  for (int i = 0; i < N; i++) {
    sum += i * i;
  }
  end = omp_get_wtime();
  printf("guided schedule: Sum = %.0f, Time = %.3f ms\n", sum, (end - start) * 1000.0);
  
  // Auto schedule
  sum = 0.0;
  start = omp_get_wtime();
#pragma omp parallel for reduction(+:sum) schedule(auto)
  for (int i = 0; i < N; i++) {
    sum += i * i;
  }
  end = omp_get_wtime();
  printf("auto schedule: Sum = %.0f, Time = %.3f ms\n", sum, (end - start) * 1000.0);
  return 0;
}
