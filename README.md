# Micro-Grid Manager

A small C-based simulation of a grid-connected micro-grid over a representative
24-hour day. The simulation balances hourly demand against solar and wind
generation, charges or discharges a battery, and uses the utility grid to cover
shortfalls or accept excess generation.

## Build and run

```sh
make
./microgrid
```

By default, the battery capacity is 20 kWh and its initial charge is half full.
You can optionally provide a battery capacity and initial charge:

```sh
./microgrid 30 12
```

The hourly table reports demand, renewable generation, battery flow (positive
when discharging and negative when charging), grid imports and exports, and
battery state of charge. Daily energy totals are printed at the end. Battery
charging and discharging are limited to 5 kWh per hour, with 90% efficiency in
each direction. The hourly demand and generation profile is built into the
simulation.

Run `make clean` to remove the compiled executable.
