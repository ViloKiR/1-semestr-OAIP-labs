#include <stdio.h>
#include <stdbool.h>
// gcc -std=c17 -Wall -Wextra -Wpedantic -Wconversion -g main.c -o lab03.exe
//.\lab03.exe


int main(void) {
    bool flag = false;
    int all_paint, red_min, red_max, budjet, mode, ch;
    
    while (!flag) { 
    
        printf("Enter the total volume of paint, Pmin, Pmax, budget:\n");
        if (scanf("%d %d %d %d", &all_paint, &red_min, &red_max, &budjet) != 4) {
            printf("Incorrect input, try one more time\n");
            while ((ch = getchar()) != '\n' && ch != EOF) { }
        } else if (!(all_paint >= 1 && all_paint <= 100)) {
            printf("Incorrect total volume (1 <= volume <= 100)\n");
        } else if (!(red_min >= 0 && red_min <= 100) || !(red_max >= 0 && red_max <= 100) || (red_max < red_min)) {
            printf("Pmin and Pmax must be between 0 and 100 and Pmin must not be greater than Pmax.\n");
        } else if (budjet < 0) {
            printf("Incorrect value of budget\n");
        } else {
            flag = true;
        }
    }

    flag = false;
    while (!flag) {
        printf("Mode: 1 - base algorithm, 2 - improved algorithm, 3 - comparison series (T = 10..100)\n");
        if (scanf("%d", &mode) != 1) {
            printf("Incorrect input, try one more time\n");
            while ((ch = getchar()) != '\n' && ch != EOF) { }
        } else if (mode < 1 || mode > 3) {
            printf("Mode must be 1, 2 or 3\n");
        } else {
            flag = true;
        }
    }

    int t_start = all_paint, t_end = all_paint, t_step = 1;
    if (mode == 3) {
        t_start = 10;
        t_end = 100;
        t_step = 10;
        printf("\n    T |   full | base iter | impr iter | base count | impr count | match\n");
    }

    for (int t = t_start; t <= t_end; t += t_step) {
        int w, cost, count_smes = 0, min_cost = 0, max_b = 0, r_min = 0, w_min = 0, count_all = 0, count_break = 0;
        int count_new = 0, min_cost_new = 0, max_b_new = 0, r_min_new = 0, w_min_new = 0;

        if (mode == 1 || mode == 3) {
            for (int r = 1; r <= t - 2; r++) {
                for (int b = 1; b <= t - r - 1; b++) {
                    w = t - r - b;
                    count_all++;
                    if (r * 100 < red_min * t || r * 100 > red_max * t) {
                        continue;
                    }
                    cost = r * 5 + b * 4 + w * 2;
                    if (cost > budjet) {
                        count_break++;
                        break;
                    }
                    count_smes++;
                    if (count_smes == 1 || cost < min_cost || (cost == min_cost && b > max_b)) {
                        min_cost = cost;
                        max_b = b;
                        r_min = r;
                        w_min = w;
                    }
                    if (mode == 1) {
                        printf("Red: %d, Blue: %d, White: %d, cost: %d\n", r, b, w, cost);
                    }
                }
            }
        }

        if (mode == 2 || mode == 3) {
            int r_lo = (red_min * t + 99) / 100;
            int r_hi = red_max * t / 100;
            if (r_lo < 1) {
                r_lo = 1;
            }
            if (r_hi > t - 2) {
                r_hi = t - 2;
            }
            for (int r = r_lo; r <= r_hi; r++) {
                int b_hi = t - r - 1;
                int b_budget = (budjet - 2 * t - 3 * r) / 2;
                if (b_budget < b_hi) {
                    b_hi = b_budget;
                }
                for (int b = 1; b <= b_hi; b++) {
                    w = t - r - b;
                    cost = r * 5 + b * 4 + w * 2;
                    count_new++;
                    if (count_new == 1 || cost < min_cost_new || (cost == min_cost_new && b > max_b_new)) {
                        min_cost_new = cost;
                        max_b_new = b;
                        r_min_new = r;
                        w_min_new = w;
                    }
                    if (mode == 2) {
                        printf("Red: %d, Blue: %d, White: %d, cost: %d\n", r, b, w, cost);
                    }
                }
            }
        }

        if (mode == 1) {
            printf("Checked variants: %d\n", count_all);
            printf("Break fired: %d times\n", count_break);
            printf("Count of correctly smesey: %d\n", count_smes);
            if (count_smes == 0) {
                printf("No suitable mixtures found.\n");
            } else {
                printf("Most cheap smes: Red: %d, Blue: %d, White: %d, cost = %d\n", r_min, max_b, w_min, min_cost);
            }
        } else if (mode == 2) {
            printf("Checked variants: %d\n", count_new);
            printf("Count of correctly smesey: %d\n", count_new);
            if (count_new == 0) {
                printf("No suitable mixtures found.\n");
            } else {
                printf("Most cheap smes: Red: %d, Blue: %d, White: %d, cost = %d\n", r_min_new, max_b_new, w_min_new, min_cost_new);
            }
        } else {
            bool same = (count_smes == count_new) &&
                        (count_smes == 0 || (min_cost == min_cost_new && r_min == r_min_new && max_b == max_b_new && w_min == w_min_new));
            printf("%5d | %6d | %9d | %9d | %10d | %10d | %s\n", t, (t - 1) * (t - 2) / 2, count_all, count_new, count_smes, count_new, same ? "YES" : "NO");
        }
    }
    return 0;
}