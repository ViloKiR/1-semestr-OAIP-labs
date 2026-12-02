#include <stdio.h>
#include "array_algorithms.h"
#include "analysis.h"

static void run_case(const char *case_name, double base[MAX_SIZE], int n) {
    double a[MAX_SIZE], b[MAX_SIZE];
    long bubble_cmp = 0, bubble_mv = 0;
    long insertion_cmp = 0, insertion_mv = 0;

    second_cop(base, n, a);
    second_cop(base, n, b);

    bubble_sort(a, n, &bubble_cmp, &bubble_mv);
    insertion_sort(b, n, &insertion_cmp, &insertion_mv);

    printf("=== %s ===\n", case_name);
    printf("Input : ");
    for (int i = 0; i < n; i++) printf("%.0lf ", base[i]);
    printf("\n");

    printf("Bubble sort   : %ld comparisons, %ld moves  -> sorted = %s\n",
           bubble_cmp, bubble_mv, is_sorted(a, n) ? "yes" : "no");
    printf("Insertion sort: %ld comparisons, %ld moves  -> sorted = %s\n",
           insertion_cmp, insertion_mv, is_sorted(b, n) ? "yes" : "no");
    printf("Both results match: %s\n\n", arrays_equal(a, b, n) ? "yes" : "no");
}

void run_analysis(void) {
    int n = 10;

    double already_sorted[MAX_SIZE] = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};
    double reverse_sorted[MAX_SIZE] = {100, 90, 80, 70, 60, 50, 40, 30, 20, 10};
    double nearly_sorted[MAX_SIZE]  = {10, 20, 30, 40, 60, 50, 70, 80, 90, 100};

    printf("Comparative experiment: bubble sort vs insertion sort (n = %d)\n\n", n);

    run_case("Already sorted (ascending)", already_sorted, n);
    run_case("Reverse sorted (descending)", reverse_sorted, n);
    run_case("Nearly sorted (one swap)", nearly_sorted, n);

}
