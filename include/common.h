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

typedef struct { size_t x; size_t y; } vect2;

static inline vect2* vect2_make(size_t x, size_t y) {
  vect2* new_vect = malloc(sizeof(vect2));
  NULL_BUFFER_HANDLING(new_vect);
  new_vect->x = x; new_vect->y = y;
  return new_vect;
}
#endif
