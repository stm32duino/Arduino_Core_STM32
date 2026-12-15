/*
 *******************************************************************************
 * Copyright (c) 2016-2021, STMicroelectronics
 * All rights reserved.
 *
 * This software component is licensed by ST under BSD 3-Clause license,
 * the "License"; You may not use this file except in compliance with the
 * License. You may obtain a copy of the License at:
 *                        opensource.org/licenses/BSD-3-Clause
 *
 *******************************************************************************
 */
#include "backup.h"
#include "clock.h"
#include "lock_resource.h"
#include "otp.h"
#include "stm32yyxx_ll_cortex.h"
#include "stm32yyxx_ll_rcc.h"

#ifdef __cplusplus
extern "C" {
#endif

uint32_t getCurrentMicros(void)
{
  // Read the millisecond tick twice around the SysTick counter reading to
  // detect a tick rollover between them, then add the elapsed fraction of the current tick
  uint32_t m0 = HAL_GetTick();
  __IO uint32_t u0 = SysTick->VAL;
  uint32_t m1 = HAL_GetTick();
  __IO uint32_t u1 = SysTick->VAL;
  const uint32_t tms = SysTick->LOAD + 1;

  if (m1 != m0) {
    return (m1 * 1000 + ((tms - u1) * 1000) / tms);
  } else {
    return (m0 * 1000 + ((tms - u0) * 1000) / tms);
  }
}

uint32_t getCurrentMillis(void)
{
  return HAL_GetTick();
}

/**
  * @brief Default OS SysTick hook, does nothing
  */
void noOsSystickHandler()
{

}

/**
  * @brief Hook called from SysTick_Handler(), aliased to noOsSystickHandler()
  *        unless an OS overrides it
  */
void osSystickHandler() __attribute__((weak, alias("noOsSystickHandler")));

/**
  * @brief SysTick interrupt handler: increment the HAL tick and call the OS hook
  */
void SysTick_Handler(void)
{
  HAL_IncTick();
#if defined(USE_HALV2_DRIVER)
  HAL_CORTEX_SYSTICK_IRQHandler();
#else
  HAL_SYSTICK_IRQHandler();
#endif
  osSystickHandler();
}

void enableClock(sourceClock_t source)
{
#if defined(USE_HALV2_DRIVER)
  hal_status_t status;
  enableBackupDomain();
  switch (source) {
    case LSI_CLOCK:
      status = HAL_RCC_LSI_Enable();
      break;
    case HSI_CLOCK:
#if defined(LL_RCC_HSIK_DIV_1)
      /* Compute divider should be done ? */
      status = HAL_RCC_HSIK_Enable(HAL_RCC_HSIK_DIV1);
#else
      /* Keep the current divider as it could clock the system */
      status = HAL_RCC_HSI_Enable((hal_rcc_hsi_div_t)LL_RCC_HSI_GetDivider());
#endif
      break;
    case LSE_CLOCK:
#if defined(LL_RCC_LSEDRIVE_LOW)
      status = HAL_RCC_LSE_Enable(HAL_RCC_LSE_ON, HAL_RCC_LSE_DRIVE_LOW);
#else
      status = HAL_RCC_LSE_Enable(HAL_RCC_LSE_ON, HAL_RCC_LSE_DRIVE_MEDIUMLOW);
#endif
      break;
    case HSE_CLOCK:
      status = HAL_RCC_HSE_Enable(HAL_RCC_HSE_ON);
      break;
    default:
      /* No valid clock to enable */
      status = HAL_ERROR;
      break;
  }
  if (status != HAL_OK) {
    Error_Handler();
  }
#else
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
#if defined(RCC_PLL_NONE)
#if defined(STM32WBAxx)
  RCC_OscInitStruct.PLL1.PLLState = RCC_PLL_NONE;
#else
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
#endif
#endif

#if defined(STM32MP1xx)
  /** Clock source selection is done by First Stage Boot Loader on Cortex A
   *  See variant.cpp for corresponding boards.
   */
  if (!IS_ENGINEERING_BOOT_MODE()) {
    return;
  }
#endif /* STM32MP1xx */

  enableBackupDomain();

  switch (source) {
    case LSI_CLOCK:
#ifdef RCC_FLAG_LSI1RDY
      __HAL_RCC_LSI1_ENABLE();
      if (__HAL_RCC_GET_FLAG(RCC_FLAG_LSI1RDY) == RESET) {
#ifdef RCC_OSCILLATORTYPE_LSI1
        RCC_OscInitStruct.OscillatorType =  RCC_OSCILLATORTYPE_LSI1;
#else
        RCC_OscInitStruct.OscillatorType =  RCC_OSCILLATORTYPE_LSI;
#endif
#ifdef RCC_LSI1_ON
        RCC_OscInitStruct.LSIState = RCC_LSI1_ON;
#else
        RCC_OscInitStruct.LSIState = RCC_LSI_ON;
#endif
      }
#else
      __HAL_RCC_LSI_ENABLE();
      if (__HAL_RCC_GET_FLAG(RCC_FLAG_LSIRDY) == RESET) {
        RCC_OscInitStruct.OscillatorType =  RCC_OSCILLATORTYPE_LSI;
        RCC_OscInitStruct.LSIState = RCC_LSI_ON;
      }
#endif
      break;
    case HSI_CLOCK:
#if defined(__HAL_RCC_HSI_ENABLE)
      __HAL_RCC_HSI_ENABLE();
#endif
#if defined(__HAL_RCC_HSI_CONFIG)
      __HAL_RCC_HSI_CONFIG(RCC_HSI_ON);
#endif
      if (__HAL_RCC_GET_FLAG(RCC_FLAG_HSIRDY) == RESET) {
        RCC_OscInitStruct.OscillatorType =  RCC_OSCILLATORTYPE_HSI;
        RCC_OscInitStruct.HSIState = RCC_HSI_ON;
#if !defined(STM32WB0x) && !defined(STM32WL3x)
#if defined(STM32MP1xx)
        RCC_OscInitStruct.HSICalibrationValue = 0x00;
#else
        RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
#endif
#endif
      }
      break;
    case LSE_CLOCK:
      __HAL_RCC_LSE_CONFIG(RCC_LSE_ON);
      if (__HAL_RCC_GET_FLAG(RCC_FLAG_LSERDY) == RESET) {
#ifdef __HAL_RCC_LSEDRIVE_CONFIG
#ifdef RCC_LSEDRIVE_LOW
        __HAL_RCC_LSEDRIVE_CONFIG(RCC_LSEDRIVE_LOW);
#else
        __HAL_RCC_LSEDRIVE_CONFIG(RCC_LSEDRIVE_MEDIUMLOW);
#endif
#endif
        RCC_OscInitStruct.OscillatorType =  RCC_OSCILLATORTYPE_LSE;
        RCC_OscInitStruct.LSEState = RCC_LSE_ON;
      }
      break;
    case HSE_CLOCK: {
#if defined(RCC_HSE_BYPASS_PWR) && defined(LORAWAN_BOARD_HAS_TCXO) && (LORAWAN_BOARD_HAS_TCXO == 1)
        uint32_t HSEState = RCC_HSE_BYPASS_PWR;
#else
        uint32_t HSEState = RCC_HSE_ON;
#endif
        __HAL_RCC_HSE_CONFIG(HSEState);
        if (__HAL_RCC_GET_FLAG(RCC_FLAG_HSERDY) == RESET) {
          RCC_OscInitStruct.OscillatorType =  RCC_OSCILLATORTYPE_HSE;
          RCC_OscInitStruct.HSEState = HSEState;
        }
      }
      break;
    default:
      /* No valid clock to enable */
      break;
  }
  if (RCC_OscInitStruct.OscillatorType != RCC_OSCILLATORTYPE_NONE) {
    hsem_lock(CFG_HW_RCC_SEMID, HSEM_LOCK_DEFAULT_RETRY);
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) {
      Error_Handler();
    }
    hsem_unlock(CFG_HW_RCC_SEMID);
  }
#endif /* USE_HALV2_DRIVER */
}

void configHSECapacitorTuning(void)
{
#if defined(OTP_AREA_BASE) && defined(STM32WBxx)
  OTP_BT_t *p_otp;
  /* Read HSE_Tuning from OTP with index 0 */
  p_otp = (OTP_BT_t *) OTP_Read(0);
  if ((p_otp) && (!LL_RCC_HSE_IsReady())) {
    LL_RCC_HSE_SetCapacitorTuning(p_otp->hse_tuning);
  }
#endif
}

void configIPClock(void)
{
  uint32_t primask = core_critical_enter();
#ifdef HSEM_BASE
  __HAL_RCC_HSEM_CLK_ENABLE();
#endif

#if defined(__HAL_RCC_PWR_CLK_ENABLE)
  /* Enable PWR clock, needed for example: voltage scaling, low power ... */
  __HAL_RCC_PWR_CLK_ENABLE();
#endif

#if defined(__HAL_RCC_SYSCFG_CLK_ENABLE)
  /* Enable SYSCFG clock, needed for example: Pin remap or Analog switch ... */
  __HAL_RCC_SYSCFG_CLK_ENABLE();
#endif

#if defined(HAL_CRC_MODULE_ENABLED)
  /* Enable CRC clock, needed for example: MotionFX Library ... */
#if defined(__HAL_RCC_CRC2_CLK_ENABLE)
  __HAL_RCC_CRC2_CLK_ENABLE();
#elif defined(__HAL_RCC_CRC_CLK_ENABLE)
  __HAL_RCC_CRC_CLK_ENABLE();
#endif
#endif
  core_critical_exit(primask);
}

#ifdef __cplusplus
}
#endif

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
