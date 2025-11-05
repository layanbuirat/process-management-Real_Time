#include <stdio.h>
#include <omp.h>

// To compile, run:
// gcc -fopenmp -o omp_barrier_no omp_barrier_no.c

int main() {
    // Set the number of threads to 4
    omp_set_num_threads(4);

    #pragma omp parallel
    {
        int tid = omp_get_thread_num();

        printf("Thread %d before the barrier\n", tid);

        // Barrier: all threads wait here until everyone arrives
        // #pragma omp barrier

        printf("Thread %d after the barrier\n", tid);
    }

    return 0;
}
