#include <stdio.h>
#include "analysis.h"

void run_experiment(int n) {
    int visits_separate = 0;
    int visits_combined = 0;

    for (int i = 0; i < n; i++) visits_separate++; 
    for (int i = 0; i < n; i++) visits_separate++; 
    for (int i = 0; i < n; i++) visits_separate++; 


    for (int i = 0; i < n; i++) visits_combined++;

   printf("\nExperiment: element visits\n");
    printf("Separate passes: %d visits\n", visits_separate);
    printf("Combined pass: %d visits\n", visits_combined);
    printf("Conclusion: combining calculations into one pass reduces element "
       "accesses by a factor of %.1f for n = %d.\n",
       (double)visits_separate / visits_combined, n);
}