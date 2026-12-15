#ifndef _STM32YYXX_UTILS_FDCAN_H_
#define _STM32YYXX_UTILS_FDCAN_H_
/* LL raised several warnings, ignore them */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"
#ifdef __cplusplus
  #pragma GCC diagnostic ignored "-Wregister"
#endif

#ifdef STM32C5xx
  #include "stm32_utils_fdcan.h"
#elif STM32G5xx
  #include "stm32_utils_fdcan.h"
#endif
#pragma GCC diagnostic pop
#endif /* _STM32YYXX_UTILS_FDCAN_H_ */
