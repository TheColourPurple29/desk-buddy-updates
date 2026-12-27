// ============================================================================
//  acts2.h - more little clips of him doing things on his own.
//    sneeze, yawn and stretch, morning coffee, painting a rainbow, fishing,
//    blowing up a balloon, stargazing, a disco dance, taking a photo, chasing
//    a butterfly, hiccups, a bright idea, soap bubbles, a yo-yo, fanning
//    himself on hot days and a scarf on cold ones.
//  Each clip: a face (actFace2), a bounce (act2Bob), props behind him
//  (drawActBack2) and props in front (drawAct2). Included from the .ino.
// ============================================================================
#pragma once

static float act2E() { return (millis() - actStart) / 1000.0f; }

// He says something once during this clip (draw code runs every frame).
void sayOnce(const char* text, uint32_t ms) {
  static uint32_t key = 0;
  if (key == actStart) return;
  key = actStart;
  say(text, ms);
}
// A one-off burst of sparkles, once per clip.
bool onceFx() {
  static uint32_t key = 0;
  if (key == actStart) return false;
  key = actStart;
  return true;
}

// How likely each new clip is right now (0 = not now).
float actWeight2(int i, float x) {
  int h = timeOK ? now_tm.tm_hour : 12;
  switch (i) {
    case A_COFFEE:  return (h >= 6 && h < 11) ? x * 4 : x * 0.4f;              // mostly mornings
    case A_YAWN:    return energy < 50 || h >= 21 || h < 7 ? x * 2.5f : x * 0.6f;
    case A_STARS:   return (h >= 19 || h < 5) ? x * 2.5f : 0;                   // evenings only
    case A_FAN:     return (wx.valid && wx.temp >= 28) ? 14 : 0;                 // hot days
    case A_SCARF:   return (wx.valid && wx.temp <= 10) ? 14 : 0;                 // cold days
    case A_HICCUPS: return x * 0.6f;
    case A_SNEEZE:  return x * 0.7f;
    default:        return x;
  }
}

// ------------------------------------------------------------------ props ---
void act2Butterfly(float e, float& x, float& y) {
  if (e < 7.0f) { x = 120 + sinf(e * 1.3f) * 80 + sinf(e * 3.1f) * 12; y = 92 + sinf(e * 2.2f) * 50; }
  else { float k = clampf((e - 7.0f) / 0.8f, 0, 1); float x0 = 120 + sinf(7 * 1.3f) * 80 + sinf(7 * 3.1f) * 12, y0 = 92 + sinf(7 * 2.2f) * 50;
         x = x0 + (120 - x0) * k; y = y0 + (40 - y0) * k; }                            // lands on his head
}

float act2YoyoDrop(float e) {                                     // how far down the yo-yo is (0..110)
  if (e > 6.0f) return 0;
  float p = fmodf(e, 1.5f) / 1.5f;
  return sinf(p * PI) * 110;
}

// ------------------------------------------------------------------ faces ---
// Returns true if it handled the clip.
bool actFace2(FaceP& tgt, float& lx, float& ly, bool& look) {
  float e = act2E();
  switch (act) {
    case A_SNEEZE:
      if (e < 1.8f) { tgt = PRESETS[M_SURPRISED]; tgt.lidT = e * 0.3f; tgt.mOpen = 0.25f + e * 0.15f; tgt.mW = 12; lx = 0; ly = -4; }
      else if (e < 2.6f) { tgt = PRESETS[M_NEUTRAL]; tgt.lidT = 0.75f; tgt.lidB = 0.6f; tgt.mOpen = 0.9f; tgt.mW = 22; lx = 0; ly = 6; }
      else if (e < 3.6f) { tgt = PRESETS[M_SURPRISED]; tgt.mOpen = 0; lx = 0; ly = 0; }
      else { tgt = PRESETS[M_HAPPY]; tgt.blush = 0.6f; }
      return true;
    case A_YAWN:
      if (e < 0.8f) { tgt = PRESETS[M_SLEEPY]; }
      else if (e < 3.2f) { tgt = PRESETS[M_SLEEPY]; tgt.lidT = 0.65f; tgt.lidB = 0.35f; tgt.mOpen = 1.0f; tgt.mW = 24; tgt.mCurve = 0; }
      else if (e < 4.6f) { tgt = PRESETS[M_HAPPY]; tgt.lidB = 0.7f; tgt.eh = PRESETS[M_HAPPY].eh * 1.15f; }    // big stretch
      else { tgt = PRESETS[M_HAPPY]; tgt.lidT = 0.15f; }
      lx = 0; ly = -6;
      return true;
    case A_COFFEE: {
      bool sip = fmodf(e, 2.6f) > 1.4f && e > 1.2f && e < 7.0f;
      tgt = PRESETS[M_HAPPY]; tgt.lidB = sip ? 0.6f : 0.2f; tgt.lidT = 0.2f; tgt.blush = 0.3f;
      tgt.mW = sip ? 8 : 16; tgt.mOpen = sip ? 0.2f : 0; lx = 10; ly = 8;
      return true;
    }
    case A_PAINT: {
      float k = clampf((e - 1.0f) / 6.0f, 0, 1), a = PI + k * PI;               // brush runs along the rainbow
      tgt = PRESETS[e > 7.2f ? M_EXCITED : M_CURIOUS]; tgt.mOpen = 0; tgt.mCurve = 0.5f; tgt.mW = 12;
      lx = cosf(a) * 22; ly = -14 + sinf(a) * 2;
      if (e > 7.2f) { lx = 0; ly = -6; }
      return true;
    }
    case A_FISHING: {
      tgt = e < 6.0f ? PRESETS[M_NEUTRAL] : (e < 7.0f ? PRESETS[M_SURPRISED] : PRESETS[M_EXCITED]);
      if (e < 6.0f) { tgt.lidT = 0.25f; tgt.mCurve = 0.2f; tgt.mW = 10; lx = -16; ly = 14; }
      else { lx = -12; ly = e < 7.0f ? 14 : -12; }
      return true;
    }
    case A_BALLOON: {
      tgt = PRESETS[M_NEUTRAL];
      if (e < 4.2f) { tgt.blush = 0.5f + 0.4f * fabsf(sinf(e * 4)); tgt.mW = 6; tgt.mOpen = 0.15f; tgt.lidT = 0.2f; lx = 0; ly = 12; }
      else if (e < 5.2f) { tgt = PRESETS[M_HAPPY]; lx = 0; ly = 10; }
      else { tgt = PRESETS[(actStart / 7) % 3 == 0 ? M_SAD : M_SURPRISED]; lx = 0; ly = (actStart / 7) % 3 == 0 ? -16 : 0; }
      if (e > 6.5f) tgt = PRESETS[M_HAPPY];
      return true;
    }
    case A_STARS:
      tgt = PRESETS[e > 5.5f && e < 7.5f ? M_LOVE : M_CURIOUS];
      tgt.mOpen = 0; tgt.mCurve = 0.4f; tgt.mW = 12;
      if (e > 5.5f && e < 7.5f) { tgt.lidT = 0.7f; tgt.lidB = 0.5f; tgt.blush = 0.7f; }          // makes a wish
      lx = e > 3.5f && e < 5.0f ? -20 + (e - 3.5f) * 26 : 6; ly = -16;
      return true;
    case A_DANCE:
      tgt = PRESETS[M_HAPPY]; tgt.blush = 0.5f; tgt.lidB = fmodf(e, 1.0f) < 0.5f ? 0.55f : 0.2f;
      lx = sinf(e * 6) * 14; ly = -4;
      return true;
    case A_PHOTO:
      if (e < 3.2f) { tgt = PRESETS[M_HAPPY]; tgt.lidB = 0.3f; tgt.mW = 22; lx = 0; ly = 4; }
      else if (e < 3.8f) { tgt = PRESETS[M_SURPRISED]; tgt.lidT = 0.6f; lx = 0; ly = 0; }       // the flash!
      else { tgt = PRESETS[M_EXCITED]; lx = 10; ly = 14; }
      return true;
    case A_BUTTERFLY: {
      float bx, by; act2Butterfly(e, bx, by);
      tgt = PRESETS[e > 7.0f ? M_LOVE : M_CURIOUS]; tgt.mOpen = 0; tgt.mCurve = 0.5f; tgt.blush = e > 7.0f ? 0.8f : 0.2f;
      lx = (bx - 120) * 0.22f; ly = (by - 100) * 0.18f;
      return true;
    }
    case A_HICCUPS: {
      float p = fmodf(e, 1.4f);
      tgt = p < 0.25f ? PRESETS[M_SURPRISED] : PRESETS[M_NEUTRAL];
      if (p >= 0.25f) { tgt.mCurve = -0.1f; tgt.mW = 10; }
      if (e > 6.0f) tgt = PRESETS[M_HAPPY];
      lx = 0; ly = p < 0.25f ? -8 : 0;
      return true;
    }
    case A_IDEA:
      if (e < 2.4f) { tgt = PRESETS[M_NEUTRAL]; tgt.lidT = 0.3f; tgt.lidA = -2; tgt.mW = 8; tgt.mCurve = -0.1f; mouthShiftX = 8; lx = -14; ly = -14; }
      else { tgt = PRESETS[M_EXCITED]; lx = 0; ly = -16; }
      return true;
    case A_BUBBLES:
      tgt = PRESETS[M_HAPPY]; tgt.mW = 8; tgt.mOpen = fmodf(e, 1.6f) < 0.6f ? 0.3f : 0.05f; tgt.blush = 0.3f;
      mouthShiftX = 6; lx = 12 + sinf(e) * 6; ly = -10 + sinf(e * 1.7f) * 4;
      return true;
    case A_YOYO: {
      float d = act2YoyoDrop(e);
      tgt = PRESETS[M_EXCITED]; tgt.mOpen = 0; tgt.mCurve = 0.6f; tgt.mW = 16;
      lx = 16; ly = -10 + d * 0.35f;
      return true;
    }
    case A_FAN:
      tgt = PRESETS[M_SLEEPY]; tgt.lidT = 0.4f; tgt.mOpen = 0.3f; tgt.mW = 14; tgt.mCurve = 0; lx = 8; ly = 0;
      return true;
    case A_SCARF:
      tgt = PRESETS[M_NEUTRAL]; tgt.lidT = 0.25f; tgt.blush = 0.9f; tgt.mW = 0; lx = 0; ly = -4;
      return true;
    default: return false;
  }
}

// --------------------------------------------------------------- movement ---
void act2Bob(float& bob, float& wob, float t) {
  if (!act || act < A_SNEEZE) return;
  float e = act2E();
  switch (act) {
    case A_SNEEZE:  if (e > 1.0f && e < 1.9f) bob -= (e - 1.0f) * 8;                 // leans back...
                    if (e >= 1.9f && e < 2.4f) { bob += 10; wob += sinf(e * 70) * 4; } // ...ACHOO
                    break;
    case A_YAWN:    if (e > 3.2f && e < 4.6f) bob -= sinf((e - 3.2f) / 1.4f * PI) * 12; break;
    case A_DANCE:   wob += sinf(e * 6) * 14; bob -= fabsf(sinf(e * 12)) * 7; break;
    case A_HICCUPS: if (e < 6.0f && fmodf(e, 1.4f) < 0.25f) bob -= sinf(fmodf(e, 1.4f) / 0.25f * PI) * 14; break;
    case A_SCARF:   wob += sinf(t * 45) * 1.5f; break;                                 // shivering
    case A_FISHING: if (e > 6.0f && e < 7.0f) bob += sinf((e - 6) * PI) * 8; break;
    case A_IDEA:    if (e > 2.4f && e < 2.9f) bob -= sinf((e - 2.4f) / 0.5f * PI) * 10; break;
    default: break;
  }
}

void drawSteam(float x, float y, float t) {
  for (int k = 0; k < 3; k++) {
    float ph = fmodf(t * 1.2f + k * 0.33f, 1.0f);
    float sx = x + (k - 1) * 7 + sinf(ph * 6 + k) * 3, sy = y - ph * 26;
    uint8_t a = (uint8_t)(200 * (1 - ph));
    spr.fillCircle(sx, sy, 2, tft.alphaBlend(a, RGB565(0xC8D2DA), COL_BG));
  }
}

// Behind him: rainbow, night sky, disco lights, water.
void drawActBack2(float t) {
  if (!act || act < A_SNEEZE) return;
  float e = act2E();
  switch (act) {
    case A_PAINT: {                                               // a rainbow appears where the brush has been
      static const uint32_t RB[6] = { 0xFF3B30, 0xFF8A1F, 0xFFD60A, 0x2EE07A, 0x3DA5FF, 0xB48CFF };
      float k = clampf((e - 1.0f) / 6.0f, 0, 1);
      if (e > 8.2f) k *= clampf((9.0f - e) / 0.8f, 0, 1) > 0 ? 1 : 0;
      int end = 90 + (int)(k * 180);
      if (end > 92) for (int b = 0; b < 6; b++) spr.drawSmoothArc(120, 128, 112 - b * 5, 108 - b * 5, 90, end, RGB565(RB[b]), COL_BG, false);
      break;
    }
    case A_STARS: {
      uint32_t seed = 12345;
      for (int i = 0; i < 26; i++) {
        seed = seed * 1103515245 + 12345;
        float sx = 20 + (seed >> 8) % 200, sy = 14 + (seed >> 16) % 70;
        float tw = 0.5f + 0.5f * sinf(t * 3 + i);
        spr.fillCircle(sx, sy, tw > 0.8f ? 2 : 1, tft.alphaBlend((uint8_t)(80 + 170 * tw), COL_TEXT, COL_BG));
      }
      if (e > 3.5f && e < 5.0f) {                                // a shooting star
        float k = (e - 3.5f) / 1.5f;
        float hx = 30 + k * 180, hy = 30 + k * 40;
        for (int j = 0; j < 10; j++) spr.fillCircle(hx - j * 5, hy - j * 1.1f, j < 2 ? 2 : 1, tft.alphaBlend(255 - j * 24, COL_GOLD, COL_BG));
      }
      break;
    }
    case A_DANCE: {                                               // coloured spotlights sweep round
      static const uint32_t L[3] = { 0xFF3B30, 0x3DA5FF, 0x2EE07A };
      for (int i = 0; i < 3; i++) {
        float a = t * 1.6f + i * 2.09f;
        spr.fillCircle(120 + cosf(a) * 70, 130 + sinf(a) * 60, 26, tft.alphaBlend(45, RGB565(L[i]), COL_BG));
      }
      break;
    }
    case A_FISHING: {                                             // the pond
      uint16_t w1 = RGB565(0x0E3A5C), w2 = RGB565(0x2E9BFF);
      spr.fillRect(0, 196, 240, 44, w1);
      for (int x = 0; x < 240; x += 4) spr.drawPixel(x, 196 + sinf(x * 0.1f + t * 3) * 2, w2);
      break;
    }
    default: break;
  }
}

// In front of him.
void drawAct2(float t, bool fx, uint32_t& nextFx) {
  uint32_t now = millis();
  float e = act2E();
  spr.setTextDatum(MC_DATUM);
  switch (act) {
    case A_SNEEZE:
      if (e < 1.9f) { spr.setTextColor(COL_DIM); spr.drawString(e < 0.9f ? "ah..." : "ah... ah...", 168, 46, 2); }
      else if (e < 2.9f) {
        spr.setTextColor(COL_GOLD); spr.drawString("ACHOO!", 120, 40, 4);
        if (fx) { nextFx = now + 60; for (int i = 0; i < 2; i++) spawn(P_PUFF, faceMX + frand(-10, 10), faceMY, frand(-60, 60), frand(10, 40), 0.7f, frand(3, 6)); }
      } else if (e > 3.6f) sayOnce("Excuse me!", 1600);
      break;
    case A_YAWN:
      if (e > 1.0f && e < 3.2f) { spr.setTextColor(COL_DIM); spr.drawString("*yaaawn*", 120, 40, 2); }
      if (e > 4.6f) sayOnce("Ahh, that's better.", 1800);
      break;
    case A_COFFEE: {
      float rise = clampf(e / 0.8f, 0, 1) * clampf((8.0f - e) / 0.8f, 0, 1);
      float mx = 176, my = 212 - rise * 52;
      uint16_t mug = RGB565(0xE8E4DA), cof = RGB565(0x6B4220);
      spr.fillSmoothRoundRect(mx - 16, my - 18, 32, 34, 5, mug, COL_BG);
      spr.drawSmoothArc(mx + 18, my, 10, 6, 180, 360, mug, COL_BG, false);
      spr.fillRect(mx - 13, my - 16, 26, 4, cof);
      spr.fillCircle(mx, my + 2, 5, COL_TOMATO); spr.fillCircle(mx - 3, my, 3, COL_TOMATO); spr.fillCircle(mx + 3, my, 3, COL_TOMATO);   // a heart on the mug
      if (rise > 0.9f) drawSteam(mx, my - 22, t);
      if (e > 4.0f) sayOnce("Ahh, coffee.", 1800);
      break;
    }
    case A_PAINT: {
      float k = clampf((e - 1.0f) / 6.0f, 0, 1), a = PI + k * PI;
      float bx = 120 + cosf(a) * 100, by = 128 + sinf(a) * 100;
      if (e < 7.4f) {
        spr.drawWideLine(bx, by, bx + 16, by + 26, 3, RGB565(0xC98B4F), COL_BG);
        spr.fillSmoothCircle(bx, by, 4, RGB565(0xFF3B30), COL_BG);
      }
      if (e > 7.2f && e < 8.6f) { spr.setTextColor(COL_GOLD); spr.drawString("ta-da!", 120, 190, 4); }
      if (e > 7.2f && fx) { nextFx = now + 200; spawn(P_SPARK, frand(30, 210), frand(30, 80), 0, -6, 0.6f, frand(4, 7)); }
      break;
    }
    case A_FISHING: {
      uint16_t rod = RGB565(0xC98B4F), line = RGB565(0x9AA7B0);
      float tipX = 44, tipY = 70;
      spr.drawWideLine(14, 190, tipX, tipY, 3, rod, COL_BG);
      if (e < 6.0f) {
        float bob = sinf(t * 3) * 2 + ((e > 4.8f && e < 6.0f) ? sinf(e * 20) * 4 + 4 : 0);   // nibble...
        spr.drawLine(tipX, tipY, 60, 196 + bob, line);
        spr.fillCircle(60, 196 + bob, 4, COL_TOMATO); spr.fillRect(56, 196 + bob, 9, 3, COL_TEXT);
      } else {
        float k = clampf((e - 6.0f) / 1.2f, 0, 1);              // ...and up comes a fish (or an old boot)
        float fx2 = 60 + k * 50, fy = 196 - sinf(k * PI) * 120 - k * 40;
        spr.drawLine(tipX, tipY, fx2, fy, line);
        bool boot = (actStart / 13) % 4 == 0;
        if (boot) { spr.fillRoundRect(fx2 - 10, fy, 14, 18, 3, RGB565(0x6B4220)); spr.fillRoundRect(fx2 - 10, fy + 12, 24, 8, 3, RGB565(0x6B4220)); }
        else {
          spr.fillEllipse(fx2, fy + 10, 14, 7, RGB565(0xFF8A1F));
          spr.fillTriangle(fx2 + 12, fy + 10, fx2 + 22, fy + 3, fx2 + 22, fy + 17, RGB565(0xFF8A1F));
          spr.fillCircle(fx2 - 7, fy + 8, 2, COL_BG);
        }
        if (e > 7.2f) sayOnce(boot ? "...an old boot?!" : "I caught a fish!", 2200);
        if (fx && !boot && e > 7.0f) { nextFx = now + 150; spawn(P_SPARK, fx2, fy, 0, -8, 0.5f, 5); }
      }
      break;
    }
    case A_BALLOON: {
      bool pops = (actStart / 7) % 3 != 0;                      // mostly pops; sometimes floats away
      float r = e < 4.2f ? 4 + e * 6 : 29;
      float bx = 120, by = faceMY + 12 + r;
      uint16_t bc = RGB565(0xFF5A8C);
      if (e < 5.2f || !pops) {
        if (e > 5.2f) { by -= (e - 5.2f) * 90; bx += sinf(e * 3) * 10; }   // drifting up and away
        if (by + r > -20) {
          spr.fillSmoothCircle(bx, by, r, bc, COL_BG);
          spr.fillCircle(bx - r * 0.35f, by - r * 0.4f, max(2.0f, r * 0.15f), RGB565(0xFFB0C8));
          spr.fillTriangle(bx - 4, by + r + 4, bx + 4, by + r + 4, bx, by + r - 2, bc);
          if (e > 5.2f) for (int j = 0; j < 30; j++) spr.drawPixel(bx + sinf(j * 0.4f + t * 4) * 3, by + r + 4 + j * 2, COL_DIM);
        }
      } else if (onceFx()) {
        for (int i = 0; i < 10; i++) spawn(P_SPARK, bx + frand(-30, 30), by + frand(-30, 30), frand(-50, 50), frand(-50, 50), 0.5f, frand(3, 6));
      }
      if (pops && e > 5.2f && e < 6.4f) { spr.setTextColor(COL_GOLD); spr.drawString("POP!", 120, 196, 4); }
      if (!pops && e > 6.2f) sayOnce("Bye bye balloon!", 2000);
      break;
    }
    case A_STARS:
      if (e > 5.5f) sayOnce("Make a wish...", 2000);
      break;
    case A_DANCE: {                                               // disco ball
      float cx = 120, cy = 26;
      spr.drawFastVLine(cx, 0, cy - 12, COL_DIM);
      spr.fillSmoothCircle(cx, cy, 13, RGB565(0xC0C8D0), COL_BG);
      for (int i = -2; i <= 2; i++) { spr.drawFastHLine(cx - 12, cy + i * 5, 24, RGB565(0x7A8590)); spr.drawFastVLine(cx + i * 5 + (int)(t * 8) % 5, cy - 12, 24, RGB565(0x7A8590)); }
      if (fx) { nextFx = now + 300; spawn(P_NOTE, random(2) ? 40 : 200, 120, frand(-10, 10), -40, 1.4f, 1); spawn(P_SPARK, cx + frand(-14, 14), cy + frand(-14, 14), 0, 0, 0.3f, 4); }
      break;
    }
    case A_PHOTO: {
      float rise = clampf(e / 0.6f, 0, 1) * clampf((6.0f - e) / 0.6f, 0, 1);
      float cx = 120, cy = 240 - rise * 62;
      uint16_t body = RGB565(0x3A4A56);
      if (e < 3.8f) {
        spr.fillSmoothRoundRect(cx - 34, cy - 20, 68, 42, 8, body, COL_BG);
        spr.fillRect(cx - 24, cy - 26, 14, 8, body);
        spr.fillSmoothCircle(cx, cy, 14, RGB565(0x111820), body);
        spr.fillSmoothCircle(cx, cy, 8, RGB565(0x2E9BFF), RGB565(0x111820));
        spr.fillCircle(cx - 3, cy - 3, 2, COL_TEXT);
        if (e > 0.8f && e < 3.2f) { char b[4]; snprintf(b, sizeof(b), "%d", 3 - (int)((e - 0.8f) / 0.8f)); spr.setTextColor(COL_GOLD); spr.drawString(b, 200, 60, 4); }
      }
      if (e >= 3.2f && e < 3.45f) spr.fillSprite(COL_TEXT);       // FLASH!
      if (e >= 3.8f) {                                           // the photo, with his eyes on it
        float k = clampf((e - 3.8f) / 0.6f, 0, 1);
        float px = 150, py = 240 - k * 92;
        spr.fillRect(px, py, 54, 64, COL_TEXT);
        spr.fillRect(px + 5, py + 5, 44, 42, RGB565(0x1E2A33));
        spr.fillRoundRect(px + 13, py + 18, 9, 14, 3, COL_EYE); spr.fillRoundRect(px + 31, py + 18, 9, 14, 3, COL_EYE);
        if (e > 4.6f) sayOnce("Nice one!", 1600);
      }
      break;
    }
    case A_BUTTERFLY: {
      float bx, by; act2Butterfly(e, bx, by);
      float flap = fabsf(sinf(t * (e > 7.8f ? 4 : 18)));
      uint16_t w1 = RGB565(0xFFB000), w2 = RGB565(0xFF5A8C);
      spr.fillEllipse(bx - 6 * flap - 2, by - 3, 6 * flap + 1, 6, w1); spr.fillEllipse(bx + 6 * flap + 2, by - 3, 6 * flap + 1, 6, w1);
      spr.fillEllipse(bx - 4 * flap - 2, by + 4, 4 * flap + 1, 4, w2); spr.fillEllipse(bx + 4 * flap + 2, by + 4, 4 * flap + 1, 4, w2);
      spr.drawFastVLine(bx, by - 6, 12, COL_BG);
      if (e > 7.9f && onceFx()) spawn(P_HEART, 120, 60, 0, -20, 1.4f, 6);
      break;
    }
    case A_HICCUPS: {
      float p = fmodf(e, 1.4f);
      if (e < 6.0f && p < 0.6f) { spr.setTextColor(COL_DIM); spr.drawString("hic!", 176 + (int)(e / 1.4f) % 2 * -110, 50 - p * 20, 2); }
      if (e > 6.0f) sayOnce("Phew, they've stopped.", 1800);
      break;
    }
    case A_IDEA:
      if (e < 2.4f) { char d[4] = "..."; d[((int)(e * 3)) % 3 + 1] = 0; spr.setTextColor(COL_DIM); spr.drawString(d, 60, 42, 4); }
      else {
        float k = clampf((e - 2.4f) / 0.3f, 0, 1);
        float cx = 120, cy = 30;
        for (int i = 0; i < 8 && k >= 1; i++) { float a = i * PI / 4 + t; spr.drawWideLine(cx + cosf(a) * 20, cy + sinf(a) * 20, cx + cosf(a) * 27, cy + sinf(a) * 27, 2, COL_GOLD, COL_BG); }
        spr.fillSmoothCircle(cx, cy, 13 * k, RGB565(0xFFE36A), COL_BG);
        spr.fillRect(cx - 6, cy + 11, 12, 8, RGB565(0x9AA7B0));
        if (e > 2.8f) sayOnce("Ooh! I've got an idea!", 1800);
      }
      break;
    case A_BUBBLES: {
      static float bx[6], by[6], br[6]; static bool on[6]; static uint32_t key = 0;
      if (key != actStart) { key = actStart; for (int i = 0; i < 6; i++) on[i] = false; }
      float wx2 = 168, wy = faceMY - 4;
      spr.drawWideLine(wx2 + 10, wy + 12, wx2 + 26, wy + 40, 2, RGB565(0xB48CFF), COL_BG);   // the wand
      spr.drawCircle(wx2 + 6, wy + 6, 8, RGB565(0xB48CFF)); spr.drawCircle(wx2 + 6, wy + 6, 7, RGB565(0xB48CFF));
      static uint32_t nextB = 0;
      if (now > nextB && e < 6.5f && fmodf(e, 1.6f) < 0.6f) {
        nextB = now + 180;
        for (int i = 0; i < 6; i++) if (!on[i]) { on[i] = true; bx[i] = wx2 + 6; by[i] = wy + 2; br[i] = frand(4, 9); break; }
      }
      static uint32_t lastT = 0; float dt = lastT ? (now - lastT) / 1000.0f : 0; lastT = now;
      for (int i = 0; i < 6; i++) if (on[i]) {
        bx[i] += (sinf(t * 2 + i) * 14 + 10) * dt; by[i] -= 34 * dt;
        if (by[i] < 18 || random(400) == 0) { on[i] = false; spawn(P_SPARK, bx[i], by[i], 0, 0, 0.25f, 3); continue; }
        spr.drawCircle(bx[i], by[i], br[i], RGB565(0xBFE9FF));
        spr.drawPixel(bx[i] - br[i] * 0.4f, by[i] - br[i] * 0.4f, COL_TEXT);
      }
      break;
    }
    case A_YOYO: {
      float d = act2YoyoDrop(e);
      float hx = 206, hy = 64;
      spr.drawLine(hx, hy, hx, hy + 20 + d, COL_DIM);
      float yy = hy + 20 + d;
      spr.fillSmoothCircle(hx, yy, 11, RGB565(0x3DA5FF), COL_BG);
      spr.drawCircle(hx, yy, 5, RGB565(0x1E5A9A));
      spr.drawLine(hx - 7, yy, hx + 7, yy, RGB565(0x1E5A9A));
      break;
    }
    case A_FAN: {
      float sw = sinf(t * 10) * 0.35f;                           // a paper fan, waving
      float cx = 196, cy = 140;
      for (int i = -3; i <= 3; i++) {
        float a = -PI / 2 + sw + i * 0.16f;
        spr.drawWideLine(cx, cy, cx + cosf(a) * 34, cy + sinf(a) * 34, 3, (i & 1) ? RGB565(0xFF7EC8) : RGB565(0xFFE0EE), COL_BG);
      }
      spr.fillCircle(cx, cy, 3, RGB565(0x6B4220));
      float sy = faceEyeY - 30 + fmodf(e * 14, 40);                // a drop of sweat
      spr.fillCircle(faceLX - 30, sy, 4, RGB565(0x7FD4FF)); spr.fillTriangle(faceLX - 34, sy - 1, faceLX - 26, sy - 1, faceLX - 30, sy - 9, RGB565(0x7FD4FF));
      if (e > 2.0f) sayOnce("Phew, it's hot!", 1800);
      break;
    }
    case A_SCARF: {
      uint16_t s1 = RGB565(0xFF3B30), s2 = RGB565(0xF4F1E8);
      float y = faceMY + 4;
      for (int x = 40; x < 200; x += 16) spr.fillRect(x, y, 16, 18, ((x / 16) & 1) ? s1 : s2);
      spr.fillSmoothRoundRect(36, y - 2, 168, 22, 10, s1, COL_BG);
      for (int x = 44; x < 196; x += 18) spr.fillRect(x, y, 9, 18, s2);
      for (int k = 0; k < 4; k++) spr.fillRect(150, y + 18 + k * 12, 18, 12, (k & 1) ? s2 : s1);   // the tail
      if (fx) { nextFx = now + 1400; spawn(P_PUFF, 120, y - 6, frand(-8, 8), -16, 1.0f, 5); }    // breath in the cold air
      if (e > 1.5f) sayOnce("Brrr! It's cold.", 1800);
      break;
    }
    default: break;
  }
}
