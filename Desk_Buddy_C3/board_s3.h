// ============================================================================
//  board_s3.h (2.8) - the Waveshare ESP32-S3-Touch-AMOLED-1.75
//  Three parts: the AMOLED panel driver (CO5300 over QSPI), a canvas that takes
//  Buddy's 240 x 240 drawing and draws it at the panel's full 466 x 466, and the
//  touch and battery chips. TFT_eSPI is only used for drawing into memory here,
//  so its User_Setup.h doesn't need to change between the two boards.
// ============================================================================
#pragma once
#include <driver/spi_master.h>
#include <esp_heap_caps.h>
#include <esp_flash.h>

// ---- which board is it? The standard 1.75 has 16 MB of flash, the 1.75C has 32 MB ----
bool s3Is175C() {
  static int8_t c = -1;
  if (c < 0) { uint32_t id = 0; c = esp_flash_read_id(NULL, &id) == ESP_OK && (id & 0xFF) == 0x19; }      // the last byte is the size: 0x18 = 16 MB, 0x19 = 32 MB
  return c;
}

#define CANVAS_PX  466
static const float K = CANVAS_PX / 240.0f;               // one of Buddy's pixels = 1.94 real ones
static inline int32_t kr(float v) { return (int32_t)lroundf(v * K); }

// ---- which way up is the picture? (moves.h turns it) ----
uint8_t s3Quarter = 0;                                   // quarter turns anticlockwise, where the picture is or is heading
float   s3Turn = 0;                                      // the same in degrees, right now: in between while it swings round

// ---- panel ----
class S3Panel {
  spi_device_handle_t dev_ = nullptr;
  enum { LINES = 16 };                                    // rows sent at a time
  uint16_t* buf_[2] = { nullptr, nullptr };
  spi_transaction_ext_t tr_[2];

  void cmd(uint8_t c, const uint8_t* d = nullptr, size_t n = 0) {
    spi_transaction_ext_t t; memset(&t, 0, sizeof(t));
    t.base.flags = SPI_TRANS_MULTILINE_CMD | SPI_TRANS_MULTILINE_ADDR;
    t.base.cmd = 0x02; t.base.addr = (uint32_t)c << 8;
    if (n) {
      t.base.flags |= SPI_TRANS_USE_TXDATA;
      memcpy(t.base.tx_data, d, n > 4 ? 4 : n);
      t.base.length = (n > 4 ? 4 : n) * 8;
    }
    digitalWrite(PIN_LCD_CS, LOW);
    spi_device_polling_transmit(dev_, &t.base);
    digitalWrite(PIN_LCD_CS, HIGH);
  }
  void cmd1(uint8_t c, uint8_t v) { cmd(c, &v, 1); }

  // Copy rows y..y+n-1 of the turned picture into out. The picture is in slow memory, which likes to be read along
  // its rows, so a quarter turn walks its rows and writes columns, and any other angle works in 16 x 16 tiles.
  void rows(const uint16_t* px, int y, int n, uint16_t* out) {
    const int W = CANVAS_PX, E = CANVAS_PX - 1;
    float a = fmodf(s3Turn, 360); if (a < 0) a += 360;
    if (a < 0.05f || a > 359.95f) { memcpy(out, px + y * W, n * W * 2); return; }
    if (fabsf(a - 180) < 0.05f) { for (int j = 0; j < n; j++) { const uint16_t* s = px + (E - y - j) * W + E; uint16_t* o = out + j * W; for (int x = 0; x < W; x++) *o++ = *s--; } return; }
    if (fabsf(a - 90) < 0.05f)  { for (int x = 0; x < W; x++) { const uint16_t* s = px + x * W + (E - y); for (int j = 0; j < n; j++) out[j * W + x] = s[-j]; } return; }
    if (fabsf(a - 270) < 0.05f) { for (int x = 0; x < W; x++) { const uint16_t* s = px + (E - x) * W + y; for (int j = 0; j < n; j++) out[j * W + x] = s[j]; } return; }
    const float r = a * 0.0174532925f, M = E / 2.0f;
    const int32_t c = (int32_t)(cosf(r) * 65536), s = (int32_t)(sinf(r) * 65536);
    int16_t half[LINES];
    for (int j = 0; j < n; j++) { float d = y + j - M; half[j] = d < 231.5f && d > -231.5f ? (int16_t)sqrtf(231.5f * 231.5f - d * d) : 0; }
    memset(out, 0, n * W * 2);                            // (outside the round screen)
    for (int tx = 0; tx < W; tx += 16)
      for (int j = 0; j < n; j++) {
        int x0 = tx, x1 = tx + 16, lo = (int)M - half[j] + 1, hi = (int)M + half[j];
        if (x0 < lo) x0 = lo;
        if (x1 > hi) x1 = hi;
        if (x0 >= x1) continue;
        float dx = x0 - M, dy = y + j - M;
        int32_t sx = (int32_t)((M + 0.5f) * 65536 + dx * c - dy * s), sy = (int32_t)((M + 0.5f) * 65536 + dx * s + dy * c);
        uint16_t* o = out + j * W + x0;
        for (int x = x0; x < x1; x++) { *o++ = px[(sy >> 16) * W + (sx >> 16)]; sx += c; sy += s; }
      }
  }

public:
  bool begin() {
    pinMode(PIN_LCD_CS, OUTPUT); digitalWrite(PIN_LCD_CS, HIGH);
    pinMode(PIN_LCD_RST, OUTPUT);
    digitalWrite(PIN_LCD_RST, HIGH); delay(10);
    digitalWrite(PIN_LCD_RST, LOW);  delay(20);
    digitalWrite(PIN_LCD_RST, HIGH); delay(200);

    spi_bus_config_t bus; memset(&bus, 0, sizeof(bus));
    bus.sclk_io_num = PIN_LCD_SCK;
    bus.mosi_io_num = PIN_LCD_D0; bus.miso_io_num = PIN_LCD_D1;
    bus.quadwp_io_num = PIN_LCD_D2; bus.quadhd_io_num = PIN_LCD_D3;
    bus.max_transfer_sz = CANVAS_PX * LINES * 2 + 8;
    bus.flags = SPICOMMON_BUSFLAG_MASTER | SPICOMMON_BUSFLAG_GPIO_PINS;
    if (spi_bus_initialize(SPI2_HOST, &bus, SPI_DMA_CH_AUTO) != ESP_OK) return false;
    spi_device_interface_config_t dc; memset(&dc, 0, sizeof(dc));
    dc.command_bits = 8; dc.address_bits = 24;
    dc.mode = 0; dc.clock_speed_hz = S3_QSPI_HZ;
    dc.spics_io_num = -1; dc.flags = SPI_DEVICE_HALFDUPLEX; dc.queue_size = 2;
    if (spi_bus_add_device(SPI2_HOST, &dc, &dev_) != ESP_OK) return false;
    for (int i = 0; i < 2; i++) {
      buf_[i] = (uint16_t*)heap_caps_malloc(CANVAS_PX * LINES * 2, MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
      if (!buf_[i]) return false;
    }
    cmd(0x11); delay(120);                                // wake up
    cmd1(0xFE, 0x00); cmd1(0xC4, 0x80);                   // normal commands, QSPI
    cmd1(0x3A, 0x55);                                     // 16-bit colour
    cmd1(0x53, 0x20); cmd1(0x63, 0xFF);                   // brightness control on
    cmd(0x29);                                            // display on
    cmd1(0x51, 0x00); cmd1(0x58, 0x00);
    delay(10);
    return true;
  }
  void brightness(uint8_t v) { if (dev_) cmd1(0x51, v); }

  // Send a whole frame (sprite memory already has the byte order the panel wants).
  // The next strip is copied out of PSRAM while the last one is still being sent.
  void push(const uint16_t* px) {
    if (!dev_ || !px) return;
    const uint8_t col[4] = { 0, LCD_COL_OFFSET, (uint8_t)((CANVAS_PX - 1 + LCD_COL_OFFSET) >> 8), (uint8_t)((CANVAS_PX - 1 + LCD_COL_OFFSET) & 0xFF) };
    const uint8_t row[4] = { 0, 0, (uint8_t)((CANVAS_PX - 1) >> 8), (uint8_t)((CANVAS_PX - 1) & 0xFF) };
    cmd(0x2A, col, 4); cmd(0x2B, row, 4);
    digitalWrite(PIN_LCD_CS, LOW);
    int inFlight = 0, b = 0;
    spi_transaction_t* done;
    for (int y = 0; y < CANVAS_PX; y += LINES) {
      int n = CANVAS_PX - y; if (n > LINES) n = LINES;
      if (inFlight == 2) { spi_device_get_trans_result(dev_, &done, portMAX_DELAY); inFlight--; }
      rows(px, y, n, buf_[b]);
      spi_transaction_ext_t& t = tr_[b];
      memset(&t, 0, sizeof(t));
      t.base.flags = SPI_TRANS_MODE_QIO;
      if (y == 0) { t.base.cmd = 0x32; t.base.addr = 0x002C00; }
      else t.base.flags |= SPI_TRANS_VARIABLE_CMD | SPI_TRANS_VARIABLE_ADDR | SPI_TRANS_VARIABLE_DUMMY;   // just more pixels
      t.base.length = n * CANVAS_PX * 16;
      t.base.tx_buffer = buf_[b];
      spi_device_queue_trans(dev_, &t.base, portMAX_DELAY);
      inFlight++; b ^= 1;
    }
    while (inFlight--) spi_device_get_trans_result(dev_, &done, portMAX_DELAY);
    digitalWrite(PIN_LCD_CS, HIGH);
  }
};
S3Panel panel;

// ---- canvas: same calls as TFT_eSprite, in Buddy's 240 x 240 coordinates ----
// (It holds a sprite instead of extending one: TFT_eSPI's own shapes call drawPixel and friends
//  internally, and those must not be scaled a second time.)
class BuddyScreen;
class BuddyCanvas {
  TFT_eSPI     gfx_;                                      // never started: the sprite just needs a parent
  TFT_eSprite  s_;
  bool         ok_ = false;
  // Buddy's font numbers -> a font that is crisp at this size
  uint8_t font(uint8_t f) {
    s_.setTextSize(1);
    switch (f) {
      case 1: return 2;
      case 2: return 4;
      case 4: s_.setFreeFont(&FreeSans24pt7b); return 1;
      default: s_.setTextSize(2); return f;               // 6, 7, 8: the big numbers, doubled
    }
  }
public:
  uint32_t textcolor = 0xFFFF;
  BuddyCanvas(BuddyScreen*) : s_(&gfx_) {}
  bool createCanvas() {
    s_.setColorDepth(16);
    s_.setAttribute(PSRAM_ENABLE, true);
    ok_ = s_.createSprite(CANVAS_PX, CANVAS_PX) != nullptr;
    return ok_;
  }
  bool   created() { return ok_; }
  int8_t getColorDepth() { return 16; }
  void*  getPointer() { return s_.getPointer(); }
  void   pushSprite(int32_t, int32_t) { if (ok_) panel.push((const uint16_t*)s_.getPointer()); }
  uint16_t alphaBlend(uint8_t a, uint16_t f, uint16_t b) { return gfx_.alphaBlend(a, f, b); }

  void fillSprite(uint32_t c) { s_.fillSprite(c); }
  // rectangles: both edges are rounded, so neighbours always meet
  void fillRect(float x, float y, float w, float h, uint32_t c) { int32_t a = kr(x), b = kr(y); s_.fillRect(a, b, kr(x + w) - a, kr(y + h) - b, c); }
  void drawRect(float x, float y, float w, float h, uint32_t c) {
    int32_t a = kr(x), b = kr(y), ww = kr(x + w) - a, hh = kr(y + h) - b;
    s_.drawRect(a, b, ww, hh, c); s_.drawRect(a + 1, b + 1, ww - 2, hh - 2, c);
  }
  void drawFastHLine(float x, float y, float w, uint32_t c) { fillRect(x, y, w, 1, c); }
  void drawFastVLine(float x, float y, float h, uint32_t c) { fillRect(x, y, 1, h, c); }
  void drawPixel(float x, float y, uint32_t c) { fillRect(x, y, 1, 1, c); }
  void drawLine(float x0, float y0, float x1, float y1, uint32_t c) { s_.drawWideLine((x0 + 0.5f) * K, (y0 + 0.5f) * K, (x1 + 0.5f) * K, (y1 + 0.5f) * K, 1.9f, c); }
  void drawWideLine(float x0, float y0, float x1, float y1, float w, uint32_t c, uint32_t bg = 0x00FFFFFF) { s_.drawWideLine(x0 * K, y0 * K, x1 * K, y1 * K, w * K, c, bg); }
  void drawWedgeLine(float x0, float y0, float x1, float y1, float r0, float r1, uint32_t c, uint32_t bg = 0x00FFFFFF) { s_.drawWedgeLine(x0 * K, y0 * K, x1 * K, y1 * K, r0 * K, r1 * K, c, bg); }
  void fillCircle(float x, float y, float r, uint32_t c) { s_.fillSmoothCircle(kr(x + 0.5f), kr(y + 0.5f), kr(r + 0.3f), c); }
  void fillSmoothCircle(float x, float y, float r, uint32_t c, uint32_t bg = 0x00FFFFFF) { s_.fillSmoothCircle(kr(x + 0.5f), kr(y + 0.5f), kr(r + 0.3f), c, bg); }
  void drawCircle(float x, float y, float r, uint32_t c) {
    int32_t a = kr(x + 0.5f), b = kr(y + 0.5f), rr = kr(r);
    s_.drawCircle(a, b, rr, c); s_.drawCircle(a, b, rr + 1, c);
  }
  void drawSmoothCircle(float x, float y, float r, uint32_t c, uint32_t bg) { drawSmoothArc(x, y, r + 1, r - 1, 0, 360, c, bg); }
  void drawSmoothArc(float x, float y, float r, float ir, uint32_t a0, uint32_t a1, uint32_t c, uint32_t bg, bool ends = false) { s_.drawSmoothArc(kr(x + 0.5f), kr(y + 0.5f), kr(r), kr(ir), a0, a1, c, bg, ends); }
  void fillEllipse(float x, float y, float rx, float ry, uint16_t c) { s_.fillEllipse(kr(x + 0.5f), kr(y + 0.5f), kr(rx), kr(ry), c); }
  void fillTriangle(float x0, float y0, float x1, float y1, float x2, float y2, uint32_t c) { s_.fillTriangle(kr(x0), kr(y0), kr(x1), kr(y1), kr(x2), kr(y2), c); }
  void fillSmoothRoundRect(float x, float y, float w, float h, float r, uint32_t c, uint32_t bg = 0x00FFFFFF) { int32_t a = kr(x), b = kr(y); s_.fillSmoothRoundRect(a, b, kr(x + w) - a, kr(y + h) - b, kr(r), c, bg); }
  void fillRoundRect(float x, float y, float w, float h, float r, uint32_t c) { fillSmoothRoundRect(x, y, w, h, r, c); }
  void drawRoundRect(float x, float y, float w, float h, float r, uint32_t c) {
    int32_t a = kr(x), b = kr(y), ww = kr(x + w) - a, hh = kr(y + h) - b, rr = kr(r);
    s_.drawRoundRect(a, b, ww, hh, rr, c); s_.drawRoundRect(a + 1, b + 1, ww - 2, hh - 2, rr - 1, c);
  }

  void setTextDatum(uint8_t d) { s_.setTextDatum(d); }
  void setTextColor(uint16_t c) { textcolor = c; s_.setTextColor(c); }
  void setTextColor(uint16_t c, uint16_t bg) { textcolor = c; s_.setTextColor(c, bg, true); }
  int16_t textWidth(const char* t, uint8_t f) { uint8_t g = font(f); return (int16_t)ceilf(s_.textWidth(t, g) / K); }
  int16_t drawString(const char* t, float x, float y, uint8_t f) { uint8_t g = font(f); return (int16_t)(s_.drawString(t, kr(x), kr(y), g) / K); }
};
extern BuddyCanvas spr;

// ---- "the screen itself": the update screens draw straight to it ----
class BuddyScreen {
public:
  void init() {
    if (!panel.begin()) Serial.println("Screen: the AMOLED didn't start");
    if (!spr.createCanvas()) Serial.println("Screen: no PSRAM - set Tools > PSRAM to \"OPI PSRAM\"");
  }
  void setRotation(uint8_t) {}
  void fillScreen(uint32_t c) { spr.fillSprite(c); }
  void setTextDatum(uint8_t d) { spr.setTextDatum(d); }
  void setTextColor(uint16_t c, uint16_t bg) { spr.setTextColor(c, bg); }
  void drawSmoothArc(float x, float y, float r, float ir, uint32_t a0, uint32_t a1, uint32_t c, uint32_t bg, bool e = false) { spr.drawSmoothArc(x, y, r, ir, a0, a1, c, bg, e); }
  int16_t drawString(const char* t, float x, float y, uint8_t f) { int16_t w = spr.drawString(t, x, y, f); spr.pushSprite(0, 0); return w; }
  uint16_t alphaBlend(uint8_t a, uint16_t f, uint16_t b) { return spr.alphaBlend(a, f, b); }
};

// ---- touch: CST9217 ----
uint8_t touchFlip = 0;                                    // bit 0 mirror x, 1 mirror y, 2 swap (found by the "tap the dot" check)

bool s3TouchRaw(int16_t& x, int16_t& y) {                 // 0..239, before touchFlip
  uint8_t b[15];
  Wire.beginTransmission(TOUCH_ADDR);
  Wire.write(0xD0); Wire.write(0x00);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom((uint8_t)TOUCH_ADDR, (uint8_t)sizeof(b)) != sizeof(b)) return false;
  for (size_t i = 0; i < sizeof(b); i++) b[i] = Wire.read();
  Wire.beginTransmission(TOUCH_ADDR);                     // "got it"
  Wire.write(0xD0); Wire.write(0x00); Wire.write(0xAB);
  Wire.endTransmission();
  uint8_t n = b[5] & 0x7F;
  if (b[6] != 0xAB || b[0] == 0xAB || n == 0 || n > 2 || (b[0] & 0x0F) != 0x06) return false;
  int rx = (b[1] << 4) | (b[3] >> 4), ry = (b[2] << 4) | (b[3] & 0x0F);
  if (rx > 480 || ry > 480) return false;
  x = constrain((int)(rx / K), 0, 239); y = constrain((int)(ry / K), 0, 239);
  return true;
}
void s3TouchFlip(int16_t& x, int16_t& y) {
  if (touchFlip & 4) { int16_t t = x; x = y; y = t; }
  if (touchFlip & 1) x = 239 - x;
  if (touchFlip & 2) y = 239 - y;
}
void s3TouchTurn(int16_t& x, int16_t& y) {                // a touch on the glass -> the same spot in the turned picture
  int16_t a = x, b = y;
  if (s3Quarter == 1) { x = 239 - b; y = a; }
  if (s3Quarter == 2) { x = 239 - a; y = 239 - b; }
  if (s3Quarter == 3) { x = b; y = 239 - a; }
}
// He asked for a tap at (200, 95): right of the middle, a little above it. Where it landed says how the panel is turned.
uint8_t s3FlipFromTap(int16_t rx, int16_t ry) {
  int dx = rx - 120, dy = ry - 120;
  uint8_t f = 0;
  if (abs(dy) > abs(dx)) { f |= 4; int t = dx; dx = dy; dy = t; }
  if (dx < 0) f |= 1;
  if (dy > 0) f |= 2;
  return f;
}

// ---- battery: AXP2101 ----
int     batPct = -1;                                      // -1 = no battery fitted, or not known
bool    batUsb = true;

int pmuRead(uint8_t reg) {
  Wire.beginTransmission(PMU_ADDR); Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return -1;
  if (Wire.requestFrom((uint8_t)PMU_ADDR, (uint8_t)1) != 1) return -1;
  return Wire.read();
}
void batteryUpdate(uint32_t now) {
  static uint32_t next = 0;
  if ((int32_t)(now - next) < 0) return;
  next = now + 20000;
  int st = pmuRead(0x00);
  if (st < 0) { batPct = -1; return; }
  batUsb = st & 0x20;                                     // USB power is good
  int p = (st & 0x08) ? pmuRead(0xA4) : -1;               // a battery is fitted: how full
  batPct = (p >= 0 && p <= 100) ? p : -1;
}
