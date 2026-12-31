# Other people's work in Desk Buddy

Desk Buddy's finished programs are built with these. They belong to their authors, and each keeps its own licence.

| What | Version | Licence and full text |
|---|---|---|
| Arduino core for the ESP32 (Espressif and contributors) | 2.0.14 | LGPL 2.1: https://github.com/espressif/arduino-esp32/blob/2.0.14/LICENSE.md |
| ESP-IDF, inside the core (Espressif and others) | 4.4 | Apache 2.0, and others listed at https://docs.espressif.com/projects/esp-idf/en/v4.4/esp32/COPYRIGHT.html |
| TFT_eSPI (Bodmer and contributors, with parts from Adafruit) | 2.5.43 | See https://github.com/Bodmer/TFT_eSPI/blob/master/license.txt |
| ArduinoJson (Benoit Blanchon) | 7.4.2 | MIT: https://github.com/bblanchon/ArduinoJson/blob/v7.4.2/LICENSE.txt |

The start-up settings for the S3 board's speaker and microphone chips (ES8311 and ES7210, in `sound.h`) follow Espressif's own
drivers, Apache 2.0: https://github.com/espressif/esp-bsp

The install page loads ESP Web Tools (ESPHome, Apache 2.0): https://github.com/esphome/esp-web-tools

The code and build steps needed to rebuild the programs with a different version of these libraries are in this repository.
