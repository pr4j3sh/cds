#ifndef DARRAY_H
#define DARRAY_H

#define DARR_DEFAULT_SIZE 0
#define DARR_DEFAULT_CAPACITY 1

int *init_darr();
int *init_tmp_darr(int *darr, int size, int new_size);
void push_darr(int *darr, int val);
void print_darr(int *darr);
int get_darr_size();

#endif
