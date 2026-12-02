#include <stdio.h>
#include <stdbool.h>
#include "array_algorithms.h"

int read_n(void) {
    int x;
    int ch;
    while (1) {
        if (scanf("%d", &x) != 1) {
            printf("Incorrect input, try one more time\n");
            while ((ch = getchar()) != '\n' && ch != EOF);
        } else if (x < 1 || x > 100) {
            printf("ERROR. Value must be between 1 and 100 . Try again.\n");
        } else {
            return x;
        }
    }
}

void read_massive(double massive[MAX_SIZE], double massive_cop[MAX_SIZE], int n) {
    double x;
    int ch;
    for (int i = 0; i < n; i++){
        while (1) {
            if (scanf("%lf", &x) != 1) {
                printf("Incorrect input, try one more time\n");
                while ((ch = getchar()) != '\n' && ch != EOF);
            } else if (x < 0 || x > 100) {
                printf("ERROR. Value must be between 0 and 100 . Try again.\n");
            } else {
                massive[i] = x;
                massive_cop[i] = x;
                break;
            }
        }
    }
}

double read_t(void) {
    double x;
    int ch;
    while (1) {
        if (scanf("%lf", &x) != 1) {
            printf("Incorrect input, try one more time\n");
            while ((ch = getchar()) != '\n' && ch != EOF);
        } else if (x < 0 || x > 100) {
            printf("ERROR. Value must be between 0 and 100 . Try again.\n");
        } else {
            return x;
        }
    }
}

int find_bigger_t(int n, double massive[MAX_SIZE], double target) {
    for (int i = 0; i < n; i++) {
        if (massive[i] >= target) {
            return i;
        }
    }
    return -1;
}

void bubble_sort(double massive_cop[MAX_SIZE], int n, long *comparisons, long *moves) {
    bool flag = true;
    double swap = 0;
    while (flag) {
        flag = false;
        for (int i = 0; i < n - 1; i++) {
            (*comparisons)++;
            if (massive_cop[i] > massive_cop[i+1]) {
                swap = massive_cop[i];
                massive_cop[i] = massive_cop[i+1];
                massive_cop[i+1] = swap;
                (*moves)++;
                flag = true;
            }
        }
    }
}

void insertion_sort(double massive[MAX_SIZE], int n, long *comparisons, long *moves) {
    for (int i = 1; i < n; i++) {
        double key = massive[i];
        int j = i - 1;

        while (j >= 0) {
            (*comparisons)++;
            if (massive[j] > key) {
                massive[j + 1] = massive[j];
                (*moves)++;
                j--;
            } else {
                break;
            }
        }
        massive[j + 1] = key;
    }
}

int bin_find(double massive_cop[MAX_SIZE], int n, double target) {
    int left = 0, right = n - 1, result = -1, mid = 0;

    while (left <= right) {
        mid = (left + right) / 2;

        if (massive_cop[mid] >= target) {
            result = mid;
            right = mid - 1;
        } else {
            left = mid + 1;
        }
    }
    return result;
}

bool is_sorted(double massive_cop[MAX_SIZE], int n) {
    for (int i = 0; i < n - 1; i++) {
        if (massive_cop[i] > massive_cop[i+1]) return false;
    }
    return true;
}

bool arrays_equal(double a[MAX_SIZE], double b[MAX_SIZE], int n) {
    for (int i = 0; i < n; i++) {
        if (a[i] != b[i]) return false;
    }
    return true;
}

void second_cop(double massive_cop[MAX_SIZE], int n, double massive_cop2[MAX_SIZE]) {
    for (int i = 0; i < n; i++) {
        massive_cop2[i] = massive_cop[i];
    }
}

void print_stat(double massive[MAX_SIZE], double massive_cop[MAX_SIZE], int n,
                 int index_t, int index_bin, double massive_cop2[MAX_SIZE],
                 long bubble_cmp, long bubble_mv,
                 long insertion_cmp, long insertion_mv) {

    printf("<<STATISTICS>>");
    printf("\nBasic massive:\n");
    for (int i = 0; i < n; i++) {
        printf("%.3lf ", massive[i]);
    }

    printf("\n\nSorted massive (bubble sort):\n");
    for (int i = 0; i < n; i++) {
        printf("%.3lf ", massive_cop[i]);
    }

    printf("\n\nSorted massive (insertion sort):\n");
    for (int i = 0; i < n; i++) {
        printf("%.3lf ", massive_cop2[i]);
    }

    if (is_sorted(massive_cop, n)) {
        printf("\n\n[PASS] First massive is sorted\n");
    } else {
        printf("\n\n[FAIL] First massive is sorted\n");
    }

    if (is_sorted(massive_cop2, n)) {
        printf("[PASS] Second massive is sorted\n");
    } else {
        printf("[FAIL] Second massive is sorted\n");
    }

    if (arrays_equal(massive_cop, massive_cop2, n)) {
        printf("[PASS] Both sorted arrays match\n");
    } else {
        printf("[FAIL] Both sorted arrays match\n");
    }

    printf("\nBubble sort: %ld comparisons, %ld moves\n", bubble_cmp, bubble_mv);
    printf("Insertion sort: %ld comparisons, %ld moves\n", insertion_cmp, insertion_mv);

    if (index_t == -1) {
        printf("\nIndex of the element found by linear search: NOT FOUND\n");
    } else {
        printf("\nIndex of the element found by linear search: %d\n", index_t);
    }

    if (index_bin == -1) {
        printf("Index of the element found by binary search: NOT FOUND\n");
    } else {
        printf("Index of the element found by binary search: %d\n", index_bin);
    }
}
