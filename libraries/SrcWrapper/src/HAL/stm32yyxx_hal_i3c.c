/* HAL raised several warnings, ignore them */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"

#ifdef STM32C5xx
  #include "stm32c5xx_hal_i3c.c"
#elif STM32G5xx
  #include "stm32g5xx_hal_i3c.c"
#elif STM32H5xx
  #include "stm32h5xx_hal_i3c.c"
#elif STM32U3xx
  #include "stm32u3xx_hal_i3c.c"
#endif
#pragma GCC diagnostic pop
