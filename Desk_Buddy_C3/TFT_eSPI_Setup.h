// TFT_eSPI setup for the ESP32-2424S012C (ESP32-C3 + 1.28" round GC9A01)
// Copy this file over libraries/TFT_eSPI/User_Setup.h (keep a backup of the old one).

#define USER_SETUP_INFO "ESP32-2424S012C"

#define GC9A01_DRIVER
#define TFT_WIDTH  240
#define TFT_HEIGHT 240

#define TFT_MISO -1
#define TFT_MOSI  7
#define TFT_SCLK  6
#define TFT_CS   10
#define TFT_DC    2
#define TFT_RST  -1          // display reset is tied to the board reset

#define TFT_BL    3
#define TFT_BACKLIGHT_ON HIGH

// Fonts used by Desk Buddy (1, 2, 4 and 7)
#define LOAD_GLCD
#define LOAD_FONT2
#define LOAD_FONT4
#define LOAD_FONT6
#define LOAD_FONT7
#define LOAD_FONT8
#define LOAD_GFXFF
#define SMOOTH_FONT

#define SPI_FREQUENCY       80000000   // drop to 40000000 if you see glitches
#define SPI_READ_FREQUENCY  20000000
