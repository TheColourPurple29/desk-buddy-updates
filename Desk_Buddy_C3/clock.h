// ============================================================================
//  clock.h - a Clock page (five skins, can be the home screen) and a
//            Stopwatch & Timer page.
//  Clock: tap left/right for the next skin, hold to make it (or stop it being)
//         the home screen, tap the middle to see Buddy.
//  Stopwatch & Timer: tap the label at the top to switch between them.
//  Included from Desk_Buddy_C3.ino.
// ============================================================================
#pragma once

static const char* WDAY_LONG[] = { "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday" };
static const char* MON_LONG[]  = { "January", "February", "March", "April", "May", "June", "July", "August",
                                   "September", "October", "November", "December" };
static const uint16_t COL_TIMER = RGB565(0xFF8A1F);    // timer: orange
static const uint16_t COL_WATCH = RGB565(0x00E5C8);    // stopwatch: teal

uint32_t clockNoteUntil = 0;                           // shows the skin's name for a moment after a change

// a temperature with a little degree ring (the built-in fonts have no degree sign)
void drawTemp(int v, float x, float y, uint8_t font, uint8_t datum) {
  char b[8]; snprintf(b, sizeof(b), "%d", v);
  int w = spr.textWidth(b, font), h = font == 4 ? 26 : 16;
  float lx = datum == ML_DATUM ? x : x - (w + 6) / 2.0f;
  spr.setTextDatum(ML_DATUM); spr.drawString(b, lx, y, font);
  spr.drawCircle(lx + w + 4, y - h / 2 + 4, font == 4 ? 3 : 2, spr.textcolor);
  spr.setTextDatum(MC_DATUM);
}

Page homePage() { return (ST.clockOn && ST.clockHome) ? PG_CLOCK : PG_FACE; }

// ------------------------------------------------------------------- time ---
void clockHM(char* out, size_t n, bool withSecs) {
  int h = now_tm.tm_hour;
  if (!ST.clock24) { h %= 12; if (!h) h = 12; }
  if (withSecs) snprintf(out, n, ST.clock24 ? "%02d:%02d:%02d" : "%d:%02d:%02d", h, now_tm.tm_min, now_tm.tm_sec);
  else snprintf(out, n, ST.clock24 ? "%02d:%02d" : "%d:%02d", h, now_tm.tm_min);
}
const char* ampm() { return ST.clock24 ? "" : (now_tm.tm_hour < 12 ? "AM" : "PM"); }

void clockDate(char* out, size_t n, bool longForm) {
  if (longForm) snprintf(out, n, "%d %s %d", now_tm.tm_mday, MON_LONG[now_tm.tm_mon % 12], now_tm.tm_year + 1900);
  else snprintf(out, n, "%d %.3s", now_tm.tm_mday, MON_LONG[now_tm.tm_mon % 12]);
}

// small weather: icon + temperature (and today's high/low)
void clockWeather(float x, float y, bool withRange) {
  if (!ST.clockWeather || !WEATHER_ON || !wx.valid) return;
  drawWxIcon(wx.code, wx.day, x - 26, y, 0.55f);
  spr.setTextColor(COL_TEXT);
  drawTemp((int)lroundf(wx.temp), x - 8, y + 1, 2, ML_DATUM);
  if (withRange) {
    char b[16]; snprintf(b, sizeof(b), "%d/%d", (int)lroundf(wx.dMax[0]), (int)lroundf(wx.dMin[0]));
    spr.setTextDatum(ML_DATUM); spr.setTextColor(COL_DIM); spr.drawString(b, x + 24, y + 1, 2); spr.setTextDatum(MC_DATUM);
  }
}

// ------------------------------------------------------------------ skins ---
void skinClassic(float X, float t) {
  char b[24];
  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(COL_EYE); spr.drawString(WDAY_LONG[now_tm.tm_wday % 7], X, 44, 4);
  clockHM(b, sizeof(b), false);
  spr.setTextColor(COL_TEXT); spr.drawString(b, X, 102, 7);
  snprintf(b, sizeof(b), ":%02d %s", now_tm.tm_sec, ampm());
  spr.setTextColor(COL_DIM); spr.drawString(b, X, 138, 2);
  clockDate(b, sizeof(b), true);
  spr.setTextColor(COL_TEXT); spr.drawString(b, X, 160, 2);
  clockWeather(X, 190, true);
}

void skinDial(float X, float t) {
  float cx = X, cy = 120;
  for (int i = 0; i < 60; i++) {                                            // ticks
    float a = i * PI / 30;
    float r0 = (i % 5) ? 108 : 98, r1 = 114;
    uint16_t c = (i % 5) ? RGB565(0x3A4A56) : COL_TEXT;
    if (i % 15 == 0) c = COL_EYE;
    spr.drawWideLine(cx + sinf(a) * r0, cy - cosf(a) * r0, cx + sinf(a) * r1, cy - cosf(a) * r1, (i % 5) ? 1.5f : 3.5f, c, COL_BG);
  }
  char b[24];
  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(COL_DIM); spr.drawString(WDAY_LONG[now_tm.tm_wday % 7], cx, 70, 2);
  clockDate(b, sizeof(b), false);
  spr.setTextColor(COL_TEXT); spr.drawString(b, cx, 168, 2);
  if (ST.clockWeather && wx.valid) {
    spr.setTextColor(COL_EYE); drawTemp((int)lroundf(wx.temp), cx + 58, cy, 2, MC_DATUM);
    drawWxIcon(wx.code, wx.day, cx - 56, cy, 0.42f);
  }
  float m = now_tm.tm_min + now_tm.tm_sec / 60.0f;
  float h = (now_tm.tm_hour % 12) + m / 60.0f;
  float ah = h * PI / 6, am = m * PI / 30, as = now_tm.tm_sec * PI / 30;
  spr.drawWedgeLine(cx, cy, cx + sinf(ah) * 56, cy - cosf(ah) * 56, 6, 3, COL_TEXT, COL_BG);
  spr.drawWedgeLine(cx, cy, cx + sinf(am) * 86, cy - cosf(am) * 86, 4.5f, 2, COL_TEXT, COL_BG);
  spr.drawWideLine(cx - sinf(as) * 16, cy + cosf(as) * 16, cx + sinf(as) * 96, cy - cosf(as) * 96, 1.5f, COL_TOMATO, COL_BG);
  spr.fillSmoothCircle(cx, cy, 6, COL_TOMATO, COL_BG);
  spr.fillSmoothCircle(cx, cy, 2, COL_BG, COL_TOMATO);
}

void skinBuddy(float X, float t) {
  // his eyes, smaller, blinking now and then, looking at the time
  float blink = fmodf(t, 4.3f) < 0.12f ? 0.15f : 1.0f;
  float eh = 26 * blink;
  spr.fillSmoothRoundRect(X - 34, 58 - eh / 2, 22, max(3.0f, eh), 8, COL_EYE, COL_BG);
  spr.fillSmoothRoundRect(X + 12, 58 - eh / 2, 22, max(3.0f, eh), 8, COL_EYE, COL_BG);
  if (ST.pupils && blink > 0.5f) { spr.fillCircle(X - 23, 63, 4, COL_PUPIL); spr.fillCircle(X + 23, 63, 4, COL_PUPIL); }
  char b[24];
  clockHM(b, sizeof(b), false);
  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(COL_TEXT); spr.drawString(b, X, 112, 7);
  snprintf(b, sizeof(b), "%s, %d %.3s", WDAY_LONG[now_tm.tm_wday % 7], now_tm.tm_mday, MON_LONG[now_tm.tm_mon % 12]);
  spr.setTextColor(COL_EYE); spr.drawString(b, X, 150, 2);
  if (ST.clockWeather && wx.valid) clockWeather(X, 180, false);
  else { spr.setTextColor(COL_DIM); spr.drawString(ampm(), X, 176, 2); }
}

void skinMinimal(float X, float t) {
  char b[24];
  clockHM(b, sizeof(b), false);
  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(COL_EYE); spr.drawString(b, X, 116, 7);
  // the seconds go round the edge
  float k = (now_tm.tm_sec + (millis() % 1000) / 1000.0f) / 60.0f;
  int e = 180 + (int)(k * 360);
  if (e > 181) spr.drawSmoothArc(X, 120, 118, 115, 180, min(e, 360), COL_EYE, COL_BG, true);
  if (e > 361) spr.drawSmoothArc(X, 120, 118, 115, 0, e - 360, COL_EYE, COL_BG, true);
  snprintf(b, sizeof(b), "%.3s %d", WDAY_LONG[now_tm.tm_wday % 7], now_tm.tm_mday);
  spr.setTextColor(COL_DIM); spr.drawString(b, X, 160, 2);
}

void skinFlip(float X, float t) {
  int h = now_tm.tm_hour;
  if (!ST.clock24) { h %= 12; if (!h) h = 12; }
  char a[4], m[4];
  snprintf(a, sizeof(a), ST.clock24 ? "%02d" : "%d", h); snprintf(m, sizeof(m), "%02d", now_tm.tm_min);
  uint16_t card = RGB565(0x1E2A33), line = COL_BG;
  for (int i = 0; i < 2; i++) {
    float x = X - 98 + i * 102;
    spr.fillSmoothRoundRect(x, 62, 94, 92, 10, card, COL_BG);
    spr.drawFastHLine(x, 107, 94, line);
    spr.drawFastHLine(x, 108, 94, line);
    spr.setTextDatum(MC_DATUM); spr.setTextColor(COL_TEXT);
    spr.drawString(i ? m : a, x + 47, 108, 7);
  }
  char b[28];
  spr.setTextColor(COL_GOLD); spr.drawString(WDAY_LONG[now_tm.tm_wday % 7], X, 40, 2);
  clockDate(b, sizeof(b), true);
  spr.setTextColor(COL_DIM); spr.drawString(b, X, 172, 2);
  if (!ST.clock24) { spr.setTextColor(COL_DIM); spr.drawString(ampm(), X, 192, 1); }
  clockWeather(X, 196 + (ST.clock24 ? 0 : 10), false);
}

void drawClockPage(float ox, float t) {
  float X = 120 + ox;
  if (!timeOK) {
    spr.setTextDatum(MC_DATUM);
    spr.setTextColor(COL_TEXT); spr.drawString("Setting the clock...", X, 112, 2);
    spr.setTextColor(COL_DIM);  spr.drawString("(needs Wi-Fi once)", X, 132, 1);
    drawPageDots(ox, PG_CLOCK);
    return;
  }
  switch (ST.clockSkin % CLOCK_SKIN_COUNT) {
    case 1:  skinDial(X, t); break;
    case 2:  skinBuddy(X, t); break;
    case 3:  skinMinimal(X, t); break;
    case 4:  skinFlip(X, t); break;
    default: skinClassic(X, t); break;
  }
  if (millis() < clockNoteUntil) {
    char b[32]; snprintf(b, sizeof(b), "%s%s", CLOCK_SKINS[ST.clockSkin % CLOCK_SKIN_COUNT], ST.clockHome ? " - home screen" : "");
    spr.setTextDatum(MC_DATUM);
    int w = spr.textWidth(b, 2) + 20;
    spr.fillSmoothRoundRect(X - w / 2, 204, w, 20, 10, RGB565(0x2A3640), COL_BG);
    spr.setTextColor(COL_TEXT); spr.drawString(b, X, 214, 2);
  } else drawPageDots(ox, PG_CLOCK);
}

void clockTap(int16_t x, int16_t y) {
  if (x < 80 || x > 160) {
    ST.clockSkin = (ST.clockSkin + (x < 80 ? CLOCK_SKIN_COUNT - 1 : 1)) % CLOCK_SKIN_COUNT;
    clockNoteUntil = millis() + 2000;
    settingsSave(); reportLocal = true; reportDone = false;
  } else goPage(PG_FACE, 1);
}

void clockLongPress() {
  ST.clockHome = !ST.clockHome;
  clockNoteUntil = millis() + 2500;
  settingsSave(); reportLocal = true; reportDone = false;
  Con.printf("Clock home screen: %s\n", ST.clockHome ? "on" : "off");
}

// ======================================================== stopwatch & timer ==
bool     twTimerMode = false;                    // false = stopwatch, true = timer
// stopwatch
bool     swRunning = false;
uint32_t swStart = 0, swAcc = 0;                 // ms, while running: swAcc + (now - swStart)
uint32_t swLaps[3] = { 0, 0, 0 };
uint8_t  swLapN = 0;
// timer
static const uint16_t TIMER_STEPS[] = { 1, 2, 3, 4, 5, 10, 15, 20, 25, 30, 45, 60, 90, 120 };   // minutes
uint16_t tmSetMin = 5;
bool     tmRunning = false, tmDone = false;
uint32_t tmEnd = 0, tmLeftPaused = 0, tmDoneAt = 0;

bool timerAlarm() { return tmDone; }
uint32_t swElapsed() { return swAcc + (swRunning ? millis() - swStart : 0); }
uint32_t tmLeft() {
  if (tmRunning) { int32_t l = (int32_t)(tmEnd - millis()); return l > 0 ? l : 0; }
  return tmLeftPaused ? tmLeftPaused : tmSetMin * 60000UL;
}
bool tmPaused() { return !tmRunning && tmLeftPaused; }

void fmtDur(uint32_t ms, char* out, size_t n, bool cs) {
  uint32_t s = ms / 1000, h = s / 3600, m = (s / 60) % 60;
  if (h) snprintf(out, n, "%lu:%02lu:%02lu", (unsigned long)h, (unsigned long)m, (unsigned long)(s % 60));
  else if (cs) snprintf(out, n, "%02lu:%02lu.%02lu", (unsigned long)m, (unsigned long)(s % 60), (unsigned long)((ms / 10) % 100));
  else snprintf(out, n, "%02lu:%02lu", (unsigned long)m, (unsigned long)(s % 60));
}

void tmStep(int dir) {
  int n = sizeof(TIMER_STEPS) / sizeof(TIMER_STEPS[0]), i = 0;
  while (i < n - 1 && TIMER_STEPS[i] < tmSetMin) i++;
  if (TIMER_STEPS[i] != tmSetMin && dir < 0) i = max(0, i - 1);
  else i = constrain(i + dir, 0, n - 1);
  tmSetMin = TIMER_STEPS[i];
  prefs.putUShort("tmMin", tmSetMin);
}

void tmReset() { tmRunning = false; tmDone = false; tmLeftPaused = 0; }

void timerTap(int16_t x, int16_t y) {
  if (tmDone) { tmReset(); blTarget = BRIGHTNESS; return; }           // stop the alarm
  if (y < 72) { twTimerMode = !twTimerMode; return; }                  // switch stopwatch / timer
  int z = x < 80 ? 0 : (x > 160 ? 2 : 1);
  uint32_t now = millis();
  if (!twTimerMode) {                                                  // stopwatch
    if (z == 1) {
      if (swRunning) { swAcc += now - swStart; swRunning = false; }
      else { swStart = now; swRunning = true; }
    } else if (z == 0) {
      if (swRunning) {                                                 // lap
        swLaps[2] = swLaps[1]; swLaps[1] = swLaps[0]; swLaps[0] = swElapsed(); if (swLapN < 99) swLapN++;
      } else { swAcc = 0; swLapN = 0; swLaps[0] = swLaps[1] = swLaps[2] = 0; }   // reset
    }
  } else {                                                             // timer
    if (z == 1) {
      if (tmRunning) { tmLeftPaused = max<uint32_t>(1, tmEnd - now); tmRunning = false; }
      else { tmEnd = now + tmLeft(); tmLeftPaused = 0; tmRunning = true; }
    } else if (!tmRunning && !tmPaused()) tmStep(z == 0 ? -1 : 1);
    else if (z == 0) tmReset();                                        // running/paused: left = cancel
  }
}

void timerLongPress() {                                                // hold: reset whichever is showing
  if (twTimerMode) tmReset();
  else { swRunning = false; swAcc = 0; swLapN = 0; swLaps[0] = swLaps[1] = swLaps[2] = 0; }
}

// the timer keeps running on any page; when it finishes, the alarm shows wherever you are
void timerBrain(uint32_t now) {
  static bool loaded = false;
  if (!loaded) { loaded = true; tmSetMin = prefs.getUShort("tmMin", 5); if (!tmSetMin) tmSetMin = 5; }
  if (tmRunning && (int32_t)(tmEnd - now) <= 0) {
    tmRunning = false; tmDone = true; tmDoneAt = now; tmLeftPaused = 0;
    twTimerMode = true;
    if (page != PG_TIMER) goPage(PG_TIMER, -1);
    say("Time's up!", 4000); sayForced = true;
    setMood(M_SURPRISED, 1500);
    Con.println("Timer: time's up!");
  }
  if (tmDone) {
    pageLastTouch = now;                                               // stay on the alarm until it's tapped
    uint8_t pulse = (now / 250) % 2 ? BRIGHTNESS : (uint8_t)max(20, BRIGHTNESS / 4);
    blTarget = pulse;
    if (now - tmDoneAt > 60000) { tmDone = false; blTarget = BRIGHTNESS; }   // give up after a minute
  }
}

void drawTimerPage(float ox, float t) {
  float X = 120 + ox;
  char b[24];
  uint32_t now = millis();
  if (tmDone) {
    bool on = (now / 250) % 2;
    spr.fillCircle(X, 120, 120, on ? COL_TIMER : COL_BG);
    spr.setTextDatum(MC_DATUM);
    spr.setTextColor(on ? COL_BG : COL_TIMER);
    spr.drawString("TIME'S UP!", X, 106, 4);
    spr.drawString("tap to stop", X, 140, 2);
    return;
  }
  uint16_t col = twTimerMode ? COL_TIMER : COL_WATCH;
  // the mode label: tap it to switch
  const char* label = twTimerMode ? "TIMER" : "STOPWATCH";
  int lw = spr.textWidth(label, 2) + 40;
  spr.fillSmoothRoundRect(X - lw / 2, 34, lw, 26, 13, col, COL_BG);
  spr.setTextDatum(MC_DATUM); spr.setTextColor(COL_BG);
  spr.drawString(label, X, 47, 2);
  spr.fillTriangle(X - lw / 2 + 8, 47, X - lw / 2 + 14, 42, X - lw / 2 + 14, 52, COL_BG);
  spr.fillTriangle(X + lw / 2 - 8, 47, X + lw / 2 - 14, 42, X + lw / 2 - 14, 52, COL_BG);

  if (!twTimerMode) {
    uint32_t e = swElapsed();
    if (swRunning) {                                                   // a dot runs round once a second
      float a = (e % 1000) / 1000.0f * 2 * PI;
      spr.fillSmoothCircle(X + sinf(a) * 112, 120 - cosf(a) * 112, 5, col, COL_BG);
    }
    fmtDur(e, b, sizeof(b), true);
    spr.setTextColor(swRunning ? COL_TEXT : (e ? COL_GOLD : COL_DIM));
    spr.drawString(b, X, 104, e >= 3600000UL ? 4 : 6);
    for (int i = 0; i < min<int>(swLapN, 3); i++) {
      char l[28], d[16]; fmtDur(swLaps[i], d, sizeof(d), true);
      snprintf(l, sizeof(l), "Lap %d  %s", swLapN - i, d);
      spr.setTextColor(i ? COL_DIM : COL_TEXT); spr.drawString(l, X, 142 + i * 16, 1);
    }
    spr.setTextColor(COL_DIM);
    spr.drawString(swRunning ? "middle: stop   left: lap" : (e ? "middle: go   left: reset" : "tap the middle to start"), X, 196, 1);
  } else {
    uint32_t left = tmLeft();
    bool idle = !tmRunning && !tmPaused();
    if (!idle) {
      float k = left / (float)max<uint32_t>(1, tmSetMin * 60000UL);
      spr.drawSmoothArc(X, 120, 119, 108, 0, 360, tft.alphaBlend(50, col, COL_BG), COL_BG, false);
      drawRing(X, k, tmPaused() && (now / 500) % 2 ? COL_DIM : col, 119, 108);
    }
    fmtDur(left + (idle ? 0 : 999), b, sizeof(b), false);
    spr.setTextColor(tmPaused() && (now / 500) % 2 ? COL_DIM : COL_TEXT);
    spr.drawString(b, X, 108, 7);
    spr.setTextColor(COL_DIM);
    if (idle) {
      spr.fillTriangle(X - 96, 98, X - 96, 118, X - 106, 108, col);
      spr.fillTriangle(X + 96, 98, X + 96, 118, X + 106, 108, col);
      spr.drawString("sides: less/more  middle: start", X, 150, 1);
    } else spr.drawString(tmRunning ? "middle: pause   left: cancel" : "middle: resume   left: cancel", X, 150, 1);
  }
  drawPageDots(ox, PG_TIMER);
}

// a little reminder on his face while the timer runs
void drawTimerBadge(float ox) {
  if (!tmRunning && !tmPaused()) return;
  char b[16]; fmtDur(tmLeft() + 999, b, sizeof(b), false);
  spr.setTextDatum(MC_DATUM);
  int w = spr.textWidth(b, 2) + 18;
  spr.fillSmoothRoundRect(120 + ox - w / 2, 188, w, 18, 9, tft.alphaBlend(200, COL_TIMER, COL_BG), COL_BG);
  spr.setTextColor(COL_BG); spr.drawString(b, 120 + ox, 197, 2);
}
