/**
 * @file SDIO.cpp
 * @brief Arduino wrapper for controller ownership, media I/O and card detection.
 * based on ST's https://github.com/stm32duino/STM32SD/blob/main/src/bsp_sd.c
 */
#include "SDIO.h"

#if defined(STM32_SDIO_ENABLED)

SDIOClass SDCard;

// The core EXTI registration API has C++ linkage. Keep its bridge here.
/**
 * @brief Detach the owned card-detect EXTI registration through the C++ core API.
 * @param obj Controller whose detection interrupt is to be disabled.
 */
extern "C" void sd_detachDetectionInterrupt(sd_t *obj)
{
#if !defined(HAL_EXTI_MODULE_DISABLED)
  if (obj && obj->detection_interrupt) {
    stm32_interrupt_disable(obj->SD_detect_gpio_port, STM_GPIO_PIN(obj->pin_detect));
    obj->detection_interrupt = false;
  }
#else
  UNUSED(obj);
#endif
}

/**
 * @brief Construct an uninitialized SDIO/SDMMC controller.
 * @param pin_d0 Arduino D0 pin, or NC for automatic selection.
 * @param pin_d1 Arduino D1 pin, or NC for automatic selection.
 * @param pin_d2 Arduino D2 pin, or NC for automatic selection.
 * @param pin_d3 Arduino D3 pin, or NC for automatic selection.
 * @param pin_cmd Arduino command pin, or NC for automatic selection.
 * @param sclk Arduino clock pin, or NC for automatic selection.
 * @note PinMap defaults are resolved during initialization. All required
 * signals must belong to one controller; only one object may own it.
 */
SDIOClass::SDIOClass(uint32_t pin_d0, uint32_t pin_d1, uint32_t pin_d2, uint32_t pin_d3, uint32_t pin_cmd, uint32_t sclk)
{
  memset((void *)&_sd, 0, sizeof(_sd));
  _sd.pin_d0 = digitalPinToPinName(pin_d0);
  _sd.pin_d1 = digitalPinToPinName(pin_d1);
  _sd.pin_d2 = digitalPinToPinName(pin_d2);
  _sd.pin_d3 = digitalPinToPinName(pin_d3);
  _sd.pin_d4 = _sd.pin_d5 = _sd.pin_d6 = _sd.pin_d7 = NC;
  _sd.pin_cmd = digitalPinToPinName(pin_cmd);
  _sd.pin_sck = digitalPinToPinName(sclk);
  _sd.pin_detect = NC;
  _sd.busMode = SDIO_MODE_4B;
  _sd.requested_clock = SDIO_SPEED_CLOCK_DEFAULT;
}

/**
* @brief Initialize SD media, or MMC when eight-bit mode is selected.
* @param useDMA Request DMA; falls back to blocking transfers if HAL DMA is disabled.
* @return True if pins, media, clock negotiation and DMA setup succeed.
*/
bool SDIOClass::begin(bool useDMA)
{
  return sd_init(&_sd, _sd.requested_clock, _sd.busMode, useDMA) == SD_OK;
}

/**
 * @brief Initialize MMC/eMMC with the configured bus width and clock.
 * @param useDMA Request DMA; falls back to blocking transfers if HAL DMA is disabled.
 * @return True on successful initialization.
 * @note Eight-bit mode requires all eight data signals and HAL MMC support.
 */
bool SDIOClass::beginMMC(bool useDMA)
{
  return sd_init_mmc(&_sd, _sd.requested_clock, _sd.busMode, useDMA) == SD_OK;
}

/**
 * @brief Set the maximum data clock for the next initialization.
 * @param hz Requested frequency in Hz; must be nonzero.
 * @return False while initialized, above 52 MHz, or above 25 MHz in one-bit mode.
 * @note Initialization also enforces the media limit (SD: 50 MHz; MMC: 52 MHz),
 * negotiates High Speed above 25 MHz and selects a realizable peripheral clock.
 */
bool SDIOClass::setClock(uint32_t hz)
{
  if (_sd.initialized || !hz || hz > SDIO_SPEED_CLOCK_MAX ||
      (_sd.busMode == SDIO_MODE_1B && hz > 25000000U)) {
    return false;
  }
  _sd.requested_clock = hz;
  return true;
}

/**
 * @brief Stop transfers and release the controller, DMA resources and detection interrupt.
 */
void SDIOClass::end(void)
{
  sd_deinit(&_sd);
}


/**
 * @brief Configure a card-detect input with an internal pull-up.
 * @param ulPin Arduino pin number for the detection input.
 * @param ulLvl Active level: zero for low, nonzero for high.
 * @return True if the pin can be configured.
 */
bool SDIOClass::setDetectionInput(uint32_t ulPin, uint32_t ulLvl)
{
  bool ret = false;
  PinName p = digitalPinToPinName(ulPin);
  if (p != NC) {
    ret = sd_setDetectionInput(&_sd, p, ulLvl);
  }
  return ret;
}

/**
 * @brief Register a callback for both edges of the card-detect input.
 * @param callback Non-null function executed in EXTI interrupt context.
 * @return False if detection is unconfigured, callback is null or EXTI is disabled.
 * @note The historical spelling is retained for source compatibility.
 */
bool SDIOClass::setDetectionCallback(void (*callback)(void))
{
#if !defined(HAL_EXTI_MODULE_DISABLED)
  if (_sd.pin_detect != NC && callback != nullptr) {
#if STM32_CORE_VERSION < 0x03000000
    // Core 2.9 registers EXTI with GPIO port + HAL pin mask.
    stm32_interrupt_enable(_sd.SD_detect_gpio_port, STM_GPIO_PIN(_sd.pin_detect), callback, GPIO_MODE_IT_RISING_FALLING);
#else
    stm32_interrupt_enable(_sd.pin_detect, callback, GPIO_MODE_IT_RISING_FALLING);
#endif
    _sd.detection_interrupt = true;
    return true;
  }
#else
  UNUSED(callback);
#endif
  return false;
}

/**
 * @brief Return whether the configured detection input matches its active level.
 * @return False if no detection input is configured.
 */
bool SDIOClass::isDetected(void)
{
  return sd_isDetected(&_sd);
}

/**
 * @brief Poll transfer and card-programming progress.
 * @return True while HAL, DMA or card programming is busy.
 * @note False also occurs on error; inspect getError() or use wait().
 */
bool SDIOClass::isBusy(void)
{
  return sd_isBusy(&_sd);
}

/**
 * @brief Wait for transfer completion and card readiness.
 * @param timeout Maximum wait in milliseconds.
 * @return True on success; false on error or timeout.
 * @note A DMA timeout aborts the transfer before returning.
 */
bool SDIOClass::wait(uint32_t timeout)
{
  return sd_wait(&_sd, timeout) == SD_OK;
}

/**
 * @brief Read consecutive 512-byte logical sectors.
 * @param[out] buf Buffer for at least blocks * 512 bytes.
 * @param address First logical sector (not a byte address).
 * @param blocks Number of sectors.
 * @return True on blocking completion or acceptance of a DMA transfer.
 * @note With DMA, keep the buffer alive and untouched until wait() succeeds.
 * Buffers require four-byte alignment, or 32-byte alignment with Cortex-M7 DMA,
 * and must reside in DMA-accessible memory. Inspect getError() on failure.
 */
bool SDIOClass::read(void *buf, uint32_t address, size_t blocks)
{
  bool ret = false;
  if (sd_read(&_sd, (uint8_t *)buf, address, blocks) == 0) {
    ret = true;
  }
  return ret;
}

/**
 * @brief Write consecutive 512-byte logical sectors.
 * @param[in] buf Source containing at least blocks * 512 bytes.
 * @param address First logical sector (not a byte address).
 * @param blocks Number of sectors.
 * @return True on blocking completion or acceptance of a DMA transfer.
 * @note With DMA, retain the source unchanged until wait() succeeds, including
 * card programming. Alignment and memory requirements are the same as read().
 */
bool SDIOClass::write(const void *buf, uint32_t address, size_t blocks)
{
  bool ret = false;
  if (sd_write(&_sd, (const uint8_t *)buf, address, blocks) == 0) {
    ret = true;
  }
  return ret;
}

/**
 * @brief Erase an inclusive logical-sector range and wait for the card.
 * @param startAddress First 512-byte logical sector.
 * @param endAddress Last 512-byte logical sector.
 * @return True on successful completion.
 */
bool SDIOClass::erase(uint32_t startAddress, uint32_t endAddress)
{
  bool ret = false;
  if (sd_erase(&_sd, startAddress, endAddress) == 0) {
    ret = true;
  }
  return ret;
}

/**
 * @brief Select bus width before initialization.
 * @param mode SDIO_MODE_1B, SDIO_MODE_4B or SDIO_MODE_8B.
 * @note Changes are ignored while initialized. Eight-bit operation requires MMC/eMMC.
 */
void SDIOClass::setDataMode(uint8_t mode)
{
  setDataMode((SDIOMode)mode);
}

/**
 * @brief Select bus width before initialization.
 * @param mode SDIO_MODE_1B, SDIO_MODE_4B or SDIO_MODE_8B.
 * @note Changes are ignored while initialized. Eight-bit operation requires MMC/eMMC.
 */
void SDIOClass::setDataMode(SDIOMode mode)
{
  // Like pin setters, mode changes apply on the next begin().
  if (!_sd.initialized) {
    _sd.busMode = mode;
  }
}

/**
 * @brief Compatibility placeholder; performs no operation.
 * @param interruptNumber Ignored interrupt number.
 */
void SDIOClass::usingInterrupt(int interruptNumber)
{
  UNUSED(interruptNumber);
}

/**
* @brief Compatibility placeholder; performs no operation.
* @param interruptNumber Ignored interrupt number.
*/
void SDIOClass::notUsingInterrupt(int interruptNumber)
{
  UNUSED(interruptNumber);
}

/**
* @brief Compatibility placeholder; performs no operation.
*/
void SDIOClass::attachInterrupt(void)
{
  // Should be enableInterrupt()
}

/**
* @brief Compatibility placeholder; performs no operation.
*/
void SDIOClass::detachInterrupt(void)
{
  // Should be disableInterrupt()
}

#endif // STM32_SDIO_ENABLED

