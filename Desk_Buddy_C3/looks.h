// ============================================================================
//  looks.h (3.1) - his three new looks: Glass, Hologram and Storybook.
//  Sizes and colours follow the approved drawings (466 x 466, divided by 1.94).
//  Included from eyes.h. The fourth look, Original, is the 3.0 painting there.
// ============================================================================
#pragma once

static void mixTo(const float* a, uint32_t hex, float k, float* o) { float b[3]; rgbOf(hex, b); for (int i = 0; i < 3; i++) o[i] = a[i] + (b[i] - a[i]) * k; }
static inline uint32_t eyeHex() { return petTint ? petTint : ST.eyeColor & 0xFFFFFF; }
static uint16_t mix565(uint32_t from, uint32_t to, float k) { float a[3], o[3]; rgbOf(from, a); mixTo(a, to, k, o); return pack565(o[0], o[1], o[2], 0); }

// An ellipse leaning over by deg degrees.
static void epTilted(float cx, float cy, float a, float b, float deg, uint16_t col, float alpha, const Cols* clip) {
  float s = sinf(deg * DEG_TO_RAD), c = cosf(deg * DEG_TO_RAD), X = sqrtf(a * a * c * c + b * b * s * s);
  if (X < 0.3f) return;
  epEllipse(cx, cy, X, a * b / X, col, alpha, clip, false, (a * a - b * b) * s * c / (X * X));
}

// A round patch whose colour changes from the middle outwards. lut: 33 colours (middle to edge), al: 33 strengths 0..128 (nullptr = solid).
// ox, oy: where the middle of the colours is, in radii.
static void epRadial(float cx, float cy, float rx, float ry, const uint16_t* lut, const uint8_t* al, const Cols* clip, float ox = 0, float oy = 0) {
  if (rx < 0.5f || ry < 0.5f || !epBuf) return;
  cx *= EKS; cy *= EKS; rx *= EKS; ry *= EKS;
  const int32_t kx = (int32_t)(4096 / rx), ky = (int32_t)(4096 / ry), fx = (int32_t)(ox * 4096), fy = (int32_t)(oy * 4096);
  int x0 = max(0, (int)floorf(cx - rx)), x1 = min(CANVAS_PX - 1, (int)ceilf(cx + rx));
  const int32_t CX = (int32_t)(cx * 16), CY = (int32_t)(cy * 16);
#if BUDDY_S3
  spr.mark(x0, (int)floorf(cy - ry), x1 + 1, (int)ceilf(cy + ry) + 1);
#endif
  for (int x = x0; x <= x1; x++) {
    float u = (x + 0.5f - cx) / rx; if (fabsf(u) >= 1) continue;
    float hy = ry * sqrtf(1 - u * u);
    int t = (int)((cy - hy) * 16), b = (int)((cy + hy) * 16), side = 32;
    if (clip) { int k = x - clip->x0; if (k < 0 || k >= clip->n) continue; t = max(t, max((int)clip->top[k], (int)clip->top[k + 1])); b = min(b, min((int)clip->bot[k], (int)clip->bot[k + 1])); side = colSide(*clip, k); }
    if (b <= t) continue;
    int y0 = max(0, t >> 4), y1 = min(CANVAS_PX - 1, (b - 1) >> 4);
    int32_t dx = (((x * 16 + 8 - CX) * kx) >> 4) - fx, dx2 = (dx * dx) >> 12;
    for (int y = y0; y <= y1; y++) {
      int32_t dy = (((y * 16 + 8 - CY) * ky) >> 4) - fy, d2 = dx2 + ((dy * dy) >> 12);     // 4096 = one radius, squared
      int i = d2 >> 7; if (i > 32) i = 32;                                          // (even steps of distance squared)
      int a = al ? (al[i] + ((x & 1) ? ((y & 1) ? 1 : 3) : ((y & 1) ? 2 : 0))) >> 2 : side;       // (a fine pattern hides the steps)
      if (!al) { if ((y + 1) * 16 - t < 16) a = a * ((y + 1) * 16 - t) / 16; if (b - y * 16 < 16) a = a * (b - y * 16) / 16; }
      if (a > 0) epPut(x, y, lut[i], a);
    }
  }
}
// Fill a shape kept as columns.
static void colsFill(const Cols& c, uint16_t col, int strength = 32) {
  for (int k = 0; k < c.n; k++)
    if (c.bot[k] > c.top[k] || c.bot[k + 1] > c.top[k + 1]) epColumn(c.x0 + k, c.top[k], c.top[k + 1], c.bot[k], c.bot[k + 1], colSide(c, k) * strength / 32, col, nullptr, 0, 0);
}
static float ramp(float u, const float* at, const float* v, int n) { for (int i = 1; i < n; i++) if (u < at[i]) return v[i - 1] + (v[i] - v[i - 1]) * (u - at[i - 1]) / (at[i] - at[i - 1]); return v[n - 1]; }

// ---- cheeks: soft, low, and always painted before his eyes, so they can never cover them
void cheeksPaint(float mx, float bob, float lean) {
  float k = clampf(face.blush, 0, 1); if (k < 0.05f) return;
  uint32_t hex = ST.blushColor & 0xFFFFFF;
  if (ST.look != LK_ORIGINAL) k = min(1.0f, k * 1.4f);
  const float grow = 1 + 0.45f * redness;                    // upside down: the blood rushes to his face
  if (redness > 0.02f) { float a[3], o[3]; rgbOf(hex, a); mixTo(a, 0xFF2222, redness * 0.75f, o); hex = ((uint32_t)o[0] << 16) | ((uint32_t)o[1] << 8) | (uint32_t)o[2]; }
  for (int i = 0; i < 2; i++) {
    float d = i ? 1 : -1, x = mx + d * (ST.look == LK_ORIGINAL ? 72 : 74.5f), y = (ST.look == LK_ORIGINAL ? 154 : 160) + bob + d * lean;
    if (ST.look == LK_ORIGINAL) { epEllipse(x, y, 15, 7, tft.alphaBlend((uint8_t)(k * 200), COL_BLUSH, COL_BG)); continue; }
    if (ST.look == LK_HOLO) {                                // three slanted strokes of light
      uint16_t c = tft.alphaBlend((uint8_t)(k * 255), RGB565(hex), COL_BG);
      for (int j = -1; j <= 1; j++) { float cx = x + j * 10.3f; spr.drawWideLine(cx + 3.6f, y - 6.2f, cx - 3.6f, y + 6.2f, 3.6f, c); }
      continue;
    }
    static uint16_t lut[33]; uint8_t al[33];
    const float at[3] = { 0, 0.45f, 1 }, v[3] = { 0.95f, 0.6f, 0 };
    for (int j = 0; j <= 32; j++) { lut[j] = RGB565(hex); al[j] = (uint8_t)(ramp(sqrtf(j / 32.0f), at, v, 3) * k * 128 + 0.4f); }
    bool st = ST.look == LK_STORY;
    epRadial(x, y, (st ? 27.8f : 25.7f) * grow, (st ? 14.4f : 12.9f) * grow, lut, al, nullptr);
  }
}

// ---- eyebrows
struct Brow { float on, y, a; };
static const Brow BROWS[M_COUNT] = {                         // how much they show, higher (-) or lower (+), slant (+ = cross)
  { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 1, -6, 0 }, { 1, -4, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 1, 3, 15 }, { 1, -2, -15 }, { 0, 0, 0 } };
Brow brow = { 0, 0, 0 };
static void browPaint(int i, const EyeGeo& g) {
  float on = ST.look == LK_STORY ? 1 : clampf(brow.on, 0, 1), s = g.w / 60;
  if (on < 0.05f || g.h < 26 || eyeBlink[i] > 0.6f) return;
  float drop = clampf(face.lidT + (i ? lidRight + xpLidR : 0), 0, 1) * 6;                          // heavy lids bring them down a little
  float y = max(9.0f, g.cy - g.h / 2 - 9.5f + brow.y * 0.6f + drop + (1 - on) * 6), sl = tanf(brow.a * DEG_TO_RAD) * 18 * (i ? -1 : 1) * s, half = 18.5f * s;
  uint32_t C = eyeHex();
  uint16_t c = ST.look == LK_STORY && brow.on < 0.5f ? mix565(C, 0x003040, 0.25f) : mix565(C, 0xFFFFFF, 0.2f);
  if (on < 0.95f) c = tft.alphaBlend((uint8_t)(on * 255), c, COL_BG);
  float cx = g.cx;
  epCurve(cx - half, cx + half, 2.5f * min(1.15f, s), c, [=](float x) { float u = (x - cx) / half; return y - 3.6f * s * (1 - u * u) + sl * u; });
}

// ---- one eye, painted
static void lookPupil(float px, float py, float r, uint8_t p, const Cols* c, bool box) {   // on glass and hologram eyes
  float rx = p == 3 ? max(2.5f, r * 0.34f) : r, ry = p == 3 ? r * 1.2f : r;
  epEllipse(px, py, rx, ry, COL_PUPIL, 1, c, box);
  if (p == 4) { epTilted(px - r * 0.36f, py - r * 0.4f, r * 0.36f, r * 0.28f, -24, 0xFFFF, 1, c); epEllipse(px + r * 0.38f, py + r * 0.36f, r * 0.16f, r * 0.16f, 0xFFFF, 0.9f, c); }
  else if (p < 3) epEllipse(px + r * 0.34f, py + r * 0.4f, max(1.0f, r * 0.17f), max(1.0f, r * 0.17f), 0xFFFF, 0.7f, c, box);
}
static void lookPaint(int i, const EyeGeo& g) {
  Cols& c = eyeCols[i];
  static uint16_t rows[(CANVAS_PX > 240 ? 280 : 144) * 2];
  const uint32_t hex = eyeHex(); float C[3]; rgbOf(hex, C);
  const float G = clampf(EL[EK_GRAD] / 50.0f, 0, 1.3f), sh = EL[EK_SHINE] / 40.0f;
  const uint8_t look = ST.look;
  int rowY = (int)floorf((g.cy - g.h / 2) * EKS), rowN = clampf(ceilf(g.h * EKS) + 1, 1, (float)(sizeof(rows) / 4));
  const int P = CANVAS_PX > 240 ? 6 : 3, Q = CANVAS_PX > 240 ? 2 : 1;                    // hologram: a dark line every P rows
  for (int k = 0; k < rowN; k++) {
    float u = (float)k / rowN, v[3];
    if (look == LK_GLASS) {
      if (u < 0.28f) mixTo(C, 0xFFFFFF, min(1.0f, G * (0.72f - 2.0f * u)), v);
      else if (u < 0.66f) { float a[3], b[3], q = (u - 0.28f) / 0.38f; mixTo(C, 0xFFFFFF, G * 0.16f, a); mixTo(C, 0x0050A0, G * 0.18f, b); for (int j = 0; j < 3; j++) v[j] = a[j] + (b[j] - a[j]) * q; }
      else { float a[3], b[3], q = (u - 0.66f) / 0.34f; mixTo(C, 0x0050A0, G * 0.18f, a); mixTo(C, 0x00285A, min(1.0f, G * 0.55f), b); for (int j = 0; j < 3; j++) v[j] = a[j] + (b[j] - a[j]) * q; }
    } else if (look == LK_HOLO) {
      mixTo(C, 0xFFFFFF, 0.12f, v);
      if (((rowY + k) % P + P) % P < Q) { float a[3]; mixTo(v, 0x001820, 0.38f, a); memcpy(v, a, sizeof(v)); }
    } else {
      const float at[3] = { 0, 0.3f, 1 }, r[3] = { 185, 244, 216 }, gg[3] = { 217, 252, 238 }, b[3] = { 230, 255, 246 };
      v[0] = ramp(u, at, r, 3); v[1] = ramp(u, at, gg, 3); v[2] = ramp(u, at, b, 3);
      if (redness > 0.02f) { float a[3]; mixTo(v, 0xFF8A80, redness * 0.35f, a); memcpy(v, a, sizeof(v)); }
    }
    rows[k * 2] = pack565(v[0], v[1], v[2], 0); rows[k * 2 + 1] = look == LK_HOLO ? rows[k * 2] : pack565(v[0], v[1], v[2], 1);
  }
  for (int k = 0; k < c.n; k++)
    if (c.bot[k] > c.top[k] || c.bot[k + 1] > c.top[k + 1]) epColumn(c.x0 + k, c.top[k], c.top[k + 1], c.bot[k], c.bot[k + 1], colSide(c, k), 0, rows, rowY, rowN);

  const float ex = eyeX[i].p, ey = eyeY[i].p, my = g.y0 + g.H / 2, lt = clampf(face.lidT + (i ? lidRight + xpLidR : 0), 0, 1);
  const bool open = g.H > 30 && lt < 0.5f, box = ST.eyeStyle == 3;
  const float mood_ = mood == M_SURPRISED || brow.y < -6.5f ? 0.66f : (mood == M_LOVE || mood == M_EXCITED || mood == M_HAPPY) ? 1.12f : 1.0f;

  if (look == LK_STORY) {
    float R = min(g.w, g.h) * 0.39f, mx = max(0.0f, g.W / 2 - R * 0.8f), mY = max(0.0f, g.H / 2 - R * 0.8f);
    float px = g.cx + clampf(ex * 0.7f - (i ? 2 : -2), -mx, mx), py = my + 4 + clampf(ey * 0.8f, -mY, mY);
    static uint16_t lut[33]; static uint32_t lutFor = 1;
    if (lutFor != hex) {
      lutFor = hex;
      for (int j = 0; j <= 32; j++) { float u = sqrtf(j / 32.0f), v[3], a[3]; if (u < 0.6f) mixTo(C, 0xFFFFFF, 0.55f * (1 - u / 0.6f), v); else mixTo(C, 0x002A4A, 0.6f * (u - 0.6f) / 0.4f, v); memcpy(a, v, sizeof(a)); lut[j] = pack565(a[0], a[1], a[2], 0); }
    }
    if (g.h < 24) R = 0;                                      // (nearly shut: nothing to see in there)
    epRadial(px, py, R, R, lut, nullptr, &c, 0, 0.24f);
    uint8_t p = ST.pupils;
    float r = R * 0.52f * mood_ * (p == 1 ? 0.75f : p == 2 ? 1.15f : 1.0f);
    epEllipse(px, py, p == 3 ? max(2.5f, r * 0.34f) : r, p == 3 ? r * 1.35f : r, COL_PUPIL, 1, &c, box);
    if (sh > 0.05f) {
      float a = min(1.0f, 0.4f + 0.6f * sh);
      epEllipse(px - R * 0.37f, py - R * 0.43f, R * 0.3f, R * 0.3f, 0xFFFF, a, &c, box);
      epEllipse(px + R * 0.35f, py + R * 0.39f, R * 0.13f, R * 0.13f, 0xFFFF, a * 0.85f, &c, box);
      if (ST.eyeStyle == 2 || p == 4) epEllipse(px + R * 0.42f, py - R * 0.35f, R * 0.14f, R * 0.14f, 0xFFFF, a * 0.8f, &c, box);
    }
    // the lids are his own colour, with a lighter edge
    uint16_t lc = mix565(hex, 0x06303A, 0.72f), le = mix565(hex, 0x06303A, 0.3f); const int E = (int)(3.4f * EKS * 16);
    for (int k = 0; k < c.n; k++) {
      int a0 = c.lid[k], a1 = c.lid[k + 1], b0 = c.top[k], b1 = c.top[k + 1], side = colSide(c, k);
      if (b0 <= a0 + 8 && b1 <= a1 + 8) continue;
      int l0 = min((int)c.bot[k], (int)c.bot[k]), l1 = c.bot[k + 1];
      b0 = max(a0, min(b0, max(l0, a0))); b1 = max(a1, min(b1, max(l1, a1)));
      epColumn(c.x0 + k, a0, a1, b0, b1, side, lc, nullptr, 0, 0);
      epColumn(c.x0 + k, max(a0, b0 - E), max(a1, b1 - E), b0, b1, side, le, nullptr, 0, 0);
    }
    return;
  }

  if (look == LK_GLASS && G > 0.02f) epEllipse(g.cx, g.cy + g.h * 0.5f, g.w * 0.42f, g.h * 0.17f, mix565(hex, 0xFFFFFF, 0.5f), 0.5f * min(1.0f, G), &c);    // light caught in the lower rim
  if (ST.pupils && g.H >= 16 && face.lidB <= 0.6f) {
    uint8_t p = ST.pupils; float r = min(g.W, g.H) * (p == 1 ? 0.2f : p == 3 ? 0.36f : 0.29f) * mood_, mx = max(0.0f, g.W / 2 - r - 3), mY = max(0.0f, g.H / 2 - r - 3);
    lookPupil(g.cx + clampf(ex * 0.68f, -mx, mx), my + 3 + clampf(ey * 0.68f, -mY, mY), r, p, &c, box);
  }
  if (look == LK_GLASS && open && sh > 0.05f) {              // the window's reflection: it stays put in the room, so it slides the other way
    float a = 0.95f * min(1.0f, 0.35f + 0.65f * sh), z = 0.72f + 0.28f * min(1.6f, sh);
    float hx = g.cx - g.w * 0.2f - ex * 0.4f, hy = g.cy - g.h * (0.27f - lt * 0.62f - fabsf(face.lidA) * 0.007f) - ey * 0.4f;
    epTilted(hx, hy, g.w * 0.17f * z, g.H * 0.1f * z, -24, 0xFFFF, a, &c);
    if (face.lidB < 0.3f) epEllipse(g.cx + g.w * 0.24f - ex * 0.3f, g.cy + g.h * 0.2f - ey * 0.3f, g.w * 0.055f * z, g.w * 0.055f * z, 0xFFFF, a * 0.8f, &c);
    if (ST.eyeStyle == 2) { epEllipse(g.cx + g.w * 0.2f - ex * 0.35f, g.cy - g.h * 0.24f - ey * 0.35f, g.w * 0.06f, g.w * 0.06f, 0xFFFF, a, &c); epEllipse(g.cx - g.w * 0.22f - ex * 0.3f, g.cy + g.h * 0.12f, g.w * 0.035f, g.w * 0.035f, 0xFFFF, a * 0.8f, &c); }
  }
}

// ---- eyes shut: a sleepy curve
static void shutPaint(float cx, float cy) {
  uint32_t hex = eyeHex(); float s = petEyeScale(), half = 26 * s;
  uint16_t c = ST.look == LK_STORY ? mix565(hex, 0xFFFFFF, 0.4f) : RGB565(hex);
  epCurve(cx - half, cx + half, 3.3f * s, c, [=](float x) { float u = (x - cx) / half; return cy + 7 + 8.7f * s * (1 - u * u); });
}

// ---- a proper heart
static void heartPaint(float x, float y, float r) {
  Cols& c = eyeCols[0]; const float hw = 1.93f * r;
  colsStart(c, (x - hw) * EKS, (x + hw) * EKS);
  for (int k = 0; k <= c.n; k++) {
    float d = fabsf(clampf((c.x0 + k) / EKS, x - hw, x + hw) - x), q = (d - 0.93f * r) / r, h = r * sqrtf(max(0.0f, 1 - q * q));
    c.top[k] = (int16_t)((y - h) * EKS * 16);
    c.bot[k] = (int16_t)((d > 1.62f * r ? y + h : y + 2.35f * r - d * 1.0f) * EKS * 16);
  }
  colsFill(c, RGB565(0xFF3D68));
  epTilted(x - r * 1.05f, y - r * 0.3f, r * 0.42f, r * 0.24f, -38, RGB565(0xFFC4D2), 0.9f, &c);
}

// ---- an open mouth: his colour round the edge, dark inside, and a tongue
static void mouthOpenPaint(float mx, float my, float wS) {
  Cols& c = eyeCols[0]; uint32_t hex = eyeHex();
  float k = clampf(face.mCurve, 0, 1), H = (3 + face.mOpen * 10) / 13 * (wS < 1 ? 0.75f : 1), rx = max(4.0f, face.mW * (0.55f + 0.12f * k) * wS);
  float up = 10.8f * H * (1 - k) + 5.0f * k * H, dn = (10.8f + 4.5f * k) * H, y = my + 2.6f * (1 - k);
  for (int pass = 0; pass < 2; pass++) {
    float in = pass ? 1.9f : -1.9f, X = rx - in; if (X < 1.5f || up + dn < 2 * in + 1) break;
    colsStart(c, (mx - X) * EKS, (mx + X) * EKS);
    for (int i = 0; i <= c.n; i++) {
      float u = clampf(((c.x0 + i) / EKS - mx) / X, -1, 1), e = sqrtf(1 - u * u), e8 = 1 - powf(fabsf(u), 14);     // k: from an "o" to a flat-topped grin
      c.top[i] = (int16_t)((y - (up - in) * (e * (1 - k) + e8 * k)) * EKS * 16);
      c.bot[i] = (int16_t)((y + (dn - in) * e) * EKS * 16);
    }
    colsFill(c, pass ? mix565(hex, 0x021418, 0.86f) : RGB565(hex));
    if (pass && H > 0.5f) epEllipse(mx, y + dn * 0.98f, X * 0.8f, 8.5f * H, RGB565(0xFF6F96), 1, &c);
  }
}

// ---- a tear for the sad face
static void tearPaint(float x, float y, float t, bool lots) {
  float u = fmodf(t, lots ? 1.8f : 4.2f) / 1.8f; if (u >= 1) return;
  float a = min(1.0f, min(u * 4, (1 - u) * 3)), Y = y - 5 + u * 30;
  uint16_t c = RGB565(0x8FDCFF);
  epEllipse(x, Y, 5.4f, 5.4f, c, a);
  for (int i = 1; i <= 5; i++) epEllipse(x, Y - i * 2.2f, 5.0f - i * 0.95f, 3, c, a);
}
