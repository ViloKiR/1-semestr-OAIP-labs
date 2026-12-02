#include <stdio.h>
#include "sequence.h"

int read_n(void) {
    int x;
    int ch;
    while (1) {
        if (scanf("%d", &x) != 1) {
            printf("Incorrect input, try one more time\n");
            while ((ch = getchar()) != '\n' && ch != EOF);
        } else if (x < 1 || x > 100) {
            printf("ERROR. Value must be between 0 and 100 . Try again.\n");
        } else {
            return x;
        }
    }
}

void read_massive(double massive[MAX_SIZE], int n) {
    double x;
    int ch;
    for (int i = 0; i < n; i++){
        while (1) {
        if (scanf("%lf", &x) != 1) {
            printf("Incorrect input, try one more time\n");
            while ((ch = getchar()) != '\n' && ch != EOF);
        } else if (x < 0) {
            printf("ERROR. Value must be not negative. Try again.\n");
        } else {
            massive[i] = x;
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
        } else if (x < 0) {
            printf("ERROR. Value must be not negative. Try again.\n");
        } else {
            return x;
        }
    }
}

void find_max(int n, double massive[MAX_SIZE], double *max, double *min, double *average) {
    *max = massive[0];
    *min = massive[0];
    double sum = 0;
    for (int i = 0; i < n; i++) {
        if (massive[i] > *max) {
            *max = massive[i];
        }
        if (massive[i] < *min) {
            *min = massive[i];
        }
        sum += massive[i];
    }
    *average = sum / n;
}

void find_bigger_t(double massive[MAX_SIZE], double massive_t[MAX_SIZE], int n, double target_time, int *index_t, int *k) {
    *k = 0;
    for (int i = 0; i < n; i++){
        if (massive[i] > target_time) {
            massive_t[*k] = massive[i];
            if (*k == 0){
                *index_t = i;
            }
            (*k)++;
        }
    }
    }

int read_1or2or0(void) {
    int x;
    int ch;
    while (1) {
        if (scanf("%d", &x) != 1) {
            printf("Incorrect input, try one more time\n");
            while ((ch = getchar()) != '\n' && ch != EOF);
        } else if (x != 0 && x != 1 && x != 2) {
            printf("ERROR. Value must be 0 or 1 or 2. Try again.\n");
        } else {
            return x;
        }
    }
}

int read_pos(int max_pos) {
    int x;
    int ch;
    while (1) {
        printf("Enter position (0..%d):\n", max_pos);
        if (scanf("%d", &x) != 1) {
            printf("Incorrect input, try one more time\n");
            while ((ch = getchar()) != '\n' && ch != EOF);
        } else if (x < 0 || x > max_pos) {
            printf("ERROR. Position must be between 0 and %d. Try again.\n", max_pos);
        } else {
            return x;
        }
    }
}

double read_value(void) {
    double x;
    int ch;
    while (1) {
        printf("Enter value:\n");
        if (scanf("%lf", &x) != 1) {
            printf("Incorrect input, try one more time\n");
            while ((ch = getchar()) != '\n' && ch != EOF);
        } else if (x < 0) {
            printf("ERROR. Value must be not negative. Try again.\n");
        } else {
            return x;
        }
    }
}

int insert_at(double massive[MAX_SIZE], int *n, int pos, double val) {
    if (*n >= MAX_SIZE) {
        printf("Array is full, insertion rejected.\n");
        return 0;
    }
    if (pos < 0 || pos > *n) {
        printf("Invalid position.\n");
        return 0;
    }
    for (int i = *n; i > pos; i--) {
        massive[i] = massive[i - 1];
    }
    massive[pos] = val;
    (*n)++;
    return 1;
}

int remove_at(double massive[MAX_SIZE], int *n, int pos) {
    if (*n == 0) {
        printf("Array is empty, nothing to remove.\n");
        return 0;
    }
    if (pos < 0 || pos >= *n) {
        printf("Invalid position.\n");
        return 0;
    }
    for (int i = pos; i < *n - 1; i++) {
        massive[i] = massive[i + 1];
    }
    (*n)--;
    return 1;
}

void print_stat(double min, double max, double average, int k, double bigger_t[MAX_SIZE], int index_t){
    printf("Minimal target time: %.3lf\n", min);
    printf("Maximum target time: %.3lf\n", max);
    printf("Average target time: %.3lf\n", average);
    
    if (k>=1){
        printf("Waiting times bigger than target time:\n");
        for (int i = 0; i<k; i++){
            printf("%lf ", bigger_t[i]);
        }
        printf("\nIndex of first element: %d\n", index_t);
    } else {
        printf("Empty massive\n");
    }
}

//УРОВЕНЬ 8
int check_domain_invariant(const double massive[MAX_SIZE], int n) {
    for (int i = 0; i < n; i++) {
        if (massive[i] < 0) {
            return 0; 
        }
    }
    return 1; 
}

int check_index_invariant(int n, int k, int index_t) {
    if (n < 0 || n > MAX_SIZE) return 0;      
    if (k < 0 || k > n) return 0;             
    if (k == 0 && index_t != -1) return 0;    
    if (k > 0 && (index_t < 0 || index_t >= n)) return 0; 
    return 1;
}
