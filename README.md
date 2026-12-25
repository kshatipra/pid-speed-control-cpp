# PID speed control

Cruise control for a simulated car. It should reach 25 m/s (90 km/h) and hold it, even when a 5 % hill starts after 30 seconds.

![Speed over time with three controllers](docs/result.png)

| Controller | Speed before the hill | Speed after 30 s of hill | Highest speed |
|---|---|---|---|
| P | 24.40 | 23.94 | 24.40 |
| PI | 25.00 | 25.00 | 25.07 |
| PID | 25.01 | 25.00 | 25.28 |

## What the three parts do

- **P** reacts to the current error. It never quite gets to 25: with no error it would give no throttle, and the car needs throttle just to hold its speed.
- **I** adds up the error over time, so it closes the gap that P leaves.
- **D** reacts to fast changes and slows them down.

D doesn't help here. A heavy car changes speed slowly, so there is little to slow down, and PI does slightly better. That's a normal result for cruise control.

One detail in `src/pid_controller.cpp` is worth a look: when the throttle is already at 100 %, the I part stops adding up. Without this it keeps growing while the car accelerates, and the car then shoots past the target. This is called anti-windup.

## Run it

```
cmake -S . -B build
cmake --build build
ctest --test-dir build
cd build && ./cruise_control
```

Plot, from the main folder: `python3 scripts/plot.py build/speed.csv` (needs `matplotlib`)

The gains are at the top of `main()`. Try P = 1.0 or I = 0.3 and compare the curves.
