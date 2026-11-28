#include <stdio.h>
#include <stdlib.h>

#include "../include/darray.h"

int darr_size = DARR_DEFAULT_SIZE;
int darr_capacity = DARR_DEFAULT_CAPACITY;

int *init_darr() {
  printf("initializing darray...\n");

  // init memory of size
  int *darr = (int *)malloc(DARR_DEFAULT_CAPACITY * sizeof(int));

  // checking for alloc failure
  if (darr == NULL) {
    return NULL;
  }

  // assigning 0 values
  for (int i = 0; i < DARR_DEFAULT_SIZE; i++) {
    *(darr + i) = 0;
  }

  return darr;
}

int *init_tmp_darr(int *darr, int size, int new_size) {
  printf("initializing temp darray, s: %d, ns: %d...\n", size, new_size);

  // init memory of size
  int *tmp_darr = (int *)malloc(new_size * sizeof(int));

  // checking for alloc failure
  if (tmp_darr == NULL) {
    return NULL;
  }

  // copying values
  for (int i = 0; i < size; i++) {
    *(tmp_darr + i) = *(darr + i);
  }

  // assigning 0 values
  for (int i = size; i < new_size; i++) {
    *(tmp_darr + i) = 0;
  }

  return tmp_darr;
}

void push_darr(int *darr, int val) {
  printf("pushing %d\n", val);
  if (darr_size == darr_capacity) {
    darr_capacity *= 2;
    int *tmp_darr = init_tmp_darr(darr, darr_size, darr_capacity);
    if (tmp_darr == NULL) {
      printf("failed to allocate memory");
    }
    *darr = *tmp_darr;
  }
  *(darr + darr_size) = val;
  darr_size++;
}

void print_darr(int *darr) {
  for (int i = 0; i < darr_size; i++) {
    printf("%d ", *(darr + i));
  }
  printf("\n");
}

int get_darr_size() { return darr_size; }
