# Understanding a quintic Bézier motion profile

This guide follows one G-code move from motor and belt settings to a
time-based speed profile and step pulses. It is an explanation of the
calculations, not an implementation or a statement of how the current
firmware works.

## 1. The example and its assumptions

We will calculate:

```gcode
G21 G90 G94
G1 X100 F1000
```

For this example:

| Item | Assumption |
|---|---:|
| Initial X position | 0 mm |
| Target X position | 100 mm |
| Starting and ending speed | 0 mm/s |
| Motor full-step angle | 1.8 degrees |
| Driver setting | 1:32 microstepping |
| Belt | GT2, 2 mm tooth pitch |
| Motor pulley | 20 teeth, direct drive, no gearing |
| Acceleration limit | 100 mm/s² |
| Jerk limit | 1,000 mm/s³ |
| DDS update interval | 10 µs |

Acceleration, jerk and the DDS interval are **illustrative**, not established
machine settings or a measurement of the current Timer1 configuration. The
example assumes that the commanded feed and motion limits are allowed by the
machine, that no feed override is active, and that there is sufficient buffer
and processing capacity. The 100 mm refers to the commanded travel, not a
guarantee of measured physical position.

`G21` selects millimetres, `G90` makes `X100` an absolute target, and `G94`
sets feed in units per minute. With X initially at 0, the commanded travel is
100 mm in the positive direction. In another starting position, `X100` would
still be the target, not necessarily a 100 mm move. `F1000` means
1,000 mm/min, not 1,000 mm/s.

## 2. Motor rotation to linear movement

### Full steps and microsteps per motor revolution

One revolution is 360 degrees:

```text
full steps per revolution = 360 / 1.8
                          = 200

microsteps per revolution = 200 * 32
                          = 6,400
```

At this driver setting, one commanded STEP pulse advances one commanded
microstep. Actual mechanical displacement and torque at each microstep depend
on the motor, driver, load and mechanics.

### Pulley travel per revolution

The belt advances by one tooth pitch for each pulley tooth:

```text
belt travel per pulley revolution = 20 teeth * 2 mm/tooth
                                  = 40 mm
```

Direct drive means one pulley revolution per motor revolution. Gearing or a
different pulley would change this value.

### Steps per millimetre

```text
steps/mm = 6,400 microsteps/revolution / 40 mm/revolution
         = 160 microsteps/mm

distance per commanded microstep = 1 / 160
                                 = 0.00625 mm
```

### Target number of steps

```text
distance = target X - starting X
         = 100 - 0
         = +100 mm

target steps = 100 mm * 160 steps/mm
             = 16,000 steps
```

The positive sign determines the X direction. For a general move, signed
position and direction must be handled separately from the non-negative
number of step pulses. A move whose distance is not an exact multiple of
0.00625 mm needs a defined position-to-step rounding policy.

## 3. Feed rate to step rate

The requested feed is:

```text
feed in mm/s = 1,000 mm/min / 60
             = 16.666667 mm/s

step rate at requested feed = 16.666667 mm/s * 160 steps/mm
                            = 2,666.666667 steps/s

average interval at requested feed = 1 / 2,666.666667 s
                                   = 375 µs per step
```

This is the **maximum requested speed for the move**, not the speed at the
first step. The motion profile must increase speed from zero and return to
zero before the end.

## 4. What the Bézier curve changes

We use a quintic curve for **speed**, not directly for motor position:

```text
u = elapsed time in this ramp / ramp duration

blend(u) = 10*u^3 - 15*u^4 + 6*u^5

speed(u) = start_speed + (end_speed - start_speed) * blend(u)
```

`u` ranges from 0 to 1. The blend starts at 0 and ends at 1, so the speed
starts and finishes at the requested ramp speeds. Its slope is zero at both
ends: acceleration starts and finishes at zero too.

```text
speed
  ^                           __________ end speed
  |                      ____/
  |                 ____/
  |            ____/
  |___________/                         start speed
  +----------------------------------> time
```

The diagram is schematic. This particular curve shapes the whole ramp:
acceleration changes throughout it rather than remaining constant in the
middle.

The same equation handles deceleration: choose an end speed smaller than
the start speed. In this example, acceleration uses 0 to 16.666667 mm/s;
deceleration uses 16.666667 to 0 mm/s.

## 5. How acceleration and jerk affect the ramp

Acceleration is the rate of change of speed. Physical jerk is the rate of
change of acceleration. Their units are:

```text
speed        mm/s
acceleration mm/s²
jerk         mm/s³
```

The word "jerk" is also used for a different junction-speed setting in some
controller firmware. Here it means the physical rate of change of
acceleration, not that junction setting.

For a ramp with speed change `delta_v` and duration `T`, differentiating
the speed equation gives:

```text
acceleration(u) = (delta_v / T) * 30*u^2*(1-u)^2

jerk(u) = (delta_v / T^2) * 60*u*(1-u)*(1-2*u)
```

The sign of `delta_v` determines acceleration versus deceleration.
Acceleration is zero at both ends and its greatest magnitude is in the
middle. Jerk is also zero at the ends. For this particular curve:

```text
peak acceleration magnitude = 1.875 * abs(delta_v) / T
peak jerk magnitude         = (10 / sqrt(3)) * abs(delta_v) / T^2
                            ≈ 5.773503 * abs(delta_v) / T^2
```

The factor 1.875 comes from the maximum of
`30*u^2*(1-u)^2`, at `u = 0.5`. The jerk factor comes from the maximum
absolute value of `60*u*(1-u)*(1-2*u)`, at approximately `u = 0.2113`
and `u = 0.7887`.

### Minimum duration from the limits

To keep both peaks within their limits:

```text
T_accel = 1.875 * abs(delta_v) / acceleration_limit
T_jerk  = sqrt((10 / sqrt(3)) * abs(delta_v) / jerk_limit)
T       = the larger of T_accel and T_jerk
```

This chooses the shortest duration for this curve **under these two
continuous-profile limits**. A controller may choose a longer duration.
Both limits must be positive for this calculation. A zero speed change
does not require a Bézier ramp.

## 6. Calculate the acceleration ramp

Here `delta_v = 16.666667 - 0 = 16.666667 mm/s`.

```text
T_accel = 1.875 * 16.666667 / 100
        = 0.312500 s

T_jerk = sqrt(5.773503 * 16.666667 / 1,000)
       ≈ 0.310202 s

ramp duration T = max(0.312500, 0.310202)
                = 0.312500 s
```

Acceleration is the limiting setting for this example. The resulting
continuous-profile peaks are:

```text
peak acceleration = 1.875 * 16.666667 / 0.312500
                  = 100.000 mm/s²

peak jerk = 5.773503 * 16.666667 / 0.312500²
          ≈ 985.344 mm/s³
```

Both meet their assumed limits.

### Values at points along the ramp

`time` below is measured from the beginning of the acceleration ramp.
Distance is also measured from its beginning.

| u | Time (s) | Speed (mm/s) | Acceleration (mm/s²) | Distance (mm) | Step rate (steps/s) |
|---:|---:|---:|---:|---:|---:|
| 0.00 | 0.000000 | 0.000000 | 0.000 | 0.000000 | 0.000 |
| 0.25 | 0.078125 | 1.725260 | 56.250 | 0.036875 | 276.042 |
| 0.50 | 0.156250 | 8.333333 | 100.000 | 0.406901 | 1,333.333 |
| 0.75 | 0.234375 | 14.941406 | 56.250 | 1.338959 | 2,390.625 |
| 1.00 | 0.312500 | 16.666667 | 0.000 | 2.604167 | 2,666.667 |

At half the ramp time, speed is half the final speed, but distance is
**not** half the ramp distance: the motor has spent the first half
at lower speeds.

### Work through the quarter-ramp point

At `u = 0.25`, the time is `0.25 * 0.312500 = 0.078125 s`. Substitute
`u` into the blend:

```text
blend(0.25) = 10*(0.25)^3 - 15*(0.25)^4 + 6*(0.25)^5
            = 0.103515625

speed = 0 + 16.666667 * 0.103515625
      ≈ 1.725260 mm/s

step rate = unrounded speed * 160
          ≈ 276.041667 steps/s
```

For the illustrative 10 µs DDS tick, this rate is about 0.002760417
steps/tick. With the 32-bit fractional-phase example in section 11, the
rounded increment at this instant is **11,855,899** phase units per tick.
The speed continues to change after this point, so this is not a fixed
increment for the entire ramp.

## 7. Calculate distance during the ramp

Distance is the integral of speed over time. Define the integral of the
blend:

```text
integral_blend(u) = 2.5*u^4 - 3*u^5 + u^6

distance_in_ramp(u) = start_speed * T * u
                    + delta_v * T * integral_blend(u)
```

At `u = 1`, `integral_blend(1) = 0.5`, giving:

```text
ramp distance = (start_speed + end_speed) / 2 * T
```

This average-speed shortcut works here because this particular blend is
symmetric in time. It should not be assumed for every possible curve.

For our acceleration ramp:

```text
acceleration distance = (0 + 16.666667) / 2 * 0.312500
                      = 2.604167 mm
```

With the same limits and the reverse speed change, the deceleration ramp
has the same duration and covers another **2.604167 mm**.

## 8. Does the move reach its requested feed?

First calculate the distance needed for both ramps:

```text
distance for both ramps = 2.604167 + 2.604167
                        = 5.208333 mm
```

There are 100 mm available, so the requested feed is reachable and the
remainder can be travelled at constant speed:

```text
cruise distance = 100 - 5.208333
                = 94.791667 mm

cruise time = 94.791667 / 16.666667
            = 5.687500 s
```

The complete ideal profile is:

| Phase | Start time (s) | End time (s) | Start position (mm) | End position (mm) |
|---|---:|---:|---:|---:|
| Accelerate | 0.000000 | 0.312500 | 0.000000 | 2.604167 |
| Cruise | 0.312500 | 6.000000 | 2.604167 | 97.395833 |
| Decelerate | 6.000000 | 6.312500 | 97.395833 | 100.000000 |

Total ideal move time is **6.312500 s**, not including command handling or
physical settling. For a distance `x` inside cruise, elapsed cruise time is
`x / cruise_speed`. During deceleration, let `u` again run from 0 to 1
over the deceleration duration:

```text
speed = cruise_speed * (1 - blend(u))
distance since deceleration began = cruise_speed * T
                                   * (u - integral_blend(u))
```

These are continuous trajectory values; the physical machine moves through
discrete commanded step pulses.

## 9. What if acceleration is changed?

Keep the same 0 to 16.666667 mm/s speed change and compare limits:

| Acceleration limit (mm/s²) | Jerk limit (mm/s³) | Ramp time (s) | Actual peak acceleration (mm/s²) | Total 100 mm move (s) |
|---:|---:|---:|---:|---:|
| 100 | 1,000 | 0.312500 | 100.000 | 6.312500 |
| 200 | 1,000 | 0.310202 | 100.741 | 6.310202 |
| 100 | 10,000 | 0.312500 | 100.000 | 6.312500 |
| 200 | 10,000 | 0.156250 | 200.000 | 6.156250 |

If acceleration is the active limit, a higher setting makes the speed
curve steeper and shortens the ramp. However, the jerk limit may become
active first. In the 1,000 mm/s³ rows, raising the acceleration setting
from 100 to 200 barely changes the ramp because the jerk limit controls
its duration. The actual acceleration never reaches 200.

The larger jerk example is only for understanding the calculation; it is
not a recommendation for the machine. Real limits depend on the mechanics,
motor torque and driver settings.

## 10. A short move with no cruise

Suppose the distance is only **0.1 mm**, with the original 100 mm/s² and
1,000 mm/s³ limits. That is:

```text
0.1 mm * 160 steps/mm = 16 steps
```

There is not enough distance to accelerate to 16.666667 mm/s and stop.
For a symmetric rest-to-rest move, a candidate peak speed `v_peak`
requires:

```text
ramp_time(v_peak) = max(1.875 * v_peak / acceleration_limit,
                        sqrt((10 / sqrt(3)) * v_peak / jerk_limit))

distance for both ramps = v_peak * ramp_time(v_peak)
```

Choose a peak no higher than the requested feed that fits the distance.
One way to find it is a bounded numerical search between zero and the
requested feed. For this example the result is approximately:

```text
peak speed          = 1.200937 mm/s
acceleration time   = 0.083268 s
deceleration time   = 0.083268 s
cruise distance     = 0 mm
total time          = 0.166537 s
peak acceleration   = 27.042 mm/s²
```

The jerk limit is active, so the actual peak acceleration is below the
100 mm/s² setting. This is an ideal continuous trajectory quantized into
16 commanded steps; it does not predict physical settling.

## 11. From speed to DDS step pulses

The profile gives speed in mm/s. Convert it to X-axis step rate:

```text
step_rate = speed_mm_per_s * 160 steps/mm
```

At the assumed fixed 10 µs tick:

```text
tick_seconds = 10 / 1,000,000 = 0.000010 s
steps_per_tick = step_rate * tick_seconds
```

At cruise speed:

```text
steps_per_tick = 2,666.666667 * 0.000010
               = 0.026666667
```

That means **an average**, not a fraction of a physical pulse. A DDS
accumulates fractional progress from one tick to the next and emits a
step when a whole-step boundary is crossed. At this speed the average
interval is 37.5 ticks, so the pulse intervals must vary between ticks
rather than always being exactly 375 µs.

### Example using a 32-bit fractional phase

If one whole step is represented by `2^32` phase units, the increment at
cruise is:

```text
phase_increment = round(steps_per_tick * 2^32)
                = round((2/75) * 4,294,967,296)
                = 114,532,461
```

The exact value of `steps_per_tick` here is `2/75`; the displayed decimal
above is rounded. Use unrounded values in calculations to avoid introducing
additional rounding error.

This is a numerical example of one possible representation, not a
requirement to use a particular type or implementation. At other points
in the ramp the increment changes with speed. Rounding causes small
frequency errors; arithmetic must also handle phase overflow correctly.

The fractional phase must not be discarded at an acceleration/cruise
boundary. For example, the ideal acceleration distance corresponds to
416.666667 steps. With the convention that a pulse is issued on each whole
step crossing, there have been 416 crossings at that boundary, with
approximately 0.666667 of a step remaining in the phase. The exact pulse
tick in an implementation depends on its discretization and rounding.

The commanded endpoint is **16,000 steps**. Step counting and phase
handling must be designed and tested together so that tick discretization,
rounding and phase changes do not silently add or lose a step. Reaching the
planned end time is not, on its own, proof that the correct number of
pulses was sent.

For example, one idealized numerical test sampled speed at each 10 µs
tick's midpoint and rounded every 32-bit increment. At the planned
6.312500 s endpoint it produced **15,999** whole-step crossings, with a
fractional phase of approximately **0.999970**. It was very close to the
last crossing, but had not reached it. This result depends on the chosen
sampling and rounding; it is not a test of the existing firmware. It shows
why the implementation needs an explicit, tested endpoint policy rather
than assuming the pulse count will always come out correctly.

### Tick and pulse limits

If a pulse is required to remain high for one complete 10 µs tick and low
for one complete tick, the *nominal model* permits at most one rising
edge every two ticks: 50,000 steps/s. The example's 2,666.667 steps/s
is below that theoretical limit. Driver pulse-width requirements, GPIO
timing, interrupt latency and actual timer frequency must be checked on
the hardware; this calculation alone does not establish a safe operating
limit.

## 12. What is known and what still needs design

For this example, the calculations define the continuous profile and the
ideal distance and speed at any time. They do **not** by themselves choose:

- The exact firmware representation of time, phase and position.
- How often the speed or DDS increment is updated.
- How a timer ISR, foreground planner and buffers exchange motion data.
- How to detect and report missed timing or a mismatch in final step count.
- How to blend nonzero entry/exit speeds or change direction at a junction.

For a ramp between arbitrary scalar speeds, the same blend and duration
formulas apply if acceleration is zero at both ends. Continuous
acceleration across blocks, multi-axis geometry and corner constraints
need additional planning; simply resetting the ramp at every block is not
equivalent to carrying acceleration through the junction.

Before using a design on a machine, check units, bounds, step counts,
short moves, direction changes and real-time pulse timing. Floating-point
precision and rounding should be tested over the intended range of
positions and move lengths.
