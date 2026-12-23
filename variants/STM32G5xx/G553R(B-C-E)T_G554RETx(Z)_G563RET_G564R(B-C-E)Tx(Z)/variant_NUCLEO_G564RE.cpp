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
#if defined(ARDUINO_NUCLEO_G564RE)
#include "pins_arduino.h"

// Digital PinName array
const PinName digitalPin[] = {
  // Arduino connectors
  PD_11,  // D0/A6 - UART4_RX
  PD_12,  // D1/A7 - UART4_TX
  PC_7,   // D2
  PB_3,   // D3 - SWO
  PC_12,  // D4
  PA_10,  // D5
  PA_9,   // D6
  PC_6,   // D7
  PB_6,   // D8
  PB_15,  // D9/A8
  PB_7,   // D10 - SB37 ON required (default OFF)
  PB_2,   // D11/A9
  PC_11,  // D12
  PG_3,   // D13 - LED
  PB_9,   // D14
  PA_15,  // D15
  // Arduino analog connector (CN8)
  PA_0,   // D16/A0
  PA_1,   // D17/A1
  PA_5,   // D18/A2
  PB_0,   // D19/A3
  PB_11,  // D20/A4
  PC_1,   // D21/A5
  // ST Morpho
  // CN7 Left Side
  PB_12,  // D22/A10 - FDCAN_RX
  PB_10,  // D23/A11
  PA_13,  // D24 - SWDIO
  PA_14,  // D25 - SWCLK
  PC_13,  // D26 - USER_BTN
  PC_14,  // D27 - OSC32_IN
  PC_15,  // D28 - OSC32_OUT
  PH_0,   // D29/A12 - OSC_IN
  PH_1,   // D30/A13 - OSC_OUT
  PB_14,  // D31/A14
  PC_3,   // D32/A15
  // CN7 Right Side
  PB_13,  // D33/A16 - FDCAN_TX
  // CN10 Left Side
  PA_8,   // D34
  // CN10 Right Side
  PE_2,   // D35
  PC_2,   // D36/A17
  PA_12,  // D37 - USB_FS_P
  PG_2,   // D38
  PA_11,  // D39 - USB_FS_N
  PC_0,   // D40/A18
  PB_5,   // D41
  PB_1,   // D42/A19
  PB_4,   // D43
  PA_7,   // D44/A20
  PA_6,   // D45/A21
  // Not on connectors
  PA_2,   // D46/A22 - VCP_TX
  PA_3,   // D47/A23 - VCP_RX
  PA_4    // D48/A24 - VBUS_DETECT
};

// Analog (Ax) pin number array
const pin_size_t analogInputPin[] = {
  16, // A0,  PA0
  17, // A1,  PA1
  18, // A2,  PA5
  19, // A3,  PB0
  20, // A4,  PB11
  21, // A5,  PC1
  0,  // A6,  PD11
  1,  // A7,  PD12
  9,  // A8,  PB15
  11, // A9,  PB2
  22, // A10, PB12
  23, // A11, PB10
  29, // A12, PH0
  30, // A13, PH1
  31, // A14, PB14
  32, // A15, PC3
  33, // A16, PB13
  36, // A17, PC2
  40, // A18, PC0
  42, // A19, PB1
  44, // A20, PA7
  45, // A21, PA6
  46, // A22, PA2
  47, // A23, PA3
  48  // A24, PA4
};

// ----------------------------------------------------------------------------
#ifdef __cplusplus
extern "C" {
#endif

/**
  * @brief  System Clock Configuration
  * @param  None
  * @retval None
  */
WEAK void SystemClock_Config(void)
{
  /* Configure the Voltage scaling level */
  if (HAL_PWR_SetMainRegulatorVoltageScalingRange(HAL_PWR_VOLT_SCALE_0) != HAL_OK) {
    Error_Handler();
  }

  /* HSE 24 MHz crystal (X3) */
  if (HAL_RCC_HSE_Enable(HAL_RCC_HSE_ON) != HAL_OK) {
    Error_Handler();
  }

  /* HSI kept for the PLL2 (LPUART1) */
  if (HAL_RCC_HSI_Enable(HAL_RCC_HSI_DIV1) != HAL_OK) {
    Error_Handler();
  }

  /* PLL1: 24 MHz / 12 = 2 MHz, x 280 = 560 MHz VCO, / 2 = 280 MHz SYSCLK */
  hal_rcc_pll_config_t config_pll1;
  config_pll1.pll_source      = HAL_RCC_PLL_SRC_HSE;
  config_pll1.pll_m           = 12U;
  config_pll1.pll_n           = 280U;
  config_pll1.pll_p           = 2U;
  config_pll1.pll_q           = 3U;
  config_pll1.pll_r           = 1U;
  config_pll1.pll_fracn       = 0;
  config_pll1.pll_input_range = HAL_RCC_PLL_INPUT_RANGE_2_4;
  config_pll1.pll_vco_range   = HAL_RCC_PLL_VCO_RANGE_128_560;
  if (HAL_RCC_PLL1_SetConfig(&config_pll1) != HAL_OK) {
    Error_Handler();
  }

  if (HAL_RCC_PLL1_Enable() != HAL_OK) {
    Error_Handler();
  }

  if (HAL_RCC_PLL1_EnableOutput(HAL_RCC_PLL1_OUTPUT_P) != HAL_OK) {
    Error_Handler();
  }

  /* Frequency will be increased */
  if (HAL_FLASH_ITF_SetLatency(HAL_FLASH, HAL_FLASH_ITF_LATENCY_6) != HAL_OK) {
    Error_Handler();
  }
  if (HAL_FLASH_ITF_SetProgrammingDelay(HAL_FLASH, HAL_FLASH_ITF_PROGRAM_DELAY_3) != HAL_OK) {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB busses clocks */
  hal_rcc_bus_clk_config_t config_bus;
  config_bus.hclk_prescaler  = HAL_RCC_HCLK_PRESCALER1;
  config_bus.pclk1_prescaler = HAL_RCC_PCLK_PRESCALER2;
  config_bus.pclk2_prescaler = HAL_RCC_PCLK_PRESCALER2;
  config_bus.pclk3_prescaler = HAL_RCC_PCLK_PRESCALER2;
  if (HAL_RCC_SetBusClockConfig(&config_bus) != HAL_OK) {
    Error_Handler();
  }

  if (HAL_RCC_SetSYSCLKSource(HAL_RCC_SYSCLK_SRC_PLLCLK) != HAL_OK) {
    Error_Handler();
  }

  if (HAL_UpdateCoreClock() != HAL_OK) {
    Error_Handler();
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

  /* Resources using ADCDIV (70 MHz):
    ADC1, ADC2, ADC3
  */
  if (HAL_RCC_ADC_SetKernelClkPrescaler(HAL_RCC_ADC_PRESCALER4) != HAL_OK) {
    Error_Handler();
  }
}

#ifdef __cplusplus
}
#endif
#endif /* ARDUINO_NUCLEO_G564RE */
