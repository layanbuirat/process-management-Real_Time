#include <stdio.h>
#include <omp.h>

// To compile, run:
// gcc -fopenmp -o omp_section omp_section.c

int main() {
    #pragma omp parallel sections num_threads(4)
    {
        #pragma omp section
        {
            printf("Section 1 executed by thread %d\n", omp_get_thread_num());
        }
        #pragma omp section
        {
            printf("Section 2 executed by thread %d\n", omp_get_thread_num());
        }
	#pragma omp section
        {
            printf("Section 3 executed by thread %d\n", omp_get_thread_num());
        }
        #pragma omp section
        {
            printf("Section 4 executed by thread %d\n", omp_get_thread_num());
        }
    }

    return 0;
}
