#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define HOURS 24
#define MAX_BATTERY_POWER_KWH 5.0
#define BATTERY_EFFICIENCY 0.90

typedef struct {
    double demand;
    double solar;
    double wind;
} HourlyData;

static const HourlyData profile[HOURS] = {
    {2.2, 0.0, 1.8}, {2.0, 0.0, 1.7}, {1.9, 0.0, 1.6},
    {1.8, 0.0, 1.5}, {1.9, 0.1, 1.5}, {2.2, 0.5, 1.6},
    {2.8, 1.5, 1.8}, {3.4, 3.0, 1.9}, {3.8, 4.5, 2.0},
    {4.0, 5.5, 2.1}, {4.2, 6.0, 2.0}, {4.4, 6.2, 1.9},
    {4.3, 5.8, 1.8}, {4.1, 5.0, 1.8}, {3.9, 4.0, 1.9},
    {3.8, 2.8, 2.0}, {4.0, 1.5, 2.1}, {4.5, 0.5, 2.2},
    {4.8, 0.0, 2.3}, {4.6, 0.0, 2.4}, {4.1, 0.0, 2.3},
    {3.5, 0.0, 2.2}, {3.0, 0.0, 2.0}, {2.5, 0.0, 1.9}
};

static int parse_nonnegative(const char *text, double *value)
{
    char *end;

    errno = 0;
    *value = strtod(text, &end);
    return errno != ERANGE && end != text && *end == '\0' &&
           isfinite(*value) && *value >= 0.0;
}

static void print_usage(const char *program)
{
    fprintf(stderr, "Usage: %s [battery-capacity-kwh [initial-charge-kwh]]\n",
            program);
}

int main(int argc, char **argv)
{
    const double charge_limit = MAX_BATTERY_POWER_KWH;
    const double discharge_limit = MAX_BATTERY_POWER_KWH;
    double capacity = 20.0;
    double state_of_charge;
    double total_demand = 0.0;
    double total_renewable = 0.0;
    double total_import = 0.0;
    double total_export = 0.0;
    double total_charge = 0.0;
    double total_discharge = 0.0;
    int hour;

    if (argc > 3) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    if (argc >= 2 && !parse_nonnegative(argv[1], &capacity)) {
        fprintf(stderr, "Invalid battery capacity: %s\n", argv[1]);
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }
    if (capacity <= 0.0) {
        fprintf(stderr, "Battery capacity must be greater than zero.\n");
        return EXIT_FAILURE;
    }

    state_of_charge = capacity / 2.0;
    if (argc == 3 && !parse_nonnegative(argv[2], &state_of_charge)) {
        fprintf(stderr, "Invalid initial charge: %s\n", argv[2]);
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }
    if (state_of_charge > capacity) {
        fprintf(stderr, "Initial charge cannot exceed battery capacity.\n");
        return EXIT_FAILURE;
    }

    printf("24-hour micro-grid simulation (battery %.1f kWh, initial charge %.1f kWh)\n",
           capacity, state_of_charge);
    printf("Hour  Demand  Solar  Wind  Battery +/-  Grid in  Grid out  SOC\n");

    for (hour = 0; hour < HOURS; hour++) {
        const HourlyData data = profile[hour];
        const double renewable = data.solar + data.wind;
        const double net_surplus = renewable - data.demand;
        double charge_input = 0.0;
        double discharge = 0.0;
        double grid_import = 0.0;
        double grid_export = 0.0;

        if (net_surplus > 0.0) {
            const double available_capacity =
                (capacity - state_of_charge) / BATTERY_EFFICIENCY;
            charge_input = fmin(net_surplus,
                                fmin(charge_limit, available_capacity));
            state_of_charge += charge_input * BATTERY_EFFICIENCY;
            grid_export = net_surplus - charge_input;
        } else if (net_surplus < 0.0) {
            const double available_energy =
                state_of_charge * BATTERY_EFFICIENCY;
            discharge = fmin(-net_surplus,
                             fmin(discharge_limit, available_energy));
            state_of_charge -= discharge / BATTERY_EFFICIENCY;
            grid_import = -net_surplus - discharge;
        }

        total_demand += data.demand;
        total_renewable += renewable;
        total_import += grid_import;
        total_export += grid_export;
        total_charge += charge_input;
        total_discharge += discharge;

        printf("%02d:00  %6.2f  %5.2f  %4.2f  %11.2f  %7.2f  %8.2f  %5.2f\n",
               hour, data.demand, data.solar, data.wind,
               discharge - charge_input, grid_import, grid_export,
               state_of_charge);
    }

    printf("\nDaily totals (kWh)\n");
    printf("Demand: %.2f | Renewable generation: %.2f\n",
           total_demand, total_renewable);
    printf("Grid import: %.2f | Grid export: %.2f\n",
           total_import, total_export);
    printf("Battery charged: %.2f | Battery discharged: %.2f\n",
           total_charge, total_discharge);
    printf("Final battery charge: %.2f / %.2f\n",
           state_of_charge, capacity);

    return EXIT_SUCCESS;
}
