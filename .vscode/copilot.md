# Pic32mzCNC XC32 project context

## Working with the user

- The user controls the project direction. Advise and explain unless the user asks for a change; an explicit request such as "implement this" or "fix it" counts as asking for the change.
- Explain concepts in beginner-friendly terms and work through decisions step by step.
- Ask the user before choosing or changing names or naming conventions, including branch names and setting names.
- Keep project-related working files and generated artifacts under `datasheets/.copilot`.
- Do not assume a handoff applies to this project just because it is present in the workspace. Check its context with the user when uncertain.
- The repository tracks build outputs. Git is set to sign commits with the user's SSH key, so a commit works only while the key is loaded in `ssh-agent`. Do not push or change Git configuration unless asked.

## Current motion direction

- The implemented and bench-verified ramp is AVR446: constant acceleration, with the step delay from its first-order Taylor recurrence, on the 32-bit Timer2/Timer3 combination with a variable period. Timer4 is a one-shot timer that ends the step pulse, nominally after 10 microseconds.
- Each planner block is produced by the foreground loop as segments: lists of whole step delays that end on a step, collecting about 10 ms of steps each. Step intervals are never split across segments. The segment queue has 5 usable slots. Do not enlarge it without a measured need: a deeper queue delays feed hold and jog cancel.
- The S-curve approach was removed in favor of AVR446 on this branch. Do not treat older S-curve discussions or comments as the current motion design.
- The `$140`-`$143` jerk settings exist but no motion code reads them yet.
- Keep axis interfaces and data aligned with the X/Y/Z/A indexes.
- Inspect the current code and tests before describing what is complete; do not assume hardware or build validation has occurred.

## Status and plan

- Bench-verified with no motors connected on the earlier time-sliced build, and to be repeated on the current build: G0/G1 up to 26,700 steps/s, G2/G3 arcs, G4, feed hold and resume, `$J` jog, G10/G92, and a 10-minute streamed file with no alarm. See `datasheets/.copilot/motion-handoff-2027-01-01.md` for details and open items.
- Next: test the AVR446 version fully on the test rig with motors, including homing and the limit switches, and get it running perfectly. Do not start the jerk work before that is done.
- Then, the user plans to branch from the fully working code and implement a time-based, jerk-limited ramp. The branch name is the user's to choose. Leave the current branch alone for this work.
- The worked design so far is in the motion handoff note. Decisions still open: whether `$140`-`$143` means true jerk in mm/s^3 or a smoothing percentage, and whether to use the time-based polynomial or smooth the recurrence.

## Existing project requirements

- Follow the project-wide requirements in `.github/copilot-instructions.md`, including the GRBL v1.1 protocol, runtime state architecture, four-axis convention, and separation of parsing, planning, and hardware control.
- Keep axis declarations centralized in `incs/globals.h`; do not reintroduce `axis.h`.
