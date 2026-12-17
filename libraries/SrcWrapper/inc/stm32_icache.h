/**
  ******************************************************************************
  * @file    stm32_icache.h
  * @brief   Instruction cache (ICACHE) management for HAL v1 and HAL v2
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026, STMicroelectronics
  * All rights reserved.
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef _STM32_ICACHE_H_
#define _STM32_ICACHE_H_

#include "stm32_def.h"
#include <stdbool.h>

#if defined(ICACHE) && !defined(HAL_ICACHE_MODULE_DISABLED)
  #include "stm32yyxx_ll_icache.h"
  #if defined(USE_HALV2_DRIVER)
    #define ICACHE_LL_INSTANCE ICACHE
  #else
    /* HAL v1 LL ICACHE functions have no instance parameter */
    #define ICACHE_LL_INSTANCE
  #endif
#endif /* ICACHE && !HAL_ICACHE_MODULE_DISABLED */

#ifdef __cplusplus
extern "C" {
#endif

/**
  * @brief Configure the instruction cache in 1-way mode and enable it.
  * @note  The cache must be disabled. No-op if there is no ICACHE or if
  *        HAL_ICACHE_MODULE_DISABLED is defined.
  */
static inline void icache_enable(void)
{
#if defined(ICACHE) && !defined(HAL_ICACHE_MODULE_DISABLED)
#if defined(USE_HALV2_DRIVER)
  LL_ICACHE_SetMode(ICACHE, LL_ICACHE_1WAY);
#else
  LL_ICACHE_SetMode(LL_ICACHE_1WAY);
#endif
  LL_ICACHE_Enable(ICACHE_LL_INSTANCE);
#endif
}

/**
  * @brief Disable the instruction cache, for example prior to an internal
  *        cacheable memory update.
  * @return true if the instruction cache was enabled, false otherwise. To be
  *         given to icache_restore().
  */
static inline bool icache_disable(void)
{
  bool icache_enabled = false;
#if defined(ICACHE) && !defined(HAL_ICACHE_MODULE_DISABLED)
  icache_enabled = (LL_ICACHE_IsEnabled(ICACHE_LL_INSTANCE) != 0U);
  if (icache_enabled) {
    LL_ICACHE_Disable(ICACHE_LL_INSTANCE);
    while (LL_ICACHE_IsEnabled(ICACHE_LL_INSTANCE) != 0U);
  }
#endif
  return icache_enabled;
}

/**
  * @brief Re-enable the instruction cache if it was enabled.
  * @param icache_enabled Value returned by icache_disable().
  */
static inline void icache_restore(bool icache_enabled)
{
#if defined(ICACHE) && !defined(HAL_ICACHE_MODULE_DISABLED)
  if (icache_enabled) {
    LL_ICACHE_Enable(ICACHE_LL_INSTANCE);
  }
#else
  (void)icache_enabled;
#endif
}

#ifdef __cplusplus
}
#endif

#endif /* _STM32_ICACHE_H_ */
