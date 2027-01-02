# Pic32mzCNC

Basic XC32 project created with PIC32-IDE-VSCode extension.

## Project Structure

```
Pic32mzCNC/
├── srcs/
│   └── main.c       # Main application code
├── incs/            # Header files
├── objs/            # Object files (generated)
├── bins/            # Binary outputs (generated)
├── Makefile         # Build configuration
└── .vscode/
    └── tasks.json   # VS Code build tasks
```

## Build Instructions

1. **Device**: The project linker script targets the PIC32MZ2048EFH100
2. **Configure XC32 Path**: Verify `XC32_PATH` in `Makefile` matches your installation
3. **Configure DFP Path**: DFP auto-detected and configured
4. **Build**: Press `Ctrl+Shift+B` or run `make`
5. **Flash**: Run `make flash` (configure flash tool first)



## Next Steps

- Add more source files to `srcs/` directory
- Configure device-specific settings in `main.c`
- Add peripheral initialization code
- Configure bootloader or programmer for flashing

Generated: 11/24/2026, 6:59:57 AM

## Clicker2 board configuration

The GPIO and UART4 configuration is restored from commit `55bf55e`. It
configures four LEDs on RA6, RA7, RE0 and RE1. Its UART4 setup specifies
RG9 for RX and RE3 for TX; verify the PPS register values and wiring on the
target before use.

`pins.h` maps the board pins to XC32 registers.
GPIO direction, initial levels, and UART PPS routing are configured in `pins.c`.

A motion executor is implemented (`srcs/gcode/gcode_coordinator.c`). It feeds a
segment queue that a buffered Timer2/3 consumer steps out, with Timer4 as the
one-shot step-pulse terminator. The restored pin initialization must still be
checked against the actual hardware, including driver enable polarity.

Motion status as of 2027-01-01:

- Verified from Universal Gcode Sender on the bench with no motors connected:
  G0/G1 at up to 26,700 steps/s, G2/G3 arcs, G4 dwell, feed hold and resume
  (`!` / `~`), `$J` jogging, G10/G92 work offsets, and a 10-minute streamed file.
- Not yet verified: any motion with motors attached, homing (`$H`) and limit
  switches, jog cancel, G28/G30, and the flash save of settings on hardware.
- Not implemented: soft limits, probing (G38), spindle and coolant outputs,
  the E-stop input (RF4 is never read), overrides, and `$1` step idle delay.

Do not connect machinery or rely on limit protection until the test rig and
homing have been verified. The firmware does not read the E-stop input.

## UART4 receive

The RX interrupt drains completed characters from the hardware FIFO whenever
`URXDA` is set. `RIDLE` only indicates that a character is not currently being
received; it is not a message-end signal. The interrupt stores bytes in a
1024-byte ring with a usable capacity of 1023 bytes.

One foreground consumer can call `UART4_ReadByte()` for a byte from 0 to 255
(or -1 when empty), or `UART4_ReadBuffer()` for a bounded, immediate read.
`UART4_ReadAvailable()` is a snapshot, not a message length. The receiver
intercepts real-time command characters and stores other bytes, including NUL
and newline, in the ring.

`UART4_RX_ErrorsGet()` reports sticky software overflow, hardware overrun,
framing, and parity flags. `UART4_RX_ErrorsGetAndClear()` acknowledges the
reported flags. Errors are not associated with individual bytes, and the
application must decide how to recover from lost or corrupted data. The protocol
latches an alarm on a receive error, discards buffered input and requires Ctrl-X
to reset. LED1 indicates the alarm. `UART4_Write()` and `printf()` can still block
if the TX ring fills.

On Windows, with GCC, GNU Make, and an MSYS `sh.exe` on PATH, run `make test`
from the project root (or `mingw32-make test`) to build and run every host
test suite, including `motion_sim`, a full-stack simulation of the parser,
planner, coordinator, stepper and settings with simulated Timer2/3 and Timer4.
Tests are separate from the firmware build, and executables are written
under `datasheets\.copilot`. Each test prints a green PASS or red FAIL in an
ANSI-color-capable terminal.

For host-side receive tests, with GCC installed, run:

```
gcc -std=c99 -Wall -Wextra -Werror -Itests\mocks -Iincs\peripheral -Iincs tests\uart4_receive_test.c -o datasheets\.copilot\uart4_receive_test.exe
.\datasheets\.copilot\uart4_receive_test.exe
```

These mock-register tests do not replace testing back-to-back input, receiver
errors, and overrun recovery on the target.

The G-code string utilities are independent of GPIO and report line, token,
and token-count overflow rather than silently dropping input. The debounce
helper takes a caller-owned state and counter samples; it is not connected to
homing. Run their host tests with:

```
gcc -std=c99 -Wall -Wextra -Werror -Iincs\gcode tests\utils_test.c srcs\gcode\utils.c -o datasheets\.copilot\utils_test.exe
.\datasheets\.copilot\utils_test.exe
```

The UART utility queues complete messages for foreground delivery through
`UART_Tasks()`. Its write functions return `false` when a message cannot be
queued; callers must retain and retry required protocol responses. The utility
feeds the protocol used by the main loop.

```
gcc -std=c99 -Wall -Wextra -Werror -Itests\mocks -Iincs\peripheral -Iincs tests\uart_utils_test.c srcs\peripheral\uart_utils.c -o datasheets\.copilot\uart_utils_test.exe
.\datasheets\.copilot\uart_utils_test.exe
```

## Protocol and settings status

The UART4 protocol is not yet a complete GRBL or UGS implementation. Motion,
jogging, dwell, hold and resume, and homing are implemented; accessory actions
(spindle and coolant outputs) are not. Reported position is a software step
count, not a measured position, and it is only meaningful after homing.

`$A` is a project-specific diagnostic: it prints the last alarm site, machine
state, pending realtime events and fault code as `[MSG:...]` lines, followed by
the worst foreground loop time, segment-build time and minimum queue depth seen
since reset. After an alarm, send `$A` before resetting. A `fault` value of 1 is
a step-queue underrun, and 2 to 8 are the other step-interrupt faults (see the
`CNC_FAULT_*` codes in `incs/globals.h`). `$$` and `$n=value` are accepted in
Alarm, and the firmware build stamp is reported by `$I`.

Check mode validates command syntax and modal state without queuing commands,
changing position, or calculating geometry and travel limits. It cannot yet
verify that a program is physically executable. Status reports include
position and work offsets, with `$10` selecting machine or work coordinates
and `$13` selecting reporting units. Startup blocks (`$N`) remain deferred.

Step timing uses the AVR446 constant-acceleration ramp (a first-order Taylor
recurrence for the step delay) with 32-bit delays on Timer2/3. The foreground loop
turns each planner block into segments, each a list of whole step delays that ends
on a step after about 10 ms of steps; a step interval is never split. The segment
queue (5 usable slots) keeps the step interrupt fed, and Timer2/3 is given one
period per step. Jerk limiting is not part of this branch; see `.vscode/copilot.md`
for the plan.

```
gcc -std=c99 -Wall -Wextra -Werror -Itests\mocks -Iincs -Iincs\motion tests\planner_test.c srcs\motion\planner.c -o datasheets\.copilot\planner_test.exe
.\datasheets\.copilot\planner_test.exe
```

The project linker script limits application program flash to
`0x9D000000–0x9D1E7FFF`. The following two 16 KB pages are reserved as
settings slots: `0x9D1E8000–0x9D1EBFFF` and
`0x9D1EC000–0x9D1EFFFF`. The next page, `0x9D1F0000–0x9D1F3FFF`, is used by
the local MikroC uploader for its boot vector; the remaining upper flash is
reserved for the bootloader. Settings use the first page: each successful
`$n=value` erases the page, writes one flash row, and verifies its checksum and
contents. At startup, invalid or erased data results in defaults and a message.
An interrupted save can lose settings, and firmware uploads may erase them.
This flash path has not yet been verified on hardware.
XC32 can also place
explicitly addressed sections outside the normal program region; check the HEX
file for overlaps before programming.

The protocol queues complete responses and retains them for retry if the output
queue is full. A reset leaves already queued output intact so the new banner
cannot be appended to a truncated response.

```
gcc -std=c99 -Wall -Wextra -Werror -Itests\mocks -Itests -Iincs -Iincs\gcode -Iincs\motion -Iincs\peripheral tests\gcode_protocol_test.c tests\settings_nvm_mock.c srcs\gcode\gcode_parser.c srcs\motion\settings.c srcs\peripheral\uart_utils.c -o datasheets\.copilot\gcode_protocol_test.exe
.\datasheets\.copilot\gcode_protocol_test.exe
gcc -std=c99 -Wall -Wextra -Werror -Itests\mocks -Itests -Iincs -Iincs\motion -Iincs\peripheral tests\settings_test.c tests\settings_nvm_mock.c srcs\motion\settings.c -o datasheets\.copilot\settings_test.exe
.\datasheets\.copilot\settings_test.exe
```
