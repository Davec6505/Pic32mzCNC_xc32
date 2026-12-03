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

1. **Configure Device**: Edit `Makefile` and set `DEVICE` to your target PIC32 device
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

## UART4 receive

The RX interrupt drains completed characters from the hardware FIFO whenever
`URXDA` is set. `RIDLE` only indicates that a character is not currently being
received; it is not a message-end signal. The interrupt stores bytes in a
128-byte ring with a usable capacity of 127 bytes.

One foreground consumer can call `UART4_ReadByte()` for a byte from 0 to 255
(or -1 when empty), or `UART4_ReadBuffer()` for a bounded, immediate read.
`UART4_ReadAvailable()` is a snapshot, not a message length. The receiver
preserves raw bytes including NUL, newline, and real-time command characters;
application code must interpret them.

`UART4_RX_ErrorsGet()` reports sticky software overflow, hardware overrun,
framing, and parity flags. `UART4_RX_ErrorsGetAndClear()` acknowledges the
reported flags. Errors are not associated with individual bytes, and the
application must decide how to recover from lost or corrupted data. The example
main loop lights LED2 on any receive error and echoes bytes using the
non-blocking `UART4_TryWriteByte()`. This echo is a transport demonstration, not
a GRBL parser. `UART4_Write()` and `printf()` can still block if the TX ring
fills.

For host-side receive tests, with GCC installed, run:

```
gcc -std=c99 -Wall -Wextra -Werror -Itests\mocks -Iincs\peripheral -Iincs tests\uart4_receive_test.c -o uart4_receive_test.exe
.\uart4_receive_test.exe
```

These mock-register tests do not replace testing back-to-back input, receiver
errors, and overrun recovery on the target.
