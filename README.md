# embedded-firmware

Firmware code for the embedded systems learning track. Lesson write-ups,
progress tracking, and mentor notes live separately in
[`knowladge/embedded/`](../knowladge/embedded/) — this repo is code only.

Target board: STM32 Nucleo-F446RE (Cortex-M4F). Final integration project
(what this firmware actually becomes) is undecided until the T26-T27
checkpoint — see `knowladge/embedded/embedded_plan.md`.

## Status

- **T1 (toolchain + CI skeleton):** in progress. No vector table, no reset
  handler, no linker script yet — `src/main.c` only proves the
  cross-compiler and CMake wiring work. Flashing/verifying on real hardware
  is blocked on a USB cable for the board.

## Building

Host-side unit tests (no hardware/toolchain needed):
```
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
```

Cross-compiled firmware (needs `arm-none-eabi-gcc`):
```
cmake -S . -B build-fw -G Ninja -DCMAKE_TOOLCHAIN_FILE=cmake/arm-none-eabi.cmake
cmake --build build-fw
```

## Layout

```
cmake/arm-none-eabi.cmake   cross-compilation toolchain file
src/                        firmware source (cross-compiled)
tests/                      host-side unit tests (native compiler, no hardware)
.gitea/workflows/ci.yaml    CI: builds both targets, runs host tests
```
