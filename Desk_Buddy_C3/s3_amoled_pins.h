// Pin map for the Waveshare ESP32-S3-Touch-AMOLED-1.75 (from Waveshare's hardware reference)
#pragma once

#define PIN_LCD_CS    12     // CO5300 AMOLED, QSPI
#define PIN_LCD_SCK   38
#define PIN_LCD_D0    4
#define PIN_LCD_D1    5
#define PIN_LCD_D2    6
#define PIN_LCD_D3    7
// The 1.75C (metal case, 32 MB) resets its screen and touch on other pins. Buddy checks which board he's on (board_s3.h).
bool s3Is175C();
#define PIN_LCD_RST   (s3Is175C() ? 1 : 39)
#define PIN_LCD_TE    13     // (not used yet)
#define LCD_COL_OFFSET 6     // the panel's first visible column
#define S3_QSPI_HZ    40000000   // 80000000 may work and draws faster; go back to 40000000 if you see glitches

#define PIN_I2C_SDA   15     // touch, motion, battery, clock and sound chips share this bus
#define PIN_I2C_SCL   14
#define PIN_TP_RST    (s3Is175C() ? 2 : 40)
#define PIN_TP_INT    11
#define TOUCH_ADDR    0x5A   // CST9217

#define HAS_IMU       1
#define IMU_ADDR      0x6B   // QMI8658
#define PMU_ADDR      0x34   // AXP2101 battery and power chip

// For the next steps (voice): not used by 2.8
#define PIN_I2S_MCLK  (s3Is175C() ? 16 : 42)
#define PIN_I2S_BCLK  9
#define PIN_I2S_WS    45
#define PIN_I2S_DOUT  8      // to the speaker codec, ES8311 at 0x18
#define PIN_I2S_DIN   10     // from the microphone chip, ES7210 at 0x40
#define PIN_AMP_EN    46
#define PIN_SD_CLK    2       // (the 1.75C has no card slot: these are its reset pins)
#define PIN_SD_CMD    1
#define PIN_SD_D0     3
