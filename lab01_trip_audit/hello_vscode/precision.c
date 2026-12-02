#include <stdio.h>
#include <math.h>
int main(void) {
    float  distance_km_f, capacity_f, start_pct_f, finish_pct_f, tariff_f;
    double distance_km_d, capacity_d, start_pct_d, finish_pct_d, tariff_d;
    int    duration_minutes, passengers;
    printf("Enter distance, duration, capacity, start%%, finish%%, tariff, passengers: ");
    scanf("%f %d %f %f %f %f %d",
          &distance_km_f, &duration_minutes, &capacity_f,
          &start_pct_f, &finish_pct_f, &tariff_f, &passengers);
    distance_km_d = distance_km_f;
    capacity_d = capacity_f;
    start_pct_d = start_pct_f;
    finish_pct_d = finish_pct_f;
    tariff_d = tariff_f;
    float  energy_used_f = capacity_f * (start_pct_f - finish_pct_f) / 100.0f;
    double energy_used_d = capacity_d * (start_pct_d - finish_pct_d) / 100.0;
    float  consumption_f = energy_used_f / distance_km_f * 100.0f;
    double consumption_d = energy_used_d / distance_km_d * 100.0;
    float  trip_cost_f = energy_used_f * tariff_f;
    double trip_cost_d = energy_used_d * tariff_d;
    printf("\n--- float ---\n");
    printf("Energy used: %.10f\n", energy_used_f);
    printf("Consumption: %.10f\n", consumption_f);
    printf("Trip cost: %.10f\n", trip_cost_f);
    printf("\n--- double ---\n");
    printf("Energy used: %.10f\n", energy_used_d);
    printf("Consumption: %.10f\n", consumption_d);
    printf("Trip cost: %.10f\n", trip_cost_d);
    printf("\n--- difference (|float - double|) ---\n");
    printf("Energy used diff: %.10f\n", fabs((double)energy_used_f - energy_used_d));
    printf("Consumption diff: %.10f\n", fabs((double)consumption_f - consumption_d));
    printf("Trip cost diff: %.10f\n", fabs((double)trip_cost_f - trip_cost_d));

    return 0;
}
    