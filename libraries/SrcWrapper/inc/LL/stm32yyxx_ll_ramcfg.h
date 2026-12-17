#ifndef _STM32YYXX_LL_RAMCFG_H_
#define _STM32YYXX_LL_RAMCFG_H_
/* LL raised several warnings, ignore them */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"
#ifdef __cplusplus
  #pragma GCC diagnostic ignored "-Wregister"
#endif

#ifdef STM32C5xx
  #include "stm32c5xx_ll_ramcfg.h"
#elif STM32G5xx
  #include "stm32g5xx_ll_ramcfg.h"
#endif
#pragma GCC diagnostic pop
#endif /* _STM32YYXX_LL_RAMCFG_H_ */
