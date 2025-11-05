#include <stdio.h>
#include <omp.h>

// To compile, run:
// gcc -fopenmp -o omp_parallelize_while_loop omp_parallelize_while_loop.c

int should_stop(int idx) {
    // Example dynamic stop: if idx reaches 5000, trigger stop
    return idx >= 5000;
}

int main()
{
  int next = 0;         // shared counter for work assignment
  int stop_flag = 0;    // shared flag to signal stop
  
#pragma omp parallel shared(next, stop_flag)
  {
    while (!stop_flag) {
      int my_job;
      
      // Atomically claim the next job index
#pragma omp atomic capture
      my_job = next++;
      
      // Check the stop condition, *could be dynamic, depends on work*
      if (should_stop(my_job)) {
	// Only one thread sets the stop flag
#pragma omp critical
	{
	  stop_flag = 1;
	}
      } else {
	// Do your regular work in here
	printf("Thread %d processing job %d\n", omp_get_thread_num(), my_job);
      }
      
      // Ensure changes to stop_flag are visible to all threads
#pragma omp flush(stop_flag)
    }
  }
  return 0;
}
