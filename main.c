#include "include/array.h"
#include "include/darray.h"
#include "include/greet.h"
#include <stdio.h>

int main(int argc, char *argv[]) {
  (void)argc;
  (void)argv;
  greet("data structures in c");

  // initializing array
  int size = 5;
  int *arr = init_arr(size);
  if (arr == NULL) {
    printf("failed to allocate memory");
    return 1;
  }
  printf("initialized array @ %p\n", (void *)arr);
  print_arr(arr, size);

  // insert elements to array
  for (int i = 0; i < size; i++) {
    arr[i] = i + 1;
  }

  arr[3] = 1000;

  print_arr(arr, size);

  // initializing darray
  int *darr = init_darr();
  if (darr == NULL) {
    printf("failed to allocate memory");
    return 1;
  }
  printf("initialized darray @ %p\n", (void *)darr);
  print_darr(darr);
  push_darr(darr, 4);
  push_darr(darr, 3);
  printf("%d\n", get_darr_size());
  push_darr(darr, 2);
  push_darr(darr, 1);

  darr[2] = 1000;

  print_darr(darr);
  printf("%d\n", get_darr_size());

  return 0;
}
