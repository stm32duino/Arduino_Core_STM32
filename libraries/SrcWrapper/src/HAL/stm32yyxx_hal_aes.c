/* HAL raised several warnings, ignore them */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"

#ifdef STM32C5xx
  #include "stm32c5xx_hal_aes.c"
#elif STM32G5xx
  #include "stm32g5xx_hal_aes.c"
#endif
#pragma GCC diagnostic pop
