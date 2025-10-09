#ifndef ARRAY
#define ARRAY

#include <stdlib.h>

typedef struct {
  double *values;
  size_t size;
  size_t reservedSize;
} Array;

void init_array(Array *a, size_t initialSize);
void insert_array(Array *a, double element);
Array copy_array(Array a, size_t start, size_t end);
void print_array(Array a);
void free_array(Array *a);

#endif