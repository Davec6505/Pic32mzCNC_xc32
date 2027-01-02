# Pic32mzCNC XC32 coding requirements

Read `.vscode/copilot.md` for project context, the current motion direction, and the user's working preferences.
If `.vscode/copilot.md` is absent or unreadable, state that explicitly and proceed using only this document. If it conflicts with this document, the rules here take precedence and the conflict must be called out before making changes.

## Coding requirements

- Follow the existing project conventions for naming, formatting, and structure.
- Maintain separation of concerns between parsing, motion planning, and hardware control.
- Use the provided interfaces for UART communication, settings management, and runtime state handling.
- Avoid introducing global variables outside of the designated `incs/globals.h` file.
- Ensure all new code is compatible with the four-axis X/Y/Z/A convention.
- Preserve GRBL v1.1 protocol compliance in all command responses and status reporting.
- Make code reuse and modularity a priority, avoiding duplication and leveraging existing functions and interfaces wherever possible.
- Document any deviations from the established conventions and justify their necessity.
- Represent flags as bits in a shared mask variable and read or write them only through the existing `bit_true`, `bit_false`, `bit_toggle`, `bit_istrue`, and `bit_isfalse` macros with named mask constants. Do not declare a separate Boolean variable per flag or use raw `&`, `|`, or shift expressions on flag words.
- Avoid using raw numeric literals for bit positions; always use the defined macros.

## Repository structure

- `incs/globals.h` is the single central declarations file.
- Do not reintroduce `axis.h`.
- Keep project-related notes, plans, logs, scratch files, and generated artifacts under `datasheets/.copilot`; edit firmware source files in their normal locations.
- The controller is designed for Universal Gcode Sender (UGS) and must preserve the GRBL v1.1 protocol shape.

## Runtime state architecture

- `CNC_RuntimeState.state` is the exclusive machine state:
  - Idle
  - Init
  - Queued
  - Cycle/Run
  - Hold
  - Homing
  - Alarm
  - Check mode
  - Jog
- `cnc_runtime.execute` is a realtime event bitfield. Multiple realtime events may be pending.
- Use named masks and the existing `bit_*` macros for execute events and independent status flags.
- Do not replace mutually exclusive machine states with separate booleans.
- Do not fragment state handling across one Boolean per state.

## Status report settings

- `$10` is a persistent status-report formatting mask only.
- Implement `$10` bit 0 as MPos/WPos reporting and bit 1 as the `Bf` field.
- Do not store check mode, alarm, run, hold, or jog in `$10`.
- Status report state text must be selected from `CNC_RuntimeState.state`.

## GRBL protocol

- Define shared protocol strings and codes in `incs/globals.h`.
- Startup sends only the Grbl 1.1 welcome banner.
- Do not send unsolicited motion, settings, or storage diagnostic messages at startup.
- `$I` uses GRBL version/build and optimizer format, for example:
  - `[VER:1.1h.<build>:Pic32mzCNC]`
  - `[OPT:<options>,<planner blocks>,<RX bytes>]`
- Use `ok` for successful command execution and `error:<code>` for rejected commands.
- Keep settings printout and command responses deterministic and separate from realtime status reports.
- Status polling with `?` must produce `<...>` reports and must not count as a streamed G-code response.

## Check mode

- `$C` is an exclusive state transition.
- `$C` may enter check mode only while idle.
- `$C` while already in check mode disables check mode, resets parser state, and returns idle.
- In Alarm, reject `$C` with `error:9`; in any other state besides Idle or Check, reject it with `error:8`. Leave `CNC_RuntimeState.state` unchanged.
- In check mode, G-code blocks are parsed and validated but do not update position or enter the motion planner.
- Check mode must return normal `ok` or `error:x` results and report `<Check>` through status reporting.

## Motion implementation

- Keep parsing, validation, planner creation, planner queueing, step generation, and status reporting as separate responsibilities.
- Preserve modal G-code state independently from physical motion state.
- New four-axis work must preserve the existing X/Y/Z/A axis convention.
- Streaming implementation must wait for actual Grbl `ok` or `error` responses and must not use status-buffer values as flow-control data.
- Motion runs through one path: planner block, then the segment queue built by `srcs/gcode/gcode_coordinator.c`, then the buffered Timer2/Timer3 consumer in `srcs/motion/stepper.c`. Do not add a second stepping path.
- A segment is a list of whole step delays that always ends on a step; the builder stops once about 10 ms of step intervals are collected. A step interval is never split, so there are no wait events, carried remainders or edge-minimum rules. Speed changes come from the ramp per step, not per segment.
- Keep each foreground motion pass short so the segment queue never runs dry. Queue at most one arc segment per pass, because each queued block re-plans the whole look-ahead. Check the worst loop time reported by `$A` after any change that adds foreground work.
- Any change to ramp, segment or hold math must keep every block ending on its exact step count and must be covered in `tests/motion_sim_test.c`.
- Hardware without motors connected is the first validation step. Do not recommend connecting motors until the user says the test rig is ready. The firmware does not read the E-stop input.

## Change discipline

- Prefer adding named state, event, mask, and response constants instead of duplicated literals.
- Reuse existing UART, settings, state, and planner interfaces where possible.
- Add focused tests for state transitions and protocol output before expanding parser behavior.
- Rebuild and run the smallest relevant test suite before firmware validation. `make test` from the project root runs every host suite, including the full-stack `motion_sim`.
- `$A` is a project diagnostic that reports the last alarm and the foreground timing figures. It is never sent unsolicited and is not part of GRBL 1.1.
