#include <stdio.h>
#include "array_algorithms.h"
#include "tests.h"

static int total_tests = 0;
static int passed_tests = 0;

static void check(const char *test_name, bool condition) {
    total_tests++;
    if (condition) {
        passed_tests++;
        printf("[PASS] %s\n", test_name);
    } else {
        printf("[FAIL] %s\n", test_name);
    }
}

static void test_sorting_produces_sorted_array(void) {
    double a[MAX_SIZE], b[MAX_SIZE];
    long cmp = 0, mv = 0;
    int n;

    double normal[MAX_SIZE] = {40, 10, 30, 20, 50};
    n = 5;
    second_cop(normal, n, a); second_cop(normal, n, b);
    bubble_sort(a, n, &cmp, &mv);
    insertion_sort(b, n, &cmp, &mv);
    check("bubble_sort sorts a normal array", is_sorted(a, n));
    check("insertion_sort sorts a normal array", is_sorted(b, n));

    double already[MAX_SIZE] = {10, 20, 30, 40, 50};
    n = 5;
    second_cop(already, n, a); second_cop(already, n, b);
    bubble_sort(a, n, &cmp, &mv);
    insertion_sort(b, n, &cmp, &mv);
    check("bubble_sort handles already-sorted input", is_sorted(a, n));
    check("insertion_sort handles already-sorted input", is_sorted(b, n));

    double reverse[MAX_SIZE] = {50, 40, 30, 20, 10};
    n = 5;
    second_cop(reverse, n, a); second_cop(reverse, n, b);
    bubble_sort(a, n, &cmp, &mv);
    insertion_sort(b, n, &cmp, &mv);
    check("bubble_sort handles reverse-sorted input", is_sorted(a, n));
    check("insertion_sort handles reverse-sorted input", is_sorted(b, n));

    double equal[MAX_SIZE] = {7, 7, 7, 7, 7};
    n = 5;
    second_cop(equal, n, a); second_cop(equal, n, b);
    bubble_sort(a, n, &cmp, &mv);
    insertion_sort(b, n, &cmp, &mv);
    check("bubble_sort handles all-equal input", is_sorted(a, n));
    check("insertion_sort handles all-equal input", is_sorted(b, n));

    double single[MAX_SIZE] = {42};
    n = 1;
    second_cop(single, n, a); second_cop(single, n, b);
    bubble_sort(a, n, &cmp, &mv);
    insertion_sort(b, n, &cmp, &mv);
    check("bubble_sort handles n = 1", is_sorted(a, n));
    check("insertion_sort handles n = 1", is_sorted(b, n));
}

static void test_both_sorts_match(void) {
    double a[MAX_SIZE], b[MAX_SIZE];
    long cmp = 0, mv = 0;

    double data[MAX_SIZE] = {33, 11, 55, 22, 44, 11, 55, 10, 99, 1};
    int n = 10;

    second_cop(data, n, a);
    second_cop(data, n, b);

    bubble_sort(a, n, &cmp, &mv);
    insertion_sort(b, n, &cmp, &mv);

    check("bubble_sort and insertion_sort produce the same result", arrays_equal(a, b, n));
}

static void test_search_consistency(void) {
    double original[MAX_SIZE] = {55, 20, 80, 45, 10, 80, 30};
    double sorted_copy[MAX_SIZE];
    long cmp = 0, mv = 0;
    int n = 7;

    second_cop(original, n, sorted_copy);
    bubble_sort(sorted_copy, n, &cmp, &mv);

    double target = 45;
    int idx_linear = find_bigger_t(n, original, target);
    int idx_binary = bin_find(sorted_copy, n, target);

    bool both_found = (idx_linear != -1) && (idx_binary != -1);
    bool values_valid = both_found &&
                         (original[idx_linear] >= target) &&
                         (sorted_copy[idx_binary] >= target) &&
                         (sorted_copy[idx_binary] <= original[idx_linear]);

    check("linear and binary search either both find or both miss", both_found);
    check("binary search's minimum value never exceeds linear search's value", values_valid);
}

static void test_search_same_value_when_first_is_minimal(void) {
    double original[MAX_SIZE] = {45, 80, 20, 55, 10};
    double sorted_copy[MAX_SIZE];
    long cmp = 0, mv = 0;
    int n = 5;

    second_cop(original, n, sorted_copy);
    bubble_sort(sorted_copy, n, &cmp, &mv);

    double target = 45;
    int idx_linear = find_bigger_t(n, original, target);
    int idx_binary = bin_find(sorted_copy, n, target);

    check("when the first qualifying value is also the minimum, both searches agree",
          idx_linear != -1 && idx_binary != -1 &&
          original[idx_linear] == sorted_copy[idx_binary]);
}

static void test_search_with_duplicates(void) {
    double original[MAX_SIZE] = {30, 30, 10, 30, 20};
    double sorted_copy[MAX_SIZE];
    long cmp = 0, mv = 0;
    int n = 5;

    second_cop(original, n, sorted_copy);
    bubble_sort(sorted_copy, n, &cmp, &mv);

    int idx_linear = find_bigger_t(n, original, 30);
    int idx_binary = bin_find(sorted_copy, n, 30);

    check("linear search finds first occurrence among duplicates", idx_linear == 0);
    check("binary search finds first occurrence among duplicates", idx_binary == 2);
}

static void test_search_not_found(void) {
    double original[MAX_SIZE] = {10, 20, 30, 40, 50};
    double sorted_copy[MAX_SIZE];
    long cmp = 0, mv = 0;
    int n = 5;

    second_cop(original, n, sorted_copy);
    bubble_sort(sorted_copy, n, &cmp, &mv);

    double target = 100;
    int idx_linear = find_bigger_t(n, original, target);
    int idx_binary = bin_find(sorted_copy, n, target);

    check("linear search returns -1 when nothing is found", idx_linear == -1);
    check("binary search returns -1 when nothing is found", idx_binary == -1);
}

static void test_boundary_threshold(void) {
    double original[MAX_SIZE] = {40, 70, 100, 55, 20};
    double sorted_copy[MAX_SIZE];
    long cmp = 0, mv = 0;
    int n = 5;

    second_cop(original, n, sorted_copy);
    bubble_sort(sorted_copy, n, &cmp, &mv);

    int idx_zero = bin_find(sorted_copy, n, 0);
    check("binary search with C = 0 finds the minimum", sorted_copy[idx_zero] == 20);

    int idx_hundred = bin_find(sorted_copy, n, 100);
    check("binary search with C = 100 finds exactly 100", sorted_copy[idx_hundred] == 100);
}

void run_all_tests(void) {
    
    test_sorting_produces_sorted_array();
    test_both_sorts_match();
    test_search_consistency();
    test_search_same_value_when_first_is_minimal();
    test_search_with_duplicates();
    test_search_not_found();
    test_boundary_threshold();

    printf("\n%d / %d tests passed.\n", passed_tests, total_tests);
}
