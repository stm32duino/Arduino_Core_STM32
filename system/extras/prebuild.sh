#!/bin/sh -

BUILD_PATH="$1"
BUILD_SOURCE_PATH="$2"
BOARD_PLATFORM_PATH="$3"
BUILD_USB="$4"
BUILD_VIRTIO="$5"
VARIANT_LDSCRIPT="$6"
VECTOR_ADDRESS="$7"
BUILD_SERIES="$8"

# Create sketch dir if not exists
if [ ! -f "$BUILD_PATH/sketch" ]; then
  mkdir -p "$BUILD_PATH/sketch"
fi

# Refresh the build copy even when the sketch script was removed.
if [ -f "$BUILD_SOURCE_PATH/ldscript.ld" ]; then
  echo "Using sketch linker script: $BUILD_SOURCE_PATH/ldscript.ld"
  cp -f "$BUILD_SOURCE_PATH/ldscript.ld" "$BUILD_PATH/ldscript.ld" || exit 1

  # Check the vector address against the board offset used for startup and
  # binary uploads. The STM32MP1 boots from RAM with a separate vector region.
  case "$BUILD_SERIES" in
    STM32C5xx) vector_section=.vectors ;;
    STM32WB0x | STM32WL3x) vector_section=.intvec ;;
    STM32MP1xx) vector_section= ;;
    *) vector_section=.isr_vector ;;
  esac
  if [ -n "$vector_section" ]; then
    printf '\nASSERT(ADDR(%s) == %s, "Check ldscript.ld and build.flash_offset: vector address mismatch")\n' \
      "$vector_section" "$VECTOR_ADDRESS" >>"$BUILD_PATH/ldscript.ld" || exit 1
  fi
else
  cp -f "$VARIANT_LDSCRIPT" "$BUILD_PATH/ldscript.ld" || exit 1
fi

# Create empty build.opt or clear it if build_opt.h does not exists in the original sketch dir
if [ ! -f "$BUILD_SOURCE_PATH/build_opt.h" ]; then
  true >"$BUILD_PATH/sketch/build.opt"
else
  # Else copy the build_opt.h as build.opt
  # Workaround to the header file preprocessing done by arduino-cli
  # See https://github.com/arduino/arduino-cli/issues/1338
  cp -f "$BUILD_SOURCE_PATH/build_opt.h" "$BUILD_PATH/sketch/build.opt"
fi
# On Windows, need to protect '\' in path
UNAME_OS="$(uname -s)"
case "${UNAME_OS}" in
  Windows*)
    prefix=$(printf '%s' "$BOARD_PLATFORM_PATH" | sed 's/\\/\\\\/g')
    ;;
  *)
    prefix=${BOARD_PLATFORM_PATH}
    ;;
esac
# Then append -fmacro-prefix-map option to change __FILE__ absolute path of
# the board platform folder to a relative path by using '.'.
# (i.e. the folder containing boards.txt)
printf '\n-fmacro-prefix-map="%s"=.' "${prefix}" >>"$BUILD_PATH/sketch/build.opt"

# Force include of SrcWrapper library
echo "#include <SrcWrapper.h>" >"$BUILD_PATH/sketch/requiredLibraries.cpp"
# Force include of USBDevice library if required
if [ -n "${BUILD_USB#*=}" ]; then
  echo "#include <USBDevice.h>" >>"$BUILD_PATH/sketch/requiredLibraries.cpp"
fi
# Force include of VirtIO library if required
if [ -n "${BUILD_VIRTIO#*=}" ]; then
  echo "#include <VirtIO.h>" >>"$BUILD_PATH/sketch/requiredLibraries.cpp"
fi
