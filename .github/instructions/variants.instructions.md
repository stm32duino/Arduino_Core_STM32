---
description: 'Rules for STM32 variant, board and system clock changes in Arduino_Core_STM32'
applyTo: 'variants/**,boards.txt'
---

# Variants and boards

Full guide: `docs/development/Add-a-new-variant/` (overview, generic variant, dedicated board).
The `board-variant-stm32duino` skill of stm32duino/agent-skills automates it.

- Generated files, never edit by hand: `PinNamesVar.h`, `PeripheralPins.c`, `variant_generic.h`,
  `variant_generic.cpp`, `boards_entry.txt` (from `CI/update/stm32variant.py`) and `CMakeLists.txt`.
  Only `generic_clock.c` (`SystemClock_Config()` body) and the added `ldscript.ld` are edited in a
  generic variant.
- `ldscript.ld` `MEMORY`: main RAM `LENGTH = LD_MAX_DATA_SIZE`, FLASH
  `ORIGIN = 0x8000000 + LD_FLASH_OFFSET, LENGTH = LD_MAX_SIZE - LD_FLASH_OFFSET`.
- `SystemClock_Config()` is `WEAK void SystemClock_Config(void)`, uses `{}` (not `{0}`) for HAL
  structure initializers and keeps the `Error_Handler()` checks. Generic variants use internal
  oscillators only (no HSE, no LSE). LPUART kernel clock from HSI (9600 baud), USB exactly 48 MHz.
- A board whose HSE differs from the series default defines `HSE_VALUE` (Hz) inside `#ifndef` in its
  `variant_<BOARD>.h`.
- Dedicated board files live in the generic MCU folder: `variant_<BOARD>.h`, `variant_<BOARD>.cpp`
  guarded by `#if defined(ARDUINO_<BOARD>)` (same guard for `PeripheralPins_<BOARD>.c`, enabled with
  `build.peripheral_pins=-DCUSTOM_PERIPHERAL_PINS`). Keep `digitalPin[]`, the `P<x><n>` numbers,
  `analogInputPin[]`, `NUM_DIGITAL_PINS` and `NUM_ANALOG_INPUTS` consistent; board defines go inside
  `#ifndef`.
- `boards.txt`: entries in alphabetical order inside their menu; generic entries copied from
  `boards_entry.txt` with sizes and `build.product_line` checked against the datasheet; optional
  `# Docs: url=` / `notes=` metadata above the board option.
- After changing boards or variant sources, run from the repository root:
  `python3 cmake/scripts/cmake_updater_hook.py`, `python3 docs/hooks/supported_boards.py`, and for
  generic boards `python3 CI/build/generic_boards_to_skip.py`. Do not edit their outputs by hand.
- Build every new board ID with arduino-cli (`CI/build/examples/BareMinimum`) and check that no
  `SystemClock_Config() is empty` warning remains.
