#ifndef SEQUENCE_H
#define SEQUENCE_H
#include <stdbool.h>

#define MAX_SIZE 100

int read_n(void);
void read_massive(double massive[MAX_SIZE], double massive_cop[MAX_SIZE], int n);
double read_t(void);
int find_bigger_t(int n, double massive[MAX_SIZE], double target);

void bubble_sort(double massive_cop[MAX_SIZE], int n, long *comparisons, long *moves);
void insertion_sort(double massive[MAX_SIZE], int n, long *comparisons, long *moves);

int bin_find(double massive_cop[MAX_SIZE], int n, double target);

bool is_sorted(double massive_cop[MAX_SIZE], int n);
bool arrays_equal(double a[MAX_SIZE], double b[MAX_SIZE], int n);

void second_cop(double massive_cop[MAX_SIZE], int n, double massive_cop2[MAX_SIZE]);

void print_stat(double massive[MAX_SIZE], double massive_cop[MAX_SIZE], int n,
                 int index_t, int index_bin, double massive_cop2[MAX_SIZE],
                 long bubble_cmp, long bubble_mv,
                 long insertion_cmp, long insertion_mv);

#endif
