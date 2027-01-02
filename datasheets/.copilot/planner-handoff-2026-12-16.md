# Planner handoff - 16 December 2026

> Superseded by `motion-handoff-2027-01-01.md`. The planner and motion executor
> described as missing below are implemented; this note is kept for history.

## Working style

The user writes the firmware changes. Provide small, concrete steps and review
the results; do not modify firmware code unless explicitly requested.

## Current state

- `planner_create_plan()` resolves four-axis targets, calculates step geometry,
  axis limits and nominal DDS rate. It deliberately returns
  `PLANNER_RESULT_ERROR` for nonzero-step moves: the candidate does not yet
  contain a complete motion profile and must not be queued as a finished plan.
- Valid zero-step moves return `PLANNER_RESULT_NO_MOTION` and advance the
  planner's commanded position without queueing motion. Tests cover accumulated
  sub-step moves and rejection without a position update.
- Path length for feed conversion uses the quantized axis step geometry.
  The current calculation treats all four axes as linear; rotary A-axis
  semantics require separate consideration.
- `PLANNER_RESULT_FULL` and `PLANNER_RESULT_PENDING` are declared but their
  acceptance/resumption behavior is not implemented. Pending means planning is
  in progress; full is retryable queue backpressure.
- The agreed direction is for the planner to own queue acceptance and planned
  position commits. A completed motion plan is committed only on successful
  queue acceptance; full or error must not advance the position. No-step moves
  are accepted without a queue entry. The current public interface and queue
  code do not yet implement this complete ownership contract.
- `make -C tests planner` passed on 16 December. Tests of the individual
  calculations do not yet verify a completed G0/G1 plan.

## DDS and timer

- Timer1 is configured for a nominal 10 us update: 50 MHz clock, 1:1
  prescaler, PR1 = 499. The LED looked good, but precise scope verification
  of the updated setup and pulse timing remains outstanding.
- Agreed STEP timing is one full tick high and one full tick low. The nominal
  maximum master event rate is therefore 50,000/s at 100 kHz. Actual pulse
  generation and driver high/low timing still need implementation and scope
  verification.
- The update frequency is passed into `planner_create_plan()`. It must remain
  consistent with the executor's actual timer while plans are queued or run.

## Resume here

Discuss a safe launch rate from rest. The smoothstep DDS ramp advances by
completed master steps, so a zero DDS increment cannot generate the first step.
No launch policy has been chosen. Consider short moves, per-axis limits, the
acceleration profile and stopping behavior before implementing it.

Then continue with complete profile generation, safe lookahead and queue
publication, full/pending handling, and focused end-to-end tests. Do not mark
an incomplete candidate as `PLANNER_RESULT_PLANNED`. Preserve physical
position reporting independently of the planner's commanded position.
