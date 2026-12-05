/**
 * \file
 * \brief Arduino SDIO/SDMMC interface for SD and MMC/eMMC media.
 * based on ST's https://github.com/stm32duino/STM32SD/blob/main/src/SDIO.c
 */

#ifndef _SDIO_H_INCLUDED
#define _SDIO_H_INCLUDED

#include <Arduino.h>
#include "utility/sdio_com.h"

#if defined(STM32_SDIO_ENABLED)

/**
 * @brief Own one SDIO/SDMMC controller and its optional DMA resources.
 * @note Configure pins, width and clock before begin() or beginMMC().
 * Unspecified pins are resolved from the variant PinMap tables.
 * Instances cannot be copied and require serialized access.
 */
class SDIOClass {
  public:
    /**
     * @brief Construct an uninitialized controller with optional Arduino pin numbers.
     * @param pin_d0 Data signal D0, or NC for PinMap selection.
     * @param pin_d1 Data signal D1, or NC for PinMap selection.
     * @param pin_d2 Data signal D2, or NC for PinMap selection.
     * @param pin_d3 Data signal D3, or NC for PinMap selection.
     * @param pin_cmd Command signal, or NC for PinMap selection.
     * @param sclk Clock signal, or NC for PinMap selection.
     */
    SDIOClass(uint32_t pin_d0 = NC, uint32_t pin_d1 = NC, uint32_t pin_d2 = NC, uint32_t pin_d3 = NC, uint32_t pin_cmd = NC, uint32_t sclk = NC);
    /**
     * @brief Release owned resources by calling end().
     */
    ~SDIOClass()
    {
      end();
    }

    // setD0...D3/CMD/SCLK have to be called before begin()
    /**
     * @brief Configure the D0 signal before initialization.
     * @param pin Arduino pin number; NC requests automatic PinMap selection.
     */
    void setD0(uint32_t pin)
    {
      _sd.pin_d0 = digitalPinToPinName(pin);
    }
    /**
     * @brief Configure the D1 signal before initialization.
     * @param pin Arduino pin number; NC requests automatic PinMap selection.
     */
    void setD1(uint32_t pin)
    {
      _sd.pin_d1 = digitalPinToPinName(pin);
    }
    /**
     * @brief Configure the D2 signal before initialization.
     * @param pin Arduino pin number; NC requests automatic PinMap selection.
     */
    void setD2(uint32_t pin)
    {
      _sd.pin_d2 = digitalPinToPinName(pin);
    }
    /**
     * @brief Configure the D3 signal before initialization.
     * @param pin Arduino pin number; NC requests automatic PinMap selection.
     */
    void setD3(uint32_t pin)
    {
      _sd.pin_d3 = digitalPinToPinName(pin);
    }
    /**
     * @brief Configure the D4 signal before initialization.
     * @param pin Arduino pin number; NC requests automatic PinMap selection.
     */
    void setD4(uint32_t pin)
    {
      _sd.pin_d4 = digitalPinToPinName(pin);
    }
    /**
     * @brief Configure the D5 signal before initialization.
     * @param pin Arduino pin number; NC requests automatic PinMap selection.
     */
    void setD5(uint32_t pin)
    {
      _sd.pin_d5 = digitalPinToPinName(pin);
    }
    /**
     * @brief Configure the D6 signal before initialization.
     * @param pin Arduino pin number; NC requests automatic PinMap selection.
     */
    void setD6(uint32_t pin)
    {
      _sd.pin_d6 = digitalPinToPinName(pin);
    }
    /**
     * @brief Configure the D7 signal before initialization.
     * @param pin Arduino pin number; NC requests automatic PinMap selection.
     */
    void setD7(uint32_t pin)
    {
      _sd.pin_d7 = digitalPinToPinName(pin);
    }
    /**
     * @brief Configure the CMD signal before initialization.
     * @param pin Arduino pin number; NC requests automatic PinMap selection.
     */
    void setCMD(uint32_t pin)
    {
      _sd.pin_cmd = digitalPinToPinName(pin);
    };
    /**
     * @brief Configure the SCK signal before initialization.
     * @param pin Arduino pin number; NC requests automatic PinMap selection.
     */
    void setSCK(uint32_t pin)
    {
      _sd.pin_sck = digitalPinToPinName(pin);
    };

    /**
     * @brief Configure the D0 signal before initialization.
     * @param pin STM32 PinName; NC requests automatic PinMap selection.
     */
    void setD0(PinName pin)
    {
      _sd.pin_d0 = pin;
    }
    /**
     * @brief Configure the D1 signal before initialization.
     * @param pin STM32 PinName; NC requests automatic PinMap selection.
     */
    void setD1(PinName pin)
    {
      _sd.pin_d1 = pin;
    }
    /**
     * @brief Configure the D2 signal before initialization.
     * @param pin STM32 PinName; NC requests automatic PinMap selection.
     */
    void setD2(PinName pin)
    {
      _sd.pin_d2 = pin;
    }
    /**
     * @brief Configure the D3 signal before initialization.
     * @param pin STM32 PinName; NC requests automatic PinMap selection.
     */
    void setD3(PinName pin)
    {
      _sd.pin_d3 = pin;
    }
    /**
     * @brief Configure the D4 signal before initialization.
     * @param pin STM32 PinName; NC requests automatic PinMap selection.
     */
    void setD4(PinName pin)
    {
      _sd.pin_d4 = pin;
    }
    /**
     * @brief Configure the D5 signal before initialization.
     * @param pin STM32 PinName; NC requests automatic PinMap selection.
     */
    void setD5(PinName pin)
    {
      _sd.pin_d5 = pin;
    }
    /**
     * @brief Configure the D6 signal before initialization.
     * @param pin STM32 PinName; NC requests automatic PinMap selection.
     */
    void setD6(PinName pin)
    {
      _sd.pin_d6 = pin;
    }
    /**
     * @brief Configure the D7 signal before initialization.
     * @param pin STM32 PinName; NC requests automatic PinMap selection.
     */
    void setD7(PinName pin)
    {
      _sd.pin_d7 = pin;
    }
    /**
     * @brief Configure the CMD signal before initialization.
     * @param pin STM32 PinName; NC requests automatic PinMap selection.
     */
    void setCMD(PinName pin)
    {
      _sd.pin_cmd = pin;
    };
    /**
     * @brief Configure the SCK signal before initialization.
     * @param pin STM32 PinName; NC requests automatic PinMap selection.
     */
    void setSCK(PinName pin)
    {
      _sd.pin_sck = pin;
    };
    // Optional explicit controller selection, applied before begin().
    /**
     * @brief Select an SDIO/SDMMC controller before initialization.
     * @param instance Peripheral register address; pins must belong to this controller.
     */
    void setInstance(SD_TypeDef *instance)
    {
      _sd.requested_instance = instance;
    }

    // Returns false if pins, clock, card initialization or DMA setup fail.
    /**
     * @brief Initialize SD media, or MMC when eight-bit mode is selected.
     * @param useDma Request DMA; falls back to blocking transfers if HAL DMA is disabled.
     * @return True if pins, media, clock negotiation and DMA setup succeed.
     */
    bool begin(bool useDma = false);
    // MMC/eMMC in 1/4/8-bit mode. begin() also selects MMC for 8-bit mode.
    /**
     * @brief Initialize MMC/eMMC with the configured bus width and clock.
     * @param useDma Request DMA; falls back to blocking transfers if HAL DMA is disabled.
     * @return True on successful initialization.
     * @note Eight-bit mode requires all eight data signals and HAL MMC support.
     */
    bool beginMMC(bool useDma = false);
    /**
     * @brief Stop transfers and release the controller, DMA resources and detection interrupt.
     */
    void end(void);
    // Requested maximum data clock, applied by the next begin()/beginMMC().
    /**
     * @brief Set the maximum data clock for the next initialization.
     * @param hz Requested frequency in Hz; must be nonzero.
     * @return False while initialized, above 52 MHz, or above 25 MHz in one-bit mode.
     * @note Initialization also enforces the media limit (SD: 50 MHz; MMC: 52 MHz),
     * negotiates High Speed above 25 MHz and selects a realizable peripheral clock.
     */
    bool setClock(uint32_t hz);
    /**
     * @brief Return the requested maximum data clock in Hz.
     */
    uint32_t getClock(void) const
    {
      return _sd.requested_clock;
    }
    /**
     * @brief Return the configured data clock in Hz (zero when unavailable).
     */
    uint32_t getActualClock(void) const
    {
      return _sd.actual_clock;
    }
    /**
     * @brief Enable or disable bounded operation logging.
     * @param enabled Whether subsequent operations should be recorded.
     */
    void setLogging(bool enabled = true)
    {
      sd_setLogging(&_sd, enabled);
    }
    /**
     * @brief Discard retained diagnostic entries without changing the logging setting.
     */
    void clearLog(void)
    {
      sd_clearLog(&_sd);
    }
    /**
     * @brief Return the number of retained diagnostic entries.
     */
    uint32_t getLogCount(void) const
    {
      return sd_getLogCount(&_sd);
    }
    // Index 0 is the oldest retained entry. Entries are returned by copy.
    /**
     * @brief Copy a retained diagnostic entry.
     * @param index Zero-based index, oldest entry first.
     * @param[out] entry Destination for the copied snapshot.
     * @return False if the index is invalid or logging storage is disabled.
     */
    bool getLog(uint32_t index, sd_log_entry_t &entry) const
    {
      return sd_getLog(&_sd, index, &entry);
    }

    /* Addresses are 512-byte logical sectors. Polling calls wait for the
     * card; DMA calls start a transfer. Use wait() before reusing the buffer.
     */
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
    bool read(void *buf, uint32_t address, size_t blocks);
    /**
     * @brief Write consecutive 512-byte logical sectors.
     * @param[in] buf Source containing at least blocks * 512 bytes.
     * @param address First logical sector (not a byte address).
     * @param blocks Number of sectors.
     * @return True on blocking completion or acceptance of a DMA transfer.
     * @note With DMA, retain the source unchanged until wait() succeeds, including
     * card programming. Alignment and memory requirements are the same as read().
     */
    bool write(const void *buf, uint32_t address, size_t blocks);
    /**
     * @brief Erase an inclusive logical-sector range and wait for the card.
     * @param startAddress First 512-byte logical sector.
     * @param endAddress Last 512-byte logical sector.
     * @return True on successful completion.
     */
    bool erase(uint32_t startAddress, uint32_t endAddress);

    /**
     * @brief Configure a card-detect input with an internal pull-up.
     * applied before begin().
     * @param ulPin Arduino pin number for the detection input.
     * @param ulLvl Active level: zero for low, nonzero for high.
     * @return True if the pin can be configured.
     */
    bool setDetectionInput(uint32_t ulPin, uint32_t ulLvl);
    /**
     * @brief Register a callback for both edges of the card-detect input.
     * @param callback Non-null function executed in EXTI interrupt context.
     * @return False if detection is unconfigured, callback is null or EXTI is disabled.
     */
    bool setDetectionCallback(void (*callback)(void));
    /**
     * @brief Return whether the configured detection input matches its active level.
     * @return False if no detection input is configured.
     */
    bool isDetected(void);
    /**
     * @brief Poll transfer and card-programming progress.
     * @return True while HAL, DMA or card programming is busy.
     * @note False also occurs on error; inspect getError() or use wait().
     */
    bool isBusy(void);
    /**
     * @brief Wait for transfer completion and card readiness.
     * @param timeout Maximum wait in milliseconds.
     * @return True on success; false on error or timeout.
     * @note A DMA timeout aborts the transfer before returning.
     */
    bool wait(uint32_t timeout = SD_TRANSFER_TIMEOUT);
    /**
     * @brief Return the active SD or MMC HAL error bitmask.
     */
    uint32_t getError(void) const
    {
      return sd_getError(&_sd);
    }

    // Select before begin(); SD supports 1/4 bits, MMC/eMMC supports 1/4/8.
    /**
     * @brief Select bus width before initialization.
     * @details Accepts SDIO_MODE_1B, SDIO_MODE_4B or SDIO_MODE_8B.
     * @note Changes are ignored while initialized. Eight-bit operation requires MMC/eMMC.
     */
    void setDataMode(uint8_t);
    /**
     * @brief Select bus width before initialization.
     * @details Accepts SDIO_MODE_1B, SDIO_MODE_4B or SDIO_MODE_8B.
     * @note Changes are ignored while initialized. Eight-bit operation requires MMC/eMMC.
     */
    void setDataMode(SDIOMode);

    // Not implemented functions. Kept for compatibility.
    /**
     * @brief Compatibility placeholder; performs no operation.
     * @param interruptNumber Ignored interrupt number.
     */
    void usingInterrupt(int interruptNumber);
    /**
     * @brief Compatibility placeholder; performs no operation.
     * @param interruptNumber Ignored interrupt number.
     */
    void notUsingInterrupt(int interruptNumber);
    /**
     * @brief Compatibility placeholder; performs no operation.
     */
    void attachInterrupt(void);
    /**
     * @brief Compatibility placeholder; performs no operation.
     */
    void detachInterrupt(void);

    // Could be used to mix Arduino API and STM32Cube HAL API (ex: DMA). Use at your own risk.
    /**
     * @brief Return the SD HAL handle for advanced integration.
     * @warning Direct HAL access must not conflict with library-owned transfers.
     */
    inline SD_HandleTypeDef *getHandle(void)
    {
      return &(_sd.handle);
    }
#if defined(HAL_MMC_MODULE_ENABLED)
    /**
     * @brief Return the MMC HAL handle when HAL MMC support is enabled.
     * @warning Direct HAL access must not conflict with library-owned transfers.
     */
    MMC_HandleTypeDef *getMMCHandle(void)
    {
      return &_sd.mmc;
    }
#endif

    // The peripheral and DMA handles cannot be copied or moved.
    SDIOClass(const SDIOClass &) = delete;
    SDIOClass &operator=(const SDIOClass &) = delete;

  protected:
    // SD instance
    sd_t         _sd;
};
/** @brief Default Arduino SD/MMC controller object. */
// SDIO is reserved by CMSIS for the peripheral register address.
extern SDIOClass SDCard;

#endif // STM32_SDIO_ENABLED
#endif  // _SDIO_H_INCLUDED

