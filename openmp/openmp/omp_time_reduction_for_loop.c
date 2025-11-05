#include <stdio.h>
#include <omp.h>

// To compile, run:
// gcc -fopenmp -o omp_time_reduction_for_loop omp_time_reduction_for_loop.c

int main() {
    int n = 100000000;
    double sum = 0.0;
    double start_time, end_time;

    // Serial execution timing
    start_time = omp_get_wtime();
    for (int i = 0; i < n; i++) {
        sum += i * 0.000001;
    }
    end_time = omp_get_wtime();
    printf("Serial execution time: %f seconds\n", end_time - start_time);

    sum = 0.0;  // reset sum for parallel run

    // Parallel execution timing
    start_time = omp_get_wtime();
    #pragma omp parallel for reduction(+:sum)
    for (int i = 0; i < n; i++) {
        sum += i * 0.000001;
    }
    end_time = omp_get_wtime();
    printf("Parallel execution time: %f seconds\n", end_time - start_time);

    return 0;
}
