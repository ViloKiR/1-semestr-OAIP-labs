#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#define DOMAIN_EPS 1e-9
#define EPS 1e-4
const int MAX_ITERATIONS = 100000;

int main(void){
    double a,b,h,n,y,z;
    double sum_y = 0 , valid_count_y = 0, min_y= 0, max_y = 0, invalid_count_y = 0;;
    bool flag = false;
    int i = 0;
    
    while (!flag) {
        printf("Enter a, b, h and z:\n");
        if (scanf("%lf %lf %lf %lf", &a, &b, &h, &z) != 4)
        {
            printf("ERROR. Wrong input\n");
        }

        else if (b < a) {
            printf("Invalid range, please try again\n");

        } else {

            if (!(h > 0)) {

                printf("Invalid valueof h, please try again\n");

            } else {

                n = floor((b - a) / h) + 1;

                if (!(n >= 1 && n <= 1000)) {
                    printf("Value of n invalid, please enter new values\n\n");

                } else {
                    flag = true;
                }
            }
        }
    }
    printf("\nPart A\n");
    n = floor((b - a) / h) + 1;

    for (i = 0; i < n; i++) {
        double x = a + i*h;
        if (x > 0.0 && fabs(x) > DOMAIN_EPS && fabs(cos((x-1)/x)) > DOMAIN_EPS && fabs(acos(-1.0) * acos(-1.0) - x * x + 1.0 / x) > DOMAIN_EPS) {
            y = log10(x) / cbrt(acos(-1.0) * acos(-1.0) - x * x + 1.0 / x) + sqrt(fabs(1.5 - x * x)) * tan((x-1)/x);    
            printf("x = %.3f, y = %.6f\n", x, y);
            if (valid_count_y == 0) {
                min_y = y;
                max_y = y;
            }
            sum_y += y;
            valid_count_y++;
            
            if (y < min_y) {
                min_y = y;
            }
            if (y > max_y) {
                max_y = y;
            }
        } else {
            printf("x = %.3f - UNDEFINED\n", x);
            invalid_count_y++;
        }
    }
    printf("\nStatistics:\n");
    printf("valid_count_y = %lf\n", valid_count_y);

    printf("invalid_count_y = %lf\n", invalid_count_y);

    printf("min_y = %.3f\n", min_y);

    printf("max_y = %.3f\n", max_y);

    if (valid_count_y != 0) {
        printf( "average_y = %.3f\n", sum_y / valid_count_y);
    } else {
        printf("valid_count_y = 0, average not exist\n");
    }
    
    double term = z;
    double sum_z = 0.0;
    int k = 0;  

    printf("\nPart B\n");
    while (fabs(term) > EPS && k < MAX_ITERATIONS) {
    sum_z += term;
    term = -term * z * z / ((2.0 * k + 2.0) * (2.0 * k + 3.0));
    k++;
    }

    int N = k;

    if (fabs(term) > EPS) {
        printf("\nIteration limit exceeded, convergence not reached\n");
    } else {
        double sinus = sin(z);
        printf("\nsumma = %.8f\n", sum_z);
        printf("sin(z) = %.8f\n", sinus);
        printf("diffrence = %.8f\n", fabs(sum_z - sinus));
        printf("N = %d\n", N);
    }

    printf("\nLevel 7: dependence on eps\n");
    printf("%-8s %-14s %-14s %-12s %s\n", "eps", "approx", "sin(z)", "abs_diff", "N");

    double eps_l = 1e-2;
    const double ref_l = sin(z);
    int N_e2 = 0, N_e3 = 0, N_e4 = 0;

    for (int j = 0; j < 3; j++) {
        double term_l = z;
        double sum_l = 0.0;
        int k_l = 0;

        while (fabs(term_l) > eps_l && k_l < MAX_ITERATIONS) {
            sum_l += term_l;
            term_l = -term_l * z * z / ((2.0 * k_l + 2.0) * (2.0 * k_l + 3.0));
            k_l++;
        }

        if (j == 0) { N_e2 = k_l; }
        else if (j == 1) { N_e3 = k_l; }
        else { N_e4 = k_l; }

        if (k_l >= MAX_ITERATIONS && fabs(term_l) > eps_l) {
            printf("%-8g iteration limit exceeded, convergence not reached\n", eps_l);
        } else {
            printf("%-8g %-14.8f %-14.8f %-12.3e %d\n",
                   eps_l, sum_l, ref_l, fabs(sum_l - ref_l), k_l);
        }

        eps_l /= 10.0;
    }

    printf("\nLevel 9: dependence on eps\n");
    double x_accum = a;
    for (i = 0; i < 100000; i++) {
    x_accum += h;
    }
    printf(" Difference between x += h and x = a + i*h %.3e\n", fabs(x_accum - (a + 100000.0 * h)));

    printf("\nLevel 10: self-checks\n");

    bool finite_ok = isfinite(sum_z) && isfinite(sum_y);
    if (valid_count_y > 0) {
        finite_ok = finite_ok && isfinite(min_y) && isfinite(max_y);
    }
    printf("CHECK 1 (finite results): %s\n", finite_ok ? "PASS" : "FAIL");

    int valid_recheck = 0;
    bool domain_ok = true;
    for (int i10 = 0; i10 < n; i10++) {
        double x10 = a + i10 * h;
        if (x10 > 0.0) {
            double u10 = acos(-1.0) * acos(-1.0) - x10 * x10 + 1.0 / x10;
            double t10 = (x10 - 1.0) / x10;
            if (fabs(u10) > DOMAIN_EPS && fabs(cos(t10)) > DOMAIN_EPS) {
                valid_recheck++;
            }
        }
    }
    if (valid_recheck != (int)valid_count_y) {
        domain_ok = false;
    }
    if ((int)(valid_count_y + invalid_count_y) != (int)n) {
        domain_ok = false;
    }
    printf("CHECK 2 (domain): %s\n", domain_ok ? "PASS" : "FAIL");

    printf("CHECK 3 (MAX_ITERATIONS): %s (N = %d)\n",
           N < MAX_ITERATIONS ? "PASS" : "FAIL", N);

    printf("CHECK 4 (monotonic N): %s (%d <= %d <= %d)\n",
           (N_e2 <= N_e3 && N_e3 <= N_e4) ? "PASS" : "FAIL", N_e2, N_e3, N_e4);

    return 0;
}