/*
 *******************************************************************************
 * Copyright (c) 2020-2026, STMicroelectronics
 * All rights reserved.
 *
 * This software component is licensed by ST under BSD 3-Clause license,
 * the "License"; You may not use this file except in compliance with the
 * License. You may obtain a copy of the License at:
 *                        opensource.org/licenses/BSD-3-Clause
 *
 *******************************************************************************
 */
#if defined(ARDUINO_GENERIC_G553RBTX) || defined(ARDUINO_GENERIC_G553RCTX) ||\
    defined(ARDUINO_GENERIC_G553RETX) || defined(ARDUINO_GENERIC_G554RETX) ||\
    defined(ARDUINO_GENERIC_G554RETXZ) || defined(ARDUINO_GENERIC_G563RETX) ||\
    defined(ARDUINO_GENERIC_G564RBTX) || defined(ARDUINO_GENERIC_G564RBTXZ) ||\
    defined(ARDUINO_GENERIC_G564RCTX) || defined(ARDUINO_GENERIC_G564RCTXZ) ||\
    defined(ARDUINO_GENERIC_G564RETX) || defined(ARDUINO_GENERIC_G564RETXZ)
#include "pins_arduino.h"

/**
  * @brief System Clock Configuration
  */
WEAK void SystemClock_Config(void)
{
  /* Configure the Voltage scaling level */
  if (HAL_PWR_SetMainRegulatorVoltageScalingRange(HAL_PWR_VOLT_SCALE_0) != HAL_OK) {
    Error_Handler()
  }

  if (HAL_RCC_HSI_Enable(HAL_RCC_HSI_DIV1) != HAL_OK) {
    Error_Handler()
  }

  hal_rcc_pll_config_t config_pll1;
  config_pll1.pll_source      = HAL_RCC_PLL_SRC_HSI;
  config_pll1.pll_m           = 32U;
  config_pll1.pll_n           = 280U;
  config_pll1.pll_p           = 2U;
  config_pll1.pll_q           = 3U;
  config_pll1.pll_r           = 1U;
  config_pll1.pll_fracn       = 0;
  config_pll1.pll_input_range = HAL_RCC_PLL_INPUT_RANGE_2_4;
  config_pll1.pll_vco_range   = HAL_RCC_PLL_VCO_RANGE_128_560;
  if (HAL_RCC_PLL1_SetConfig(&config_pll1) != HAL_OK) {
    Error_Handler()
  }

  if (HAL_RCC_PLL1_Enable() != HAL_OK) {
    Error_Handler()
  }

  if (HAL_RCC_PLL1_EnableOutput(HAL_RCC_PLL1_OUTPUT_P) != HAL_OK) {
    Error_Handler()
  }

  /* Frequency will be increased */
  if (HAL_FLASH_ITF_SetLatency(HAL_FLASH, HAL_FLASH_ITF_LATENCY_6) != HAL_OK) {
    Error_Handler()
  }
  if (HAL_FLASH_ITF_SetProgrammingDelay(HAL_FLASH, HAL_FLASH_ITF_PROGRAM_DELAY_3) != HAL_OK) {
    Error_Handler()
  }

  /** Initializes the CPU, AHB and APB busses clocks */
  hal_rcc_bus_clk_config_t config_bus;
  config_bus.hclk_prescaler  = HAL_RCC_HCLK_PRESCALER1;
  config_bus.pclk1_prescaler = HAL_RCC_PCLK_PRESCALER2;
  config_bus.pclk2_prescaler = HAL_RCC_PCLK_PRESCALER2;
  config_bus.pclk3_prescaler = HAL_RCC_PCLK_PRESCALER2;
  if (HAL_RCC_SetBusClockConfig(&config_bus) != HAL_OK) {
    Error_Handler()
  }

  if (HAL_RCC_SetSYSCLKSource(HAL_RCC_SYSCLK_SRC_PLLCLK) != HAL_OK) {
    Error_Handler()
  }

  if (HAL_UpdateCoreClock() != HAL_OK) {
    Error_Handler()
  }
  /* Resources using HSI48 (48 MHz):
     USB_DRD_FS
   */
  if (HAL_RCC_HSI48_Enable() != HAL_OK) {
    Error_Handler();
  }

  /* Resources using LSI (32 kHz):
    RTC
  */
  if (HAL_RCC_LSI_Enable() != HAL_OK) {
    Error_Handler();
  }

  /* Resources using PLL2 (560 MHz):
    PLL2Q
  */

  hal_rcc_pll_config_t config_pll2;
  config_pll2.pll_source      = HAL_RCC_PLL_SRC_HSI;
  config_pll2.pll_m           = 4U;
  config_pll2.pll_n           = 35U;
  config_pll2.pll_p           = 1U;
  config_pll2.pll_q           = 16U;
  config_pll2.pll_r           = 1U;
  config_pll2.pll_fracn       = 0;
  config_pll2.pll_input_range = HAL_RCC_PLL_INPUT_RANGE_8_16;
  config_pll2.pll_vco_range   = HAL_RCC_PLL_VCO_RANGE_128_560;
  if (HAL_RCC_PLL2_SetConfig(&config_pll2) != HAL_OK) {
    Error_Handler();
  }

  if (HAL_RCC_PLL2_Enable() != HAL_OK) {
    Error_Handler();
  }

  /* Resources using PLL2Q (35 MHz):
    LPUART1
  */

  if (HAL_RCC_PLL2_EnableOutput(HAL_RCC_PLL2_OUTPUT_Q) != HAL_OK) {
    Error_Handler();
  }

  if (HAL_RCC_USB_SetKernelClkSource(HAL_RCC_USB_CLK_SRC_HSI48) != HAL_OK) {
    Error_Handler();
  }

  if (HAL_RCC_LPUART1_SetKernelClkSource(HAL_RCC_LPUART1_CLK_SRC_PLL2Q) != HAL_OK) {
    Error_Handler();
  }
}

#endif /* ARDUINO_GENERIC_* */
