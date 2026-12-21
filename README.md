# NES Emulator (C)

This is an emulator for the Nintendo Entertainment System (NES) written in C. This is a project I undertook
in order to dip my toes in emulation and as a software architecture exercise.

## Status

This is an early-stage emulator and is **not yet playable**.

Currently implemented:
- Basic emulator loop (`src/main.c`) that runs the system clock-by-clock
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
- Proper logging mechanism
- Unit Test Support
- SDL integration Plan

## Requirements

- [CMake](https://cmake.org/) 3.16 or newer
- A console C toolchain: GCC/MinGW-w64 or Clang, plus its `make` (MinGW Makefiles)
- A compatible iNES ROM file (`.nes`) using mapper 0

> Note: This project is under active development and may require minor source/build fixes depending on the current state of the code.

## Build

The source can be built as follows:
```powershell
cd [project_root]
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
```

To run the emulator:
```powershell
.\build\nes.exe [-v <0-4>] path\to\rom.nes
```

`-v` sets the log verbosity: `0` = no logs, `1` = errors, `2` = warnings, `3` = info, `4` = debug (default `4`).

## ROM Support / Limitations

- ROM format: iNES
- Supported mapper: **Mapper 0 (NROM)** only
- Supported PRG-ROM size: **1 or 2 x 16KB banks**
  - 1-bank ROMs are mirrored into the upper PRG-ROM bank
- Unsupported mappers/ROM layouts will fail to load

## References

See the `Docs/` folder for local reference material, including:
- 6502/NES documentation PDFs and text files
- Memory/opcode diagrams
- A 6502 programming manual reference link (`Docs/Resources.txt`)
