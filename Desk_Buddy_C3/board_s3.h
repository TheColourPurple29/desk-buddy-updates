// ============================================================================
//  board_s3.h (3.5.2) - the Waveshare ESP32-S3-Touch-AMOLED-1.75
//  Three parts: the AMOLED panel driver (CO5300 over QSPI), a canvas that takes
//  Buddy's 240 x 240 drawing and draws it at the panel's full 466 x 466, and the
//  touch and battery chips. TFT_eSPI is only used for drawing into memory here,
//  so its User_Setup.h doesn't need to change between the two boards.
// ============================================================================
#pragma once
#include <driver/spi_master.h>
#include <esp_heap_caps.h>
#include <esp_flash.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/semphr.h>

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
    float a = fmodf(jobTurn_, 360); if (a < 0) a += 360;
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
    startTask();
    return true;
  }

  // ---- sending. Only the parts that changed go to the screen, and the other core does it while the next frame is drawn ----
public:
  struct Rect { int16_t x, y, w, h; };                    // on the glass, even numbers only (the panel insists)
  enum { RECTS = 32 };
private:
  Rect job_[RECTS]; int jobN_ = 0; const uint16_t* jobPx_ = nullptr; float jobTurn_ = 0;
  volatile int wantBright_ = -1;
  volatile bool wantFrame_ = false;
  TaskHandle_t task_ = nullptr;
  SemaphoreHandle_t idle_ = nullptr;                       // free = nothing is being sent

  // n rows of a rectangle, from a picture that's straight or a quarter turned
  static void grab(const uint16_t* px, int q, int x, int w, int y, int n, uint16_t* o) {
    const int W = CANVAS_PX, E = W - 1;
    if (q == 0) { for (int j = 0; j < n; j++) memcpy(o + j * w, px + (y + j) * W + x, w * 2); return; }
    if (q == 2) { for (int j = 0; j < n; j++) { const uint16_t* s = px + (E - y - j) * W + (E - x); for (int i = 0; i < w; i++) *o++ = *s--; } return; }
    for (int i = 0; i < w; i++) {                          // sideways: walk his rows, write columns
      if (q == 1) { const uint16_t* s = px + (x + i) * W + (E - y); for (int j = 0; j < n; j++) o[j * w + i] = s[-j]; }
      else        { const uint16_t* s = px + (E - x - i) * W + y;   for (int j = 0; j < n; j++) o[j * w + i] = s[j]; }
    }
  }
  static int quarterOf(float turn) { float a = fmodf(turn, 360); if (a < 0) a += 360; int q = (int)lroundf(a / 90); return fabsf(a - q * 90) < 0.05f ? q & 3 : -1; }
  void sendRect(const Rect& r) {
    const int q = quarterOf(jobTurn_), x1 = r.x + r.w - 1 + LCD_COL_OFFSET, x0 = r.x + LCD_COL_OFFSET, y1 = r.y + r.h - 1;
    const uint8_t col[4] = { (uint8_t)(x0 >> 8), (uint8_t)x0, (uint8_t)(x1 >> 8), (uint8_t)x1 }, row[4] = { (uint8_t)(r.y >> 8), (uint8_t)r.y, (uint8_t)(y1 >> 8), (uint8_t)y1 };
    cmd(0x2A, col, 4); cmd(0x2B, row, 4);
    digitalWrite(PIN_LCD_CS, LOW);
    const int most = q < 0 ? LINES : min(CANVAS_PX * LINES / r.w, 64);
    int inFlight = 0, b = 0;
    spi_transaction_t* done;
    for (int y = 0; y < r.h; ) {                           // the next strip is copied while the last one is being sent
      const int n = min(most, r.h - y);
      if (inFlight == 2) { spi_device_get_trans_result(dev_, &done, portMAX_DELAY); inFlight--; }
      if (q < 0) rows(jobPx_, r.y + y, n, buf_[b]); else grab(jobPx_, q, r.x, r.w, r.y + y, n, buf_[b]);
      spi_transaction_ext_t& t = tr_[b];
      memset(&t, 0, sizeof(t));
      t.base.flags = SPI_TRANS_MODE_QIO;
      if (y == 0) { t.base.cmd = 0x32; t.base.addr = 0x002C00; }
      else t.base.flags |= SPI_TRANS_VARIABLE_CMD | SPI_TRANS_VARIABLE_ADDR | SPI_TRANS_VARIABLE_DUMMY;   // just more pixels
      t.base.length = n * r.w * 16;
      t.base.tx_buffer = buf_[b];
      spi_device_queue_trans(dev_, &t.base, portMAX_DELAY);
      inFlight++; b ^= 1; y += n;
    }
    while (inFlight--) spi_device_get_trans_result(dev_, &done, portMAX_DELAY);
    digitalWrite(PIN_LCD_CS, HIGH);
  }
  void work() {
    int v = wantBright_; if (v >= 0) { wantBright_ = -1; cmd1(0x51, (uint8_t)v); }
    if (!wantFrame_) return;
    uint32_t t = micros();
    for (int i = 0; i < jobN_; i++) sendRect(job_[i]);
    wantFrame_ = false;
    sendUs = micros() - t;
  }
  static void taskFn(void* p) {
    S3Panel* me = (S3Panel*)p;
    for (;;) {
      ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
      if (me->wantFrame_) { me->work(); xSemaphoreGive(me->idle_); }
      else if (me->wantBright_ >= 0) me->work();
    }
  }
public:
  float lastTurn() { return jobTurn_; }
  volatile uint32_t sendUs = 0;                           // how long the last frame took to send
  void startTask() {                                      // (if it can't start, everything is simply sent from here instead)
    idle_ = xSemaphoreCreateBinary();
    if (!idle_) return;
    xSemaphoreGive(idle_);
    if (xTaskCreatePinnedToCore(taskFn, "screen", 4096, this, 3, &task_, 0) != pdPASS) task_ = nullptr;
  }
  void brightness(uint8_t v) {
    if (!dev_) return;
    wantBright_ = v;
    if (task_) xTaskNotifyGive(task_); else work();
  }
  void waitIdle() { if (task_) { xSemaphoreTake(idle_, portMAX_DELAY); xSemaphoreGive(idle_); } }
  // The rectangles are in Buddy's picture. They're turned here if the picture is.
  void push(const uint16_t* px, const Rect* r, int n, float turn) {
    if (!dev_ || !px) return;
    if (task_) xSemaphoreTake(idle_, portMAX_DELAY);
    const int q = quarterOf(turn), W = CANVAS_PX;
    jobN_ = 0; jobPx_ = px; jobTurn_ = turn;
    if (q < 0) { Rect all = { 0, 0, CANVAS_PX, CANVAS_PX }; job_[jobN_++] = all; }          // swinging round: all of it
    else for (int i = 0; i < n && i < RECTS; i++) {
      Rect c = r[i], o = c;
      if (q == 1) { o.x = c.y; o.y = W - c.x - c.w; o.w = c.h; o.h = c.w; }
      if (q == 2) { o.x = W - c.x - c.w; o.y = W - c.y - c.h; }
      if (q == 3) { o.x = W - c.y - c.h; o.y = c.x; o.w = c.h; o.h = c.w; }
      job_[jobN_++] = o;
    }
    wantFrame_ = true;
    if (task_) xTaskNotifyGive(task_); else work();
  }
};
S3Panel panel;


// ---- lines with round ends, a row at a time ----
// The library works out the distance to the line for every pixel around it. Here only the soft edge needs that: the middle of
// each row is simply filled in. It looks the same and takes a fraction of the time.
static inline uint16_t capMix(uint16_t f, uint16_t b, uint32_t a) {       // a: 0..32
  const uint32_t F = (f | ((uint32_t)f << 16)) & 0x07E0F81F, B = (b | ((uint32_t)b << 16)) & 0x07E0F81F, r = ((F * a + B * (32 - a)) >> 5) & 0x07E0F81F;
  return (uint16_t)(r | (r >> 16));
}
struct CapLine { float x0, y0, x1, y1, dx, dy, len, il2; };
static bool capRow(const CapLine& l, float y, float r, int& a, int& b) {    // where a line of half-width r crosses row y
  float lo = 1e9f, hi = -1e9f;
  float h = r * r - (y - l.y0) * (y - l.y0); if (h >= 0) { h = sqrtf(h); lo = l.x0 - h; hi = l.x0 + h; }
  h = r * r - (y - l.y1) * (y - l.y1); if (h >= 0) { h = sqrtf(h); lo = min(lo, l.x1 - h); hi = max(hi, l.x1 + h); }
  float p = -1e9f, q = 1e9f;                                // the straight part between the ends
  const float ky = y - l.y0;
  if (fabsf(l.dy) > 1e-4f) { const float m = ky * l.dx / l.dy, w = fabsf(r * l.len / l.dy); p = m - w; q = m + w; } else if (fabsf(ky) > r) q = -2e9f;
  if (fabsf(l.dx) > 1e-4f) { float u = -ky * l.dy / l.dx, v = (l.len * l.len - ky * l.dy) / l.dx; if (u > v) { const float t = u; u = v; v = t; } p = max(p, u); q = min(q, v); }
  else { const float t = ky * l.dy * l.il2; if (t < 0 || t > 1) q = -2e9f; }
  if (l.len > 0 && p <= q) { lo = min(lo, l.x0 + p); hi = max(hi, l.x0 + q); }
  if (lo > hi) return false;
  a = (int)ceilf(max(lo, -4.0f)); b = (int)floorf(min(hi, (float)CANVAS_PX + 4));
  return a <= b;
}
static void IRAM_ATTR capDraw(uint16_t* px, float x0, float y0, float x1, float y1, float r, uint16_t c) {
  CapLine l = { x0, y0, x1, y1, x1 - x0, y1 - y0, 0, 0 };
  const float l2 = l.dx * l.dx + l.dy * l.dy; if (l2 > 1e-6f) { l.len = sqrtf(l2); l.il2 = 1 / l2; } else { l.dx = l.dy = 0; }
  const uint16_t solid = (uint16_t)(c >> 8 | c << 8); const float R = r + 0.5f;
  const int Y0 = max(0, (int)ceilf(min(y0, y1) - R)), Y1 = min(CANVAS_PX - 1, (int)floorf(max(y0, y1) + R));
  for (int y = Y0; y <= Y1; y++) {
    int a, b, s, e; if (!capRow(l, y, R, a, b)) continue;
    if (r < 0.55f || !capRow(l, y, r - 0.47f, s, e)) { s = b + 1; e = b; }
    a = max(a, 0); b = min(b, CANVAS_PX - 1); s = max(s, a); e = min(e, b);
    uint16_t* row = px + y * CANVAS_PX;
    for (int x = a; x <= b; x++) {
      if (x == s && s <= e) { uint16_t* p = row + s; for (int n = e - s + 1; n > 0; n--) *p++ = solid; x = e; continue; }
      float ax = x - x0, ay = y - y0, t = (ax * l.dx + ay * l.dy) * l.il2; t = t < 0 ? 0 : t > 1 ? 1 : t; ax -= t * l.dx; ay -= t * l.dy;
      const int k = (int)((R - sqrtf(ax * ax + ay * ay)) * 32 + 0.5f);
      if (k <= 0) continue;
      if (k >= 32) { row[x] = solid; continue; }
      const uint16_t u = (uint16_t)(row[x] >> 8 | row[x] << 8), m = capMix(c, u, k); row[x] = (uint16_t)(m >> 8 | m << 8);
    }
  }
}

// ---- canvas: same calls as TFT_eSprite, in Buddy's 240 x 240 coordinates ----
// (It holds a sprite instead of extending one: TFT_eSPI's own shapes call drawPixel and friends
//  internally, and those must not be scaled a second time.)
// 3.5.2: there are two canvases, one being drawn while the other is sent. Each remembers which parts have something on them,
// in strips 16 pixels tall, so only those are wiped and sent. The rest of the screen is background and is left alone.
class BuddyScreen;
class BuddyCanvas {
  enum { BANDS = (CANVAS_PX + 15) / 16 };
  struct Band { int16_t a, b; };                          // from a up to (not including) b. a >= b: nothing there
  TFT_eSPI     gfx_;                                      // never started: the sprite just needs a parent
  TFT_eSprite  s0_, s1_;
  TFT_eSprite* s_;
  uint16_t*    px_[2] = { nullptr, nullptr };
  uint8_t      cur_ = 0;
  Band         used_[2][BANDS], shown_[BANDS];            // drawn on each canvas, and on the glass right now
  int32_t      base_[2] = { -1, -1 }, shownBase_ = -1;    // the background colour of each
  float        shownTurn_ = -999;
  bool         ok_ = false, lazy_ = false;
  uint16_t     lazyC_ = 0;
  const uint16_t* shownPx_ = nullptr;

  static void none(Band* b) { for (int i = 0; i < BANDS; i++) { b[i].a = CANVAS_PX; b[i].b = 0; } }
  static void paint(uint16_t* p, int n, uint16_t c) {     // c: the panel's byte order
    if (n > 0 && ((uintptr_t)p & 2)) { *p++ = c; n--; }
    uint32_t* q = (uint32_t*)p; const uint32_t v = c | (uint32_t)c << 16;
    for (; n >= 16; n -= 16) { q[0] = v; q[1] = v; q[2] = v; q[3] = v; q[4] = v; q[5] = v; q[6] = v; q[7] = v; q += 8; }
    p = (uint16_t*)q; while (n-- > 0) *p++ = c;
  }
  void wipe() {                                           // a fillSprite that was waiting to see if anything gets drawn on it
    lazy_ = false;
    const uint16_t c = (uint16_t)(lazyC_ >> 8 | lazyC_ << 8);
    uint16_t* p = px_[cur_]; Band* u = used_[cur_];
    if (base_[cur_] == lazyC_) { for (int i = 0; i < BANDS; i++) if (u[i].a < u[i].b) for (int y = i * 16; y < min(i * 16 + 16, CANVAS_PX); y++) paint(p + y * CANVAS_PX + u[i].a, u[i].b - u[i].a, c); }
    else { paint(p, CANVAS_PX * CANVAS_PX, c); base_[cur_] = lazyC_; }
    none(u);
  }
  void both(uint8_t d) { s0_.setTextDatum(d); s1_.setTextDatum(d); }
  // Buddy's font numbers -> a font that is crisp at this size
  uint8_t font(uint8_t f) {
    s_->setTextSize(1);
    switch (f) {
      case 1: return 2;
      case 2: return 4;
      case 4: s_->setFreeFont(&FreeSans24pt7b); return 1;
      default: s_->setTextSize(2); return f;              // 6, 7, 8: the big numbers, doubled
    }
  }
  uint8_t datum_ = 0;
  void markF(float x0, float y0, float x1, float y1) { mark((int)floorf(x0) - 2, (int)floorf(y0) - 2, (int)ceilf(x1) + 3, (int)ceilf(y1) + 3); }
public:
  uint32_t textcolor = 0xFFFF;
  uint32_t waitUs = 0, sentPx = 0;                        // how long the last frame waited for the screen, and how much was sent
  BuddyCanvas(BuddyScreen*) : s0_(&gfx_), s1_(&gfx_), s_(&s0_) {}
  bool createCanvas() {
    TFT_eSprite* S[2] = { &s0_, &s1_ };
    for (int i = 0; i < 2; i++) {
      S[i]->setColorDepth(16);
      S[i]->setAttribute(PSRAM_ENABLE, true);
      px_[i] = (uint16_t*)S[i]->createSprite(CANVAS_PX, CANVAS_PX);
      none(used_[i]);
    }
    none(shown_);
    ok_ = px_[0] && px_[1];
    return ok_;
  }
  bool   created() { return ok_; }
  const uint16_t* shownNow() { return shownPx_; }         // the picture on the glass (for checking)
  int8_t getColorDepth() { return 16; }
#ifdef SIM_CHECK
  int strays() { int n = 0; uint16_t c = (uint16_t)((uint16_t)shownBase_ >> 8 | (uint16_t)shownBase_ << 8); for (int y = 0; y < CANVAS_PX; y++) for (int x = 0; x < CANVAS_PX; x++) if ((x < shown_[y >> 4].a || x >= shown_[y >> 4].b) && shownPx_[y * CANVAS_PX + x] != c) n++; return n; }
#endif
  // For code that draws straight into memory. It must call mark() for what it draws, before it draws.
  void*  getPointer() { if (lazy_ && ok_) wipe(); return px_[cur_]; }
  void mark(int x0, int y0, int x1, int y1) {             // real pixels, x1 and y1 not included
    if (!ok_) return;
    if (lazy_) wipe();
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > CANVAS_PX) x1 = CANVAS_PX;
    if (y1 > CANVAS_PX) y1 = CANVAS_PX;
    if (x0 >= x1 || y0 >= y1) return;
    Band* u = used_[cur_];
    for (int i = y0 >> 4, e = (y1 - 1) >> 4; i <= e; i++) { if (x0 < u[i].a) u[i].a = x0; if (x1 > u[i].b) u[i].b = x1; }
  }
  // Where there's something on this canvas (one box round all of it). false: nothing
  bool usedBox(int& x0, int& y0, int& x1, int& y1) {
    if (lazy_) wipe();
    x0 = y0 = CANVAS_PX; x1 = y1 = 0;
    for (int i = 0; i < BANDS; i++) { const Band& u = used_[cur_][i]; if (u.a >= u.b) continue; x0 = min<int>(x0, u.a); x1 = max<int>(x1, u.b); y0 = min(y0, i * 16); y1 = min(i * 16 + 16, CANVAS_PX); }
    return x0 < x1;
  }
  // "Everything outside this box is now plain c"
  void settled(uint16_t c, int x0, int y0, int x1, int y1) { none(used_[cur_]); base_[cur_] = c; mark(x0, y0, x1, y1); }
  // keep: go on drawing on the same picture afterwards (the update screens add to it bit by bit)
  void present(bool keep) {
    if (!ok_) return;
    if (lazy_) wipe();
    S3Panel::Rect r[S3Panel::RECTS]; int n = 0;
    const Band* u = used_[cur_];
    const bool all = base_[cur_] != shownBase_ || shownTurn_ != s3Turn;
    sentPx = 0;
    for (int i = 0; i < BANDS; i++) {
      int a = all ? 0 : min(u[i].a, shown_[i].a), b = all ? CANVAS_PX : max(u[i].b, shown_[i].b);
      if (a >= b) continue;
      a &= ~1; b = min((b + 1) & ~1, CANVAS_PX);
      const int y = i * 16, h = min(16, CANVAS_PX - y);
      if (n && r[n - 1].y + r[n - 1].h == y) {            // join it to the strip above if that hardly adds anything
        S3Panel::Rect& p = r[n - 1]; const int A = min<int>(p.x, a), B = max<int>(p.x + p.w, b);
        if ((B - A) * (p.h + h) <= p.w * p.h + (b - a) * h + 1500) { sentPx += (B - A) * (p.h + h) - p.w * p.h; p.x = A; p.w = B - A; p.h += h; continue; }
      }
      S3Panel::Rect q = { (int16_t)a, (int16_t)y, (int16_t)(b - a), (int16_t)h }; r[n++] = q; sentPx += (b - a) * h;
    }
    uint32_t t = micros();
    panel.push(px_[cur_], r, n, s3Turn);                  // (waits here if the last frame is still on its way)
    waitUs = micros() - t;
    memcpy(shown_, u, sizeof(shown_)); shownBase_ = base_[cur_]; shownTurn_ = s3Turn;
    shownPx_ = px_[cur_];
    if (keep) panel.waitIdle();
    else { cur_ ^= 1; s_ = cur_ ? &s1_ : &s0_; }
  }
  void   pushSprite(int32_t, int32_t) { present(false); }
  uint16_t alphaBlend(uint8_t a, uint16_t f, uint16_t b) { return gfx_.alphaBlend(a, f, b); }

  void fillSprite(uint32_t c) { lazy_ = true; lazyC_ = (uint16_t)c; }
  // rectangles: both edges are rounded, so neighbours always meet
  void fillRect(float x, float y, float w, float h, uint32_t c) {
    int32_t a = kr(x), b = kr(y), a2 = kr(x + w), b2 = kr(y + h);
    if (a <= 0 && b <= 0 && a2 >= CANVAS_PX && b2 >= CANVAS_PX) { fillSprite(c); return; }      // that's the whole screen
    if (a < 0) a = 0;
    if (b < 0) b = 0;
    if (a2 > CANVAS_PX) a2 = CANVAS_PX;
    if (b2 > CANVAS_PX) b2 = CANVAS_PX;
    if (a >= a2 || b >= b2 || !ok_) return;
    mark(a, b, a2, b2);
    const uint16_t v = (uint16_t)((c & 0xFFFF) >> 8 | (c & 0xFF) << 8);
    for (int y = b; y < b2; y++) paint(px_[cur_] + y * CANVAS_PX + a, a2 - a, v);
  }
  void drawRect(float x, float y, float w, float h, uint32_t c) {
    int32_t a = kr(x), b = kr(y), ww = kr(x + w) - a, hh = kr(y + h) - b;
    mark(a, b, a + ww, b + hh);
    s_->drawRect(a, b, ww, hh, c); s_->drawRect(a + 1, b + 1, ww - 2, hh - 2, c);
  }
  void drawFastHLine(float x, float y, float w, uint32_t c) { fillRect(x, y, w, 1, c); }
  void drawFastVLine(float x, float y, float h, uint32_t c) { fillRect(x, y, 1, h, c); }
  void drawPixel(float x, float y, uint32_t c) { fillRect(x, y, 1, 1, c); }
  void drawLine(float x0, float y0, float x1, float y1, uint32_t c) { drawWideLine(x0 + 0.5f, y0 + 0.5f, x1 + 0.5f, y1 + 0.5f, 1.9f / K, c); }
  void drawWideLine(float x0, float y0, float x1, float y1, float w, uint32_t c, uint32_t bg = 0x00FFFFFF) { drawWedgeLine(x0, y0, x1, y1, w / 2, w / 2, c, bg); }
  void drawWedgeLine(float x0, float y0, float x1, float y1, float r0, float r1, uint32_t c, uint32_t bg = 0x00FFFFFF) {
    const float m = max(r0, r1) * K; x0 *= K; y0 *= K; x1 *= K; y1 *= K;
    markF(min(x0, x1) - m, min(y0, y1) - m, max(x0, x1) + m, max(y0, y1) + m);
    if (!ok_) return;
    if (r0 == r1) capDraw(px_[cur_], x0, y0, x1, y1, r0 * K, (uint16_t)c);
    else s_->drawWedgeLine(x0, y0, x1, y1, r0 * K, r1 * K, c, bg);
  }
  void fillCircle(float x, float y, float r, uint32_t c) { fillSmoothCircle(x, y, r, c); }
  void fillSmoothCircle(float x, float y, float r, uint32_t c, uint32_t bg = 0x00FFFFFF) { int32_t a = kr(x + 0.5f), b = kr(y + 0.5f), q = kr(r + 0.3f); markF(a - q, b - q, a + q, b + q); s_->fillSmoothCircle(a, b, q, c, bg); }
  void drawCircle(float x, float y, float r, uint32_t c) {
    int32_t a = kr(x + 0.5f), b = kr(y + 0.5f), rr = kr(r);
    markF(a - rr - 1, b - rr - 1, a + rr + 1, b + rr + 1);
    s_->drawCircle(a, b, rr, c); s_->drawCircle(a, b, rr + 1, c);
  }
  void drawSmoothCircle(float x, float y, float r, uint32_t c, uint32_t bg) { drawSmoothArc(x, y, r + 1, r - 1, 0, 360, c, bg); }
  void drawSmoothArc(float x, float y, float r, float ir, uint32_t a0, uint32_t a1, uint32_t c, uint32_t bg, bool ends = false) {
    int32_t a = kr(x + 0.5f), b = kr(y + 0.5f), q = kr(r), m = q + (ends ? kr(r - ir) : 0) + 1;
    markF(a - m, b - m, a + m, b + m);
    s_->drawSmoothArc(a, b, q, kr(ir), a0, a1, c, bg, ends);
  }
  void fillEllipse(float x, float y, float rx, float ry, uint16_t c) { int32_t a = kr(x + 0.5f), b = kr(y + 0.5f), p = kr(rx), q = kr(ry); markF(a - p, b - q, a + p, b + q); s_->fillEllipse(a, b, p, q, c); }
  void fillTriangle(float x0, float y0, float x1, float y1, float x2, float y2, uint32_t c) {
    markF(min(min(x0, x1), x2) * K, min(min(y0, y1), y2) * K, max(max(x0, x1), x2) * K, max(max(y0, y1), y2) * K);
    s_->fillTriangle(kr(x0), kr(y0), kr(x1), kr(y1), kr(x2), kr(y2), c);
  }
  void fillSmoothRoundRect(float x, float y, float w, float h, float r, uint32_t c, uint32_t bg = 0x00FFFFFF) { int32_t a = kr(x), b = kr(y), ww = kr(x + w) - a, hh = kr(y + h) - b; markF(a, b, a + ww, b + hh); s_->fillSmoothRoundRect(a, b, ww, hh, kr(r), c, bg); }
  void fillRoundRect(float x, float y, float w, float h, float r, uint32_t c) { fillSmoothRoundRect(x, y, w, h, r, c); }
  void drawRoundRect(float x, float y, float w, float h, float r, uint32_t c) {
    int32_t a = kr(x), b = kr(y), ww = kr(x + w) - a, hh = kr(y + h) - b, rr = kr(r);
    markF(a, b, a + ww, b + hh);
    s_->drawRoundRect(a, b, ww, hh, rr, c); s_->drawRoundRect(a + 1, b + 1, ww - 2, hh - 2, rr - 1, c);
  }

  void setTextDatum(uint8_t d) { datum_ = d; both(d); }
  void setTextColor(uint16_t c) { textcolor = c; s0_.setTextColor(c); s1_.setTextColor(c); }
  void setTextColor(uint16_t c, uint16_t bg) { textcolor = c; s0_.setTextColor(c, bg, true); s1_.setTextColor(c, bg, true); }
  int16_t textWidth(const char* t, uint8_t f) { uint8_t g = font(f); return (int16_t)ceilf(s_->textWidth(t, g) / K); }
  int16_t drawString(const char* t, float x, float y, uint8_t f) {
    uint8_t g = font(f);
    const int w = s_->textWidth(t, g), X = kr(x), Y = kr(y), H = f == 1 ? 18 : f == 2 ? 28 : f == 4 ? 58 : 158;      // (a little taller than each font)
    const int col = datum_ % 3, line = datum_ > 8 ? 3 : datum_ / 3;
    const int l = col == 0 ? X : col == 1 ? X - w / 2 : X - w, u = line == 0 ? Y : line == 1 ? Y - H / 2 : Y - H;
    markF(l - 4, u - 4, l + w + 6, u + (line == 3 ? H * 2 : H) + 6);
    return (int16_t)(s_->drawString(t, X, Y, g) / K);
  }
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
  int16_t drawString(const char* t, float x, float y, uint8_t f) { int16_t w = spr.drawString(t, x, y, f); spr.present(true); return w; }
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
static bool pmuWrite(uint8_t reg, uint8_t v) { Wire.beginTransmission(PMU_ADDR); Wire.write(reg); Wire.write(v); return Wire.endTransmission() == 0; }
static bool pmuSet(uint8_t reg, uint8_t mask, uint8_t v) {  // change some bits, and make sure it took
  int r = pmuRead(reg); if (r < 0) return false;
  if ((r & mask) == v) return true;
  if (!pmuWrite(reg, (r & ~mask) | v)) return false;
  r = pmuRead(reg); return r >= 0 && (r & mask) == v;
}
// How the battery is charged. The chip's own default depends on how the factory set it up, so Buddy always sets it himself.
// 300 mA to 4.2 V is gentle on a battery of 1000 mAh or more. DON'T raise it without checking what your battery allows.
bool batGentle = false;                                   // every setting was checked
int8_t batTemp = 0;                                       // the board's sensor: -1 too cold to charge, 1 too warm
bool chargeGentle() {
  const bool ok = pmuSet(0x62, 0x1F, 0x09)                // main charge: 300 mA
      & pmuSet(0x64, 0x07, 0x03)                          // stop at 4.2 V
      & pmuSet(0x61, 0x0F, 0x02)                          // waking a flat battery: 50 mA
      & pmuSet(0x63, 0x1F, 0x11)                          // full when the current falls to 25 mA, then stop
      & pmuSet(0x65, 0x03, 0x01)                          // slow down if the chip reaches 80 C: he lives in a plastic box
      & pmuSet(0x30, 0x02, 0x02)                          // read the board's temperature sensor (RP4, a 10K thermistor) ...
      & pmuSet(0x50, 0x1F, 0x06)                          // ... with 50 uA through it, and let it pause the charging
      & pmuSet(0x54, 0xFF, 0x29)                          // too cold: 0 C
      & pmuSet(0x55, 0xFF, 0x7B);                         // too hot: 45 C (the chip's own default is about 55 C)
  const bool sw = pmuSet(0x18, 0x02, ok ? 0x02 : 0x00);   // no charging at all unless all of that took
  static int8_t said = -1; const int8_t is = ok && sw ? 2 : sw ? 1 : 0;
  if (is != said) Con.println(is == 2 ? "Battery: charging is set to 300 mA, 4.2 V, between 0 and 45 C" : is == 1 ? "Battery: couldn't set the charging speed, so charging is off"
                                                                                       : "Battery: CAN'T CONTROL THE CHARGER. Unplug the battery.");
  said = is; return batGentle = is == 2;
}
void batteryUpdate(uint32_t now) {
  static uint32_t next = 0;
  if ((int32_t)(now - next) < 0) return;
  next = now + 20000;
  int st = pmuRead(0x00);
  if (st < 0) { batPct = -1; return; }
  chargeGentle();                                         // (the chip forgets when it loses all power)
  const int th = pmuRead(0x36), tl = pmuRead(0x37);       // the sensor, in half millivolts: lower is warmer
  if (th >= 0 && tl >= 0) { const int mv = ((th & 0x3F) << 8 | tl) / 2; batTemp = mv < 250 ? 1 : mv > 1300 ? -1 : 0; static int8_t told = 9; if (batTemp != told) Con.printf("Battery: sensor at %d mV (500 is 25 C, 246 is 45 C)%s\n", mv, batTemp ? ", so charging waits" : ""); told = batTemp; }
  batUsb = st & 0x20;                                     // USB power is good
  int p = (st & 0x08) ? pmuRead(0xA4) : -1;               // a battery is fitted: how full
  batPct = (p >= 0 && p <= 100) ? p : -1;
}
