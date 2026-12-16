# NES Emulator (C)

This is an emulator for the Nintendo Entertainment System (NES) written in C. This is a project I undertook
in order to dip my toes in emulation.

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

## Requirements

- [CMake](https://cmake.org/) 3.16 or newer
- A console C toolchain: GCC/MinGW-w64 or Clang, plus its `make` (MinGW Makefiles) or Ninja generator
- A compatible iNES ROM file (`.nes`) using mapper 0

> Note: This project is under active development and may require minor source/build fixes depending on the current state of the code.

## Build

The project uses CMake and has been verified on Windows with TDM-GCC 9.2.0 and CMake 3.16. All generated files live in `build/`.

### Configure

From the project root, using MinGW Makefiles:

```powershell
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
```

Or, if you have Ninja installed:

```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
```

If the generator is omitted, CMake picks a default for your environment. Set `-DCMAKE_BUILD_TYPE=Debug` for a debug build (symbols, no optimization).

### Build

```powershell
cmake --build build
```

The executable is written to `build\nes.exe` (on Windows) or `build/nes` on other platforms.

## Run

```powershell
.\build\nes.exe path\to\rom.nes
```

On other platforms:

```bash
./build/nes path/to/rom.nes
```

The path to the ROM is resolved relative to the current working directory, so an absolute path is the simplest option when running from `build/`.

The emulator currently prints CPU/debug information to the console while executing cycles.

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
