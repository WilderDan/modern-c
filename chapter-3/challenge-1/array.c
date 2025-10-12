// true is a keyword in C23 onwards... otherwise need stdbool.h
#include "array.h"
#include <stdbool.h>
#include <stdio.h>

void init_array(Array *a, size_t initialSize) {
  a->values = malloc(initialSize * sizeof(double));
  a->size = 0;
  a->reservedSize = initialSize;
}

void insert_array(Array *a, double element) {
  // a->used is the number of used entries, because a->array[a->used++] updates
  // a->used only *after* the array has been accessed. Therefore a->used can go
  // up to a->size
  if (a->size == a->reservedSize) {
    a->reservedSize *= 2;
    a->values = realloc(a->values, a->reservedSize * sizeof(double));
  }
  a->values[a->size++] = element;
}

Array copy_array(Array a, size_t start, size_t end) {
  Array copy;
  init_array(&copy, end - start);

  for (int i = start; i < end; i++) {
    insert_array(&copy, a.values[i]);
  }

  return copy;
}

void print_array(Array a) {
  for (int i = 0; i < a.size; ++i) {
    printf("%.2f\n", a.values[i]);
  }
}

void free_array(Array *a) {
  free(a->values);
  a->values = NULL;
  a->size = a->reservedSize = 0;
}
