#include <stdio.h>
#include <omp.h>

// To compile, run:
// gcc -fopenmp -o omp_scheduling_policies_1 omp_scheduling_policies_1.c

// OpenMP offers several scheduling policies:
// * static (default) divides iterations evenly between threads at the start of the parallel section.
// * dynamic assigns iterations in chunks as threads become free.
// * guided like dynamic, but the chunk size shrinks over time in order to improve load balancing.
// * auto delegates the task of scheduling to the compiler/runtime.

// The chunk size could be passed as a second parameter. If omitted the default value is 1 for guided
// and dynamic, and evenly divided for static.

int main()
{
  int i;
  const int N = 16;
  
  // Example array to process
  int array[N];
  for (i = 0; i < N; i++) {
    array[i] = i;
  }
  
  // Static scheduling: iterations divided evenly among threads, chunk size 4
#pragma omp parallel for schedule(static, 4)
  for (i = 0; i < N; i++) {
    printf("Static schedule: Thread %d processing iteration %d\n", omp_get_thread_num(), i);
  }
  
  // Dynamic scheduling: each thread grabs chunks of size 2 when available
#pragma omp parallel for schedule(dynamic, 2)
  for (i = 0; i < N; i++) {
    printf("Dynamic schedule: Thread %d processing iteration %d\n", omp_get_thread_num(), i);
  }
  
  // Guided scheduling: chunk size decreases over time, minimum chunk size 1
#pragma omp parallel for schedule(guided, 1)
  for (i = 0; i < N; i++) {
    printf("Guided schedule: Thread %d processing iteration %d\n", omp_get_thread_num(), i);
  }
  
  // Single section: only one thread executes this block
#pragma omp parallel
  {
#pragma omp single
    {
      printf("Single threaded section executed by thread %d\n", omp_get_thread_num());
    }
  }
  
  return 0;
}
