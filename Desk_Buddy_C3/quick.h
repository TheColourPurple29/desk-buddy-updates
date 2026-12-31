// ============================================================================
//  quick.h (3.7) - volume and brightness, round the rim. (The C3 board has no
//  speaker, so it only gets brightness.)
//    Swipe down from the top of any page, or Settings > System, top line.
//    Slide a finger along an edge. Tap the speaker for silence, and again to
//    get it back. Tap his face, swipe up, or wait, to close.
//  It sits on top of whatever was showing, which carries on underneath.
// ============================================================================
#pragma once

bool quickOn = false;
static uint8_t  qkLast = 0;                                   // what was touched last: 0 brightness, 1 volume
static int8_t   qkDrag = -1;                                  // the one under a finger
static uint32_t qkAt = 0, qkOpenAt = 0;
static uint8_t  qkBl = 0; static bool qkBright = false;       // the brightness to go back to, unless it was changed
static float    qkB = 0, qkV = 0;                             // where the sliders are drawn: they glide
#define QK_STAY 6000
#define QK_LO   (0.70f * PI)                                  // the left slider starts here (bottom) ...
#define QK_LEN  (0.60f * PI)                                  // ... and goes this far round. The right one is its mirror image.

static int qkPct() { return (ST.brightness * 100 + 127) / 255; }
#if BUDDY_S3
static uint8_t qkLoud = 3;                                    // what to go back to after silence
static int  qkVol() { return volNow(); }
static void qkBoop() {                                        // a small sound to judge the volume by
  static uint8_t* b = nullptr; const uint32_t N = SND_RATE / 7;
  if (!sndVol || sndMode != SN_IDLE || (page == PG_MEMO && msView == MS_PLAY)) return;                // (never over a memo)
  if (!b) {
    b = (uint8_t*)heap_caps_malloc(N / 2 + 2, MALLOC_CAP_SPIRAM); if (!b) return;
    Adp a = { 0, 0 }; float ph = 0;
    for (uint32_t i = 0; i < N; i++) {
      const float k = (float)i / N; ph += TWO_PI * (520 + 420 * k) / SND_RATE;
      const uint8_t c = adpPack(a, (int32_t)((sinf(ph) + 0.25f * sinf(ph * 2)) * 11000 * min(1.0f, k * 14) * (1 - k) * (1 - k)));
      if (i & 1) b[i >> 1] |= c << 4; else b[i >> 1] = c;
    }
  }
  sndPlay(b, N);
}
#else
static int  qkVol() { return 0; }
#endif

static bool quickCan() {
  return !quickOn && !rem && !pageAnimStart && !updating && !tmDone && !(portalOn && millis() > portalHideUntil)
      && !(page == PG_PLAY && game != G_NONE)                 // swipes belong to the game
#if BUDDY_S3
      && !hwOpenNow()
#endif
      ;
}
void quickOpen(uint8_t what) {
  if (!quickCan()) return;
  quickOn = true; qkLast = what; qkDrag = -1; qkAt = qkOpenAt = millis(); qkBl = blTarget; qkBright = false; qkB = qkV = 0;
#if BUDDY_S3
  if (volNow()) qkLoud = sndVol;
#endif
  interacted();
}
static void quickClose() {
  if (!quickOn) return;
  quickOn = false; qkDrag = -1; pageLastTouch = millis();
  blTarget = mood == M_ASLEEP ? SLEEP_BRIGHTNESS : qkBright ? BRIGHTNESS : qkBl;
  if (qkBright) { settingsChangedHere(); qkBright = false; }
}
void quickBrain() {
  if (!quickOn) return;
  const uint32_t now = millis();
  if (rem || tmDone || updating) { quickClose(); return; }     // something more important
  blTarget = BRIGHTNESS; lastInteraction = pageLastTouch = now;
  if (qkDrag < 0 && now - qkAt > QK_STAY) quickClose();
}
static void qkSlide(float px, float py) {                     // a finger on a slider
  float a = atan2f(py - 233, px - 233);
  if (qkDrag == 0) {
    if (px > 233) return;                                     // (wandered over to the other side)
    if (a < 0) a += TWO_PI;
    const int pct = 10 + 5 * (int)(clampf((a - QK_LO) / QK_LEN, 0, 1) * 18 + 0.5f);
    const uint8_t v = (pct * 255 + 50) / 100;
    if (v != ST.brightness) { ST.brightness = v; qkBright = true; }
  }
#if BUDDY_S3
  else {
    if (px < 233) return;
    const int v = (int)(clampf((PI - QK_LO - a) / QK_LEN, 0, 1) * 5 + 0.5f);
    if (v != sndVol) { sndSetVol(v); if (v) qkLoud = v; }
  }
#endif
}
void quickTouch(bool down, int16_t x, int16_t y) {
  static bool was = false; static float sx = 0, sy = 0, lx = 0, ly = 0;
  if (down) {
    lx = x * 466 / 240.0f; ly = y * 466 / 240.0f; qkAt = millis();
    if (!was) {
      was = true; sx = lx; sy = ly; qkDrag = -1;
      const float r = hypotf(sx - 233, sy - 233);
      if (r > 138 && fabsf(sy - 233) < 200) {
        if (sx < 233 && !(sy > 350 && sx > 140)) qkDrag = qkLast = 0;
#if BUDDY_S3
        else if (sx > 233 && !(sy > 350 && sx < 326) && spkOK) qkDrag = qkLast = 1;
#endif
      }
    }
    if (qkDrag >= 0) qkSlide(lx, ly);
    return;
  }
  if (!was) return;
  was = false;
  if (qkDrag >= 0) {
#if BUDDY_S3
    if (qkDrag == 1) qkBoop();
#endif
    qkDrag = -1; return;
  }
#if BUDDY_S3
  if (spkOK && hypotf(sx - 294, sy - 392) < 46 && hypotf(lx - sx, ly - sy) < 40) {          // the speaker: silence, and back
    qkLast = 1; if (sndVol) { qkLoud = sndVol; sndSetVol(0); } else { sndSetVol(qkLoud ? qkLoud : 3); qkBoop(); }
    return;
  }
#endif
  if (sy - ly > 50 || (hypotf(lx - sx, ly - sy) < 40 && hypotf(sx - 233, sy - 200) < 150)) quickClose();
}

// ---------------------------------------------------------------- drawing ---
static void qkArc(float lo, float len, float k, uint32_t c) {               // from lo, going k of the way round len
  const float a = min(lo, lo + len * k), b = max(lo, lo + len * k);
  aSlice(191 * AK, 221 * AK, a, b, 0, max(2, (int)(26 * k)), c);
  aDot(233 + cosf(a) * 206, 233 + sinf(a) * 206, 15, c); aDot(233 + cosf(b) * 206, 233 + sinf(b) * 206, 15, c);
}
void drawQuick(float t) {
  const uint32_t SUN = 0xFFD34D, SND = 0x00D5F5, OFF = 0x22323B, GREY = 0x9FB0BA;
  const int pct = qkPct(), vol = qkVol(); char b[20];
  qkB += ((pct - 10) / 90.0f - qkB) * 0.35f; qkV += (vol / 5.0f - qkV) * 0.35f;
  spr.fillSprite(COL_BG); aOx = 0;
  bool sound = false;
#if BUDDY_S3
  sound = spkOK;
#endif
  const Mood m = qkLast == 0 ? (pct >= 90 ? M_SURPRISED : pct <= 25 ? M_SLEEPY : M_HAPPY) : !vol ? M_BORED : vol >= 5 ? M_EXCITED : M_HAPPY;
  miniFace(m, 0.56f, 176, 0, t);
  qkArc(QK_LO, QK_LEN, 1, OFF); if (qkB > 0.01f) qkArc(QK_LO, QK_LEN, clampf(qkB, 0, 1), SUN); else aDot(233 + cosf(QK_LO) * 206, 233 + sinf(QK_LO) * 206, 15, SUN);
  const float sx = BUDDY_S3 ? 168 : 233;
  aDot(sx, 392, 9.5f, SUN); for (int i = 0; i < 8; i++) { const float a = i * PI / 4; aLine(sx + cosf(a) * 17, 392 + sinf(a) * 17, sx + cosf(a) * 23, 392 + sinf(a) * 23, 5, SUN); }
#if BUDDY_S3
  qkArc(PI - QK_LO, -QK_LEN, 1, OFF); if (sound && qkV > 0.01f) qkArc(PI - QK_LO, -QK_LEN, clampf(qkV, 0, 1), SND);
  const uint32_t c = sound && vol ? SND : GREY;
  aRect(273, 384, 11, 16, c); aTri(281, 392, 297, 372, 297, 412, c);
  if (sound && vol) { aLine(306, 384, 309, 392, 5, c); aLine(309, 392, 306, 400, 5, c); if (vol > 2) { aLine(313, 377, 318, 392, 5, c); aLine(318, 392, 313, 407, 5, c); } }
  else { aLine(306, 385, 319, 399, 5, c); aLine(319, 385, 306, 399, 5, c); }
#endif
  if (qkLast == 0) snprintf(b, sizeof(b), "%d%%", pct); else if (!sound) strlcpy(b, "No speaker", sizeof(b)); else if (!vol) strlcpy(b, "Off", sizeof(b)); else snprintf(b, sizeof(b), "%d of 5", vol);
  aText(233, 286, b, qkLast == 0 ? SUN : sound ? SND : GREY, 4);
  aText(233, 330, qkLast == 0 ? "Brightness" : "Volume", GREY, 2);
}
