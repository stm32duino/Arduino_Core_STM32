# Linker script

The linker script defines where the firmware is placed in flash and RAM. This page explains which script the core uses, which board properties control it, and how to change the memory layout, for example to place an application after a custom bootloader.

To write the linker script of a new variant, see the [generic variant guide](../development/Add-a-new-variant/generic-variant.md#5-add-the-default-linker-script).

## Scripts used for a build

Two scripts are passed to the linker by `recipe.c.combine.pattern` in [`platform.txt`](https://github.com/stm32duino/Arduino_Core_STM32/blob/main/platform.txt):

```text
"-Wl,--default-script={build.variant.path}/{build.ldscript}" "-Wl,--script={build.system.path}/ldscript.ld"
```

| Script | Role |
| --- | --- |
| `variants/<series>/<variant>/ldscript.ld` | Main script: memory regions, sections, heap and stack sizes. |
| `system/ldscript.ld` | Common to all boards. Adds the `.noinit` section after `.bss`, for variables that keep their value across a reset. |

`build.ldscript` is `ldscript.ld` by default. A board that shares a variant folder but needs another layout sets it to another file of that folder in `boards.txt`:

```text
GenH7.menu.pnum.DAISY_SEED.build.ldscript=DAISY_SEED.ld
```

> [!IMPORTANT]
> The script is always searched in the variant folder. An `ldscript.ld` file in the sketch folder is ignored, without any warning. Linker options in [`build_opt.h`](Customize-build-options-using-build_opt.h.md) are ignored too: with the Arduino IDE and Arduino CLI, this file is only used to compile, not to link.

## Memory layout properties

The board properties are given to the script as linker symbols:

| Board property | Linker symbol | Meaning |
| --- | --- | --- |
| `build.flash_offset` | `LD_FLASH_OFFSET` | Offset of the firmware from the start of the flash. `0x0` without bootloader. |
| `upload.maximum_size` | `LD_MAX_SIZE` | Flash size, counted from the start of the flash. It **includes** the offset. |
| `upload.maximum_data_size` | `LD_MAX_DATA_SIZE` | RAM size. |

The variant script uses them in its `MEMORY` block:

```text
MEMORY
{
  RAM    (xrw)    : ORIGIN = 0x20000000,   LENGTH = LD_MAX_DATA_SIZE
  FLASH    (rx)    : ORIGIN = 0x8000000 + LD_FLASH_OFFSET, LENGTH = LD_MAX_SIZE - LD_FLASH_OFFSET
}
```

> [!WARNING]
> Some variant scripts have fixed values instead of these symbols. For those, `build.flash_offset` does not move the firmware, and the build does not fail. Check the `MEMORY` block of your variant first, then [check the result](#check-the-result).

### What depends on the flash offset

`build.flash_offset` is not only used by the linker script. These must all agree:

| Item | Source |
| --- | --- |
| Link address | `LD_FLASH_OFFSET` in the linker script. |
| Vector table address (`SCB->VTOR`) | `VECT_TAB_OFFSET`, defined from `build.flash_offset` at compile time. STM32C5 uses the address of the linked vector table instead. |
| Upload address with STM32CubeProgrammer | `upload.address` + `build.flash_offset`, because a `.bin` file has no address. |
| Upload address with OpenOCD or Black Magic Probe | The `.elf` file, so the linker script. |

A script with a hard-coded flash address and a `build.flash_offset` left at `0x0` therefore builds without error, but the interrupts use the vector table at the start of the flash, and STM32CubeProgrammer writes the application over the bootloader. Always change the offset with `build.flash_offset`.

The STM32F0 has no `VTOR` register. Setting the offset is not enough: the vector table must also be copied to the start of the RAM, and the RAM remapped at address 0.

## Place an application after a bootloader

The examples use a bootloader of `0x5600` bytes. The offset must be a multiple of the flash erase size, and must respect the vector table alignment of the core: the size of the table rounded up to a power of two.

### Arduino IDE

Add a menu to the board with a `boards.local.txt` file, next to the `boards.txt` file of the installed core. This example is for the *Generic STM32L0 series* board:

```text
menu.flash_layout=Flash layout
GenL0.menu.flash_layout.full=Full flash
GenL0.menu.flash_layout.app=Application at 0x08005600
GenL0.menu.flash_layout.app.build.flash_offset=0x5600
```

Restart the IDE and select **Tools > Flash layout**. The link address, the vector table and the upload address are all updated.

This file is in the folder of the installed core version: keep a copy with your project, and install it again after a core update. To distribute the configuration, create a [custom board package](Custom-board-based-on-a-core.md) instead.

### Arduino CLI

Override the property for both the compilation and the upload:

```console
arduino-cli compile --fqbn <fqbn> --build-property build.flash_offset=0x5600 <sketch-directory>
arduino-cli upload --fqbn <fqbn> -p <port> --upload-property build.flash_offset=0x5600 <sketch-directory>
```

Without `--upload-property`, STM32CubeProgrammer writes the application at the start of the flash.

### Bootloader sketch

A bootloader keeps an offset of `0x0`. Reduce `upload.maximum_size` to its reserved size, so the link fails if it becomes too large:

```console
arduino-cli compile --fqbn <fqbn> --build-property upload.maximum_size=22016 <sketch-directory>
```

Do not reduce `upload.maximum_size` for the application: the offset is already subtracted by the linker script.

## Use a linker script from the sketch folder

A different script is only needed when the properties above are not enough, for example to add a memory region or a section.

With Arduino CLI, add a second `--default-script` option. The last one is used:

```console
arduino-cli compile --fqbn <fqbn> \
  --build-property 'compiler.c.elf.extra_flags="-Wl,--default-script={build.source.path}/ldscript.ld"' \
  <sketch-directory>
```

The Arduino IDE has no setting for this in the sketch folder. The same property can be set in a `platform.local.txt` file next to `platform.txt`, but it then applies to every sketch, and those without an `ldscript.ld` file no longer link. In a board menu, as above, it is only used when the option is selected:

```text
GenL0.menu.flash_layout.custom=Linker script of the sketch
GenL0.menu.flash_layout.custom.build.flash_offset=0x5600
GenL0.menu.flash_layout.custom.compiler.c.elf.extra_flags="-Wl,--default-script={build.source.path}/ldscript.ld"
```

In both cases, also set `build.flash_offset` if the script places the firmware after a bootloader: see [What depends on the flash offset](#what-depends-on-the-flash-offset).

### Requirements for a custom script

Start from a copy of the script of your variant, and keep:

- The `LD_FLASH_OFFSET`, `LD_MAX_SIZE` and `LD_MAX_DATA_SIZE` symbols in the `MEMORY` block.
- The vector table section first in flash: `.isr_vector`, or `.vectors` for the STM32C5.
- The `.bss` output section: `system/ldscript.ld` inserts `.noinit` after it.
- The symbols used by the startup code and by `_sbrk()`: `_estack`, `_sidata`, `_sdata`, `_edata`, `_sbss`, `_ebss`, `_end` and `_Min_Stack_Size`. The STM32C5 scripts use other names, such as `HEAP_SIZE`, `STACK_SIZE` and `end`.

The size printed at the end of the build only counts `.text`, `.rodata`, `.data`, `.bss` and `.noinit`. Other sections are not included.

The [EEPROM library](../libraries/built-in/EEPROM-library.md) emulates an EEPROM in flash on MCUs without data EEPROM. The linker script does not reserve the flash it uses: do not place code there.

## Check the result

Read the section addresses of the `.elf` file with the toolchain of the core. The build folder is shown by the verbose output:

```console
arm-none-eabi-readelf -SW <build-path>/<sketch>.ino.elf
```

The vector table must be at the expected address, here `0x08005600`:

```text
[ 1] .isr_vector       PROGBITS        08005600 000600 0000c0 00   A  0   0  1
```

The `<sketch>.ino.map` file, in the same folder, lists the memory regions and the address of every symbol.

## Other build systems

- **PlatformIO**: `board_build.flash_offset` sets the offset for the linker script and the vector table. `board_build.arduino.ldscript` selects another file of the variant folder. `board_build.ldscript` sets the path of a custom script, but it replaces both scripts: `system/ldscript.ld` is not used, so add a `.noinit` section if the sketch needs it.
- **CMake**: the script and the three symbols are defined for each board in `cmake/boards_db.cmake`, generated from `boards.txt`.

## Troubleshooting

| Symptom | Cause |
| --- | --- |
| ``region `FLASH' overflowed`` | The firmware is larger than `upload.maximum_size - build.flash_offset`. |
| The changes of `ldscript.ld` have no effect | The file is in the sketch folder, or the board uses another `build.ldscript`. Look for `--default-script` in the verbose output. |
| The application starts, then stops at the first interrupt | `SCB->VTOR` does not match the link address. Check `build.flash_offset` and the `MEMORY` block. |
| The bootloader is erased by the upload | `build.flash_offset` was not set for the upload. |
