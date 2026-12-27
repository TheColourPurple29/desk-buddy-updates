// ============================================================================
//  board.h (2.8) - which board is this? Everything else in Buddy is the same on both.
//    ESP32-2424S012C                 ESP32-C3, 1.28" round LCD, 240 x 240
//    Waveshare S3-Touch-AMOLED-1.75  ESP32-S3, 1.75" round AMOLED, 466 x 466
//  The Arduino IDE sets this by itself from Tools > Board.
// ============================================================================
#pragma once
#include <TFT_eSPI.h>

#if CONFIG_IDF_TARGET_ESP32S3
  #define BUDDY_S3 1
#else
  #define BUDDY_S3 0
#endif

#if BUDDY_S3
  #include "s3_amoled_pins.h"
  #include "board_s3.h"
  BuddyScreen  tft;
  BuddyCanvas  spr(&tft);
  #define BOARD_NAME    "Waveshare S3 AMOLED 1.75"
  #define BOARD_ID      "desk-buddy-s3"          // must match "board" in the update note on GitHub
  #define BOARD_NOTE    "buddy-s3.json"
  #define BOARD_BIN     "Desk_Buddy_S3.bin"
  #define BOARD_CHIP    9                        // ESP32-S3, as written inside a program file
#else
  #include "c3_round_pins.h"
  TFT_eSPI     tft;
  TFT_eSprite  spr(&tft);
  #define BOARD_NAME    "ESP32-2424S012C"
  #define BOARD_ID      "desk-buddy-c3"
  #define BOARD_NOTE    "buddy.json"
  #define BOARD_BIN     "Desk_Buddy_C3.ino.bin"
  #define BOARD_CHIP    5                        // ESP32-C3
  #define CANVAS_PX     240
#endif

// ---- the frame buffer ------------------------------------------------------
// C3: 115 KB of the only RAM there is. A secure connection needs about 45 KB, so when memory is short the
// network side can ask for a "slim" canvas (8-bit colour, half the size) for a few seconds.
volatile bool canvasSlimReq = false;
bool canvasSlim = false;

bool canvasCreate(bool slim) {
#if BUDDY_S3
  canvasSlim = false;
  return spr.createCanvas();
#else
  if (spr.created()) spr.deleteSprite();
  spr.setAttribute(PSRAM_ENABLE, false);
  spr.setColorDepth(slim ? 8 : 16);
  if (spr.createSprite(240, 240)) { canvasSlim = slim; return true; }
  spr.setColorDepth(8);
  canvasSlim = true;
  return spr.createSprite(240, 240) != nullptr;
#endif
}

void canvasBrain(uint32_t now) {                 // main loop: change over when asked
#if !BUDDY_S3
  static uint32_t retryAt = 0;
  if (canvasSlimReq && !canvasSlim) canvasCreate(true);
  else if (!canvasSlimReq && canvasSlim && (int32_t)(now - retryAt) >= 0) {
    canvasCreate(false);
    if (canvasSlim) retryAt = now + 10000;       // no room for full colour yet: try again shortly
  }
#endif
}
