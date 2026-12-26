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
- Configurable logging via `NES_LOG` and `-v` verbosity control
- CMake/Unity unit test setup with one executable per test module

Not implemented yet:
- PPU (graphics)
- APU (audio)
- Controller input
- Mappers beyond mapper 0
- Full 6502 opcode coverage
- Interrupt handling/timing accuracy beyond current scaffold
- Frontend/rendering/audio output
- Comprehensive unit test coverage
- SDL integration Plan

## Requirements

- [CMake](https://cmake.org/) 3.16 or newer
- A console C toolchain: GCC/MinGW-w64 or Clang, plus its `make` (MinGW Makefiles)
- A compatible iNES ROM file (`.nes`) using mapper 0
- For tests: Unity's `unity.c`, `unity.h`, and `unity_internals.h` under `test/unity/`

> Note: This project is under active development and may require minor source/build fixes depending on the current state of the code.

## Build

Run all commands from the project root unless noted.

### Main application

Configure an app-only build with tests disabled:
```powershell
cmake -S . -B build -G "MinGW Makefiles" -DNES_BUILD_TESTS=OFF
cmake --build build --target nes
```

To run the emulator:
```powershell
.\build\nes.exe -v 4 path\to\rom.nes
```

`-v` sets the log verbosity: `0` = no logs, `1` = errors, `2` = warnings, `3` = info, `4` = debug (default `4`).

### Unit tests

Configure a separate test build with tests enabled:
```powershell
cmake -S . -B build-tests -G "MinGW Makefiles" -DNES_BUILD_TESTS=ON
```

Build all test executables without building `nes.exe`:
```powershell
cmake --build build-tests --target unit_tests
```

Each `test/*_test.c` file is built as a separate executable under `build-tests/test/`. Each test file provides its own Unity `main()`, `setUp()`, and `tearDown()`.

Run all tests from inside the test build directory:
```powershell
Set-Location build-tests
ctest --output-on-failure
Set-Location ..
```

Run a single test:
```powershell
Set-Location build-tests
ctest -R <test_name> --output-on-failure
Set-Location ..
```

Or run a test executable directly:
```powershell
.\build-tests\test\<test_name>.exe
```

`ctest` must be run from inside `build-tests/` because the project targets CMake 3.16, which predates `ctest --test-dir`.

To build only the main app in a test-enabled build directory:
```powershell
cmake --build build-tests --target nes
```

To build both the app and all tests:
```powershell
cmake --build build-tests
```

`NES_BUILD_TESTS` defaults to `ON`. Use `-DNES_BUILD_TESTS=OFF` for app-only configuration that does not require the Unity files.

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
