# Pic32mzCNC XC32 project context

## Working with the user

- The user controls the project direction and normally makes the code changes. Explain and advise without editing code unless the user explicitly requests a change.
- Explain concepts in beginner-friendly terms and work through decisions step by step.
- Ask the user before choosing or changing names or naming conventions.
- Keep project-related working files and generated artifacts under `datasheets/.copilot`.
- Do not assume a handoff applies to this project just because it is present in the workspace. Check its context with the user when uncertain.

## Current motion direction

- The S-curve approach was removed in favor of AVR446. Get AVR446 working correctly first; explore adding jerk to the calculation afterward.
- Do not treat older S-curve discussions or comments as the current motion design.
- Use the 32-bit Timer2/Timer3 combination with a variable period for step timing, not a fixed-period Timer1.
- Timer4 is used as a one-shot timer to end the step pulse, nominally after 10 microseconds.
- Keep axis interfaces and data aligned with the X/Y/Z/A indexes.
- Inspect the current code and tests before describing what is complete; do not assume hardware or build validation has occurred.

## Existing project requirements

- Follow the project-wide requirements in `.github/copilot-instructions.md`, including the GRBL v1.1 protocol, runtime state architecture, four-axis convention, and separation of parsing, planning, and hardware control.
- Keep axis declarations centralized in `incs/globals.h`; do not reintroduce `axis.h`.
