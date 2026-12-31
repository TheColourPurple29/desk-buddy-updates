// ============================================================================
//  eyes.h (3.1) - how his eyes move and how they're painted.
//  Every number here can be tuned from the eye lab: Settings > Eye lab shows a
//  code to scan, and the page on your phone sends the new look straight to him.
//  Included from Desk_Buddy_C3.ino, just before animate().
// ============================================================================
#pragma once

enum EyeKey : uint8_t { EK_SPEED, EK_BOUNCE, EK_SQUASH, EK_LAG, EK_SNAP, EK_WINDUP, EK_BLINK, EK_DEPTH, EK_GLOW, EK_GRAD, EK_SHINE, EK_LID, EK_COUNT };
uint8_t EL[EK_COUNT] = { 60, 42, 45, 40, 62, 45, 60, 60, 45, 50, 40, 55 };      // 0..100 each ("Lively" in the eye lab)

void eyesLoad() {
  uint8_t t[EK_COUNT];
  if (prefs.getBytesLength("eyelab") == sizeof(t) && prefs.getBytes("eyelab", t, sizeof(t)) == sizeof(t)) memcpy(EL, t, sizeof(t));
}
void eyesSave() { prefs.putBytes("eyelab", EL, sizeof(EL)); }

// ---------------------------------------------------------------- movement ---
struct Spring { float p, v; };
static inline void springTo(Spring& s, float target, float w, float z, float dt) { s.v += (w * w * (target - s.p) - 2 * z * w * s.v) * dt; s.p += s.v * dt; }

#define FACE_N ((int)(sizeof(FaceP) / sizeof(float)))
Spring  eyeX[2], eyeY[2], eyeSq[2], headX, headY, headTilt, heartS = { 1, 0 };
float   eyeBlink[2] = { 0, 0 };
static Spring faceS[12];
static float  faceFrom[12];
static bool   faceReady = false;
static uint32_t faceEventAt = 0, glanceAt = 0;
static float  glanceDir = 0, glanceX = 0, glanceY = 0;
// order: ew eh er | lidT lidA lidB | mCurve mOpen mW | blush | lS rS.  Lids lead, the mouth follows.
static const uint8_t FACE_DELAY[12] = { 30, 30, 30, 0, 0, 0, 80, 80, 80, 120, 30, 30 };     // ms
static const float   FACE_QUICK[12] = { 1, 1, 1, 1.25f, 1.25f, 1.25f, 0.85f, 0.85f, 0.85f, 1, 1, 1 };

// One frame of movement. steady = follow exactly (a finger, or an act that steers his eyes).
void eyesMove(const FaceP& tgt, float lx, float ly, bool steady, float tiltWant, float dt) {
  uint32_t now = millis();
  const float* to = (const float*)&tgt;
  if (!faceReady) { faceReady = true; for (int i = 0; i < 12; i++) faceS[i] = { to[i], 0 }; }

  static uint32_t lastKey = 0xFFFFFFFF;                      // a new expression?
  uint32_t key = (uint32_t)mood | ((uint32_t)act << 8) | ((uint32_t)rem << 16);
  static bool windOK = true;
  if (key != lastKey) { windOK = now - faceEventAt > 350; lastKey = key; faceEventAt = now;     // (moods flipping quickly: no wind-up)
    for (int i = 0; i < 12; i++) faceFrom[i] = faceS[i].p; heartS.v = 9; }
  if (fabsf(lx - glanceX) + fabsf(ly - glanceY) > 4 && !steady) { glanceDir = lx > glanceX ? 1 : -1; glanceAt = now; }
  if (steady) glanceDir = 0;
  glanceX = lx; glanceY = ly;

  const bool asleep = mood == M_ASLEEP;
  const float wind = EL[EK_WINDUP] / 100.0f, lag = EL[EK_LAG] * 0.0042f, spd = EL[EK_SPEED] / 100.0f;
  const float fw = asleep ? 4.5f : 9 + EL[EK_SNAP] * 0.26f, fz = asleep ? 1.0f : max(0.3f, 1 - EL[EK_BOUNCE] * 0.0062f);
  const float gw = 11 + EL[EK_SPEED] * 0.24f, gz = max(0.24f, 1 - EL[EK_BOUNCE] * 0.0085f);
  const uint32_t windMs = 50 + (uint32_t)(70 * wind);

  float want[12];
  for (int i = 0; i < 12; i++) {                             // a small lean the wrong way, then the snap
    want[i] = to[i];
    int32_t e = (int32_t)(now - faceEventAt) - FACE_DELAY[i];
    if (asleep || !windOK) continue;
    if (e < 0) want[i] = faceFrom[i];
    else if (e < (int32_t)windMs && i != 9) want[i] = faceFrom[i] - (to[i] - faceFrom[i]) * wind * 0.55f + (i == 1 ? 9 * wind : 0);
  }
  float ts = now / 1000.0f;                                  // a dart lands a hair short, then corrects; tiny drifts while he holds
  float hold = (!steady && now - glanceAt < 130 + (uint32_t)(60 * (1 - spd))) ? 0.9f : 1.0f;
  float gx = lx * hold, gy = ly * hold;
  if (!steady && !asleep) { gx += sinf(ts * 1.7f) * 0.5f + sinf(ts * 4.3f) * 0.22f; gy += sinf(ts * 1.3f + 2) * 0.4f; }

  int n = max(1, (int)ceilf(dt / 0.005f));
  float h = min(dt, 0.06f) / n;
  for (int k = 0; k < n; k++) {
    for (int i = 0; i < 12; i++) springTo(faceS[i], want[i], fw * FACE_QUICK[i], i == 9 ? 1.0f : fz, h);
    springTo(headX, gx, gw * 0.55f, 0.8f, h);
    springTo(headY, gy, gw * 0.55f, 0.8f, h);
    for (int i = 0; i < 2; i++) {                            // the eye on the side he turns to goes first
      float w = gw * (1 + (i ? 1 : -1) * glanceDir * lag);
      springTo(eyeX[i], gx, w, gz, h);
      springTo(eyeY[i], gy, w, gz, h);
      float s = clampf((fabsf(eyeX[i].v) - fabsf(eyeY[i].v) * 1.1f) / 420.0f, -0.35f, 0.42f) * EL[EK_SQUASH] / 100.0f;
      springTo(eyeSq[i], s, 38, 0.42f, h);                   // jelly: it overshoots as he stops
    }
    springTo(headTilt, tiltWant + headX.p * 0.14f, 11, 0.45f + 0.3f * (1 - EL[EK_BOUNCE] / 100.0f), h);
    springTo(heartS, 1, 16, 0.25f, h);
  }
  float* f = (float*)&face;
  for (int i = 0; i < 12; i++) f[i] = faceS[i].p;
  face.lidB = max(0.0f, face.lidB); face.mOpen = max(0.0f, face.mOpen); face.mW = max(0.0f, face.mW);
  face.blush = clampf(face.blush, 0, 1); face.er = max(3.0f, face.er);
  lookX = headX.p; lookY = headY.p; tilt = headTilt.p;
}

// Shut fast, open slowly, one eye a whisker behind. Returns false when the blink is over.
bool eyesBlink(uint32_t started) {
  float L = (mood == M_SLEEPY ? 2.3f : 1.0f) * (1.55f - EL[EK_BLINK] * 0.0095f);
  float a = 0.07f * L, h = 0.025f * L, o = 0.19f * L;
  bool busy = false;
  for (int i = 0; i < 2; i++) {
    float e = (millis() - started) / 1000.0f - i * 0.012f, b = 0;
    if (e < 0) busy = true;
    else if (e < a) { b = (e / a) * (e / a); busy = true; }
    else if (e < a + h) { b = 1; busy = true; }
    else if (e < a + h + o) { b = powf(1 - (e - a - h) / o, 2.4f); busy = true; }
    eyeBlink[i] = b;
  }
  return busy;
}

// ---------------------------------------------------------------- his looks ---
enum Look : uint8_t { LK_GLASS, LK_HOLO, LK_STORY, LK_ORIGINAL, LK_COUNT };
struct LookDef { float w, h, r; };                           // how big his eyes are, against the 3.0 ones
static const LookDef LOOK_DEFS[4] = { { 1.066f, 1.073f, 1.18f }, { 1.158f, 0.944f, 1.03f }, { 1.085f, 1.044f, 1.5f }, { 1, 1, 1 } };
#define LOOK_EYE_Y ((ST.look == LK_ORIGINAL ? 100 : 103) + eyeDrop)
extern float xpLidR;                                         // (express.h: a cocked eyelid)
uint8_t xpKind(int i); bool xpBrowSkips(int i);
float lidRight = 0;                                          // the right lid's own extra (one eye peeking)
float redness = 0;                                           // 0..1: hanging upside down

// ---------------------------------------------------------------- painting ---
// Shapes are kept as columns: where each one starts and ends, in 1/16ths of a pixel. That gives smooth
// edges at any position, so slow movement glides instead of stepping from pixel to pixel.
#define EKS  (CANVAS_PX / 240.0f)
#define COLS_MAX (CANVAS_PX > 240 ? 280 : 144)
struct Cols { int x0, n; float xl, xr; int16_t top[COLS_MAX + 1], bot[COLS_MAX + 1], lid[COLS_MAX + 1]; };   // lid: where the eye would start without its top lid
static Cols eyeCols[2];

static uint8_t to332(uint16_t c) { return ((c & 0xE000) >> 8) | ((c & 0x0700) >> 6) | ((c & 0x0018) >> 3); }
static uint16_t from332(uint8_t c) { return ((c & 0xE0) << 8) | ((c & 0x1C) << 6) | ((c & 0x03) << 3); }
static inline uint16_t swap16(uint16_t c) { return (c >> 8) | (c << 8); }
static uint8_t* epBuf; static bool epSlim;                   // this frame's canvas

static inline uint16_t blend565(uint16_t f, uint16_t b, uint32_t a) {    // a: 0..32
  uint32_t F = (f | ((uint32_t)f << 16)) & 0x07E0F81F, B = (b | ((uint32_t)b << 16)) & 0x07E0F81F;
  uint32_t r = ((F * a + B * (32 - a)) >> 5) & 0x07E0F81F;
  return (uint16_t)(r | (r >> 16));
}
static inline void epPut(int x, int y, uint16_t c, int a) {              // a: 0..32
  int i = y * CANVAS_PX + x;
  if (epSlim) { epBuf[i] = to332(a >= 32 ? c : blend565(c, from332(epBuf[i]), a)); return; }
  uint16_t* p = (uint16_t*)epBuf + i;
  *p = swap16(a >= 32 ? c : blend565(c, swap16(*p), a));
}
static bool epBegin() { epBuf = (uint8_t*)spr.getPointer(); epSlim = spr.getColorDepth() == 8; return epBuf && spr.created(); }

// Paint one column. t0/t1 = its top edge at the left and right side, b0/b1 the same for the bottom.
// rows: a colour for each row starting at rowY (nullptr = plain colour c).
static void IRAM_ATTR epColumn(int x, int t0, int t1, int b0, int b1, int side, uint16_t c, const uint16_t* rows, int rowY, int rowN) {
  if (x < 0 || x >= CANVAS_PX || side <= 0) return;
  int ta = min(t0, t1), tb = max(t0, t1), ba = min(b0, b1), bb = max(b0, b1);
  if (bb <= ta) return;
  int y0 = max(0, ta >> 4), y1 = min(CANVAS_PX - 1, (bb - 1) >> 4), td = tb - ta + 16, bd = bb - ba + 16;
#if BUDDY_S3
  if (y0 > y1) return;
  spr.mark(x, y0, x + 1, y1 + 1);
  uint16_t* p = (uint16_t*)epBuf + y0 * CANVAS_PX + x;
  uint16_t solid = swap16(c); const int ys = max(y0, (tb + 15) >> 4), ye = min(y1, (ba >> 4) - 1);      // these rows are covered from edge to edge
  for (int y = y0; y <= y1; y++, p += CANVAS_PX) {
    int a = side;
    if (y < ys || y > ye) {
      int ct = (y + 1) * 16 - ta, cb = bb - y * 16;
      if (ct < td) a = a * ct / td;
      if (cb < bd) a = a * cb / bd;
      if (a <= 0) continue;
    }
    if (rows) { int r = y - rowY; r = r < 0 ? 0 : r >= rowN ? rowN - 1 : r; c = rows[r * 2 + ((x ^ y) & 1)]; solid = swap16(c); }
    *p = a >= 32 ? solid : swap16(blend565(c, swap16(*p), a));
  }
  return;
#endif
  for (int y = y0; y <= y1; y++) {
    int a = side;
    int ct = (y + 1) * 16 - ta, cb = bb - y * 16;
    if (ct < td) a = a * ct / td;
    if (cb < bd) a = a * cb / bd;
    if (a <= 0) continue;
    if (rows) { int r = y - rowY; r = r < 0 ? 0 : r >= rowN ? rowN - 1 : r; c = rows[r * 2 + ((x ^ y) & 1)]; }
    epPut(x, y, c, a);
  }
}

static void colsStart(Cols& c, float xl, float xr) {         // real pixels
  c.xl = xl; c.xr = xr;
  c.x0 = (int)floorf(xl);
  c.n = min((int)ceilf(xr) - c.x0, COLS_MAX);
  if (c.n < 0) c.n = 0;
}
static inline int colSide(const Cols& c, int i) {            // how much of this column the shape covers, 0..32
  float l = max((float)(c.x0 + i), c.xl), r = min((float)(c.x0 + i + 1), c.xr);
  return (int)((r - l) * 32 + 0.5f);
}

// A smooth ellipse (or box), optionally only where it's inside an eye. Buddy's 240 coordinates.
void epEllipse(float cx, float cy, float rx, float ry, uint16_t col, float alpha = 1, const Cols* clip = nullptr, bool box = false, float slope = 0) {
  if (rx < 0.3f || ry < 0.3f || !epBuf) return;
  cx *= EKS; cy *= EKS; rx *= EKS; ry *= EKS;
  int x0 = max(0, (int)floorf(cx - rx)), x1 = min(CANVAS_PX, (int)ceilf(cx + rx)), A = (int)(clampf(alpha, 0, 1) * 32 + 0.5f);
  float hy = 0; int pt = 0, pb = 0;
  for (int x = x0; x <= x1; x++) {
    float u = clampf((x - cx) / rx, -1, 1);
    hy = box ? ry : ry * sqrtf(1 - u * u);
    float mid = cy + slope * (clampf((float)x, cx - rx, cx + rx) - cx);
    int t = (int)((mid - hy) * 16), b = (int)((mid + hy) * 16);
    if (x > x0) {
      int X = x - 1, tt0 = pt, tt1 = t, bb0 = pb, bb1 = b;
      float l = max((float)X, cx - rx), r = min((float)(X + 1), cx + rx);
      int side = (int)((r - l) * A);
      if (clip) {
        int k = X - clip->x0;
        if (k < 0 || k >= clip->n) { pt = t; pb = b; continue; }
        tt0 = max(tt0, (int)clip->top[k]); tt1 = max(tt1, (int)clip->top[k + 1]);
        bb0 = min(bb0, (int)clip->bot[k]); bb1 = min(bb1, (int)clip->bot[k + 1]);
        side = min(side, colSide(*clip, k) * A / 32);
      }
      if (bb0 > tt0 || bb1 > tt1) epColumn(X, tt0, tt1, bb0, bb1, side, col, nullptr, 0, 0);
    }
    pt = t; pb = b;
  }
}

static void rgbOf(uint32_t hex, float* c) { c[0] = (hex >> 16) & 255; c[1] = (hex >> 8) & 255; c[2] = hex & 255; }
static uint16_t pack565(float r, float g, float b, int dither) {         // dither: 0 or 1, hides the steps in a gradient
  int R = clampf(r + dither * 4 - 2, 0, 255), G = clampf(g + dither * 2 - 1, 0, 255), B = clampf(b + dither * 4 - 2, 0, 255);
  return ((R >> 3) << 11) | ((G >> 2) << 5) | (B >> 3);
}

#if BUDDY_S3
// ---- glow: a small blurred copy of his eyes, stretched back over the screen (S3 only)
#define GC 60                                                // cells across; each is 8 real pixels
static uint8_t gA[GC][GC], gB[GC][GC], gF[GC][GC];            // gF: how many of a cell's 8 columns an eye fills from top to bottom
static int gX0, gX1, gY0, gY1;                              // the cells that have anything in them
static void glowClear() { memset(gA, 0, sizeof(gA)); memset(gF, 0, sizeof(gF)); gX0 = gY0 = GC; gX1 = gY1 = -1; }
static void glowAdd(const Cols& c) {
  for (int i = 0; i < c.n; i += 2) {
    int gx = (c.x0 + i) >> 3; if (gx < 0 || gx >= GC) continue;
    int t = c.top[i] >> 4, b = c.bot[i] >> 4;
    for (int gy = max(0, t >> 3); gy < GC && gy * 8 < b; gy++) {
      int o = min(b, gy * 8 + 8) - max(t, gy * 8);
      if (o > 0) { gA[gy][gx] = min(255, gA[gy][gx] + o * 8 - (o >> 3)); gX0 = min(gX0, gx); gX1 = max(gX1, gx); gY0 = min(gY0, gy); gY1 = max(gY1, gy); }
    }
  }
  for (int i = 1; i < c.n - 1; i++) {                        // (not the first or last column: those have soft sides)
    const int gx = (c.x0 + i) >> 3; if (gx < 0 || gx >= GC) continue;
    const int t = (max((int)c.top[i], (int)c.top[i + 1]) + 15) >> 4, b = min((int)c.bot[i], (int)c.bot[i + 1]) >> 4;
    for (int gy = max(0, (t + 7) >> 3); gy < GC && gy * 8 + 8 <= b; gy++) gF[gy][gx]++;
  }
}
static void glowBlur(int r) {
  if (gX1 < 0) return;
  gX0 = max(0, gX0 - 2 * r); gX1 = min(GC - 1, gX1 + 2 * r); gY0 = max(0, gY0 - 2 * r); gY1 = min(GC - 1, gY1 + 2 * r);
  const int n = 2 * r + 1, m = 65536 / n + 1;               // (a running total, and no dividing)
  for (int pass = 0; pass < 2; pass++) {
    for (int y = gY0; y <= gY1; y++) { int s = 0; for (int x = gX0; x < min(GC, gX0 + r); x++) s += gA[y][x]; for (int x = gX0; x <= gX1; x++) { if (x + r < GC) s += gA[y][x + r]; if (x - r - 1 >= gX0) s -= gA[y][x - r - 1]; gB[y][x] = (uint8_t)(s * m >> 16); } }
    for (int x = gX0; x <= gX1; x++) { int s = 0; for (int y = gY0; y < min(GC, gY0 + r); y++) s += gB[y][x]; for (int y = gY0; y <= gY1; y++) { if (y + r <= gY1) s += gB[y + r][x]; if (y - r - 1 >= gY0) s -= gB[y - r - 1][x]; gA[y][x] = (uint8_t)(s * m >> 16); } }
  }
}
static void IRAM_ATTR glowPaint(uint32_t hex, float strength) {
  uint16_t lut[66], bg = swap16(COL_BG);
  uint16_t C = RGB565(hex);
  for (int i = 0; i <= 65; i++) lut[i] = swap16(tft.alphaBlend((uint8_t)min(255.0f, min(i, 64) * 4 * strength), C, COL_BG));
  lut[0] = bg;
  uint16_t* px = (uint16_t*)epBuf;
  if (gX1 < 0) return;
  spr.mark(gX0 * 8 - 4, gY0 * 8 - 4, gX1 * 8 + 12, gY1 * 8 + 12);
  for (int gy = max(0, gY0 - 1); gy < min(GC - 1, gY1 + 1); gy++) for (int gx = max(0, gX0 - 1); gx < min(GC - 1, gX1 + 1); gx++) {
    int a = gA[gy][gx], b = gA[gy][gx + 1], c = gA[gy + 1][gx], d = gA[gy + 1][gx + 1];
    if (!(a | b | c | d)) continue;
    if (gF[gy][gx] >= 8 && gF[gy][gx + 1] >= 8 && gF[gy + 1][gx] >= 8 && gF[gy + 1][gx + 1] >= 8) continue;      // his eye will cover all of it
    int X = gx * 8 + 4, Y = gy * 8 + 4;                      // between the middles of four cells
    const int wide = min(8, CANVAS_PX - X);
    for (int j = 0; j < 8 && Y + j < CANVAS_PX; j++) {
      const int l = a * (8 - j) + c * j, step = b * (8 - j) + d * j - l;       // l: 0..2040
      uint16_t* row = px + (Y + j) * CANVAS_PX + X;
      int v = l * 8 + ((j & 1) ? 192 : 64), flip = (j & 1) ? -128 : 128;       // (a fine pattern hides the steps)
      for (int i = 0; i < wide; i++) {
        if (row[i] == bg) row[i] = lut[v >> 8];              // 0..64
        v += step + flip; flip = -flip;
      }
    }
  }
}
#endif

// A soft-edged line that follows y = f(x): his mouth.
template <typename Fn> void epCurve(float x0, float x1, float half, uint16_t col, Fn f) {
  if (!epBuf || x1 <= x0) return;
  float a = x0 * EKS, b = x1 * EKS, H = half * EKS;
  int X0 = (int)floorf(a), X1 = (int)ceilf(b), pt = 0, pb = 0;
  for (int X = X0; X <= X1; X++) {
    float x = clampf((float)X, a, b), y = f(x / EKS) * EKS, y2 = f(x / EKS + 0.5f) * EKS;
    float sl = (y2 - y) / (0.5f * EKS), e = min(x - a, b - x), th = H * min(1.6f, sqrtf(1 + sl * sl));
    if (e < H) th *= sqrtf(max(0.0f, 1 - (1 - e / H) * (1 - e / H)));       // round ends
    int t = (int)((y - th) * 16), bb = (int)((y + th) * 16);
    if (X > X0) { float l = max((float)(X - 1), a), r = min((float)X, b); epColumn(X - 1, pt, t, pb, bb, (int)((r - l) * 32 + 0.5f), col, nullptr, 0, 0); }
    pt = t; pb = bb;
  }
}

// Work out one eye's outline. Everything in Buddy's 240 coordinates until the end.
struct EyeGeo { float cx, cy, w, h, x0, y0, W, H, sc; };
static void eyeShape(int i, EyeGeo& g) {
  Cols& c = eyeCols[i];
  float q = eyeSq[i].p, bl = eyeBlink[i];
  float persp = g.w;                                         // (handed in by eyesDraw)
  const bool story = ST.look == LK_STORY;
  const LookDef& L = LOOK_DEFS[ST.look & 3];
  float w = face.ew * L.w * g.sc * (0.55f + 0.45f * persp) * (1 + q) * (1 + (story ? 0 : bl * 0.2f)), h = face.eh * L.h * g.sc / (1 + q);
  if (ST.motion) h *= 1 + 0.014f * sinf(millis() / 640.0f);  // breathing
  if (ST.eyeStyle == 4) { w *= 0.62f; h *= 0.62f; }          // little
  if (ST.eyeStyle == 7) { w *= 0.72f; h *= 1.12f; }          // tall
  if (ST.eyeStyle == 8) { w *= 1.25f; h *= 0.7f; }           // wide
  w = max(6.0f, w); h = max(6.0f, h);
  float h2 = story ? h : max(4.0f, h * (1 - bl * 0.93f)), top = g.cy - h / 2 + (h - h2) * 0.62f;      // the lids meet a little below the middle
  g.w = w; g.h = h; g.W = w; g.H = h2; g.x0 = g.cx - w / 2; g.y0 = top;
  if (ST.eyeStyle == 3) {                                    // pixel: snaps to a grid on purpose
    g.W = max(8.0f, roundf(w / 8) * 8); g.H = max(8.0f, roundf(h2 / 8) * 8);
    g.x0 = roundf((g.cx - g.W / 2) / 2) * 2; g.y0 = roundf((top + (h2 - g.H) / 2) / 2) * 2;
  }
  float r = min(face.er * L.r * g.sc * (1 + q * 0.5f), min(g.W, g.H) / 2);
  if (ST.eyeStyle == 1 || ST.eyeStyle == 4) r = min(g.W, g.H) / 2;
  if (ST.eyeStyle == 6) r = min(3.0f, g.H / 2);
  if (ST.eyeStyle == 3) r = 0;
  float cv = EL[EK_LID] / 100.0f;
  float lt = clampf(face.lidT + (i ? lidRight + xpLidR : 0), 0, 1);
  if (story) lt = lt + (1.02f - lt) * bl;                    // storybook: a blink is the lid coming down
  bool lid = lt > 0.01f || fabsf(face.lidA) > 0.4f, cheek = face.lidB > 0.01f;
  float yl = g.cy - h / 2 + lt * h, a = face.lidA * g.sc * (i ? -1 : 1);
  float bulge = clampf(lt * 2.2f + fabsf(face.lidA) * 0.03f, 0, 1) * cv * (1 - lt * lt) * w * 0.17f * (face.lidA > 6 ? -0.5f : 1.0f);
  float LA = yl - a + bulge * 0.4f, LB = yl - bulge * 1.2f, LC = yl + a + bulge * 0.4f;       // a curve through three points
  float cry = h * (0.62f - 0.1f * cv), crx = w * (0.8f - 0.12f * cv), ccy = g.cy + h / 2 - face.lidB * h + cry;

  colsStart(c, g.x0 * EKS, (g.x0 + g.W) * EKS);
  for (int k = 0; k <= c.n; k++) {
    float x = clampf((c.x0 + k) / EKS, g.x0, g.x0 + g.W), in = 0;
    if (ST.eyeStyle == 5) { float u = clampf((x - g.cx) / (g.W / 2), -1, 1); in = g.H / 2 * (1 - sqrtf(1 - u * u)); }
    else { float d = max(r - (x - g.x0), r - (g.x0 + g.W - x)); if (d > 0) in = r - sqrtf(max(0.0f, r * r - d * d)); }
    float t = g.y0 + in, b = g.y0 + g.H - in;
    c.lid[k] = (int16_t)(clampf(t, -20, 260) * EKS * 16);
    if (lid) { float s = (x - (g.cx - w / 2 - 4)) / (w + 8), m = 1 - s; t = max(t, m * m * LA + 2 * s * m * LB + s * s * LC); }
    if (cheek) { float u = (x - g.cx) / crx; if (fabsf(u) < 1) b = min(b, ccy - cry * sqrtf(1 - u * u)); }
    c.top[k] = (int16_t)(clampf(t, -20, 260) * EKS * 16);
    c.bot[k] = (int16_t)(clampf(b, -20, 260) * EKS * 16);
  }
}

#include "looks.h"

static void eyePaint(int i, const EyeGeo& g) {
  if (ST.look < LK_ORIGINAL) { lookPaint(i, g); return; }
  const Cols& c = eyeCols[i];
  static uint16_t rows[(CANVAS_PX > 240 ? 280 : 144) * 2];   // a colour for each row, two versions for dithering
  float C[3]; rgbOf(ST.eyeColor, C);
  float G = EL[EK_GRAD] / 100.0f, D[3] = { C[0] * 0.35f + 20, C[1] * 0.45f, C[2] * 0.8f };
  int rowY = (int)floorf((g.cy - g.h / 2) * EKS), rowN = clampf(ceilf(g.h * EKS) + 1, 1, (float)(sizeof(rows) / 4));
  for (int k = 0; k < rowN; k++) {
    float u = (float)k / rowN, v[3];
    for (int j = 0; j < 3; j++) v[j] = u < 0.45f ? C[j] + (255 - C[j]) * 0.34f * G * (1 - u / 0.45f) : C[j] + (D[j] - C[j]) * 0.75f * G * (u - 0.45f) / 0.55f;
    rows[k * 2] = pack565(v[0], v[1], v[2], 0); rows[k * 2 + 1] = pack565(v[0], v[1], v[2], 1);
    if (G <= 0.02f) rows[k * 2] = rows[k * 2 + 1] = COL_EYE;
  }
  for (int k = 0; k < c.n; k++)
    if (c.bot[k] > c.top[k] || c.bot[k + 1] > c.top[k + 1]) epColumn(c.x0 + k, c.top[k], c.top[k + 1], c.bot[k], c.bot[k + 1], colSide(c, k), 0, rows, rowY, rowN);

  float ex = eyeX[i].p, ey = eyeY[i].p, my = g.y0 + g.H / 2;
  // pupils: follow where he's looking, and change size with his mood
  if (ST.pupils && g.H >= 16 && face.lidB <= 0.6f) {
    float k = mood == M_SURPRISED ? 0.7f : (mood == M_LOVE || mood == M_EXCITED || mood == M_HAPPY) ? 1.15f : mood == M_SLEEPY ? 0.9f : 1.0f;
    uint8_t p = ST.pupils;
    float pr = min(g.W, g.H) * (p == 1 ? 0.2f : p == 3 ? 0.36f : 0.34f) * k;
    float rx = p == 3 ? max(2.5f, g.W * 0.1f * k) : pr, ry = min(p == 3 ? min(g.H * 0.4f, pr * 1.2f) : pr, g.H / 2 - 2);
    float mx = max(0.0f, g.W / 2 - rx - 3), mY = max(0.0f, g.H / 2 - ry - 3);
    float px = g.cx + clampf(ex * 0.68f, -mx, mx), py = my + clampf(ey * 0.68f, -mY, mY);
    bool box = ST.eyeStyle == 3;
    epEllipse(px, py, rx, ry, COL_PUPIL, 1, &c, box);
    if (p < 3)  epEllipse(px - pr * 0.35f, py - pr * 0.4f, max(1.0f, pr * 0.3f), max(1.0f, pr * 0.3f), COL_TEXT, 1, &c, box);
    if (p == 3) epEllipse(px, py - ry * 0.45f, max(1.0f, rx * 0.35f), max(1.0f, rx * 0.35f), COL_TEXT, 1, &c, box);
    if (p == 4) { epEllipse(px - pr * 0.38f, py - pr * 0.42f, pr * 0.34f, pr * 0.34f, COL_TEXT, 1, &c); epEllipse(px + pr * 0.4f, py + pr * 0.35f, max(1.0f, pr * 0.15f), max(1.0f, pr * 0.15f), COL_TEXT, 1, &c); }
  }
  // shine: the light stays put in the room, so it slides the other way
  if (EL[EK_SHINE] && g.H > 16) {
    float s = EL[EK_SHINE] / 100.0f, al = 0.25f + 0.7f * s;
    float hx = g.cx - g.w * 0.2f - ex * 0.45f, hy = g.cy - g.h * (0.27f - clampf(face.lidT, 0, 0.6f) * 0.75f - fabsf(face.lidA) * 0.006f) - ey * 0.45f;
    epEllipse(hx, hy, g.w * (0.05f + 0.085f * s), g.H * (0.04f + 0.065f * s), 0xFFFF, al, &c);
    if (ST.eyeStyle == 2) epEllipse(g.cx + g.w * 0.16f - ex * 0.3f, g.cy + g.h * 0.08f, g.w * 0.055f, g.w * 0.055f, 0xFFFF, al, &c);
  }
}

// Both eyes. shift = sideways wobble, bob = up and down.
void eyesDraw(float shift, float bob) {
  if (!epBegin()) return;
  float dep = ST.motion ? EL[EK_DEPTH] / 100.0f : 0, turn = clampf(headX.p / 22.0f, -1.1f, 1.1f), ang = turn * dep * 0.62f;
  const float R = (ST.look == LK_ORIGINAL ? 52 : 53.5f) * petSepScale(), base = 0.5806f;        // his eyes sit on a ball: turning slides them round it
  EyeGeo g[2];
  for (int i = 0; i < 2; i++) {
    float d = i ? 1 : -1;
    g[i].cx = 120 + R / 0.62f * sinf(base * d + ang) - sinf(ang) * R * 0.55f + eyeX[i].p * 1.05f + shift;
    g[i].cy = LOOK_EYE_Y + eyeY[i].p + bob + (ST.motion ? d * headTilt.p : 0) - fabsf(turn) * dep * 1.5f;
    g[i].sc = (i ? face.rS : face.lS) * petEyeScale() * (1 - d * 0.098f * turn * dep);
    g[i].w = cosf(base * d + ang) / 0.8361f;
    eyeShape(i, g[i]);
  }
#if BUDDY_S3
  if (EL[EK_GLOW] > 2) {
    float s = EL[EK_GLOW] / 100.0f;
    glowClear(); for (int i = 0; i < 2; i++) if (!xpKind(i)) glowAdd(eyeCols[i]);
    glowBlur(s < 0.35f ? 1 : s < 0.8f ? 2 : 3);
    glowPaint(eyeHex(), 0.35f + 0.65f * s);
  }
#endif
  for (int i = 0; i < 2; i++) if (!xpKind(i)) eyePaint(i, g[i]);
  if (ST.look < LK_HOLO || ST.look == LK_STORY) for (int i = 0; i < 2; i++) if (!xpBrowSkips(i)) browPaint(i, g[i]);
}
