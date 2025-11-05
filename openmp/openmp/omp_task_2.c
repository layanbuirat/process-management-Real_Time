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
// gcc -fopenmp -o omp_task_2 omp_task_2.c

// Recursive Fibonacci with tasks and task synchronization
int fib(int n) {
  int x, y;
  
  if (n < 2) {
    return n;
  } else {
    // Create task for fib(n-1)
#pragma omp task shared(x)
    x = fib(n - 1);
    
    // Create task for fib(n-2)
#pragma omp task shared(y)
    y = fib(n - 2);
    
    // Wait for both tasks to finish before continuing
#pragma omp taskwait
    
    return x + y;
  }
}

int main() {
  int n = 30;
  int result;
  
  // Start parallel region
#pragma omp parallel
  {
    // Single thread creates initial task
#pragma omp single
    {
      result = fib(n);
    }
  }
  
  printf("Fibonacci(%d) = %d\n", n, result);
  return 0;
}
