/**
  ******************************************************************************
  * @file    backup.h
  * @author  fpistm
  * @brief   Header for backup domain driver
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2017 STMicroelectronics.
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
#ifndef __BACKUP_H
#define __BACKUP_H

/* Includes ------------------------------------------------------------------*/
#include "stm32_def.h"
#include "stm32yyxx_ll_pwr.h"
#include "stm32yyxx_ll_rtc.h"
#include "stm32yyxx_ll_tamp.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Exported macro ------------------------------------------------------------*/
#if !defined(RTC_BKP_INDEX) && defined(LL_RTC_BKP_DR1)
#define RTC_BKP_INDEX LL_RTC_BKP_DR1
#else
#define RTC_BKP_INDEX 0
#endif
#ifndef RTC_BKP_VALUE
/** @brief Default value written in an RTC backup register */
#define RTC_BKP_VALUE 0x32F2
#endif

#if defined (BL_HID)
#if !defined(HID_MAGIC_NUMBER_BKP_INDEX)
/** @brief Backup register holding the HID bootloader magic number */
#define HID_MAGIC_NUMBER_BKP_INDEX LL_RTC_BKP_DR4
#endif /* HID_MAGIC_NUMBER_BKP_INDEX */
#if !defined(HID_OLD_MAGIC_NUMBER_BKP_INDEX) && defined(LL_RTC_BKP_DR10)
/** @brief Backup register holding the magic number of the old HID bootloader */
#define HID_OLD_MAGIC_NUMBER_BKP_INDEX LL_RTC_BKP_DR10
#endif /* HID_OLD_MAGIC_NUMBER_BKP_INDEX */
#ifndef HID_MAGIC_NUMBER_BKP_VALUE
/** @brief Magic number written in the backup register to enter the HID
 *         bootloader */
#define HID_MAGIC_NUMBER_BKP_VALUE 0x424C
#endif /* HID_MAGIC_NUMBER_BKP_VALUE */
#endif /* BL_HID */

#if defined(HAL_PWR_MODULE_ENABLED) && \
    (defined(PWR_CR_DBP) || defined(PWR_CR1_DBP) || defined(PWR_DBPR_DBP))
#define PWR_ENABLE_BACKUP_ACCESS_EXIST
#endif

/* Exported functions ------------------------------------------------------- */
/**
 * @brief Reset the backup domain (RTC and backup registers).
 * @note  Backup domain write access is enabled as part of the reset.
 */
static inline void resetBackupDomain(void)
{
#if defined(USE_HALV2_DRIVER)
  HAL_PWR_DisableRTCDomainWriteProtection();
  HAL_RCC_ResetRTCDomain();
  LL_RCC_EnableRTC();
#else
#if defined(PWR_ENABLE_BACKUP_ACCESS_EXIST)
  /*  Enable access to the RTC registers */
  HAL_PWR_EnableBkUpAccess();
  /**
    *  Write twice the value to flush the APB-AHB bridge
    *  This bit shall be written in the register before writing the next one
    */
  HAL_PWR_EnableBkUpAccess();
#endif
#if defined(__HAL_RCC_BACKUPRESET_FORCE)
  __HAL_RCC_BACKUPRESET_FORCE();
  __HAL_RCC_BACKUPRESET_RELEASE();
#endif
#if defined(LL_APB0_GRP1_PERIPH_RTC)
  LL_RCC_DisableRTC();
  /* Wait until RTC is disabled */
  while (LL_RCC_IsEnabledRTC());
  LL_RCC_EnableRTC();
#endif
#endif
}

/**
 * @brief Enable access to the backup domain and its clocks (RTC, backup
 *        registers and SRAM).
 */
static inline void enableBackupDomain(void)
{
#if defined(USE_HALV2_DRIVER)
  HAL_PWR_DisableRTCDomainWriteProtection();
  HAL_RCC_RTCAPB_EnableClock();
  if (!LL_RCC_IsEnabledRTC()) {
    if (LL_RCC_LSE_IsEnabled()) {
      LL_RCC_LSCO_SetSource(LL_RCC_LSCO_CLKSOURCE_LSE);
    } else {
      /* Configure the Low Speed Clock to LSI */
      LL_RCC_LSCO_SetSource(LL_RCC_LSCO_CLKSOURCE_LSI);
      if (!LL_RCC_LSI_IsEnabled()) {
        /* Enable LSI */
        LL_RCC_LSI_Enable();
        /* Wait until LSI is ready */
        while (!LL_RCC_LSI_IsReady());
      }
    }
    LL_RCC_EnableRTC();
  }
#else
#if defined(PWR_ENABLE_BACKUP_ACCESS_EXIST)
  /* Allow access to Backup domain */
  HAL_PWR_EnableBkUpAccess();
#endif
  uint32_t primask = core_critical_enter();
#ifdef __HAL_RCC_BKP_CLK_ENABLE
  /* Enable BKP CLK for backup registers */
  __HAL_RCC_BKP_CLK_ENABLE();
#endif
#ifdef __HAL_RCC_BKPSRAM_CLK_ENABLE
  /* Enable BKPSRAM CLK for backup SRAM */
  __HAL_RCC_BKPSRAM_CLK_ENABLE();
#endif
#if defined(TAMP_BKP0R) && defined(__HAL_RCC_RTCAPB_CLK_ENABLE)
  /* Enable RTC CLK for TAMP backup registers */
  __HAL_RCC_RTCAPB_CLK_ENABLE();
#endif
  core_critical_exit(primask);
#if defined(LL_APB0_GRP1_PERIPH_RTC)
  if (!LL_RCC_IsEnabledRTC()) {
    if (LL_RCC_LSE_IsEnabled()) {
      LL_RCC_LSCO_SetSource(LL_RCC_LSCO_CLKSOURCE_LSE);
    } else {
      /* Configure the Low Speed Clock to LSI */
      LL_RCC_LSCO_SetSource(LL_RCC_LSCO_CLKSOURCE_LSI);
      if (!LL_RCC_LSI_IsEnabled()) {
        /* Enable LSI */
        LL_RCC_LSI_Enable();
        /* Wait until LSI is ready */
        while (!LL_RCC_LSI_IsReady());
      }
    }
    LL_RCC_EnableRTC();
  }
#endif
#endif /* USE_HALV2_DRIVER */
}

/**
 * @brief Disable the backup domain clocks (RTC, backup registers and SRAM).
 */
static inline void disableBackupDomain(void)
{
#if defined(USE_HALV2_DRIVER)
  HAL_PWR_EnableRTCDomainWriteProtection();
  HAL_RCC_RTCAPB_DisableClock();
  LL_RCC_DisableRTC();
#else
#if defined(PWR_ENABLE_BACKUP_ACCESS_EXIST)
  /* Forbid access to Backup domain */
  HAL_PWR_DisableBkUpAccess();
#endif
  uint32_t primask = core_critical_enter();
#ifdef __HAL_RCC_BKPSRAM_CLK_DISABLE
  /* Disable BKPSRAM CLK for backup SRAM */
  __HAL_RCC_BKPSRAM_CLK_DISABLE();
#endif
#ifdef __HAL_RCC_BKP_CLK_DISABLE
  /* Disable BKP CLK for backup registers */
  __HAL_RCC_BKP_CLK_DISABLE();
#endif
#if defined(TAMP_BKP0R) && defined(__HAL_RCC_RTCAPB_CLK_DISABLE)
  /* Disable RTC CLK for TAMP backup registers */
  __HAL_RCC_RTCAPB_CLK_DISABLE();
#endif
  core_critical_exit(primask);
#if defined(LL_APB0_GRP1_PERIPH_RTC)
  LL_RCC_DisableRTC();
#endif
#endif /* USE_HALV2_DRIVER */
}

/**
 * @brief Write a value in a backup register.
 * @param index Backup register index.
 * @param value Value to write.
 * @note Does nothing if backup registers are not available.
 */
static inline void setBackupRegister(uint32_t index, uint32_t value)
{
#if defined(USE_HALV2_DRIVER)
  LL_TAMP_BKP_SetRegister(index, value);
#elif defined(BKP_BASE)
  LL_RTC_BKP_SetRegister(BKP, index, value);
#elif defined(RTC_BKP0R) || defined(RTC_BKP0R_BKP)
  LL_RTC_BAK_SetRegister(RTC, index, value);
#elif defined(TAMP_BKP0R)
#if defined(STM32G4xx) || defined(STM32H5xx) || defined(STM32L5xx) ||\
    defined(STM32U3xx) || defined(STM32U5xx) || defined(STM32MP1xx) || \
    defined(STM32WBAxx) || defined(STM32WLxx)
  /* For those series this API requires RTC even if it is not used
     and TAMP is used instead */
  LL_RTC_BKP_SetRegister(RTC, index, value);
#else
  LL_RTC_BKP_SetRegister(TAMP, index, value);
#endif
#elif defined(PWR_BKP0R)
  LL_PWR_BKP_SetRegister(index, value);
#else
  (void)index;
  (void)value;
#endif
}

/**
 * @brief Read a value from a backup register.
 * @param index Backup register index.
 * @return The value stored in the backup register, or 0 if backup registers
 *         are not available.
 */
static inline uint32_t getBackupRegister(uint32_t index)
{
#if defined(USE_HALV2_DRIVER)
  return LL_TAMP_BKP_GetRegister(index);
#elif defined(BKP_BASE)
  return LL_RTC_BKP_GetRegister(BKP, index);
#elif defined(RTC_BKP0R) || defined(RTC_BKP0R_BKP)
  return LL_RTC_BAK_GetRegister(RTC, index);
#elif defined(TAMP_BKP0R)
#if defined(STM32G4xx) || defined(STM32H5xx) || defined(STM32L5xx) ||\
    defined(STM32U3xx) || defined(STM32U5xx) || defined(STM32MP1xx) || \
    defined(STM32WBAxx) || defined(STM32WLxx)
  /* For those series this API requires RTC even if it is not used
     and TAMP is used instead */
  return LL_RTC_BKP_GetRegister(RTC, index);
#else
  return LL_RTC_BKP_GetRegister(TAMP, index);
#endif
#elif defined(PWR_BKP0R)
  return LL_PWR_BKP_GetRegister(index);
#else
  (void)index;
  return 0;
#endif
}

/**
 * @brief Write 32-bit words to the backup SRAM.
 * @param offset Offset, in 32-bit words, from the start of the backup SRAM.
 * @param data Pointer to the data to write.
 * @param length Number of 32-bit words to write.
 * @note Does nothing if backup SRAM is not available.
 */
static inline void writeBackupSRAM(uint32_t offset, uint32_t *data, uint32_t length)
{
#if defined(BKPSRAM_BASE)
  uint32_t i = 0;
  /* Write 32-Bit data to Backup SRAM */
  for (i = 0; i < length; i++) {
    *(__IO uint32_t *)(BKPSRAM_BASE + (offset + i) * 4) = data[i];
  }
#else
  (void)offset;
  (void)data;
  (void)length;
#endif
}

/**
 * @brief Read 32-bit words from the backup SRAM.
 * @param offset Offset, in 32-bit words, from the start of the backup SRAM.
 * @param data Pointer to the buffer receiving the data.
 * @param length Number of 32-bit words to read.
 * @note Does nothing if backup SRAM is not available.
 */
static inline void readBackupSRAM(uint32_t offset, uint32_t *data, uint32_t length)
{
#if defined(BKPSRAM_BASE)
  uint32_t i = 0;
  /* Read 32-Bit data from Backup SRAM */
  for (i = 0; i < length; i++) {
    data[i] = *(__IO uint32_t *)(BKPSRAM_BASE + (offset + i) * 4);
  }
#else
  (void)offset;
  (void)data;
  (void)length;
#endif
}

#ifdef __cplusplus
}
#endif

#endif /* __BACKUP_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
