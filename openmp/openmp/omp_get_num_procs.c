#include <stdio.h>
#include <omp.h>

// To compile, run:
// gcc -fopenmp -o omp_get_num_procs omp_get_num_procs.c

int main() {
    int num_procs = omp_get_num_procs();
    printf("Number of processors available: %d\n", num_procs);
    return 0;
}
