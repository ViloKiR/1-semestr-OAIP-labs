#include <stdio.h>
#include "array_algorithms.h"
#include "analysis.h"
#include "tests.h"

int main(void){

    int n, index_t, index_t_bin;
    double proc[MAX_SIZE], proc_cop[MAX_SIZE], proc_cop2[MAX_SIZE], target_proc;
    long bubble_cmp = 0, bubble_mv = 0;
    long insertion_cmp = 0, insertion_mv = 0;

    printf("Enter number of elements:\n");
    n = read_n();

    printf("Enter procents of loading:\n");
    read_massive(proc, proc_cop, n);

    printf("Enter target procent:\n");
    target_proc = read_t();

    index_t = find_bigger_t(n, proc, target_proc);

    bubble_sort(proc_cop, n, &bubble_cmp, &bubble_mv);

    index_t_bin = bin_find(proc_cop, n, target_proc);

    second_cop(proc, n, proc_cop2);
    insertion_sort(proc_cop2, n, &insertion_cmp, &insertion_mv);

    print_stat(proc, proc_cop, n, index_t, index_t_bin, proc_cop2,
               bubble_cmp, bubble_mv, insertion_cmp, insertion_mv);

    run_all_tests();

    run_analysis();

    return 0;
}
