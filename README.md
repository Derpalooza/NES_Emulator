# NES Emulator (C)

A work-in-progress Nintendo Entertainment System (NES) emulator written in C.  
The project currently focuses on the 6502 CPU core, basic bus/memory mapping, and iNES ROM loading.

## Status

This is an early-stage emulator and is **not yet playable**.

Currently implemented:
- Basic emulator loop (`main.c`) that runs the system clock-by-clock
- Bus/device abstraction with clock/read/write callbacks
- iNES ROM loading (mapper 0 / NROM only)
- CPU initialization from the 6502 reset vector (`$FFFC/$FFFD`)
- Cycle-stepped CPU execution skeleton
- Opcode dispatch table with a partial 6502 instruction set
- CPU debug logging (PC/opcode/register/state/cycle info)

Not implemented yet:
- PPU (graphics)
- APU (audio)
- Controller input
- Mappers beyond mapper 0
- Full 6502 opcode coverage
- Interrupt handling/timing accuracy beyond current scaffold
- Frontend/rendering/audio output

## Project Structure

- `main.c` — Program entry point; loads a ROM and runs the CPU/bus loop
- `bus.c`, `bus.h` — Bus implementation, ROM loading, address routing, device registration
- `cpu.c`, `cpu.h` — CPU initialization and per-cycle execution
- `cpu_internal.c`, `cpu_internal.h` — CPU helpers (flags, register handling, addressing-mode helpers, debug output)
- `opcode.c`, `opcode.h` — Opcode handlers and opcode jump table
- `memory.c`, `memory.h` — RAM device module (work-in-progress / not fully integrated)
- `nes_memory_map.h` — NES CPU memory map constants
- `status.h` — Common status/error codes
- `Docs/` — Reference materials (6502/NES docs, diagrams, notes)
- `nes-test-roms-master/` — NES test ROM collection for development/validation

## Requirements

- A C compiler (e.g. GCC or Clang)
- A compatible iNES ROM file (`.nes`) using mapper 0

> Note: This project is under active development and may require minor source/build fixes depending on the current state of the code.

## Build (example)

From the project root:

```bash
gcc main.c bus.c cpu.c cpu_internal.c opcode.c memory.c -o nes_emu
```

If your toolchain/build setup differs, compile all `.c` source files in the repository root together.

## Run

```bash
./nes_emu path/to/rom.nes
```

Example (Windows PowerShell):

```powershell
.\nes_emu.exe .\path\to\rom.nes
```

The emulator currently prints CPU/debug information to the console while executing cycles.

## ROM Support / Limitations

- ROM format: iNES
- Supported mapper: **Mapper 0 (NROM)** only
- Supported PRG-ROM size: **1 or 2 x 16KB banks**
  - 1-bank ROMs are mirrored into the upper PRG-ROM bank
- Unsupported mappers/ROM layouts will fail to load

## Development Notes

- The CPU is driven by the bus clock (`bus_execute_clock_cycle()`), which calls registered device clock handlers.
- Opcode execution is implemented as a state machine to model cycle-by-cycle behavior.
- Many opcodes are still unimplemented (`NULL` entries in the opcode table).
- The codebase includes both bus-side memory routing and a separate RAM module (`memory.c`), indicating ongoing refactoring.

## Roadmap (suggested)

- [ ] Complete 6502 instruction set coverage
- [ ] Stabilize bus/RAM architecture
- [ ] Add interrupt support (NMI/IRQ/BRK behavior)
- [ ] Implement PPU
- [ ] Implement APU
- [ ] Add controller input
- [ ] Add a simple frontend (window/rendering/audio)
- [ ] Add automated test ROM execution/log comparison

## References

See the `Docs/` folder for local reference material, including:
- 6502/NES documentation PDFs and text files
- Memory/opcode diagrams
- A 6502 programming manual reference link (`Docs/Resources.txt`)
