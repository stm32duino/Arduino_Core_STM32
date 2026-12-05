#include <Arduino.h>
#include <SDIO.h>

// Set to 1 for MMC/eMMC 8-bit validation. H562 in LQFP64 can only use
// MMC 1/4-bit: change VALIDATION_WIDTH accordingly on that package.
#ifndef SDIO_VALIDATION_MMC
#define SDIO_VALIDATION_MMC 0
#endif

#if defined(STM32_SDIO_ENABLED) && \
    ((!SDIO_VALIDATION_MMC && defined(HAL_SD_MODULE_ENABLED)) || \
     (SDIO_VALIDATION_MMC && defined(HAL_MMC_MODULE_ENABLED)))
#include <SDIOExampleClock.h>

#ifndef SDIO_VALIDATION_WIDTH
#define SDIO_VALIDATION_WIDTH (SDIO_VALIDATION_MMC ? SDIO_MODE_8B : SDIO_MODE_4B)
#endif
#ifndef SDIO_VALIDATION_CLOCK
#define SDIO_VALIDATION_CLOCK 15000000U
#endif

alignas(32) static uint8_t reference[1024];
alignas(32) static uint8_t received[1024];

static bool startCard(bool dma)
{
#if SDIO_VALIDATION_MMC
  return SDCard.beginMMC(dma);
#else
  return SDCard.begin(dma);
#endif
}

static void dumpLog()
{
  sd_log_entry_t entry;
  for (uint32_t i = 0; i < SDCard.getLogCount(); ++i) {
    if (!SDCard.getLog(i, entry)) { break; }
    Serial.print("t="); Serial.print(entry.timestamp);
    Serial.print(" op="); Serial.print((unsigned)entry.operation);
    Serial.print(" phase="); Serial.print((unsigned)entry.phase);
    Serial.print(" sector="); Serial.print(entry.address);
    Serial.print(" blocks="); Serial.print(entry.blocks);
    Serial.print(" status="); Serial.print((unsigned)entry.status);
    Serial.print(" error=0x"); Serial.print(entry.error, HEX);
    if (entry.registers_valid) {
      Serial.print(" CMD=0x"); Serial.print(entry.command, HEX);
      Serial.print(" ARG=0x"); Serial.print(entry.argument, HEX);
      Serial.print(" RESP1=0x"); Serial.print(entry.response[0], HEX);
    }
    Serial.println();
  }
}

static void fail(const char *step)
{
  Serial.print("FAIL: ");
  Serial.print(step);
  Serial.print(" HAL error=0x");
  Serial.println(SDCard.getError(), HEX);
  dumpLog();
  SDCard.end();
}

void setup()
{
  Serial.begin(115200);
  SDCard.setLogging();
  if (!SDCard.setClock(SDIO_VALIDATION_CLOCK)) { fail("requested clock"); return; }
  if (SDCard.setClock(0) || SDCard.setClock(SDIO_SPEED_CLOCK_MAX + 1U) ||
      SDCard.getClock() != SDIO_VALIDATION_CLOCK) {
    fail("clock validation"); return;
  }
  if (!SDIOExampleConfigureClock()) { fail("kernel clock"); return; }
  SDCard.setD0(PC_8);
  SDCard.setD1(PC_9);
  SDCard.setD2(PC_10);
  SDCard.setD3(PC_11);
  SDCard.setD4(PB_8);
  SDCard.setD5(PB_9);
  SDCard.setD6(PC_6);
  SDCard.setD7(PC_7);
  SDCard.setCMD(PD_2);
  SDCard.setSCK(PC_12);
  SDCard.setDataMode(SDIO_VALIDATION_WIDTH);
  if (!startCard(false)) { fail("polling init / pins"); return; }
  if (!SDCard.getActualClock() || SDCard.getActualClock() > SDCard.getClock() || SDCard.setClock(1000000U)) {
    fail("active clock validation"); return;
  }
  Serial.print("SD data clock (Hz): requested="); Serial.print(SDCard.getClock());
  Serial.print(" actual="); Serial.println(SDCard.getActualClock());
  if (!SDCard.read(reference, 0, 2)) { fail("polling read"); return; }
  SDCard.end();
  if (!startCard(true)) { fail("DMA init"); return; }
  for (unsigned i = 0; i < 100; ++i) {
    if (!SDCard.read(received, 0, 2) || !SDCard.wait(2000)) { fail("DMA read/wait"); return; }
    if (memcmp(reference, received, sizeof(reference)) != 0) { fail("DMA data comparison"); return; }
  }
#if SDIO_LOG_CAPACITY > 0
  sd_log_entry_t last;
  uint32_t count = SDCard.getLogCount();
  if (!count || count > SDIO_LOG_CAPACITY || !SDCard.getLog(count - 1U, last) ||
      last.operation != SD_LOG_READ || last.phase != SD_LOG_COMPLETE || last.status != SD_OK ||
      last.address != 0 || last.blocks != 2 || SDCard.getLog(count, last)) {
    fail("diagnostic history validation"); return;
  }
#endif
  Serial.println("PASS: polling and 100 DMA reads agree (sectors 0-1 unchanged)");
  SDCard.end();
  dumpLog();
}

#else
// The selected SD/MMC test requires a supported controller and HAL module.
void setup() {}
#endif

void loop() {}
