#include "threads.h"

/* thread t of all the 4 */
int t;

/* thread creation loop counter */
size_t i;

pthread_t thread[4];


/*
 * print_hello - prints hello anytime it is called
 * return: the string hello
 */

void *print_hello(void *t)
{

	printf("Hello from thread %p \n", t);
	pthread_exit(NULL);
}


/*
 * create_hello_threads - function to create threads
 * return: 0 success and otherwise on fail
 */


int create_hello_threads(size_t n)
{
	int status;

	for (i = 0; i < n; i++)
	{
		status = pthread_create(&thread[i], NULL, print_hello, (void *)i);
	}

	return (status);
	
}
