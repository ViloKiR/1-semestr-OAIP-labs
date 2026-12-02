#include <stdio.h>
#include "sequence.h"
#include "tests.h"

static int tests_passed = 0;
static int tests_failed = 0;

static void check(int condition, const char *test_name) {
    if (condition) {
        printf("[PASS] %s\n", test_name);
        tests_passed++;
    } else {
        printf("[FAIL] %s\n", test_name);
        tests_failed++;
    }
}

static void test_boundaries(void) {
    double a[MAX_SIZE] = {5.0, 10.0, 15.0};
    int n = 3;

    check(insert_at(a, &n, 0, 99.0) == 1, "insert at position 0 succeeds");
    check(a[0] == 99.0 && n == 4, "array state correct after insert at 0");

    check(insert_at(a, &n, n, 77.0) == 1, "insert at position n succeeds");
    check(a[n - 1] == 77.0 && n == 5, "array state correct after insert at n");

    check(remove_at(a, &n, 0) == 1, "remove at position 0 succeeds");
    check(n == 4, "n decreased after remove at 0");

    check(remove_at(a, &n, n - 1) == 1, "remove at position n-1 succeeds");
    check(n == 3, "n decreased after remove at n-1");
}

static void test_full_array(void) {
    double a[MAX_SIZE];
    int n = MAX_SIZE;

    check(insert_at(a, &n, 0, 1.0) == 0, "insert rejected when array is full");
    check(n == MAX_SIZE, "n unchanged after rejected insert");
}

static void test_empty_filter(void) {
    double a[MAX_SIZE] = {1.0, 2.0, 3.0};
    double result[MAX_SIZE];
    int index_t = -1, k = -1;

    find_bigger_t(a, result, 3, 100.0, &index_t, &k);

    check(k == 0, "no elements found above target_time");
    check(index_t == -1, "index_t stays -1 when nothing found");
}

static void test_invariant_violation(void) {
    double bad[MAX_SIZE] = {5.0, -3.0, 10.0};
    check(check_domain_invariant(bad, 3) == 0, "negative value detected as invariant violation");

    double good[MAX_SIZE] = {5.0, 3.0, 10.0};
    check(check_domain_invariant(good, 3) == 1, "valid array passes invariant check");
}

void run_all_tests(void) {
    printf("\n=== Running automated tests ===\n");
    test_boundaries();
    test_full_array();
    test_empty_filter();
    test_invariant_violation();
    printf("=== Results: %d passed, %d failed ===\n\n", tests_passed, tests_failed);
}