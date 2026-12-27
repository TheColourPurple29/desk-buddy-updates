// Pin map for the ESP32-2424S012C (ESP32-C3, 1.28" round GC9A01, CST816D touch)
// The display SPI pins (MOSI 7, SCLK 6, CS 10, DC 2) live in TFT_eSPI_Setup.h.
#pragma once

#define PIN_LCD_BL    3      // backlight (PWM)

#define PIN_I2C_SDA   4      // touch controller I2C
#define PIN_I2C_SCL   5
#define PIN_TP_RST    1      // touch reset
#define PIN_TP_INT    0      // touch interrupt (not used by the sketch)
#define TOUCH_ADDR    0x15   // CST816D

// No motion sensor on this board. Set to 1 only if you wire a QMI8658 to SDA/SCL.
#define HAS_IMU       0
#define IMU_ADDR      0x6B
