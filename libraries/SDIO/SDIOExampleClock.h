// Optional clock setup for examples on generic H562 boards. The SDIO driver
// itself never changes the board's PLLs. Call explicitly from setup().
#pragma once
#include <Arduino.h>

inline bool SDIOExampleConfigureClock()
{
#if defined(STM32H5xx)
  // Respect a clock already supplied by the board. The generic H562 variant
  // leaves SystemClock_Config empty, so its SDMMC kernel clock is stopped.
  if (HAL_RCCEx_GetPeriphCLKFreq(RCC_PERIPHCLK_SDMMC1) != 0U) {
    return true;
  }
  RCC_OscInitTypeDef osc = {};
  osc.OscillatorType = RCC_OSCILLATORTYPE_CSI;
  osc.CSIState = RCC_CSI_ON;
  osc.CSICalibrationValue = RCC_CSICALIBRATION_DEFAULT;
  osc.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&osc) != HAL_OK) {
    return false;
  }
  RCC_PeriphCLKInitTypeDef clock = {};
  clock.PeriphClockSelection = RCC_PERIPHCLK_SDMMC1;
  clock.Sdmmc1ClockSelection = RCC_SDMMC1CLKSOURCE_PLL2R;
  clock.PLL2.PLL2Source = RCC_PLL2_SOURCE_CSI;
  clock.PLL2.PLL2M = 2;
  clock.PLL2.PLL2N = 192;
  clock.PLL2.PLL2P = 2;
  clock.PLL2.PLL2Q = 8;
  clock.PLL2.PLL2R = 8;
  clock.PLL2.PLL2RGE = RCC_PLL2_VCIRANGE_1;
  clock.PLL2.PLL2VCOSEL = RCC_PLL2_VCORANGE_WIDE;
  clock.PLL2.PLL2FRACN = 0;
  clock.PLL2.PLL2ClockOut = RCC_PLL2_DIVR;
  // CSI 4 MHz / 2 * 192 / 8 = 48 MHz. Only use this helper when PLL2 is
  // available; applications sharing PLL2 should configure it at board level.
  return HAL_RCCEx_PeriphCLKConfig(&clock) == HAL_OK;
#else
  return true;
#endif
}
