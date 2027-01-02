# Stepper handoff - 2026-12-29

> Superseded by `motion-handoff-2027-01-01.md`. The stepper, handoff and protocol
> items listed as unresolved below have since been implemented; this note is kept
> for history.

- The user makes code changes and wants to discuss design and names first.
- Paused stepper and kinematics work to check RGB_X scaling.
- Timer2/3 and Timer4 are configured for 1:8 prescaling (6.25 MHz assuming a
  50 MHz peripheral clock). Timer4 uses PR4 = 62 for a nominal 10.08 us pulse.
- Timer3's callback selects step outputs, starts Timer4, and increments the
  ramp step count. Timer4 stops itself and clears the outputs. Motion start,
  direction, position updates, ramp timing, and completion still need work.
- Pulse overlap and minimum low-time protection were discussed and explicitly
  deferred by the user until after initial motion work.
- Interpolation errors stop Timer2/3 and post an alarm event. Protected runtime
  event helpers and alarm/reset priority handling were added. Protocol
  ALARM:<code> output for this fault is not yet resolved.
- Kinematics now accepts 32-bit initial delays, while the ramp's signed delay
  fields limit the usable range to INT32_MAX. Ramp calculations and their
  sequencing still need verification before hardware motion.
- Callback initialization and the planner-to-stepper handoff are not yet
  connected. No build or hardware validation was performed for these changes.
