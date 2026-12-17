/* HAL raised several warnings, ignore them */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"

#ifdef STM32C5xx
  #include "stm32_utils_i2c.c"
#elif STM32G5xx
  #include "stm32_utils_i2c.c"
#endif
#pragma GCC diagnostic pop
