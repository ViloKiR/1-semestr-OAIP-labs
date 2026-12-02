#include <stdio.h>
#include "sequence.h"
#include "analysis.h" 
#include "tests.h"
//gcc -std=c17 -Wall -Wextra -Wpedantic -Wconversion -g main.c sequence.c analysis.c tests.c -o lab05.exe
//.\lab05.exe
int main(void)
{
    int n, index_t = -1, k = 0, desicion = 3; // k это количество элементов во втором массиве
    double vremena[MAX_SIZE], bigger_t[MAX_SIZE], target_time, max, min, average;

    printf("Enter number of characters:\n");
    n = read_n();

    printf("Enter the waiting times:\n");
    read_massive(vremena, n);

    printf("Enter target time:\n");
    target_time = read_t();

    find_max(n, vremena, &max, &min, &average);

    find_bigger_t(vremena, bigger_t, n, target_time, &index_t, &k);


    printf("Statistics:\n");
    print_stat(min, max, average, k, bigger_t, index_t);

    
    run_experiment(n);   // уровень 9
    
   while (desicion != 0) {
    printf("\n\nIf you want to append new element write '1', if you want delete some element write '2', if you want pass this choice write '0':\n");
    desicion = read_1or2or0();

    if (desicion == 1) {
        int pos = read_pos(n);         
        double val = read_value();
        if (insert_at(vremena, &n, pos, val)) {
            printf("Array after insertion:\n");
            for (int i = 0; i < n; i++) {
                printf("%.3lf ", vremena[i]);
            }
            printf("\n");

            if (n > 0) {
                find_max(n, vremena, &max, &min, &average);
                find_bigger_t(vremena, bigger_t, n, target_time, &index_t, &k);

                //уровень 8
                if (!check_domain_invariant(vremena, n)) {
                    printf("WARNING: domain invariant violated!\n");
                }
                if (!check_index_invariant(n, k, index_t)) {
                    printf("WARNING: index invariant violated!\n");
                }
            } else {
                printf("Array is now empty — statistics unavailable.\n");
            }
        }
    } else if (desicion == 2) {
        if (n == 0) {
            printf("Array is empty, nothing to remove.\n");
            continue;   
        }
        int pos = read_pos(n - 1);      
        if (remove_at(vremena, &n, pos)) {
            printf("Array after deletion:\n");
            for (int i = 0; i < n; i++) {
                printf("%.3lf ", vremena[i]);
            }
            printf("\n");

            if (n > 0) {
                find_max(n, vremena, &max, &min, &average);
                find_bigger_t(vremena, bigger_t, n, target_time, &index_t, &k);

                //уровень 8
                if (!check_domain_invariant(vremena, n)) {
                    printf("WARNING: domain invariant violated!\n");
                }
                if (!check_index_invariant(n, k, index_t)) {
                    printf("WARNING: index invariant violated!\n");
                }
            } else {
                printf("Array is now empty — statistics unavailable.\n");
            }
        }
    }

}

    printf("FINAL STATISTICS:\n");
    print_stat(min, max, average, k, bigger_t, index_t);
    

    run_all_tests();   // уровень 10

    return 0;
}