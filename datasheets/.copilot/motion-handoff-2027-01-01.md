# Motion handoff - 2027-01-01

This supersedes `planner-handoff-2026-12-16.md` and `stepper-handoff-2026-12-29.md`.
The user makes the final design decisions and chooses names.

## State of this branch (AVR446, merged to master at `aa2487c`)

- Constant-acceleration AVR446 ramps on 32-bit Timer2/Timer3 (6.25 MHz), with
  Timer4 ending each step pulse after 10 us.
- The foreground loop (`GCODE_ServiceMotion`) claims planner blocks and produces
  them as segments: lists of whole step delays that end on a step after about 10 ms
  of steps. A step interval is never split across segments (the earlier time-sliced
  design was removed, see below). The segment queue has 5 usable slots.
- Implemented: G0/G1, G2/G3 arcs, G4, feed hold and resume, `$J` jog and cancel,
  `$H` homing, G10/G92/G92.1, G28/G30 (and .1), G43.1/G49, flash save at a barrier.
- Bench-verified with no motors connected, from UGS, on the earlier time-sliced
  build (repeat on the current build): rapids and feeds up to
  26,700 steps/s, arcs, dwells, hold and resume, jog, G10 work zero, and a
  10-minute streamed file. No alarms.
- Scope check on the current (whole-step segment) build, no motors: clean
  acceleration, cruise and deceleration on the STEP pin; pulse width 10 us, as set
  by Timer4 and `$0`. Not yet measured: interval jitter across segment boundaries
  at slow feed, and minimum STEP-low gap at top speed.
- Not verified: any motion with motors, `$H` and the limit switches, jog cancel,
  G28/G30, flash settings on hardware.
- Not implemented: soft limits, probing, spindle and coolant outputs, E-stop input
  (RF4 is never read), overrides, `$1` step idle delay.

## Machine settings used on the bench

1.8 degree steppers, DRV8825 at 1/32, GT2 belt with 20 tooth pulleys:
`$100`=`$101`=160 steps/mm. The bench settings were `$120`/`$121`=200 mm/s^2 and
`$110`/`$111` raised to 10000 mm/min for the speed tests. These are saved in flash.
**Lower `$110`/`$111` (for example to 1000) before connecting motors.**

## Faults found and fixed

- Alarm on every fast move (`fault 4`, deadline): the time-sliced segment builder
  could leave a wait of about 5 us at a segment edge. First patched with a 40 us
  edge minimum, then removed at the root: segments now end on a step and step
  intervals are never split, so no short edge wait or remainder can exist. The
  bench timing table below and the hold/arc/streaming verification were taken
  BEFORE this change and must be repeated on the new build.
- Alarm at the start of the arc program (`fault 1`, underrun, worst loop 10.4 ms):
  eight arc blocks queued per pass, each re-planning the look-ahead. Fixed by
  `MOTION_ARC_BATCH` = 1 (worst loop now about 2.3 ms).

## Timing measured with `$A` (worst foreground loop, with no alarm)

| Speed limit | Worst loop | Segment build |
|---|---|---|
| 600 mm/min | 403 us | 230 us |
| 1500 mm/min | 2,272 us | 358 us |
| 3000 mm/min | 2,460 us | 582 us |
| 5000 mm/min | 902 us | 897 us |
| 10000 mm/min (cruise) | 2,216 us | 2,139 us |

Segment build grows about 80 us per 1,000 steps/s. Each row came from a different test
program (arcs, long straight moves), so compare the segment build column, not the loop
column. Do not enlarge the 5-slot
segment queue without a measured need; a deeper queue delays feed hold.

## Next steps, in order

1. Finish testing this branch on the test rig with motors: distance calibration,
   stall limits, homing and the limit switches, jog cancel, G28/G30. Get it running
   perfectly.
2. Next month, branch from the fully working code to add a time-based, jerk-limited
   ramp. The user chooses the branch name.

## Jerk design worked out so far (not implemented, open decisions marked)

The AVR446 recurrence `c_n = c_(n-1) - 2*c_(n-1)/(4n+1)` is a first-order Taylor
approximation and only applies to constant acceleration. With jerk it applies only
to the constant-acceleration middle.

Time-domain ramp with acceleration `A` and jerk `J` (seven phases: J+, A, J-,
cruise, J-, D, J+). Rounded time `t_j = A/J`, and `k = A^2/J`.

- Full ramp (`dv >= k`): `T = dv/A + A/J`, distance `S = (v0+v1)/2 * T`.
- Short ramp (`dv < k`): peak acceleration `sqrt(J*dv)`, `T = 2*sqrt(dv/J)`.
- Speed reachable after distance `S` from `v0` (full case):
  `v1 = (-k + sqrt(k^2 + 4*(v0^2 - k*v0 + 2*A*S))) / 2`.
- Block peak speed with no cruise (both ramps full), with
  `C = A*S + (v0^2 + v1^2)/2 - k*(v0 + v1)/2`: `vp = (-k + sqrt(k^2 + 4*C)) / 2`.
  If either ramp is short, solve numerically (distance rises steadily with `vp`).
- Worked example, 0 to 50 mm/s, `A`=200, `J`=4000, 160 steps/mm: phases last
  0.05 s, 0.20 s, 0.05 s; distances 0.083, 5.000, 2.417 mm; total 0.30 s, 7.5 mm.
  Carry the fractional step at phase boundaries.
- Step timing: track time `t`, find the phase, evaluate `v(t)` at the interval
  midpoint, delay `= alpha / v` (`alpha` = mm per step), advance `t`. End the ramp on
  the exact step count.
- Replaces `STEPPER_AdvanceRamp`, the startup and ending tables and the decel
  "virtual end" fields; hold and resume must be reworked with it.

Alternative considered: keep the recurrence and vary `a_n`,
`c_n = c_(n-1) * (1 - a_n * c_(n-1)^2 / alpha)`, with `a_n = A * shape(n/N)` over a
fraction `p` of the steps at each end. The planner then uses `A_eff = A*(1-p)`.
It needs a launch speed above zero and smooths in distance, not time.

Open decisions: whether `$140`-`$143` becomes true jerk in mm/s^3 (default about
`A/0.05 s` = 4000 for `A`=200; the current default of 500 is far too soft) or a
smoothing percentage, and which of the two approaches above to use.
