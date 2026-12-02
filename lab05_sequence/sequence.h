#ifndef SEQUENCE_H
#define SEQUENCE_H

#define MAX_SIZE 100

int read_n(void);
void read_massive(double massive[MAX_SIZE], int n);
double read_t(void);
void find_max(int n, double massive[MAX_SIZE], double *max, double *min, double *average);
void find_bigger_t(double massive[MAX_SIZE], double massive_t[MAX_SIZE], int n, double target_time, int *index_t, int *k);
int read_1or2or0(void);
int read_pos(int max_pos);
double read_value(void);
int insert_at(double massive[MAX_SIZE], int *n, int pos, double val);
int remove_at(double massive[MAX_SIZE], int *n, int pos);
void print_stat(double min, double max, double average, int k, double bigger_t[MAX_SIZE], int index_t);
// уровень 8 
int check_domain_invariant(const double massive[MAX_SIZE], int n);
int check_index_invariant(int n, int k, int index_t);


#endif