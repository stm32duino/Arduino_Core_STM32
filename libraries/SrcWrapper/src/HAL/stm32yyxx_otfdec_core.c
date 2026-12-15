/* HAL raised several warnings, ignore them */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"

#ifdef STM32G5xx
  #include "stm32g5xx_otfdec_core.c"
#endif
#pragma GCC diagnostic pop
