#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <time.h>
#include <math.h>

/*
  Explanation:
  #pragma omp parallel: Starts a parallel region with multiple threads.
  
  #pragma omp single: Specifies that only one thread will execute the following block (to avoid creating duplicate tasks).
  
  #pragma omp task: Creates a new task for each iteration of the loop. These tasks can run concurrently on different threads.
  
  task_function(i): The function being executed by each task, printing the task number and the thread executing it.
  
  This example creates 5 tasks that print messages showing which thread executed each task. The output order may vary due to parallel execution.
*/

// To compile, run:
// gcc -fopenmp -o omp_task_1 omp_task_1.c

void task_function(int n) {
  printf("Task %d is executing on thread %d\n", n, omp_get_thread_num());
}

int main() {
  omp_set_num_threads(4);
  
#pragma omp parallel
  {
#pragma omp single
    {
      for (int i = 1; i <= 5; i++) {
#pragma omp task
	task_function(i);
      }
    }
  }
  
  return 0;
}
