#include <stdio.h>
#include <omp.h>

// To compile, run:
// gcc -fopenmp -o omp_get_max_threads omp_get_max_threads.c

int main() {
    int max_threads = omp_get_max_threads();
    printf("Maximum number of threads: %d\n", max_threads);

    // Example of a parallel region using the max threads
    #pragma omp parallel
    {
        printf("Hello from thread %d out of %d threads\n", omp_get_thread_num(), max_threads);
    }
    return 0;
}
