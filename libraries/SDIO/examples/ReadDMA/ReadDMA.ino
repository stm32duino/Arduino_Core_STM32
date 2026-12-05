#include <Arduino.h>
#include <SDIO.h>

#if defined(STM32_SDIO_ENABLED) && defined(HAL_SD_MODULE_ENABLED)
#include <SDIOExampleClock.h>

// Keep the buffer in DMA-accessible SRAM, aligned to a 32-bit word.
alignas(32) uint8_t sector[512];
bool cardReady;

void setup()
{
  Serial.begin(115200);
  if (!SDIOExampleConfigureClock()) {
    Serial.println("SDMMC kernel clock configuration failed");
    return;
  }
#if defined(STM32F446xx) || defined(STM32F407xx)
  SDCard.setD0(PC_8);
  SDCard.setD1(PC_9);
  SDCard.setD2(PC_10);
  SDCard.setD3(PC_11);
  SDCard.setSCK(PC_12);
  SDCard.setCMD(PD_2);
#endif
  SDCard.setDataMode(SDIO_MODE_4B);
  cardReady = SDCard.begin(true);
  if (!cardReady) {
    Serial.print("SD initialization failed: ");
    Serial.println(SDCard.getError(), HEX);
    return;
  }

  // Addresses are logical 512-byte sectors, including on SDSC cards.
  // DMA read/write return when the transfer starts. Wait before using data.
  if (!SDCard.read(sector, 0, 1) || !SDCard.wait(1000)) {
    Serial.print("SD read failed: ");
    Serial.println(SDCard.getError(), HEX);
  } else {
    Serial.println("Sector 0 read successfully");
    for (unsigned i = 0; i < 32; ++i) {
      Serial.print(sector[i], HEX);
      Serial.print(' ');
    }
    Serial.println();
  }
  SDCard.end();
}

#else
// Keep the sketch buildable on targets without SDIO/SDMMC or HAL SD support.
void setup() {}
#endif

void loop() {}
