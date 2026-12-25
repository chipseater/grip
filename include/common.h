#ifndef COMMON
#define COMMON
#include <stdlib.h>
#include <stdio.h>

#define NULL_BUFFER_HANDLING(BUFFER) do { \
  if ((BUFFER) == NULL) { \
    perror("Allocation error\n"); \
    exit(EXIT_FAILURE); \
  } \
} while (0)


#define MAX(a, b) (a) > (b) ? a : b
#define MIN(a, b) (a) < (b) ? a : b
#endif
