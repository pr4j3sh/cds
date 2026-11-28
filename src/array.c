#include <stdio.h>
#include <stdlib.h>

#include "../include/array.h"

int *init_arr(int size) {
  printf("initializing array...\n");

  // init memory of size
  int *arr = (int *)malloc(size * sizeof(int));

  // checking for alloc failure
  if (arr == NULL) {
    return NULL;
  }

  // assigning 0 values
  for (int i = 0; i < size; i++) {
    *(arr + i) = 0;
  }

  return arr;
}

void print_arr(int *arr, int size) {
  for (int i = 0; i < size; i++) {
    printf("%d ", *(arr + i));
  }
  printf("\n");
}
