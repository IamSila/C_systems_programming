#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include "threads.h"

/**
 * main - main function/program
 * return: 0 on success and otherwise on fail
 */

int main(void)
{

	if (create_hello_threads(4) != 0)
	{
		return (EXIT_FAILURE);
	}
	return (EXIT_SUCCESS);
}


