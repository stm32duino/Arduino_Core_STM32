/**
 * @brief C HAL bridge for SDIO/SDMMC, SD and MMC/eMMC transfers.
 * @file sdio_com.h
 * @note Logical addresses and counts use 512-byte sectors. Configuration and I/O
 * must be serialized by the caller; one owner is allowed per controller.
 */
/*
 * Copyright (c) 2016 Frederic Pillon <frederic.pillon@st.com> for
 * STMicroelectronics. All right reserved.
 * This file is free software; you can redistribute it and/or modify
 * it under the terms of either the GNU General Public License version 2
 * or the GNU Lesser General Public License version 2.1, both as
 * published by the Free Software Foundation.
 */
#ifndef SDIO_COM_H
#define SDIO_COM_H

#include <stdbool.h>
#include "stm32_def.h"
#if (defined(STM32F1xx) || defined(STM32F2xx) || defined(STM32F4xx) || defined(STM32F7xx) || defined(STM32H5xx)) && \
  (defined(SDIO) || defined(SDMMC1) || defined(SDMMC2)) && defined(HAL_SD_MODULE_ENABLED)
  /** @brief SDIO API is available for this target and HAL configuration. */
  #define STM32_SDIO_ENABLED
#endif

#if defined(STM32_SDIO_ENABLED)
#include "PeripheralPins.h"

#if defined(STM32H5xx)
  #define SDIO_USE_IDMA 1
#else
  #define SDIO_USE_IDMA 0
#endif

/** @brief DMA is optional; disabled builds use blocking transfers. */
#if defined(HAL_DMA_MODULE_ENABLED)
  #define SDIO_DMA_ENABLED 1
#else
  #define SDIO_DMA_ENABLED 0
#endif
#define SDIO_USE_EXTERNAL_DMA (SDIO_DMA_ENABLED && !SDIO_USE_IDMA)

#if defined(SDMMC1) || defined(SDMMC2)
  #define SD_BUS_WIDE_1B SDMMC_BUS_WIDE_1B
  #define SD_BUS_WIDE_4B SDMMC_BUS_WIDE_4B
  #define SD_BUS_WIDE_8B SDMMC_BUS_WIDE_8B
#else
  #define SD_BUS_WIDE_1B SDIO_BUS_WIDE_1B
  #define SD_BUS_WIDE_4B SDIO_BUS_WIDE_4B
  #define SD_BUS_WIDE_8B SDIO_BUS_WIDE_8B
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define SDIO_SPEED_CLOCK_DEFAULT 25000000U
#define SDIO_SPEED_CLOCK_SD_HIGH 50000000U
#define SDIO_SPEED_CLOCK_MMC_HIGH 52000000U
#define SDIO_SPEED_CLOCK_MAX SDIO_SPEED_CLOCK_MMC_HIGH
#ifndef SDIO_LOG_CAPACITY
#define SDIO_LOG_CAPACITY 10
#elif SDIO_LOG_CAPACITY < 0
#error "SDIO_LOG_CAPACITY cannot be negative"
#endif
#ifndef SD_TRANSFER_TIMEOUT
#define SD_TRANSFER_TIMEOUT 1000U
#elif SD_TRANSFER_TIMEOUT <= 0
#error "SD_TRANSFER_TIMEOUT must be positive"
#endif
#ifndef SDIO_IRQ_PRIORITY
#define SDIO_IRQ_PRIORITY 5U
#endif

/**
 * @brief Supported bus widths; eight-bit mode is reserved for MMC/eMMC.
 */
typedef enum {
  SDIO_MODE_1B = 0,
  SDIO_MODE_4B = 1,
  SDIO_MODE_8B = 2
} SDIOMode;

/**
 * @brief Transfer and initialization result codes.
 */
typedef enum {
  SD_OK = 0,
  SD_TIMEOUT = 1,
  SD_ERROR = 2
} sd_status_e;

/**
 * @brief Operation represented by a diagnostic snapshot.
 */
typedef enum {
  SD_LOG_INIT, SD_LOG_READ, SD_LOG_WRITE, SD_LOG_ERASE, SD_LOG_END
} sd_log_operation_e;

/**
 * @brief Lifecycle phase represented by a diagnostic snapshot.
 */
typedef enum {
  SD_LOG_SUBMIT, SD_LOG_COMPLETE, SD_LOG_ABORT, SD_LOG_FAILURE
} sd_log_phase_e;

/* Operation snapshots, not a trace of every command sent inside the HAL. */
/**
 * @brief Bounded operation snapshot, not a trace of every command inside HAL.
 * @note timestamp is in milliseconds; addresses/counts are sectors and clocks are Hz.
 * Register values are meaningful only when registers_valid is true.
 */
typedef struct {
  uint32_t timestamp;
  uintptr_t instance;
  uint32_t address;
  uint32_t blocks;
  uint32_t error;
  uint32_t command;
  uint32_t argument;
  uint32_t response[4];
  uint32_t requested_clock;
  uint32_t actual_clock;
  sd_log_operation_e operation;
  sd_log_phase_e phase;
  sd_status_e status;
  SDIOMode mode;
  bool mmc: 1;
  bool dma: 1;
  bool registers_valid: 1;
  bool high_speed: 1;
} sd_log_entry_t;

/**
 * @brief Controller configuration, HAL handles, DMA ownership and diagnostic state.
 * @note Initialize storage before use. Do not copy an active controller or modify
 * its buffers and handles during transfers.
 */
typedef struct sd_s {
  SD_HandleTypeDef handle;
#if defined(HAL_MMC_MODULE_ENABLED)
  MMC_HandleTypeDef mmc;
#endif
#if SDIO_USE_EXTERNAL_DMA
  DMA_HandleTypeDef dma_rx;
  DMA_HandleTypeDef dma_tx;
#endif
  SD_TypeDef *sd;
  SD_TypeDef *requested_instance;
  IRQn_Type irq;
#if SDIO_USE_EXTERNAL_DMA
  IRQn_Type dma_rx_irq;
  IRQn_Type dma_tx_irq;
#endif
  PinName pin_d0;
  PinName pin_d1;
  PinName pin_d2;
  PinName pin_d3;
  PinName pin_d4;
  PinName pin_d5;
  PinName pin_d6;
  PinName pin_d7;
  PinName pin_cmd;
  PinName pin_sck;
  PinName pin_detect;
  GPIO_TypeDef *SD_detect_gpio_port;
  uint32_t SD_detect_ll_gpio_pin;
  uint32_t SD_detect_level;
  SDIOMode busMode;
  uint8_t *rx_buffer;
  uint32_t rx_bytes;
  uint32_t requested_clock;
  uint32_t actual_clock;
#if SDIO_LOG_CAPACITY > 0
  sd_log_entry_t log[SDIO_LOG_CAPACITY];
  uint32_t log_next;
  uint32_t log_count;
  sd_log_operation_e log_operation;
  uint32_t log_address;
  uint32_t log_blocks;
  bool logging: 1;
  bool log_pending: 1;
#endif
  bool high_speed: 1;
  bool useDMA: 1;
  bool isMMC: 1;
  bool initialized: 1;
  bool detection_interrupt: 1;
} sd_t;

/**
 * @brief Initialize SD media; eight-bit mode selects MMC initialization.
 * @param obj Controller configuration and runtime state.
 * @param speed Requested maximum data clock in Hz.
 * @param mode Bus width.
 * @param dmaEnabled Nonzero requests DMA; ignored if HAL DMA is disabled.
 * @return SD_OK on success, SD_ERROR on initialization failure.
 */
sd_status_e sd_init(sd_t *obj, uint32_t speed, SDIOMode mode, uint8_t dmaEnabled);
/**
 * @brief Initialize MMC/eMMC explicitly.
 * @param obj Controller configuration and runtime state.
 * @param speed Requested maximum data clock in Hz.
 * @param mode One-, four- or eight-bit bus mode.
 * @param dmaEnabled Nonzero requests DMA; ignored if HAL DMA is disabled.
 * @return SD_OK on success, SD_ERROR on failure, including missing HAL MMC support.
 */
sd_status_e sd_init_mmc(sd_t *obj, uint32_t speed, SDIOMode mode, uint8_t dmaEnabled);
/**
 * @brief Abort activity and release peripheral, DMA, pins and controller ownership.
 * @param obj Controller to release; null is allowed.
 */
void sd_deinit(sd_t *obj);
/**
 * @brief Read consecutive 512-byte logical sectors.
 * @param obj Initialized controller.
 * @param[out] buffer Destination of at least blocks * 512 bytes.
 * @param address First logical sector.
 * @param blocks Sector count; 1..511 for external DMA, otherwise 1..65535.
 * @return SD_OK on DMA acceptance or blocking completion; otherwise an error status.
 * @note Buffers must be four-byte aligned (32 for Cortex-M7 DMA) and DMA-accessible.
 * Keep DMA buffers untouched until sd_wait() completes successfully.
 */
sd_status_e sd_read(sd_t *obj, uint8_t *buffer, uint32_t address, uint32_t blocks);
/**
 * @brief Write consecutive 512-byte logical sectors.
 * @param obj Initialized controller.
 * @param[in] buffer Source of at least blocks * 512 bytes.
 * @param address First logical sector.
 * @param blocks Sector count; 1..511 for external DMA, otherwise 1..65535.
 * @return SD_OK on DMA acceptance or blocking completion; otherwise an error status.
 * @note Alignment and lifetime requirements match sd_read(). Keep the source
 * unchanged until transfer and card programming complete.
 */
sd_status_e sd_write(sd_t *obj, const uint8_t *buffer, uint32_t address, uint32_t blocks);
/**
 * @brief Erase an inclusive range and wait for card readiness.
 * @param obj Initialized controller.
 * @param start_address First logical sector.
 * @param end_address Last logical sector.
 * @return SD_OK, SD_TIMEOUT or SD_ERROR.
 */
sd_status_e sd_erase(sd_t *obj, uint32_t start_address, uint32_t end_address);
/**
 * @brief Return the peripheral kernel input clock in Hz, not the divided card clock.
 * @param obj Controller used to select the clock source.
 */
uint32_t sd_getClkFreq(sd_t *obj);
/**
 * @brief Return the active SD/MMC HAL error mask, or a parameter error for null.
 * @param obj Controller to inspect.
 */
uint32_t sd_getError(const sd_t *obj);
/**
 * @brief Enable or disable recording of bounded operation snapshots.
 * @param obj Controller to configure.
 * @param enabled Whether recording is enabled.
 */
void sd_setLogging(sd_t *obj, bool enabled);
/**
 * @brief Clear retained operation snapshots.
 * @param obj Controller whose log is cleared.
 */
void sd_clearLog(sd_t *obj);
/**
 * @brief Return the retained entry count, or zero when storage is disabled.
 * @param obj Controller to inspect.
 */
uint32_t sd_getLogCount(const sd_t *obj);
/**
 * @brief Copy a retained operation snapshot.
 * @param obj Controller to inspect.
 * @param index Zero-based index, oldest first.
 * @param[out] entry Destination snapshot.
 * @return True if an entry was copied.
 */
bool sd_getLog(const sd_t *obj, uint32_t index, sd_log_entry_t *entry);
/**
 * @brief Configure a pull-up input for card detection and detach its previous EXTI.
 * Call it before sd_init
 * @param obj Controller to configure.
 * @param pin Detection pin.
 * @param level Active level: zero for low, nonzero for high.
 * @return True if configuration succeeds.
 */
bool sd_setDetectionInput(sd_t *obj, PinName pin, uint32_t level);
/**
 * @brief Disable the controller-owned detection EXTI registration.
 * @param obj Controller to update.
 */
void sd_detachDetectionInterrupt(sd_t *obj);
/**
 * @brief Return whether the detection pin matches its configured active level.
 * @param obj Controller to inspect.
 * @return False when detection is unconfigured.
 */
bool sd_isDetected(sd_t *obj);
/**
 * @brief Poll HAL, DMA and card readiness, finishing RX cache maintenance and logging.
 * @param obj Controller to poll.
 * @return True while busy; false also on error or an uninitialized controller.
 * @note Inspect sd_getError() to distinguish completion from failure.
 */
bool sd_isBusy(sd_t *obj);
/**
 * @brief Wait for transfer completion and card readiness; abort DMA on timeout.
 * @param obj Initialized controller.
 * @param timeout Maximum wait in milliseconds.
 * @return SD_OK, SD_TIMEOUT or SD_ERROR.
 */
sd_status_e sd_wait(sd_t *obj, uint32_t timeout);

/* Optional board overrides for SD signal setup/teardown. */
/**
 * @brief Weak board hook to configure active signal pins.
 * @param obj Controller with resolved pins and bus width.
 * @param params Reserved context; unused by the default implementation.
 */
void SDIO_MspInit(sd_t *obj, void *params);
/**
 * @brief Weak board hook to release active signal pins.
 * @param obj Controller with resolved pins.
 * @param params Reserved context; unused by the default implementation.
 */
void SDIO_MspDeInit(sd_t *obj, void *params);

#ifdef __cplusplus
}
#endif
#endif // STM32_SDIO_ENABLED
#endif
