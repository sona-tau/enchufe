#ifndef UTILS_H_
#define UTILS_H_
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define try(a) do { \
		if ((a) < 0) { \
			fprintf(stderr, "[ERROR]: Error connecting socket: %s\n", strerror(errno)); \
			exit (EXIT_FAILURE); \
		} \
	} while(0)

#endif // UTILS_H_ header
