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

The Clicker2 mapping uses UART2 TX on RE8 and RX on RE9. The original
output-compare mapping is OC5/RD4 (X), OC2/RD5 (Y), OC7/RF0 (Z),
OC3/RF1 (A), OC6/RG1 and OC8/RE3. Only X/Y/Z/A are motion axes.
Their active-low enable pins start disabled.

`pins.h` maps the board pins to XC32 registers using the original pin names.
GPIO direction, initial levels, and PPS routing are configured in `pins.c`.

The direct executor connects G0/G1 commands to output-compare interrupts for
up to two simultaneous axes, without a motion planner queue. Feed hold and
resume are implemented. The output-compare channels start stopped; Timer1
remains fixed at 10 microseconds. This path has only been tested using host
register mocks, not motors or a PIC32. Do not connect machinery or rely on
limit protection: board wiring, STEP/DIR waveforms, enable polarity and timing
must first be verified on hardware.

The output-compare timers use a 1:64 prescaler. At 50 MHz this is a
1.28 microsecond tick, and a 16-bit timer spans about 83.89 milliseconds.
The original timer register value selected 1:8, despite conflicting comments
in the old source. Timer and pulse timing must be checked on the hardware.
The master now runs in continuous output-compare mode and changes its timer
period while running; follower axes still use single pulses. The master pulse
crosses timer rollover, so its high time varies with speed rather than being
fixed at `$0`. Inverted STEP pulses remain unsupported. The PIC32 timer manual
cautions about updating the period while the timer is enabled; this arrangement
and its timing guards have not been verified on hardware.

## UART2 receive

The RX interrupt drains completed characters from the hardware FIFO whenever
`URXDA` is set. `RIDLE` only indicates that a character is not currently being
received; it is not a message-end signal. The interrupt stores bytes in a
1024-byte ring with a usable capacity of 1023 bytes.

One foreground consumer can call `UART2_ReadByte()` for a byte from 0 to 255
(or -1 when empty), or `UART2_ReadBuffer()` for a bounded, immediate read.
`UART2_ReadAvailable()` is a snapshot, not a message length. The receiver
preserves raw bytes including NUL, newline, and real-time command characters;
application code must interpret them.

`UART2_RX_ErrorsGet()` reports sticky software overflow, hardware overrun,
framing, and parity flags. `UART2_RX_ErrorsGetAndClear()` acknowledges the
reported flags. Errors are not associated with individual bytes, and the
application must decide how to recover from lost or corrupted data. The protocol
latches an alarm on a receive error, discards buffered input and requires Ctrl-X
to reset. LED1 indicates the alarm. `UART2_Write()` and `printf()` can still block
if the TX ring fills.

On Windows, with GCC, GNU Make, and an MSYS `sh.exe` on PATH, run `make test`
from the project root (or `mingw32-make test`) to build and run all six host
tests. Tests are separate from the firmware build, and executables are written
under `datasheets\.copilot`. Each test prints a green PASS or red FAIL in an
ANSI-color-capable terminal.

For host-side receive tests, with GCC installed, run:

```
gcc -std=c99 -Wall -Wextra -Werror -Itests\mocks -Iincs\peripheral -Iincs tests\uart2_receive_test.c -o datasheets\.copilot\uart2_receive_test.exe
.\datasheets\.copilot\uart2_receive_test.exe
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

The UART2 protocol is not yet a complete GRBL or UGS implementation. G0/G1
motion is accepted by the direct executor before it finishes executing; `ok`
does not mean the motors have stopped. The executor rejects arcs, homing,
jogging, dwell and accessory actions, moves involving more than two axes,
inverted STEP pulses, and motion with hard or soft limits enabled. It also
rejects timing values outside the output-compare timer range. Reported
position is a software step count, not a measured or homed position.

Check mode validates command syntax and modal state without queuing commands,
changing position, or calculating geometry and travel limits. It cannot yet
verify that a program is physically executable. Status reports include
position and work offsets, with `$10` selecting machine or work coordinates
and `$13` selecting reporting units. Startup blocks (`$N`) remain deferred.

The output-compare ramp and interpolation have host tests, but hardware pulse
timing and actual motor motion have not been verified. There is no look-ahead
or planner queue in the direct execution path.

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
