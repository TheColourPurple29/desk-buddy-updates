// ============================================================================
//  petart.h (3.5) - pictures for the pet: food, bath, bed, eggs, his room, the
//  stage, what he wears as he grows, and the things he makes. Only drawing here:
//  the rules are in pet.h and life.h. Positions are in the 466 x 466 grid of the
//  approved drawings (see art.h).
// ============================================================================
#pragma once
#include <stddef.h>

// ---- a place to draw in: moved, resized, turned and mirrored
struct Place { float x, y, s, c, n, f, deg; };
static Place TF = { 0, 0, 1, 1, 0, 1, 0 };
static void tf(float x = 0, float y = 0, float s = 1, float deg = 0, bool flip = false) { TF = { x, y, s, cosf(deg * DEG_TO_RAD), sinf(deg * DEG_TO_RAD), flip ? -1.0f : 1.0f, deg }; }
static inline float kX(float a, float b) { return TF.x + (a * TF.c - b * TF.n) * TF.s * TF.f; }
static inline float kY(float a, float b) { return TF.y + (a * TF.n + b * TF.c) * TF.s; }
static void tDot(float x, float y, float r, uint32_t c, float a = 1) { aDot(kX(x, y), kY(x, y), r * TF.s, c, a); }
static void tEll(float x, float y, float rx, float ry, uint32_t c, float deg = 0, float a = 1) {
  float d = (deg + TF.deg) * TF.f;
  if (fabsf(d) < 0.5f) aEll(kX(x, y), kY(x, y), rx * TF.s, ry * TF.s, c, a);
  else epTilted(ax_(kX(x, y)), ay_(kY(x, y)), rx * TF.s * AK, ry * TF.s * AK, d, aC(c), a, nullptr);
}
static void tLine(float x0, float y0, float x1, float y1, float w, uint32_t c) { aLine(kX(x0, y0), kY(x0, y0), kX(x1, y1), kY(x1, y1), w * TF.s, c); }
static void tTri(float x0, float y0, float x1, float y1, float x2, float y2, uint32_t c) { aTri(kX(x0, y0), kY(x0, y0), kX(x1, y1), kY(x1, y1), kX(x2, y2), kY(x2, y2), c); }
static void tQuad(float x0, float y0, float x1, float y1, float x2, float y2, float x3, float y3, uint32_t c) { tTri(x0, y0, x1, y1, x2, y2, c); tTri(x0, y0, x2, y2, x3, y3, c); }
static void tRect(float x, float y, float w, float h, uint32_t c, float r = 0) {
  if (fabsf(TF.n) < 0.01f) aRect(TF.f > 0 ? kX(x, y) : kX(x + w, y), kY(x, y), w * TF.s, h * TF.s, c, r * TF.s);
  else tQuad(x, y, x + w, y, x + w, y + h, x, y + h, c);
}
static void tArc(float x, float y, float rx, float ry, float a0, float a1, float w, uint32_t c, int n) {      // part of an oval outline, degrees
  float px = 0, py = 0;
  for (int i = 0; i <= n; i++) { float a = (a0 + (a1 - a0) * i / n) * DEG_TO_RAD, qx = x + rx * cosf(a), qy = y + ry * sinf(a); if (i) tLine(px, py, qx, qy, w, c); px = qx; py = qy; }
}
typedef std::function<float(float)> Edge;
// Any shape with one top and one bottom edge, given as heights along x. c0 to c1: its colour, top to bottom.
static void aShape(float x0, float x1, const Edge& top, const Edge& bot, uint32_t c0, uint32_t c1 = 0xFF000000, float y0 = 0, float y1 = 466) {
  if (!epBegin()) return;
  static uint16_t rows[CANVAS_PX * 2]; const uint16_t* use = nullptr; int rowY = 0, rowN = 1;
  if (c1 != 0xFF000000) {
    rowY = (int)(ay_(y0) * EKS); rowN = clampf((ay_(y1) - ay_(y0)) * EKS, 1, CANVAS_PX); use = rows;
    for (int k = 0; k < rowN; k++) { float v[3]; uint32_t m = aMix(c0, c1, (float)k / rowN); if (aDimK < 1) m = aMix(0, m, aDimK); rgbOf(m, v); rows[k * 2] = pack565(v[0], v[1], v[2], 0); rows[k * 2 + 1] = pack565(v[0], v[1], v[2], 1); }
  }
  const float l = ax_(x0) * EKS, r = ax_(x1) * EKS; int a = max(0, (int)floorf(l)), b = min(CANVAS_PX, (int)ceilf(r)); int pt = 0, pb = 0; const uint16_t col = aC(c0);
  for (int x = a; x <= b; x++) {
    float u = clampf((x / EKS - aOx) / AK, x0, x1);
    int t = (int)(clampf(ay_(top(u)), -30, 270) * EKS * 16), q = (int)(clampf(ay_(bot(u)), -30, 270) * EKS * 16);
    if (x > a) { float cover = min((float)x, r) - max((float)(x - 1), l); if (q > t || pb > pt) epColumn(x - 1, pt, t, pb, q, (int)(cover * 32 + 0.5f), col, use, rowY, rowN); }
    pt = t; pb = q;
  }
}
static float zig(float x, float w) { float v = x / w, f = v - floorf(v); return fabsf(2 * f - 1); }           // 1, 0, 1, 0 ...
static float hump(float u, float k) { return powf(max(0.0f, 1 - u * u), k); }

// ------------------------------------------------------------------- food ----
enum Food : uint8_t { FD_RAMEN, FD_ROAST, FD_GREENS, FD_APPLE, FD_DONUT, FD_COOKIE, FOODS };
static const char* FOOD_NAMES[FOODS] = { "Ramen", "Roast", "Greens", "Apple", "Donut", "Cookie" };
static const char* FOOD_SAYS[FOODS]  = { "ramen", "roast", "greens", "an apple", "a donut", "a cookie" };
static void pRamen(float x, float y, float s, float left = 1) {
  tf(x, y, s);
  tEll(0, -6, 48, 13, 0xF3C969);
  if (left > 0.35f) { for (int i = 0; i < 3; i++) tArc(-22 + i * 20, -8, 10, 6, 180, 360, 4, 0xFBE3A2, 4); for (int i = 0; i < 2; i++) tArc(-16 + i * 20, -3, 10, 4, 180, 360, 3.5f, 0xFBE3A2, 4); }
  if (left > 0.6f) { tDot(-17, -11, 11, 0xFFFFFF); tDot(-17, -11, 5.5f, 0xFFAE1F); }
  if (left > 0.3f) tLine(17, -24, 13, -8, 14, 0x1F4A33);
  tLine(20, -48, 4, -8, 4, 0xC98B4F); tLine(30, -45, 12, -7, 4, 0xC98B4F);
  aShape(x - 50 * s, x + 50 * s, [=](float) { return y - 6 * s; }, [=](float q) { float u = clampf((fabsf(q - x) / s - 14) / 36, 0, 1); return y + (-6 + 48 * sqrtf(1 - u * u)) * s; }, 0xE5484D);
  tRect(-47, 6, 94, 8, 0xFFFFFF); tLine(-40, 18, -31, 30, 5, 0xFF9B9E);
}
static void pRoast(float x, float y, float s) {
  tf(x, y, s); tEll(-6, 2, 27, 19, 0xB9703A, -24); tEll(-11, -4, 14, 7, 0xE2A569, -24); tLine(16, -10, 32, -20, 8, 0xFFF5E2); tDot(33, -25, 6, 0xFFF5E2); tDot(38, -17, 6, 0xFFF5E2);
}
static void pGreens(float x, float y, float s) {
  tf(x, y, s); tQuad(-7, 4, 7, 4, 12, 30, -12, 30, 0x9CCB6A); tDot(-15, -4, 13, 0x3F8F45); tDot(15, -4, 13, 0x3F8F45); tDot(0, -14, 16, 0x4AA552); tDot(0, 0, 12, 0x3F8F45);
}
static void pFood(uint8_t f, float x, float y, float s, uint32_t hole, float left = 1) {      // about 50 across at s = 1
  switch (f) { case FD_RAMEN: pRamen(x, y + 3 * s, 0.55f * s, left); break; case FD_ROAST: pRoast(x - 3 * s, y, 0.8f * s); break; case FD_GREENS: pGreens(x, y - 4 * s, 0.95f * s); break;
    case FD_APPLE: gApple(x, y, s); break; case FD_DONUT: gDonut(x, y, s, hole); break; default: gCookie(x, y, s); break; }
}

// ----------------------------------------------------------------- things ----
static void pDuck(float x, float y, float s) { tf(x, y, s); tEll(0, 6, 26, 16, 0xFFD34D); tDot(17, -13, 13, 0xFFD34D); tTri(28, -15, 43, -11, 28, -5, 0xFF8A2C); tDot(20, -16, 2.6f, 0x16202B); tEll(-6, 4, 12, 7, 0xF0B62A); }
static void pPoo(float x, float y, float s) {
  tf(x, y, s); tEll(0, -4, 29, 12, 0x7A4A26); tEll(0, -18, 21, 11, 0x8B5A2F); tEll(1, -30, 13, 9, 0x9A6838); tTri(-6, -34, 8, -34, 5, -48, 0x9A6838); tEll(-9, -20, 6, 3, 0xB98350);
  tDot(-7, -8, 2.8f, 0x2A160A); tDot(7, -8, 2.8f, 0x2A160A); tLine(-3, -2, 3, -2, 2.4f, 0x2A160A);
}
static void pSpoon(float x, float y, float s) { tf(x, y, s); tLine(22, 6, 96, 44, 10, 0xAEB9C4); tLine(22, 4, 94, 41, 4, 0xE8EEF3); tEll(0, 0, 30, 19, 0xC4CED8); tEll(0, -3, 25, 14, 0xFF5FAE); tEll(-8, -7, 8, 4, 0xFFB3D9); }
static void pMoon(float x, float y, float s, uint32_t bg) { aDot(x, y, 25 * s, 0xFFE9A8); aDot(x + 11 * s, y - 8 * s, 21 * s, bg); }
static void pHeart(float x, float y, float r, uint32_t c) { gHeart(x, y, r, c); }
static void pTwinkle(float x, float y, float r, float t, uint32_t c = 0xFFD34D) { float k = fabsf(sinf(t)); if (k > 0.1f) aSpark(x, y, r * (0.3f + 0.7f * k), c); }

enum Icon : uint8_t { IC_FOOD, IC_PLAY, IC_WASH, IC_BED, IC_TRAIN, IC_MED, IC_BOOKS, IC_COG };
static void pIcon(uint8_t i, float x, float y, float s, uint32_t bg) {            // about 48 across at s = 1
  switch (i) {
    case IC_FOOD: pRamen(x, y + 5 * s, 0.56f * s); break;
    case IC_PLAY: aDot(x, y, 23 * s, 0xFF5A6E); aShape(x - 23 * s, x + 23 * s, [=](float q) { float u = (q - x) / (23 * s); return y - 23 * s * sqrtf(max(0.0f, 1 - u * u)); }, [=](float q) { float u = (q - x) / (23 * s); return y - 6 * s * (1 - u * u); }, 0xFFFFFF); aDot(x, y - 2 * s, 8 * s, 0xFFC63D); break;
    case IC_WASH: pDuck(x - 3 * s, y + 3 * s, 0.84f * s); break;
    case IC_BED:  pMoon(x - 2 * s, y, s, bg); tf(x, y, s); tLine(10, -10, 21, -10, 4, 0xFFFFFF); tLine(21, -10, 10, 3, 4, 0xFFFFFF); tLine(10, 3, 21, 3, 4, 0xFFFFFF); break;
    case IC_TRAIN: tf(x, y, s); tLine(-20, 18, 10, -8, 6, 0x9A6A40); tLine(4, -3, 11, -9, 6, 0xFFFFFF); aStar(x + 14 * s, y - 12 * s, 14 * s, 0, 0xFFD34D); break;
    case IC_MED:  aRect(x - 21 * s, y - 15 * s, 42 * s, 34 * s, 0xFFFFFF, 8 * s); aRect(x - 9 * s, y - 22 * s, 18 * s, 8 * s, 0xC4CED8, 3 * s); aRect(x - 4 * s, y - 8 * s, 8 * s, 21 * s, 0xE5484D); aRect(x - 10.5f * s, y - 1.5f * s, 21 * s, 8 * s, 0xE5484D); break;
    case IC_BOOKS: aRect(x - 19 * s, y - 22 * s, 38 * s, 44 * s, 0xA8323E, 5 * s); aRect(x - 19 * s, y - 22 * s, 9 * s, 44 * s, 0x7D222C, 4 * s); pHeart(x + 5 * s, y - 2 * s, 10 * s, 0xFFD9D9); break;
    default: for (int k = 0; k < 4; k++) { float a = k * PI / 4; aLine(x - cosf(a) * 19 * s, y - sinf(a) * 19 * s, x + cosf(a) * 19 * s, y + sinf(a) * 19 * s, 9 * s, 0xB9C7D0); } aDot(x, y, 16 * s, 0xB9C7D0); aDot(x, y, 7 * s, bg); break;
  }
}
static uint32_t gaugeC(float v) { return v < 25 ? 0xFF5A4A : v < 50 ? 0xFFB52E : 0x4BD183; }
static void pGauge(float x, float y, float r, float w, float v, uint32_t c) {      // v: 0 to 100
  aDot(x, y, r, 0x33454F); aDot(x, y, r - w, 0x1B2A33);
  float k = clampf(v / 100, 0.02f, 1), a0 = -HALF_PI, a1 = a0 + TWO_PI * k, m = r - w / 2;
  aSlX = x * AK - 120; aSlY = y * AK - 120; aSlice((r - w) * AK, r * AK, a0, a1, 0, max(2, (int)(36 * k)), c); aSlX = aSlY = 0;
  aDot(x + m * cosf(a0), y + m * sinf(a0), w / 2, c); aDot(x + m * cosf(a1), y + m * sinf(a1), w / 2, c);
}
static void pThought(float x, float y, float s, float t) {                         // an empty thought: put something in it
  y += sinf(t * 2.6f) * 3; aDot(x - 46 * s, y + 44 * s, 6 * s, 0xFFFFFF); aDot(x - 34 * s, y + 30 * s, 10 * s, 0xFFFFFF); aDot(x, y, 32 * s, 0xFFFFFF); aDot(x - 20 * s, y + 8 * s, 20 * s, 0xFFFFFF); aDot(x + 22 * s, y + 6 * s, 21 * s, 0xFFFFFF);
}
static void pBtn(float x, float y, float w, const char* s, uint32_t bg, uint32_t fg) { aRect(x - w / 2, y - 27, w, 54, bg, 27); aText(x, y + 1, s, fg, 2); }

// ------------------------------------------------------------------- eggs ----
static const uint32_t EGG_C[4][3] = { { 0xFFF1F6, 0xE79AB8, 0xFF8FB8 }, { 0xFFF3DA, 0xE8A852, 0xFF7A3D }, { 0xECEAFF, 0x9D90E0, 0x7A6CF0 }, { 0xE4FBFF, 0x4FB8D6, 0x1F86D6 } };      // shy, cheeky, dreamy, bold
static float eggTop(float u) { return 18 - 122 * hump(u, 0.579f); }
static float eggBot(float u) { return 18 + 74 * hump(u, 0.421f); }
static void pCloud(float x, float y, float s, uint32_t c) { aDot(x - 13 * s, y + 2 * s, 10 * s, c); aDot(x + s, y - 5 * s, 14 * s, c); aDot(x + 15 * s, y + 2 * s, 10 * s, c); aRect(x - 14 * s, y + s, 30 * s, 11 * s, c, 5 * s); }
static void pEgg(float x, float y, float s, uint8_t kind, uint8_t crack, float glow) {
  const uint32_t* C = EGG_C[kind & 3];
  if (glow > 0) for (int i = 12; i > 0; i--) aEll(x, y, (76 + i * 5.5f) * s, (96 + i * 4.8f) * s, aMix(0x101C22, C[0], glow * 0.42f * (13 - i) / 12));
  auto U = [=](float q) { return clampf((q - x) / (78 * s), -1, 1); };
  aShape(x - 78 * s, x + 78 * s, [=](float q) { return y + eggTop(U(q)) * s; }, [=](float q) { return y + eggBot(U(q)) * s; }, C[0], C[1], y - 104 * s, y + 92 * s);
  const uint32_t p = aMix(aMix(C[0], C[1], 0.4f), C[2], 0.75f);
  auto band = [&](Edge f, float w) { aShape(x - 78 * s, x + 78 * s, [=](float q) { float u = U(q); return y + clampf(f(u * 78), eggTop(u), eggBot(u)) * s; }, [=](float q) { float u = U(q); return y + clampf(f(u * 78) + w, eggTop(u), eggBot(u)) * s; }, p); };
  switch (kind & 3) {
    case 0: { static const int8_t D[7][3] = { { -34, -34, 11 }, { 26, -58, 9 }, { 38, 8, 13 }, { -18, 22, 9 }, { -46, 42, 10 }, { 12, 60, 12 }, { 0, -14, 7 } }; for (int i = 0; i < 7; i++) aDot(x + D[i][0] * s, y + D[i][1] * s, D[i][2] * s, p); break; }
    case 1: for (int i = 0; i < 4; i++) band([=](float q) { return -66 + i * 38 - q * 0.17f; }, 13); break;
    case 2: { static const int8_t D[3][2] = { { -26, -30 }, { 30, 8 }, { -22, 48 } }, E[3][2] = { { 24, -52 }, { -42, 14 }, { 16, 64 } }; for (int i = 0; i < 3; i++) { pCloud(x + D[i][0] * s, y + D[i][1] * s, s, 0xF7F5FF); aDot(x + E[i][0] * s, y + E[i][1] * s, 4 * s, C[2]); } break; }
    default: for (int i = 0; i < 2; i++) band([=](float q) { return -46 + i * 50 + 20 * zig(q + 84, 42); }, 12); break;
  }
  tf(x, y, s); tEll(-30, -52, 13, 25, 0xFFFFFF, 24, 0.8f);
  if (crack) {
    static const int8_t K[8][2] = { { -62, -16 }, { -42, -4 }, { -30, -24 }, { -14, 0 }, { 4, -18 }, { 18, 2 }, { 38, -12 }, { 58, -6 } };
    for (int i = 0; i < 7; i++) tLine(K[i][0], K[i][1], K[i + 1][0], K[i + 1][1], 5, 0x4A3A30);
    if (crack > 1) { tLine(-12, -4, -18, 20, 4, 0x4A3A30); tLine(-18, 20, -4, 32, 4, 0x4A3A30); tLine(22, 0, 32, 20, 4, 0x4A3A30); }
  }
}
static void pNest(float x, float y, float s) {
  static const uint32_t C[3] = { 0xD9A95A, 0xB98438, 0xE8C583 };
  aEll(x, y + 8 * s, 128 * s, 30 * s, 0x6B4A24); tf(x, y, s);
  for (int i = 0; i < 26; i++) { float a = -128 + i * 8.9f, b = 10 + (i * 7) % 16, d = -4 + (i % 5) * 4, m = -14 + (i % 3) * 5; tLine(a, b, a + 12 + (i % 4) * 2, b + m, 5, C[i % 3]); tLine(a + 12 + (i % 4) * 2, b + m, a + 30, b + d, 5, C[i % 3]); }
}
static void pPeek(float x, float y, float s, float look) {                         // two wide eyes
  const uint32_t c = ST.eyeColor & 0xFFFFFF;
  for (int d = -1; d <= 1; d += 2) { aRect(x + (d * 27 - 15 + look) * s, y - 26 * s, 30 * s, 50 * s, c, 11 * s); aEll(x + (d * 27 - 5 + look) * s, y - 14 * s, 5 * s, 6 * s, 0xFFFFFF); }
}
static void pHatch(float x, float y, uint8_t kind, float e, float t) {             // e: seconds since the crack
  const uint32_t* C = EGG_C[kind & 3]; const float up = e < 0.5f ? 0 : 12 + 14 * fabsf(sinf((e - 0.5f) * 2.2f)), rise = clampf((e - 0.6f) / 0.7f, 0, 1);
  aEll(x, y + 6, 86, 40, 0x0A0F14);
  pPeek(x, y + 34 - 44 * rise, 1, e > 2 ? sinf(t * 2) * 6 : 0);
  aShape(x - 98, x + 98, [=](float q) { return y - 12 + 22 * zig(q - x + 98, 44); }, [=](float q) { return y + 10 + 104 * hump((q - x) / 98, 0.5f); }, C[0], C[1], y - 12, y + 114);
  if (kind == 2) { pCloud(x - 44, y + 58, 0.9f, 0xF7F5FF); pCloud(x + 42, y + 74, 0.8f, 0xF7F5FF); } else for (int i = 0; i < 4; i++) aDot(x - 48 + i * 32, y + 52 + (i & 1) * 18, 8, aMix(C[1], C[2], 0.8f));
  aShape(x - 78, x + 78, [=](float q) { return y - 74 - up - 74 * hump((q - x) / 78, 0.55f) - (q - x) * 0.25f; }, [=](float q) { return y - 66 - up + 15 * zig(q - x + 78, 39) - (q - x) * 0.25f; }, C[0], C[1], y - 170 - up, y - 40 - up);
}

// ---------------------------------------------------------------- clothes ----
// Drawn in a place set by tf(), which follows his face. Positions are on the full-size face.
static void wShell(uint8_t kind) {                                                 // half an eggshell
  const Place P0 = TF; const uint32_t* C = EGG_C[kind & 3];
  aShape(kX(96, 0), kX(370, 0), [=](float q) { float u = ((q - P0.x) / P0.s - 233) / 137; return P0.y + (96 - 136 * hump(u, 0.55f)) * P0.s; }, [=](float q) { return P0.y + (70 + 26 * zig((q - P0.x) / P0.s - 96, 68.5f)) * P0.s; }, C[0], C[1], kY(0, -40), kY(0, 130));
  if (kind == 2) { pCloud(kX(206, 24), kY(206, 24), P0.s, 0xFFFFFF); tDot(290, 50, 12, 0xFFFFFF); } else for (int i = 0; i < 3; i++) tDot(180 + i * 54, i == 1 ? 0 : 40, 13, aMix(C[1], C[2], 0.8f));
}
static void wTuft(uint32_t c, bool wild) {
  if (!wild) { tLine(211, 104, 200, 74, 11, c); tLine(200, 74, 207, 48, 11, c); tLine(233, 98, 235, 62, 11, c); tLine(235, 62, 247, 36, 11, c); tLine(255, 104, 266, 80, 11, c); tLine(266, 80, 289, 66, 11, c); return; }
  static const int16_t H[5][6] = { { 170, 104, 150, 76, 150, 42 }, { 200, 96, 188, 58, 202, 20 }, { 233, 92, 238, 52, 257, 18 }, { 264, 96, 282, 60, 312, 44 }, { 294, 104, 316, 84, 350, 78 } };
  for (int i = 0; i < 5; i++) { tLine(H[i][0], H[i][1], H[i][2], H[i][3], 13, c); tLine(H[i][2], H[i][3], H[i][4], H[i][5], 13, c); }
}
static void wPlaster(float x, float y, float deg) { const Place w = TF; float X = kX(x, y), Y = kY(x, y); tf(X, Y, w.s, deg); tLine(-17, 0, 17, 0, 20, 0xF0B98A); tRect(-9, -9, 18, 18, 0xD9966A); TF = w; }
static void wPhones() {
  tArc(233, 206, 175, 148, 184, 356, 20, 0x2C3947, 16); tArc(233, 196, 170, 146, 190, 350, 6, 0x4A5C6E, 16);
  for (int i = 0; i < 2; i++) { float x = i ? 388 : 32; tRect(x, 170, 46, 86, 0xFF5A6E, 20); tRect(i ? 414 : 40, 182, 12, 60, i ? 0xC23A4C : 0xFFA3AE, 6); }
}
static void wStars(float t) { for (int i = 0; i < 5; i++) { float a = PI * (1.18f + i * 0.16f), k = 0.75f + 0.25f * sinf(t * 3.4f - i * 0.8f); aStar(kX(233 + 230 * cosf(a), 262 + 230 * sinf(a)), kY(233 + 230 * cosf(a), 262 + 230 * sinf(a)), (i == 2 ? 30 : i & 1 ? 22 : 16) * TF.s * (0.86f + 0.14f * k), 0, aMix(0x7A6010, 0xFFD34D, k)); } }
static void wGlasses() {
  for (int i = 0; i < 2; i++) { float x = i ? 325 : 141; aSlX = ax_(kX(x, 200)) - 120 - aOx; aSlY = ay_(kY(x, 200)) - 120; aSlice(84.5f * TF.s * AK, 95.5f * TF.s * AK, 0, TWO_PI, 0, 44, 0xFFB52E); }
  aSlX = aSlY = 0; tLine(229, 184, 237, 184, 11, 0xFFB52E);
}
static void wCap() { tQuad(150, 78, 316, 78, 316, 112, 150, 112, 0x232C42); tEll(233, 112, 83, 22, 0x232C42); tQuad(233, 14, 372, 58, 233, 102, 94, 58, 0x2F3B57); tLine(233, 58, 352, 66, 6, 0xFFD34D); tLine(352, 66, 352, 112, 6, 0xFFD34D); tRect(343, 112, 18, 26, 0xFFD34D, 4); }
static void wBand(float t) {
  const Place w = TF; auto g = [=](float q, float a, float b) { float u = ((q - w.x) / w.s - 233) / 180; return w.y + (a - b * (1 - u * u)) * w.s; };
  tTri(410, 80, 446, 60 + sinf(t * 3) * 4, 438, 94, 0xC2343A); tTri(410, 100, 448, 114 + sinf(t * 3 + 1) * 4, 428, 134, 0xC2343A);
  aShape(kX(53, 0), kX(413, 0), [=](float q) { return g(q, 78, 24); }, [=](float q) { return g(q, 118, 24); }, 0xE5484D); aShape(kX(54, 0), kX(412, 0), [=](float q) { return g(q, 92, 24); }, [=](float q) { return g(q, 104, 24); }, 0xFFFFFF);
}
static void wSweat(float t) { float u = fmodf(t, 2.4f) / 2.4f; if (u < 0.8f) { tDot(96, 262 + u * 30, 11, 0x8FDCFF); tTri(86, 258 + u * 30, 106, 258 + u * 30, 96, 238 + u * 30, 0x8FDCFF); } }
static void wBeanie() {
  const Place w = TF;
  aShape(kX(62, 0), kX(404, 0), [=](float q) { float u = ((q - w.x) / w.s - 233) / 171; return w.y + (112 - 148 * hump(u, 0.5f)) * w.s; }, [=](float) { return w.y + 112 * w.s; }, 0x7A6CF0);
  tLine(120, 100, 134, 40, 7, 0x6656DC); tLine(134, 40, 180, -18, 7, 0x6656DC); tLine(233, 96, 233, -30, 7, 0x6656DC); tLine(346, 100, 332, 40, 7, 0x6656DC); tLine(332, 40, 286, -18, 7, 0x6656DC);
  tRect(48, 86, 370, 44, 0xA79CFF, 20); for (int x = 80; x < 400; x += 40) tLine(x, 95, x, 121, 5, 0x8D80F5); tDot(233, -40, 24, 0xFFFFFF);
}
static void wIceBag() { tRect(150, 24, 166, 72, 0x8FD0F5, 34); tEll(233, 76, 83, 24, 0x8FD0F5); tLine(178, 58, 210, 36, 8, 0xDFF3FF); tRect(205, 6, 56, 24, 0x5B92F2, 8); }

// ------------------------------------------------------------ whole scenes ---
static void pBedBack(float t, float k) {                                            // k: 1 bright .. 0 just switched off
  aDimK = 0.12f + 0.88f * k; aFill(0x141A3D);
  static const int16_t S[6][2] = { { 70, 120 }, { 392, 96 }, { 420, 220 }, { 44, 236 }, { 330, 44 }, { 408, 300 } };
  for (int i = 0; i < 6; i++) aDot(S[i][0], S[i][1], 3.4f, 0xFFFFFF, 0.25f + 0.75f * fabsf(sinf(t * 1.3f + i)));
  pMoon(52, 294, 1.35f, 0x141A3D); aDimK = 1;
}
static void pBedFront(float t, float k) {
  aDimK = 0.25f + 0.75f * k; const float b = sinf(t * 1.1f) * 4;
  aShape(80, 408, [](float x) { float u = (x - 80) / 324; return x < 270 ? 124 - 90 * sinf(clampf((x - 80) / 190, 0, 1) * HALF_PI) : 34 + 154 * (1 - cosf(clampf((x - 270) / 136, 0, 1) * HALF_PI)) + 0 * u; },
         [](float x) { return x < 320 ? 124 - 30 * sinf(clampf((x - 80) / 240, 0, 1) * PI) + (x - 80) * 0.017f : 128 + 62 * powf((x - 320) / 88, 1.3f); }, 0x7A6CF0);
  aShape(72, 336, [](float x) { float u = (x - 204) / 132; return 114 - 38 * (1 - u * u); }, [](float x) { float u = (x - 204) / 132; return 142 - 38 * (1 - u * u); }, 0xFFFFFF); aDot(406, 196, 23, 0xFFFFFF);
  auto edge = [=](float x) { return 360 + 13 * sinf((x - 200) / 62) + b; };
  aShape(0, 466, edge, [](float) { return 470.0f; }, 0xE5584F); for (int i = 0; i < 5; i++) aDot(50 + i * 92, 424 + (i & 1) * 14 + b, 11, 0xFFB3A8);
  aShape(0, 466, edge, [=](float x) { return edge(x) + 25; }, 0xFFF3E6); aDimK = 1;
}
static void pFoamHat(float x, float y) { aDot(x - 44, y + 6, 24, 0xFFFFFF); aDot(x - 14, y - 8, 32, 0xFFFFFF); aDot(x + 24, y - 4, 28, 0xFFFFFF); aDot(x + 50, y + 10, 19, 0xFFFFFF); aDot(x - 22, y - 16, 13, 0xE2F4FF); }
static void pBath(float t, float k) {                                               // k: how full, 0 to 1
  const float d = (1 - k) * 150;
  for (int i = 0; i < 11; i++) { float x = 18 + i * 43, r = 30 + (i * 7) % 15, y = 384 + (i % 3) * 7 + d; aDot(x, y, r, 0xFFFFFF); aDot(x - 8, y - 8, r * 0.5f, 0xE2F4FF); }
  aRect(0, 398 + d, 466, 80, 0x4FB8D6); aRect(0, 392 + d, 466, 14, 0xDFF6FF); pDuck(352 + sinf(t * 0.9f) * 14, 356 + d + sinf(t * 2.4f) * 4, 1.3f);
  if (k > 0.8f) for (int i = 0; i < 6; i++) { static const int16_t B[6][3] = { { 90, 300, 15 }, { 396, 260, 11 }, { 60, 210, 9 }, { 410, 170, 14 }, { 130, 340, 10 }, { 350, 330, 12 } }; float u = fmodf(t / 3 + i * 0.21f, 1), y = B[i][1] - u * 110, x = B[i][0] + sinf(t * 2 + i) * 6; if (u < 0.92f) { aDot(x, y, B[i][2], 0xBFE9FF, 0.28f); aDot(x - B[i][2] * 0.35f, y - B[i][2] * 0.35f, B[i][2] * 0.25f, 0xFFFFFF); } }
}
static void pSmell(float x, float y, float t) { float y0 = y + sinf(t * 3) * 4; tf(x, y0); tLine(0, 0, -7, -14, 5, 0x7F9650); tLine(-7, -14, 4, -30, 5, 0x7F9650); tLine(4, -30, 0, -44, 5, 0x7F9650); }
static void pFly(float x, float y, float t) { float X = x + sinf(t * 3.7f) * 26, Y = y + sinf(t * 5.3f + 1) * 10; aEll(X - 6, Y - 7, 6, 3, 0xDFE9EF); aEll(X + 6, Y - 7, 6, 3, 0xDFE9EF); aDot(X, Y, 5, 0x59616C); }

static void pWindow(float x, float y, float w, float h, bool night, uint8_t sky) {  // sky: 0 sun, 1 cloud, 2 rain
  aRect(x - 5, y - 5, w + 10, h + 10, 0xF6ECD2, 6); aRect(x, y, w, h, night ? 0x16224D : sky ? 0x8FA9B8 : 0x8FD6F7, 3);
  if (night) { aDot(x + w * 0.66f, y + h * 0.34f, h * 0.16f, 0xFFE9A8); aDot(x + w * 0.25f, y + h * 0.3f, 2, 0xFFFFFF); aDot(x + w * 0.36f, y + h * 0.66f, 2, 0xFFFFFF); }
  else if (!sky) { aDot(x + w * 0.72f, y + h * 0.3f, h * 0.17f, 0xFFD34D); aEll(x + w * 0.34f, y + h * 0.66f, w * 0.22f, h * 0.1f, 0xFFFFFF); }
  else { pCloud(x + w * 0.45f, y + h * 0.34f, w / 60, 0xE8EEF2); if (sky == 2) for (int i = 0; i < 4; i++) aLine(x + w * (0.2f + i * 0.2f), y + h * 0.62f, x + w * (0.16f + i * 0.2f), y + h * 0.82f, 3, 0x4A8FD8); }
  aRect(x + w / 2 - 2, y, 4, h, 0xF6ECD2); aRect(x, y + h / 2 - 2, w, 4, 0xF6ECD2);
}
static void pRoom(bool night, uint8_t sky) {                                        // seen through the round hole in the middle
  const uint32_t wall = night ? 0x2A2F5E : 0xF2B680, fl = night ? 0x3A2C4D : 0xB9703A; const float R = 122;
  aDot(233, 233, R + 3, 0x0C1418); aDot(233, 233, R, wall);
  for (int i = 0; i < 4; i++) { float x = 137 + i * 54, d = max(fabsf(x - 233), fabsf(x + 20 - 233)), top = 233 - sqrtf(max(0.0f, R * R - d * d)) + 1; aRect(x, top, 20, 290 - top, aMix(wall, 0xFFFFFF, 0.09f)); }
  aShape(126, 340, [](float) { return 292.0f; }, [=](float x) { float d = x - 233; return 233 + sqrtf(max(0.0f, R * R - d * d)); }, fl);
  aRect(127, 288, 212, 6, aMix(fl, 0xFFFFFF, 0.35f)); pWindow(248, 148, 50, 52, night, sky);
  aEll(228, 322, 76, 15, night ? 0x574A8A : 0xE5584F); aEll(228, 322, 58, 10, night ? 0x6B5CA6 : 0xF08A7E);
}

static void pStage() {
  aFill(0x3A0F2A); aTri(233, -60, 80, 352, 386, 352, aMix(0x3A0F2A, 0xFFF3C4, 0.15f));
  aRect(0, 350, 466, 116, 0x8A4A2A); aRect(0, 346, 466, 8, 0xC47A4A); aEll(233, 372, 130, 20, 0xA9643C);
  for (int i = 0; i < 2; i++) {
    auto low = [=](float x) { float q = i ? 466 - x : x; return q < 24 ? 350 - q * 0.83f : 330 * (1 - powf((q - 24) / 72, 1.9f)); };
    aShape(i ? 370 : 0, i ? 466 : 96, [](float) { return -2.0f; }, low, 0xB3202F);
    for (int k = 0; k < 3; k++) { float a = 26 + k * 25, b = a * 0.42f, y = low(i ? 466 - (a + b) / 2 : (a + b) / 2) * 0.85f; aLine(i ? 466 - a : a, 0, i ? 466 - b : b, y, 8, 0x8A1622); }
  }
}
static void pRose(float x, float y, float deg) { tf(x, y, 1, deg); tLine(0, 0, 0, 32, 4, 0x3F9E52); tDot(0, -4, 10, 0xFF4D6D); tLine(-3, -5, 3, -5, 2.5f, 0xA8203C); }

// ------------------------------------------------------- things he makes ----
static void pLeaf(float x, float y, float deg, float s, bool flip) {                // in the current place
  float a = deg * DEG_TO_RAD, c = cosf(a) * s, n = sinf(a) * s, f = flip ? -1 : 1;
  auto X = [=](float p, float q) { return x + (p * c - q * n) * f; }; auto Y = [=](float p, float q) { return y + p * n + q * c; };
  tEll(X(33, -7), Y(33, -7), 34 * s, 13 * s, 0x3FAE5A, (deg - 6) * f); tLine(X(6, -2), Y(6, -2), X(54, -8), Y(54, -8), 3 * s, 0x2B8244);
}
static void pPot(bool sign, const char* name) {
  tEll(233, 400, 54, 7, 0x4A2C1A); tRect(168, 398, 130, 24, 0xD9703F, 6); tQuad(178, 420, 288, 420, 276, 480, 190, 480, 0xC25B2E); tEll(233, 400, 52, 5, 0x4A2C1A);
  if (sign) { tLine(268, 396, 268, 352, 6, 0xE3C08A); tRect(232, 326, 78, 38, 0xF2E0BD, 5); aText(kX(271, 345), kY(271, 345), name, 0x5A3A1C, TF.s > 0.8f ? 2 : 1); tEll(214, 398, 16, 7, 0x6A4327); }
}
static void pPlantTop(uint8_t stage, float t) {                                     // stages 1 to 3, growing out of the pot at (233, 398)
  const Place w = TF; const float X = kX(233, 398), Y = kY(233, 398), a = sinf(t * (stage == 1 ? 2.1f : 1.6f)) * (stage == 1 ? 3 : stage == 2 ? 2.5f : 4), s = w.s * (stage == 3 ? 0.81f : 1);
  tf(X, Y, s, w.deg + a);
  if (stage == 1) { tLine(0, 0, 0, -42, 8, 0x3FAE5A); pLeaf(0, -36, -20, 0.6f, false); pLeaf(0, -30, -26, 0.5f, true); }
  else if (stage == 2) { tLine(0, 0, -3, -48, 10, 0x3FAE5A); tLine(-3, -48, 1, -94, 10, 0x3FAE5A); pLeaf(-1, -26, -14, 0.95f, false); pLeaf(-1, -62, -30, 0.7f, false); pLeaf(-3, -42, -22, 0.95f, true); tEll(1, -102, 17, 23, 0x4BBD68); tTri(-9, -114, 11, -114, 1, -128, 0xFFC63D); }
  else {
    tLine(0, 0, -4, -38, 11, 0x3FAE5A); tLine(-4, -38, 0, -72, 11, 0x3FAE5A); pLeaf(-2, -18, -10, 1, false); pLeaf(-3, -26, -16, 1, true);
    for (int i = 0; i < 14; i++) { float r = i * 25.71f * DEG_TO_RAD; tEll(39 * sinf(r), -86 - 39 * cosf(r), 24, 10, i & 1 ? 0xFFC63D : 0xFFAE1F, i * 25.71f - 90); }
    tDot(0, -86, 25, 0x6B3F1D); tDot(-8, -90, 3.5f, 0xFFE9B8); tDot(8, -90, 3.5f, 0xFFE9B8); tArc(0, -83, 7, 6, 20, 160, 3, 0xFFE9B8, 5);
  }
  TF = w;
}
static void pCan(float t) {
  tQuad(52, 322, 114, 322, 106, 372, 60, 372, 0x5B92F2); tLine(112, 334, 154, 312, 11, 0x5B92F2); tArc(54, 348, 16, 15, 100, 260, 8, 0x5B92F2, 6);
  for (int i = 0; i < 4; i++) { float u = fmodf(t * 1.1f + i * 0.25f, 1); tDot(158 + i * 9 + u * 20, 316 + u * 74, 5, 0x8FDCFF); }
}
static void pUke(bool broken) {
  const Place w = TF; tf(kX(233, 380), kY(233, 380), w.s, -24); auto O = [](float x) { return x - 233; };
  tRect(O(236), -14, 196, 25, 0x7A4A22); tLine(O(430), 0, O(456), 0, 36, 0x5A3416); tDot(O(196), -1, 62, 0xD9924A); tDot(O(258), -1, 46, 0xD9924A); tDot(O(196), -1, 53, 0xE8A75F); tDot(O(256), -1, 38, 0xE8A75F); tDot(O(226), -1, 19, 0x3A1F0C);
  for (int i = 0; i < 4; i++) tLine(O(270 + i * 30), -13, O(270 + i * 30), 10, 2.5f, 0xC8B79F);
  for (int i = 0; i < 4; i++) { float y = -10 + i * 6; if (broken && i == 1) { tLine(O(164), y, O(212), y, 2.5f, 0xF4F7F9); tLine(O(212), y, O(228), -34, 2.5f, 0xF4F7F9); tLine(O(228), -34, O(214), -66, 2.5f, 0xF4F7F9); tLine(O(214), -66, O(200), -60, 2.5f, 0xF4F7F9); } else tLine(O(164), y, O(440), y, 2.2f, 0xF4F7F9); }
  tRect(O(158), -16, 11, 30, 0x5A3416); TF = w;
}
static void pNote(float x, float y, uint32_t c, float t, float at, bool bad) {
  float u = fmodf(t / 1.8f + at, 1), k = sinf(u * PI); if (k < 0.12f) return;
  uint32_t q = aMix(0, c, clampf(k * 1.5f, 0, 1)); float X = x + (bad ? -8 : 8) * u, Y = y + (bad ? 26 * u : 10 - 44 * u);
  tEll(X, Y, 11, 8, q); if (bad) tLine(X + 9, Y, X + 24, Y - 33, 5, q); else { tLine(X + 9, Y, X + 9, Y - 38, 5, q); tLine(X + 9, Y - 38, X + 29, Y - 29, 5, q); }
}
static void pCardSide(float x, float y, float deg, int k) { const Place w = TF; tf(kX(x, y), kY(x, y), w.s, deg); tQuad(-6, -57, 6, -57, 6, 0, -6, 0, 0xFFFFFF); tQuad(-3, -53, 3, -53, 3, -4, -3, -4, k & 1 ? 0xE5484D : 0x3D6BE0); TF = w; }
static void pTent(float x, float y, int k) { pCardSide(x - 21, y, 21, k); pCardSide(x + 21, y, -21, k + 1); }
static void pSlab(float x, float y) { tRect(x - 34, y - 6, 68, 8, 0xFFFFFF, 3); tRect(x - 30, y - 4, 60, 3, 0x3D6BE0); }
static void pCardFlat(float x, float y, float deg, int k) { const Place w = TF; tf(kX(x, y), kY(x, y), w.s, deg); tQuad(-19, -54, 19, -54, 19, 0, -19, 0, 0xFFFFFF); tQuad(-14, -49, 14, -49, 14, -5, -14, -5, k & 1 ? 0xE5484D : 0x3D6BE0); tQuad(0, -39, 8, -27, 0, -15, -8, -27, 0xFFFFFF); TF = w; }
static void pCards(uint8_t stage, float t, bool fallen) {
  tRect(60, 436, 346, 40, 0x8A5A34, 6); tRect(60, 436, 346, 7, 0xA9744A, 3);
  if (fallen) { static const int16_t C[8][3] = { { 96, 432, 86 }, { 142, 436, 64 }, { 196, 438, 94 }, { 246, 432, 78 }, { 300, 438, 101 }, { 352, 434, 82 }, { 226, 420, 58 }, { 170, 424, 110 } }; for (int i = 0; i < 8; i++) pCardFlat(C[i][0], C[i][1], C[i][2], i); return; }
  float w = sinf(t * 2.8f) * 0.8f;
  if (!stage) pTent(233, 436, 0);
  else if (stage == 1) { pTent(203, 436, 0); pTent(263, 436, 1); pSlab(233 + w, 382); pTent(233 + w * 2, 378, 0); }
  else { for (int i = 0; i < 3; i++) pTent(173 + i * 60, 436, i); pSlab(203, 382); pSlab(263, 382); pTent(203, 378, 1); pTent(263, 378, 0); pSlab(233, 324); pTent(233, 321, 1); }
}
static void pProject(uint8_t kind, uint8_t stage, float t, const char* name) {      // kind: 0 sunflower, 1 ukulele, 2 card tower. In the current place.
  if (kind == 0) { if (stage) pPlantTop(stage, t); pPot(!stage, name); if (stage == 2) pCan(t); }
  else if (kind == 1) {
    pUke(stage == 1);
    if (stage == 0) { pNote(84, 322, 0x8A97A0, t, 0, true); pNote(330, 292, 0x8A97A0, t, 0.4f, true); } else if (stage == 1) pNote(92, 326, 0x8A97A0, t, 0.2f, true);
    else if (stage == 2) { pNote(80, 318, 0xFFD34D, t, 0, false); pNote(340, 300, 0x8A97A0, t, 0.45f, true); }
    else { static const int16_t N[4][2] = { { 74, 318 }, { 108, 288 }, { 336, 302 }, { 374, 330 } }; for (int i = 0; i < 4; i++) pNote(N[i][0], N[i][1], 0xFFD34D, t, i * 0.27f, false); }
  } else pCards(stage, t, stage == 2);
}

// ------------------------------------------------------- likes, fears, jokes ---
enum Fear : uint8_t { FE_MOTH, FE_BALLOON, FE_SOCK, FE_SPOON, FEARS };
static const char* FEAR_NAMES[FEARS] = { "Moths", "Balloons", "Odd socks", "Big spoons" };
static void pFear(uint8_t f, float x, float y, float s, float t) {
  tf(x, y, s);
  switch (f) {
    case FE_MOTH: { float k = 0.35f + 0.65f * fabsf(sinf(t * 14)); for (int d = -1; d <= 1; d += 2) { tEll(d * 27 * k, -11, 25 * k, 17, 0xC9B08A, d * 18); tDot(d * 28 * k, -10, 6 * k + 1, 0x6B5536); } tEll(0, 2, 6, 18, 0x8A7048); tLine(-3, -15, -12, -28, 3, 0x8A7048); tLine(3, -15, 12, -28, 3, 0x8A7048); break; }
    case FE_BALLOON: tLine(0, 24, 3, 40, 2.5f, 0xC8D4DC); tLine(3, 40, -3, 58, 2.5f, 0xC8D4DC); tEll(0, -8, 25, 30, 0xE5484D); tTri(-6, 26, 6, 26, 0, 18, 0xE5484D); tEll(-9, -19, 6, 9, 0xFFB3B6, 20); break;
    case FE_SOCK: tQuad(-14, -34, 12, -34, 12, 10, -14, 10, 0x4BB7E8); tLine(0, 14, 24, 20, 24, 0x4BB7E8); tQuad(-14, -34, 12, -34, 12, -24, -14, -24, 0xFFFFFF); tQuad(-14, -14, 12, -14, 12, -6, -14, -6, 0xFFD34D); tDot(28, 20, 11, 0xFF7AC8); break;
    default: tLine(0, 0, 0, 44, 10, 0xAEB9C4); tEll(0, -16, 20, 27, 0xC4CED8); tEll(-3, -18, 13, 19, 0xE8EEF3); break;
  }
}
static void pBoot(float x, float y, float s) { tf(x, y, s); tQuad(-18, -34, 12, -34, 12, 26, -18, 26, 0x8A5A34); tEll(20, 14, 24, 13, 0x8A5A34); tRect(-18, 12, 62, 14, 0x8A5A34, 5); tRect(-20, 24, 66, 9, 0x4A2C1A, 3); tLine(-4, -22, 10, -22, 3, 0xF2E0BD); tLine(-4, -10, 10, -10, 3, 0xF2E0BD); }
static void pClock(float x, float y, float s) { aDot(x, y, 36 * s, 0xFFFFFF); aDot(x, y, 30 * s, 0x1D2A33); aLine(x, y, x, y - 19 * s, 5 * s, 0xFFD34D); aLine(x, y, x + 14 * s, y + 8 * s, 5 * s, 0xFFD34D); }
static void pCake(float x, float y, float s) { aRect(x - 22 * s, y + 6 * s, 44 * s, 14 * s, 0xFF8FB8, 4 * s); aRect(x - 17 * s, y - 8 * s, 34 * s, 14 * s, 0x8A5A3A, 4 * s); aRect(x - 12 * s, y - 22 * s, 24 * s, 14 * s, 0xFFF1D6, 4 * s); aDot(x, y - 27 * s, 5 * s, 0xE5392F); }
