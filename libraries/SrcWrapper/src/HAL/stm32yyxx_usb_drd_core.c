/* HAL raised several warnings, ignore them */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"

#ifdef STM32C5xx
  #include "stm32c5xx_usb_drd_core.c"
#elif STM32G5xx
  #include "stm32g5xx_usb_drd_core.c"
#endif
#pragma GCC diagnostic pop
