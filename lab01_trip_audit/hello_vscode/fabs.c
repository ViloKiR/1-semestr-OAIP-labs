#include<stdio.h>
#include<math.h>


int main(void) {
	double distance_km;
	int duration_minutes;
	double battery_capacity_kwh;
	double start_charge_percent;
	double finish_charge_percent;
	double tariff_byn_per_kwh;
	int passengers;

	double time_hours, energy_used_kwh, average_speed_kmh, consumption_kwh_per_100km, trip_cost_byn, cost_per_passenger_byn;


	printf("Enter distance: ");
	scanf("%lf", &distance_km);

	printf("Enter duration of trip in minutes: ");
	scanf("%d", &duration_minutes);

	printf("Enter battery capacity: ");
	scanf("%lf", &battery_capacity_kwh);

	printf("Enter start charge procent: ");
	scanf("%lf", &start_charge_percent);

	printf("Enter finish charge percent: ");
	scanf("%lf", &finish_charge_percent);

	printf("Enter tariff per km/h: ");
	scanf("%lf", &tariff_byn_per_kwh);

	printf("Enter number of passengers: ");
	scanf("%d", &passengers);

	time_hours = duration_minutes / 60.0;
	energy_used_kwh = battery_capacity_kwh * (start_charge_percent - finish_charge_percent) / 100.0;
	average_speed_kmh = distance_km / time_hours;
	consumption_kwh_per_100km = energy_used_kwh / distance_km * 100.0;
	trip_cost_byn = energy_used_kwh * tariff_byn_per_kwh;
	cost_per_passenger_byn = trip_cost_byn / passengers;


	printf("\nEnergy used: %.2f kWh\n", energy_used_kwh);
	printf("Average speed: %.2f km/h\n", average_speed_kmh);
	printf("Consumption: %.2f kWh/100 km\n", consumption_kwh_per_100km);
	printf("Trip cost: %.2f BYN\n", trip_cost_byn);
	printf("Cost per passenger: %.2f BYN\n", cost_per_passenger_byn);

    double residual_speed = fabs(average_speed_kmh * time_hours - distance_km);
    double residual_consumption = fabs(consumption_kwh_per_100km * distance_km / 100.0 - energy_used_kwh);
    double residual_cost = fabs(cost_per_passenger_byn * (double)passengers - trip_cost_byn);
    printf("Residual speed: %.10f\n", residual_speed);
    printf("Residual consumption: %.10f\n", residual_consumption);
    printf("Residual cost: %.10f\n", residual_cost);
	return 0;
}