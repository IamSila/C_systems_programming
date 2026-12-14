# 0x20. C - Multithreading

`C` `Syscall` `Threads` `Concurrency` `pthreads` `Group` `Advanced`

![Multithreading banner](https://s3.amazonaws.com/alx-intranet.hbtn.io/uploads/medias/threads.png)

## Background Context

A single-threaded program does one thing at a time. A **multithreaded** program can run several flows of execution inside the same process, sharing the same memory. Done right, this makes programs faster and more responsive. Done wrong, it produces some of the nastiest bugs in computing: race conditions that appear once in a thousand runs, deadlocks that freeze a server at 3 a.m., and data corruption nobody can reproduce.

In this project you will use the POSIX threads library (`pthreads`) to create threads, pass data to them, protect shared state, make threads coordinate, and finally build a small thread pool. You will also learn to **prove** your code is correct with tools like ThreadSanitizer and Helgrind, not just hope that it is.

> "It works on my machine" is not a proof of correctness for concurrent code. Run it 1000 times. Then run it under a sanitizer.

## Resources

**Read or watch**:

* [POSIX Threads Programming (LLNL tutorial)](https://hpc-tutorials.llnl.gov/posix/)
* [`pthread_create(3)` man page](https://man7.org/linux/man-pages/man3/pthread_create.3.html)
* [`pthread_mutex_lock(3p)` man page](https://man7.org/linux/man-pages/man3/pthread_mutex_lock.3p.html)
* [`pthread_cond_wait(3p)` man page](https://man7.org/linux/man-pages/man3/pthread_cond_wait.3p.html)
* [Race conditions and deadlocks](https://en.wikipedia.org/wiki/Race_condition)
* [Dining philosophers problem](https://en.wikipedia.org/wiki/Dining_philosophers_problem)
* [ThreadSanitizer documentation](https://github.com/google/sanitizers/wiki/ThreadSanitizerCppManual)

**man or help**:

* `man 7 pthreads`
* `man 3 pthread_create`
* `man 3 pthread_join`
* `man 3 pthread_exit`
* `man 3 pthread_mutex_init`
* `man 3 pthread_cond_init`

## Learning Objectives

At the end of this project, you are expected to be able to [explain to anyone](https://fs.blog/feynman-learning-technique/), **without the help of Google**:

### General

* What a thread is, and how it differs from a process
* What resources threads share, and what each thread owns privately (stack, registers, `errno`)
* How to create, pass arguments to, return values from, and join a thread
* What a **race condition** is and why `counter++` is not atomic
* What a **mutex** is and how to use it to protect a critical section
* What a **condition variable** is and why it must always be used inside a `while` loop
* What a **deadlock** is, and the four conditions required for one to occur
* How to avoid deadlock with lock ordering
* What a **thread pool** is and why servers use one instead of one thread per request
* How to detect threading bugs with `-fsanitize=thread` and `valgrind --tool=helgrind`

## Requirements

### General

* Allowed editors: `vi`, `vim`, `emacs`
* All your files will be compiled on Ubuntu 20.04 LTS using `gcc`, with the options `-Wall -Werror -Wextra -pedantic -std=gnu89 -pthread`
* All your files should end with a new line
* A `README.md` file, at the root of the project folder, is mandatory
* Your code should use the `Betty` style. It will be checked using `betty-style.pl` and `betty-doc.pl`
* You are not allowed to use global variables unless a task explicitly says so
* No more than 5 functions per file
* The only C standard library functions allowed are those from `stdio.h`, `stdlib.h`, `string.h`, `unistd.h` and `pthread.h`. Any other function or system call is forbidden unless the task says otherwise
* You must check the return value of **every** `pthread_*` call you make. Silent failure is a bug
* Your programs must not leak memory. They will be checked with `valgrind --leak-check=full`
* Your programs must be free of data races. They will be checked with `-fsanitize=thread`
* Your prototypes must all be included in your header file called `threads.h`
* All your header files should be include guarded
* Unless stated otherwise, **do not** use `sleep()` or `usleep()` to "fix" a synchronisation problem. A sleep is not synchronisation

### Compilation

```
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -pthread 0-main.c 0-hello_threads.c -o hello
```

To check for data races, add the ThreadSanitizer flag:

```
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -pthread -fsanitize=thread -g 0-main.c 0-hello_threads.c -o hello
```

To check with Helgrind:

```
valgrind --tool=helgrind ./hello
```

## More Info

### Thread output order is not guaranteed

Unless a task states otherwise, the order in which threads print is **not** deterministic. The checker for each task takes this into account. If your output matches the example in a different order, it is still correct.

### The header file

Every task shares a single header. Here is the starting point; add the prototypes of each task as you go.

```c
#ifndef THREADS_H
#define THREADS_H

#include <stddef.h>
#include <pthread.h>

/* Task 0 */
int create_hello_threads(size_t n);

/* Task 1 */
int run_squares(const int *values, size_t n, long *results);

/* Task 2 and 3 */
long race_counter(size_t nthreads, size_t iterations);
long safe_counter(size_t nthreads, size_t iterations);

/* Task 4 */
typedef struct bounded_buffer_s bounded_buffer_t;
bounded_buffer_t *bb_create(size_t capacity);
void bb_put(bounded_buffer_t *bb, int item);
int bb_get(bounded_buffer_t *bb);
void bb_destroy(bounded_buffer_t *bb);

/* Task 5 */
long parallel_sum(const int *array, size_t size, size_t nthreads);

/* Task 6 */
int dine(size_t philosophers, size_t meals);

/* Task 7 */
typedef struct thread_pool_s thread_pool_t;
thread_pool_t *tp_create(size_t nthreads);
int tp_submit(thread_pool_t *tp, void (*fn)(void *), void *arg);
void tp_destroy(thread_pool_t *tp);

#endif /* THREADS_H */
```

## Quiz questions

<details>
<summary><strong>Great! You've completed the quiz successfully! Keep going!</strong> (click to reveal the questions)</summary>

1. What is shared between threads of the same process?
   * Heap and global variables
   * The stack
   * File descriptors
   * Registers
2. What does `pthread_join` do if the thread has already finished?
   * It blocks forever
   * It returns immediately with the thread's return value
   * It returns an error
   * It kills the thread
3. Why must `pthread_cond_wait` be called inside a `while` loop and not an `if`?
   * Because of spurious wakeups and because another thread may consume the condition first
   * Because it is faster
   * Because the compiler requires it
   * It does not need a loop
4. Which of these is NOT a necessary condition for a deadlock?
   * Mutual exclusion
   * Hold and wait
   * No preemption
   * Thread priority inversion

</details>

## Tasks

### 0. Hello, threads
mandatory

Write a function that creates `n` threads. Each thread prints a greeting containing its own index, and the main thread waits for all of them to finish before returning.

* Prototype: `int create_hello_threads(size_t n);`
* Each thread prints exactly one line: `Hello from thread <index>` followed by a new line, where `<index>` goes from `0` to `n - 1`
* The index must be passed to each thread **safely**. Do not pass the address of a loop variable that changes while the threads are starting
* You must `pthread_join` every thread you created
* Returns `0` on success, `-1` on failure (for example if `n` is `0`, if memory allocation fails, or if a thread cannot be created). On a failure part-way through, join the threads already created before returning
* You are not allowed to use global variables

```
alex@ubuntu:~/0x20-c-multithreading$ cat 0-main.c
#include <stdlib.h>
#include "threads.h"

/**
 * main - Entry point
 *
 * Return: EXIT_SUCCESS or EXIT_FAILURE
 */
int main(void)
{
	if (create_hello_threads(4) != 0)
		return (EXIT_FAILURE);
	return (EXIT_SUCCESS);
}
alex@ubuntu:~/0x20-c-multithreading$ gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -pthread 0-main.c 0-hello_threads.c -o hello
alex@ubuntu:~/0x20-c-multithreading$ ./hello
Hello from thread 0
Hello from thread 2
Hello from thread 1
Hello from thread 3
alex@ubuntu:~/0x20-c-multithreading$ ./hello | sort
Hello from thread 0
Hello from thread 1
Hello from thread 2
Hello from thread 3
alex@ubuntu:~/0x20-c-multithreading$
```

**Repo:**

* GitHub repository: `alx-low_level_programming`
* Directory: `0x20-c-multithreading`
* File: `0-hello_threads.c`, `threads.h`

---

### 1. Arguments in, results out
mandatory

Threads can take one `void *` argument and return one `void *`. Write a function that computes the square of each value in an array, **one thread per value**, and collects the results.

* Prototype: `int run_squares(const int *values, size_t n, long *results);`
* For each `values[i]`, create a thread that computes `values[i] * values[i]` as a `long`
* The thread must return its result through `pthread_exit` (or `return`) as a pointer to a heap-allocated `long`. The main thread retrieves it with `pthread_join`, copies it into `results[i]`, and frees it
* `results[i]` must correspond to `values[i]`, regardless of the order in which the threads finish
* Returns `0` on success, `-1` on failure. No memory may leak on any path, including failure paths
* You are not allowed to use global variables

```
alex@ubuntu:~/0x20-c-multithreading$ cat 1-main.c
#include <stdio.h>
#include <stdlib.h>
#include "threads.h"

/**
 * main - Entry point
 *
 * Return: EXIT_SUCCESS or EXIT_FAILURE
 */
int main(void)
{
	int values[] = {1, 2, 3, 4, 5, -6};
	long results[6];
	size_t i;

	if (run_squares(values, 6, results) != 0)
		return (EXIT_FAILURE);
	for (i = 0; i < 6; i++)
		printf("%d^2 = %ld\n", values[i], results[i]);
	return (EXIT_SUCCESS);
}
alex@ubuntu:~/0x20-c-multithreading$ gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -pthread 1-main.c 1-squares.c -o squares
alex@ubuntu:~/0x20-c-multithreading$ ./squares
1^2 = 1
2^2 = 4
3^2 = 9
4^2 = 16
5^2 = 25
-6^2 = 36
alex@ubuntu:~/0x20-c-multithreading$ valgrind --leak-check=full ./squares 2>&1 | grep "All heap blocks"
==4021== All heap blocks were freed -- no leaks are possible
alex@ubuntu:~/0x20-c-multithreading$
```

**Repo:**

* GitHub repository: `alx-low_level_programming`
* Directory: `0x20-c-multithreading`
* File: `1-squares.c`

---

### 2. The race
mandatory

Time to break things on purpose. Write a function where several threads increment the **same** counter **without any protection**.

* Prototype: `long race_counter(size_t nthreads, size_t iterations);`
* Create `nthreads` threads. Each thread increments one shared counter `iterations` times with `counter++`
* Join all threads and return the final value of the counter
* The counter must be shared between the threads without using a global variable (pass a pointer to a struct through the thread argument)
* **Do not** add any synchronisation in this task. The point is to observe the bug
* The counter must be declared `volatile long` so the compiler does not optimise the loop away
* Returns `-1` on failure

In a `README.md` section called **Task 2**, answer in your own words:
1. Why is the result usually smaller than `nthreads * iterations`?
2. Write out the three machine-level steps hidden inside `counter++`, and show an interleaving of two threads that loses an update

```
alex@ubuntu:~/0x20-c-multithreading$ cat 2-main.c
#include <stdio.h>
#include <stdlib.h>
#include "threads.h"

/**
 * main - Entry point
 *
 * Return: EXIT_SUCCESS or EXIT_FAILURE
 */
int main(void)
{
	int run;

	for (run = 0; run < 5; run++)
		printf("expected 400000, got %ld\n", race_counter(4, 100000));
	return (EXIT_SUCCESS);
}
alex@ubuntu:~/0x20-c-multithreading$ gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -pthread 2-main.c 2-race.c -o race
alex@ubuntu:~/0x20-c-multithreading$ ./race
expected 400000, got 213507
expected 400000, got 187290
expected 400000, got 251833
expected 400000, got 198114
expected 400000, got 229960
alex@ubuntu:~/0x20-c-multithreading$ gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -pthread -fsanitize=thread -g 2-main.c 2-race.c -o race_tsan
alex@ubuntu:~/0x20-c-multithreading$ ./race_tsan 2>&1 | head -4
==================
WARNING: ThreadSanitizer: data race (pid=4187)
  Write of size 8 at 0x7ffd1c2a3f10 by thread T2:
    #0 incrementer 2-race.c:18 (race_tsan+0x...)
alex@ubuntu:~/0x20-c-multithreading$
```

Your exact numbers will differ. They will almost never be `400000`.

**Repo:**

* GitHub repository: `alx-low_level_programming`
* Directory: `0x20-c-multithreading`
* File: `2-race.c`, `README.md`

---

### 3. Fix the race with a mutex
mandatory

Now fix the bug from the previous task.

* Prototype: `long safe_counter(size_t nthreads, size_t iterations);`
* Same behaviour as `race_counter`, but the result must be **exactly** `nthreads * iterations` every single time
* Protect the counter with a `pthread_mutex_t`. The mutex must be initialised before the threads start and destroyed before the function returns
* Keep the critical section as small as possible. Locking once per increment is correct but slow. In a section of your `README.md` called **Task 3**, also implement and explain a version where each thread counts in a **local** variable and only locks **once** at the end to add its total. Compare the timings with the `time` command and explain the difference
* The code must be clean under `-fsanitize=thread` and under `valgrind --tool=helgrind`

```
alex@ubuntu:~/0x20-c-multithreading$ cat 3-main.c
#include <stdio.h>
#include <stdlib.h>
#include "threads.h"

/**
 * main - Entry point
 *
 * Return: EXIT_SUCCESS or EXIT_FAILURE
 */
int main(void)
{
	int run;

	for (run = 0; run < 5; run++)
		printf("expected 400000, got %ld\n", safe_counter(4, 100000));
	return (EXIT_SUCCESS);
}
alex@ubuntu:~/0x20-c-multithreading$ gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -pthread 3-main.c 3-safe.c -o safe
alex@ubuntu:~/0x20-c-multithreading$ ./safe
expected 400000, got 400000
expected 400000, got 400000
expected 400000, got 400000
expected 400000, got 400000
expected 400000, got 400000
alex@ubuntu:~/0x20-c-multithreading$ gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -pthread -fsanitize=thread -g 3-main.c 3-safe.c -o safe_tsan
alex@ubuntu:~/0x20-c-multithreading$ ./safe_tsan
expected 400000, got 400000
expected 400000, got 400000
expected 400000, got 400000
expected 400000, got 400000
expected 400000, got 400000
alex@ubuntu:~/0x20-c-multithreading$
```

**Repo:**

* GitHub repository: `alx-low_level_programming`
* Directory: `0x20-c-multithreading`
* File: `3-safe.c`, `README.md`

---

### 4. Producer and consumer
mandatory

A mutex protects data. A **condition variable** lets threads wait for something to become true. Implement a thread-safe bounded buffer (a fixed-size FIFO queue), the classic building block of producer/consumer systems.

* Prototypes:
  * `bounded_buffer_t *bb_create(size_t capacity);`
  * `void bb_put(bounded_buffer_t *bb, int item);`
  * `int bb_get(bounded_buffer_t *bb);`
  * `void bb_destroy(bounded_buffer_t *bb);`
* `bb_create` returns a new empty buffer able to hold `capacity` items, or `NULL` on failure
* `bb_put` appends an item. If the buffer is **full**, the calling thread must **block** until there is room
* `bb_get` removes and returns the oldest item. If the buffer is **empty**, the calling thread must **block** until an item is available
* Items must come out in the same order they went in (FIFO)
* Use one mutex and two condition variables (`not_full`, `not_empty`). Always wait inside a `while` loop that re-checks the condition
* Blocking must not use busy waiting. A solution that spins in a loop burning CPU gets no points
* You must define the `struct bounded_buffer_s` in `threads.h`
* `bb_destroy` frees everything and destroys the mutex and condition variables. It is only called when no thread is using the buffer
* You are not allowed to use global variables

```
alex@ubuntu:~/0x20-c-multithreading$ cat 4-main.c
#include <stdio.h>
#include <stdlib.h>
#include "threads.h"

#define N_ITEMS 20

/**
 * producer - Pushes 0..N_ITEMS-1 into the buffer
 * @arg: The bounded buffer
 *
 * Return: NULL
 */
static void *producer(void *arg)
{
	bounded_buffer_t *bb = arg;
	int i;

	for (i = 0; i < N_ITEMS; i++)
		bb_put(bb, i);
	return (NULL);
}

/**
 * consumer - Pops N_ITEMS items and sums them
 * @arg: The bounded buffer
 *
 * Return: Pointer to a heap-allocated sum
 */
static void *consumer(void *arg)
{
	bounded_buffer_t *bb = arg;
	int *sum = malloc(sizeof(*sum));
	int i, prev = -1, item;

	*sum = 0;
	for (i = 0; i < N_ITEMS; i++)
	{
		item = bb_get(bb);
		if (item != prev + 1)
			printf("Out of order: %d after %d\n", item, prev);
		prev = item;
		*sum += item;
	}
	return (sum);
}

/**
 * main - Entry point
 *
 * Return: EXIT_SUCCESS or EXIT_FAILURE
 */
int main(void)
{
	bounded_buffer_t *bb = bb_create(3);
	pthread_t prod, cons;
	int *sum;

	if (!bb)
		return (EXIT_FAILURE);
	pthread_create(&prod, NULL, producer, bb);
	pthread_create(&cons, NULL, consumer, bb);
	pthread_join(prod, NULL);
	pthread_join(cons, (void **)&sum);
	printf("Sum: %d\n", *sum);
	free(sum);
	bb_destroy(bb);
	return (EXIT_SUCCESS);
}
alex@ubuntu:~/0x20-c-multithreading$ gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -pthread 4-main.c 4-bounded_buffer.c -o bb
alex@ubuntu:~/0x20-c-multithreading$ ./bb
Sum: 190
alex@ubuntu:~/0x20-c-multithreading$
```

The buffer has capacity 3 but 20 items pass through it, so the producer **must** block repeatedly. The checker also runs several producers and several consumers at once.

**Repo:**

* GitHub repository: `alx-low_level_programming`
* Directory: `0x20-c-multithreading`
* File: `4-bounded_buffer.c`, `threads.h`

---

### 5. Divide and conquer
mandatory

Use threads to do real work faster. Sum a large array by splitting it into chunks, one chunk per thread.

* Prototype: `long parallel_sum(const int *array, size_t size, size_t nthreads);`
* Split `array` into `nthreads` contiguous chunks of (almost) equal size. If `size` is not divisible by `nthreads`, spread the remainder so that **every element is counted exactly once**
* Each thread sums its own chunk into its **own** result. Threads must not write to a shared total
* The main thread joins all the threads and adds up the partial sums
* If `nthreads` is greater than `size`, do not create more threads than there are elements
* If `nthreads` is `0` or `array` is `NULL` and `size` is not `0`, return `-1`. An empty array (`size == 0`) has a sum of `0`
* You may use **no mutex at all** in this task. If you find you need one, rethink your design
* In `README.md`, section **Task 5**, measure and report the time for `nthreads` = 1, 2, 4, 8 on an array of 100 million integers (`time ./psum`). Explain why doubling the threads does not always halve the time

```
alex@ubuntu:~/0x20-c-multithreading$ cat 5-main.c
#include <stdio.h>
#include <stdlib.h>
#include "threads.h"

#define SIZE 1000000

/**
 * main - Entry point
 *
 * Return: EXIT_SUCCESS or EXIT_FAILURE
 */
int main(void)
{
	int *array = malloc(SIZE * sizeof(*array));
	size_t i;

	if (!array)
		return (EXIT_FAILURE);
	for (i = 0; i < SIZE; i++)
		array[i] = (int)(i + 1);
	printf("1 thread  : %ld\n", parallel_sum(array, SIZE, 1));
	printf("4 threads : %ld\n", parallel_sum(array, SIZE, 4));
	printf("7 threads : %ld\n", parallel_sum(array, SIZE, 7));
	printf("empty     : %ld\n", parallel_sum(array, 0, 4));
	free(array);
	return (EXIT_SUCCESS);
}
alex@ubuntu:~/0x20-c-multithreading$ gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -pthread 5-main.c 5-parallel_sum.c -o psum
alex@ubuntu:~/0x20-c-multithreading$ ./psum
1 thread  : 500000500000
4 threads : 500000500000
7 threads : 500000500000
empty     : 0
alex@ubuntu:~/0x20-c-multithreading$
```

**Repo:**

* GitHub repository: `alx-low_level_programming`
* Directory: `0x20-c-multithreading`
* File: `5-parallel_sum.c`, `README.md`

---

### 6. Dining philosophers
#advanced

Five philosophers sit at a round table. Between each pair of neighbours lies one fork, so there are five forks. To eat, a philosopher needs **both** the fork on their left and the fork on their right. Philosophers alternate between thinking and eating.

If every philosopher picks up their left fork at the same moment, nobody can get a right fork, and everyone waits forever. That is a **deadlock**.

Write a solution that **can never deadlock**.

* Prototype: `int dine(size_t philosophers, size_t meals);`
* Create one thread per philosopher and one mutex per fork
* Each philosopher eats exactly `meals` times, then finishes
* To eat, a philosopher locks both adjacent forks, prints `Philosopher <id> is eating (meal <k>)`, releases both forks, then thinks (you may use `usleep(100)` here, and only here, to simulate thinking)
* After finishing all their meals, a philosopher prints `Philosopher <id> is done`
* Your solution must avoid deadlock by **breaking the circular wait condition**. The accepted approach is **lock ordering**: always lock the fork with the lower index first. Explain in `README.md` (section **Task 6**) why this removes the deadlock, and relate it to the four Coffman conditions
* No two philosophers may hold the same fork at the same time
* Returns `0` on success, `-1` on failure. `philosophers` must be at least `2`
* The program must terminate. The checker kills it after 10 seconds, so a deadlock means failure

```
alex@ubuntu:~/0x20-c-multithreading$ cat 6-main.c
#include <stdlib.h>
#include "threads.h"

/**
 * main - Entry point
 *
 * Return: EXIT_SUCCESS or EXIT_FAILURE
 */
int main(void)
{
	if (dine(5, 3) != 0)
		return (EXIT_FAILURE);
	return (EXIT_SUCCESS);
}
alex@ubuntu:~/0x20-c-multithreading$ gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -pthread 6-main.c 6-philosophers.c -o dine
alex@ubuntu:~/0x20-c-multithreading$ ./dine
Philosopher 0 is eating (meal 1)
Philosopher 2 is eating (meal 1)
Philosopher 1 is eating (meal 1)
Philosopher 3 is eating (meal 1)
Philosopher 4 is eating (meal 1)
Philosopher 0 is eating (meal 2)
...
Philosopher 3 is done
Philosopher 4 is done
alex@ubuntu:~/0x20-c-multithreading$ ./dine | grep -c "is eating"
15
alex@ubuntu:~/0x20-c-multithreading$ ./dine | grep -c "is done"
5
alex@ubuntu:~/0x20-c-multithreading$
```

**Repo:**

* GitHub repository: `alx-low_level_programming`
* Directory: `0x20-c-multithreading`
* File: `6-philosophers.c`, `README.md`

---

### 7. Build a thread pool
#advanced

Creating a thread for every task is expensive. Real servers keep a fixed set of worker threads alive and feed them tasks through a queue. Build one.

* Prototypes:
  * `thread_pool_t *tp_create(size_t nthreads);`
  * `int tp_submit(thread_pool_t *tp, void (*fn)(void *), void *arg);`
  * `void tp_destroy(thread_pool_t *tp);`
* `tp_create` starts `nthreads` worker threads that wait for tasks. Returns `NULL` on failure, cleaning up anything it already created
* `tp_submit` adds the task `fn(arg)` to an **unbounded FIFO queue** (a linked list) and wakes a sleeping worker. Returns `0` on success, `-1` on failure (for example if the pool is shutting down)
* Workers must **sleep** while the queue is empty (condition variable). No busy waiting
* `tp_destroy` performs a **graceful shutdown**:
  1. Stop accepting new tasks
  2. Let the workers **finish every task already queued**
  3. Wake all sleeping workers so they can exit
  4. Join all workers, then free all memory and destroy the mutex and condition variable
* Several threads may call `tp_submit` at the same time, so the queue must be fully protected
* Tasks must run **concurrently**. If 4 workers exist and 4 slow tasks are submitted, they must run at the same time, not one after another
* You must define `struct thread_pool_s` in `threads.h`
* You are not allowed to use global variables
* The code must be clean under `-fsanitize=thread`, `valgrind --tool=helgrind` and `valgrind --leak-check=full`

```
alex@ubuntu:~/0x20-c-multithreading$ cat 7-main.c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "threads.h"

/**
 * task - Prints its id and simulates work
 * @arg: Pointer to an int id
 */
static void task(void *arg)
{
	int id = *(int *)arg;

	printf("Task %d started\n", id);
	usleep(100000);
	printf("Task %d finished\n", id);
}

/**
 * main - Entry point
 *
 * Return: EXIT_SUCCESS or EXIT_FAILURE
 */
int main(void)
{
	thread_pool_t *tp = tp_create(4);
	int ids[10];
	int i;

	if (!tp)
		return (EXIT_FAILURE);
	for (i = 0; i < 10; i++)
	{
		ids[i] = i;
		if (tp_submit(tp, task, &ids[i]) != 0)
			return (EXIT_FAILURE);
	}
	tp_destroy(tp);
	printf("All tasks done\n");
	return (EXIT_SUCCESS);
}
alex@ubuntu:~/0x20-c-multithreading$ gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -pthread 7-main.c 7-thread_pool.c -o pool
alex@ubuntu:~/0x20-c-multithreading$ time ./pool
Task 0 started
Task 1 started
Task 2 started
Task 3 started
Task 0 finished
Task 4 started
...
Task 9 finished
All tasks done

real	0m0.312s
user	0m0.001s
sys	0m0.004s
alex@ubuntu:~/0x20-c-multithreading$ ./pool | grep -c finished
10
alex@ubuntu:~/0x20-c-multithreading$
```

Ten tasks of 0.1 s each on 4 workers should take roughly 0.3 s (three "waves"), **not** 1 second. If your total is close to 1 s, your tasks are running one at a time.

**Repo:**

* GitHub repository: `alx-low_level_programming`
* Directory: `0x20-c-multithreading`
* File: `7-thread_pool.c`, `threads.h`

---

## Project submission checklist

Before you submit, make sure that:

- [ ] Every `pthread_*` return value is checked
- [ ] `valgrind --leak-check=full` reports no leaks on every task
- [ ] `-fsanitize=thread` reports no data races on tasks 3, 4, 5, 6 and 7
- [ ] Task 2 is the **only** task with a data race, and it is there on purpose
- [ ] You ran each program **at least 100 times** in a loop to look for rare failures:
  ```
  for i in $(seq 1 100); do ./pool > /dev/null || echo "FAILED on run $i"; done
  ```
- [ ] Every task that asks for a `README.md` section has one, written in your own words
- [ ] Betty style passes on every `.c` and `.h` file

## Peer review hints

When reviewing a classmate, ask them to explain out loud:

1. Which data is shared between threads in this program, and what protects each piece?
2. What happens if two threads reach this line at the same time?
3. Why is this `while` and not `if`?
4. In what order are the locks taken, and can any other code path take them in a different order?
