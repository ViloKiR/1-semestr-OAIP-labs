#include <stdio.h>
#include <math.h>

const double fee1 = 1.5;
const double fee2 = 3;
const double rate1 = 0.12;
const double rate2 = 0.2;
const double max_average = 25;
const double battery_alert = 15;
const double eps = 1e-9;
const double scenario_step = 0.25;

enum status {
    DATA_ERROR,
    PAYMENT_REQUIRED,
    SPEED_ALERT,
    BATTERY_ALERT,
    COMPLETE
};

void print_status(enum status st) {
    switch (st) {
        case DATA_ERROR:       printf("DATA_ERROR");       break;
        case PAYMENT_REQUIRED: printf("PAYMENT_REQUIRED"); break;
        case SPEED_ALERT:      printf("SPEED_ALERT");      break;
        case BATTERY_ALERT:    printf("BATTERY_ALERT");    break;
        case COMPLETE:         printf("COMPLETE");         break;
        default:               printf("UNKNOWN");          break;
    }
}

double read_number_double(double min, double max) {
    double x;
    int ch;
    while (1) {
        if (scanf("%lf", &x) != 1) {
            printf("Incorrect input, try one more time\n");
            while ((ch = getchar()) != '\n' && ch != EOF);
        } else if (x < min || x > max) {
            printf("ERROR. Value must be between %.2f and %.2f. Try again.\n", min, max);
        } else {
            return x;
        }
    }
}

int read_type_bike(void) {
    double x;
    int ch;
    while (1) {
        if (scanf("%lf", &x) != 1) {
            printf("Incorrect input, try one more time\n");
            while ((ch = getchar()) != '\n' && ch != EOF);
        } else if (x != 1 && x != 2) {
            printf("ERROR. Value must be 1 or 2\n");
        } else {
            return (int)x;
        }
    }
}

double fee(int bike_type) {
    if (bike_type == 1) {
        return fee1;
    } else {
        return fee2;
    }
}

double rate(int bike_type) {
    if (bike_type == 1) {
        return rate1;
    } else {
        return rate2;
    }
}

double find_speed(double distance, double minutes) {
    return distance / (minutes / 60);
}

double total_pay(double pay_fee, double pay_rate, double minutes) {
    return pay_fee + pay_rate * minutes;
}

double battery_find(double start, double end) {
    return start - end;
}

double consumption_find(double used, double distance) {
    return used / distance;
}

double change_find(double payment, double total) {
    return payment - total;
}

enum status status_find(double battery_end, double battery_start, double payment,
                        double total, double average_speed, int bike_type) {
    if (battery_end > battery_start) {
        return DATA_ERROR;
    } else if (payment < total) {
        return PAYMENT_REQUIRED;
    } else if (average_speed > max_average) {
        return SPEED_ALERT;
    } else if (bike_type == 2 && battery_end < battery_alert) {
        return BATTERY_ALERT;
    } else {
        return COMPLETE;
    }
}

void otchet(double total, double average_speed, double battery_used, double consumption,
            double change, enum status statuss) {
    printf("Total cost: %.2f\n", total);
    printf("Change: %.2f\n", change);
    printf("Average speed: %.2f\n", average_speed);
    printf("Battery used: %.2f\n", battery_used);
    printf("Consumption: %.2f\n", consumption);
    printf("Status: ");
    print_status(statuss);
    printf("\n");
}

void print_result(int level, int id, int bad) {
    printf("L%d test %d: ", level, id);
    if (bad) {
        printf("FAIL\n");
    } else {
        printf("PASS\n");
    }
}

int check_double(int id, double actual, double expected) {
    int bad = fabs(actual - expected) >= eps;
    print_result(7, id, bad);
    return bad;
}

int check_status(int id, enum status actual, enum status expected) {
    int bad = (actual != expected);
    print_result(7, id, bad);
    return bad;
}

int run_level7(void) {
    int f = 0;
    f += check_double(1, total_pay(fee(1), rate(1), 30), 5.1);
    f += check_double(2, find_speed(10, 30), 20.0);
    f += check_status(3, status_find(90, 80, 10, 5, 20, 1), DATA_ERROR);
    f += check_status(4, status_find(50, 80, 10, 5, 25, 1), COMPLETE);
    f += check_status(5, status_find(5, 80, 1, 5, 30, 2), PAYMENT_REQUIRED);
    return f;
}

void print_scenario(double minutes, double distance, int bike_type,
                    double battery_start, double battery_end, double payment) {
    double total = total_pay(fee(bike_type), rate(bike_type), minutes);
    double speed = find_speed(distance, minutes);
    printf("minutes=%.2f total=%.2f speed=%.2f status=", minutes, total, speed);
    print_status(status_find(battery_end, battery_start, payment, total, speed, bike_type));
    printf("\n");
}

void run_level8(double minutes, double distance, int bike_type,
                double battery_start, double battery_end, double payment) {
    print_scenario(minutes * (1 - scenario_step), distance, bike_type, battery_start, battery_end, payment);
    print_scenario(minutes, distance, bike_type, battery_start, battery_end, payment);
    print_scenario(minutes * (1 + scenario_step), distance, bike_type, battery_start, battery_end, payment);
}

int property_cost(void) {
    int bad = 0;
    for (int t = 1; t <= 2; t++) {
        for (int i = 1; i <= 200; i++) {
            double now = total_pay(fee(t), rate(t), (double)i);
            double next = total_pay(fee(t), rate(t), (double)i + 1);
            if (now < fee(t) || next <= now) {
                bad = 1;
            }
        }
    }
    print_result(9, 1, bad);
    return bad;
}

int property_speed(void) {
    int bad = 0;
    for (int i = 1; i <= 500; i++) {
        double m = (double)i;
        if (fabs(find_speed(10, 2 * m) - find_speed(10, m) / 2) > eps) {
            bad = 1;
        }
    }
    print_result(9, 2, bad);
    return bad;
}

int property_battery(void) {
    int bad = 0;
    for (int end = 0; end <= 100; end++) {
        double used = battery_find(100, (double)end);
        if (used < 0 || fabs(used + (double)end - 100) > eps) {
            bad = 1;
        }
    }
    print_result(9, 3, bad);
    return bad;
}

int property_payment(void) {
    int bad = 0;
    for (int i = 1; i <= 100; i++) {
        double total = total_pay(fee(1), rate(1), (double)i);
        if (status_find(80, 80, total - 0.01, total, 10, 1) != PAYMENT_REQUIRED ||
            status_find(80, 80, total, total, 10, 1) == PAYMENT_REQUIRED) {
            bad = 1;
        }
    }
    print_result(9, 4, bad);
    return bad;
}

int run_level9(void) {
    return property_cost() + property_speed() + property_battery() + property_payment();
}

double total_pay_mutant(double pay_fee, double pay_rate, double minutes) {
    return pay_fee + pay_rate * (minutes + 1);
}

int check_zero_minutes(double cost) {
    return fabs(cost - fee(1)) > eps;
}
int run_level10(void) {
    int original_bad = check_zero_minutes(total_pay(fee(1), rate(1), 0));
    int mutant_bad = check_zero_minutes(total_pay_mutant(fee(1), rate(1), 0));
    print_result(10, 1, original_bad);
    print_result(10, 2, !mutant_bad);
    return original_bad || !mutant_bad;
}

int main(void) {
    double distance, minutes, battery_start, battery_end, payment;
    double total, average_speed, battery_used, consumption, change;
    int bike_type, failed;

    printf("Enter minutes:\n");
    minutes = read_number_double(1, 1000000);
    printf("Enter distance(km):\n");
    distance = read_number_double(0.001, 1000000);
    printf("Enter bike type(1 or 2):\n");
    bike_type = read_type_bike();
    printf("Enter start value of battery(%%):\n");
    battery_start = read_number_double(0, 100);
    printf("Enter end value of battery(%%):\n");
    battery_end = read_number_double(0, 100);
    printf("Enter payment(BYN):\n");
    payment = read_number_double(0, 1000000);

    total = total_pay(fee(bike_type), rate(bike_type), minutes);
    average_speed = find_speed(distance, minutes);
    battery_used = battery_find(battery_start, battery_end);
    consumption = consumption_find(battery_used, distance);
    change = change_find(payment, total);
    otchet(total, average_speed, battery_used, consumption, change, status_find(battery_end, battery_start, payment, total, average_speed, bike_type));

    printf("\nlevel 8:\n");
    run_level8(minutes, distance, bike_type, battery_start, battery_end, payment);

    printf("\n");
    failed = run_level7() + run_level9() + run_level10();
    printf("Failed checks: %d\n", failed);
    return 0;
}