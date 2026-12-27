// ============================================================================
//  express.h (3.4) - his finer expressions, and the short scenes made of them.
//  Every number follows the approved drawings. A "scene" is up to four
//  expressions in a row, with something to say. His springs do the moving, so he
//  glides from one to the next. WHO he is and WHAT he feels: soul.h.
//  Included from Desk_Buddy_C3.ino, after moves.h.
// ============================================================================
#pragma once
#include <functional>

enum Xp : uint8_t { XP_NONE, XP_CALM, XP_SHY, XP_SHYAWAY, XP_SHYPEEK, XP_SHYSMILE, XP_CHEEK, XP_WINK, XP_SIDEEYE, XP_DREAM, XP_DREAMHAPPY, XP_BOLD, XP_BOLDGRIN,
                    XP_MELT, XP_STARTLE, XP_GLANCE, XP_HOLD, XP_LAUGH, XP_SULK, XP_SULKPEEK, XP_PROUD, XP_FIBL, XP_FIBR, XP_THINK, XP_DROOP, XP_DROOP2, XP_SNAP,
                    XP_SORRY, XP_SORRYUP, XP_TOUCHED, XP_JOY, XP_NERVOUS, XP_PHEW, XP_INNOCENT, XP_INNOPEEK, XP_DOWN, XP_GLAD, XP_COUNT, XP_MOOD = 64 };      // 64 + a mood = that mood's own face
enum XpMouth : uint8_t { MT_SMILE, MT_SMALL, MT_FLAT, MT_GRIN, MT_O, MT_WOBBLE, MT_SMIRK, MT_SMIRKBIG, MT_PRESS, MT_POUT, MT_TIGHT, MT_SIDE, MT_FROWN, MT_ZIG, MT_OSMALL };
#define XE_SWEAT 1
#define XE_CRUMB 2
#define XE_SPARK 4
#define XE_DOTS  8
#define XE_NOTE  16
#define XE_AIR   32
#define XE_SHINE 64
#define XE_PUFF  128
#define XE_TEAR  256
#define XE_BROWR 512                                         // only the right eyebrow
enum XpMove : uint8_t { XM_NONE, XM_TREMBLE, XM_NOD, XM_BOUNCE, XM_HIDE, XM_LEAN, XM_TILT, XM_DRIFT };

struct Expr {
  uint8_t ew, eh; float lidT, lidA, lidB, lidR;              // lidR: the right lid's own extra
  int8_t lx, ly, bOn, bY, bA; float blush;
  uint8_t mouth, kl, kr; uint16_t ex; uint8_t mv;            // kl, kr: 0 open, 1 happy arch, 2 shut
};
static const Expr XPS[XP_COUNT] = {
  { 56, 72, 0, 0, 0, 0,          0, 0,   0, 0, 0,    0,    MT_SMILE, 0, 0, 0, 0 },                   // none
  { 56, 72, 0, 0, 0, 0,          0, 0,   0, 0, 0,    0,    MT_SMILE, 0, 0, 0, 0 },                   // calm
  { 50, 61, 0, 0, 0, 0,         -7, 9,   1, 1, -12,  0.7f, MT_SMALL, 0, 0, 0, 0 },                   // shy
  { 47, 54, 0, 0, 0, 0,        -20, 15,  1, 1, -14,  1,    MT_WOBBLE, 0, 0, 0, XM_HIDE },            // shy, looking away
  { 51, 64, 0.22f, 0, 0, 0,      2, 12,  0, 0, 0,    1,    MT_SMALL, 0, 0, 0, XM_HIDE },             // shy, peeking back
  { 52, 63, 0, 0, 0.33f, 0,      0, 5,   1, 0, -10,  1,    MT_SMILE, 0, 0, 0, 0 },                   // shy smile
  { 56, 70, 0.16f, 0, 0, -0.16f, 3, 0,   1, -5, 0,   0,    MT_SMIRK, 0, 0, XE_BROWR, 0 },            // cheeky
  { 56, 70, 0, 0, 0, 0,          3, 0,   1, -7, 0,   0.5f, MT_SMIRKBIG, 1, 0, XE_BROWR, XM_TILT },   // wink
  { 56, 70, 0.44f, 0, 0, 0,     17, 2,   1, 4, 0,    0,    MT_SMIRK, 0, 0, 0, XM_TILT },             // side eye
  { 56, 69, 0.36f, 0, 0, 0,      6, -9,  0, 0, 0,    0.4f, MT_SMALL, 0, 0, 0, XM_DRIFT },            // dreamy
  { 56, 70, 0.24f, 0, 0.31f, 0,  4, -6,  0, 0, 0,    0.8f, MT_SMILE, 0, 0, 0, XM_DRIFT },            // dreamy, happy
  { 61, 77, 0, 0, 0, 0,          0, 0,   1, 3, 9,    0,    MT_SMILE, 0, 0, 0, 0 },                   // bold
  { 62, 76, 0, 0, 0.22f, 0,      0, 0,   1, 1, 9,    0.4f, MT_GRIN, 0, 0, 0, XM_LEAN },              // bold grin
  { 58, 14, 0, 0, 0, 0,          0, 0,   0, 0, 0,    1,    MT_SMILE, 2, 2, 0, 0 },                   // melting
  { 44, 81, 0, 0, 0, 0,         -4, -5,  1, -6, -12, 0,    MT_O, 0, 0, 0, 0 },                       // startled
  { 52, 60, 0, 0, 0, 0,        -19, 6,   1, 0, -12,  1,    MT_WOBBLE, 0, 0, 0, 0 },                  // embarrassed
  { 57, 42, 0, 0, 0.37f, 0,      0, 0,   1, -1, 6,   1,    MT_PRESS, 0, 0, XE_PUFF, XM_TREMBLE },    // trying not to laugh
  { 58, 14, 0, 0, 0, 0,          0, 0,   0, 0, 0,    1,    MT_GRIN, 1, 1, 0, XM_BOUNCE },            // laughing
  { 56, 72, 0.42f, 6, 0, 0,     17, 7,   0, 0, 0,    0.7f, MT_POUT, 0, 0, XE_PUFF, 0 },              // sulking
  { 56, 72, 0.30f, 6, 0, 0.12f,  3, 4,   0, 0, 0,    0.7f, MT_POUT, 0, 0, XE_PUFF, 0 },              // sulking, but checking you're looking
  { 58, 14, 0, 0, 0, 0,          0, -10, 0, 0, 0,    0.8f, MT_SMIRK, 1, 1, XE_SPARK, XM_NOD },       // proud
  { 50, 68, 0, 0, 0, 0,        -18, -3,  1, -5, 0,   0,    MT_TIGHT, 0, 0, XE_SWEAT | XE_CRUMB, 0 }, // fibbing
  { 50, 68, 0, 0, 0, 0,         18, -3,  1, -5, 0,   0,    MT_TIGHT, 0, 0, XE_SWEAT | XE_CRUMB, 0 },
  { 56, 72, 0.20f, 0, 0, -0.14f, 12, -9, 1, -4, 0,   0,    MT_SIDE, 0, 0, XE_DOTS | XE_BROWR, 0 },   // hesitating
  { 56, 72, 0.62f, 0, 0, 0,      0, 2,   0, 0, 0,    0,    MT_FLAT, 0, 0, 0, 0 },                    // nodding off
  { 56, 72, 0.86f, 0, 0, 0,      0, 12,  0, 0, 0,    0,    MT_FLAT, 0, 0, 0, XM_HIDE },
  { 58, 77, 0, 0, 0, 0,          0, 0,   1, -7, 0,   0,    MT_FLAT, 0, 0, 0, 0 },                    // wide awake!
  { 56, 72, 0.22f, -10, 0, 0,    0, 11,  1, 1, -16,  0,    MT_FROWN, 0, 0, 0, 0 },                   // sorry
  { 60, 73, 0, 0, 0, 0,          0, 1,   1, 0, -18,  0,    MT_FROWN, 0, 0, XE_SHINE, 0 },            // sorry, looking up
  { 61, 74, 0, 0, 0, 0,          0, 0,   1, -1, -14, 0.8f, MT_WOBBLE, 0, 0, XE_SHINE, 0 },           // touched
  { 56, 72, 0, 0, 0.44f, 0,      0, 0,   1, -2, -10, 1,    MT_SMILE, 0, 0, XE_TEAR, 0 },             // happy tears
  { 45, 63, 0, 0, 0, 0,          0, 0,   1, -2, -14, 0,    MT_ZIG, 0, 0, XE_SWEAT, XM_TREMBLE },     // nervous
  { 58, 14, 0, 0, 0, 0,          0, 4,   0, 0, 0,    0.5f, MT_OSMALL, 2, 2, XE_AIR, 0 },             // relieved
  { 53, 67, 0, 0, 0, 0,        -12, -12, 1, -5, 0,   0,    MT_OSMALL, 0, 0, XE_NOTE, 0 },            // wasn't me
  { 56, 72, 0.30f, 0, 0, 0,     15, 0,   1, -2, 0,   0,    MT_OSMALL, 0, 0, XE_NOTE, 0 },
  { 55, 68, 0.20f, -8, 0, 0,     0, 6,   1, -1, -13, 0,    MT_FROWN, 0, 0, 0, 0 },                   // a bit down
  { 56, 72, 0, 0, 0.12f, 0,      0, -2,  0, 0, 0,    0.6f, MT_SMILE, 0, 0, 0, 0 },                   // in a good mood
};
static const float XP_MOUTHS[][3] = {                        // curve, open, width: what the plain, cat and pixel mouths do instead
  { 0.8f, 0, 26 }, { 0.5f, 0, 13 }, { 0, 0, 14 }, { 1, 0.7f, 26 }, { 0, 1, 16 }, { 0, 0, 26 }, { 0.5f, 0, 22 }, { 0.9f, 0, 26 }, { 0, 0, 22 }, { -0.7f, 0, 17 }, { 0.5f, 0, 28 }, { 0.2f, 0, 14 }, { -0.6f, 0, 15 }, { 0, 0, 28 }, { 0, 0.3f, 12 } };

// ------------------------------------------------------------------ scenes ---
struct XStep { uint8_t x; uint16_t ms; };
struct Scene { XStep s[4]; uint8_t sayStep; };               // sayStep: the words come with this step (0..3)
static const Scene* scene = nullptr;
static uint8_t  scStep = 0;
static uint32_t scStepAt = 0;
static bool     scMine = false;                              // the mood is being changed by the scene itself
static char     scWords[48] = "";
static bool     scLoud = false;                              // show the words even with speech bubbles off
uint8_t  xpNow = XP_NONE; float xpHow = 0;                   // what's on his face this frame, and how strongly
uint8_t  xpRestKind(float& how);                             // his everyday face (soul.h)
static Spring xmX, xmY, xmZ = { 1, 0 };
float    xpLidR = 0;

uint8_t sceneProp = 0, sceneArg = 0;                         // something in the scene with him (life.h). Gone when it ends
bool sceneOn() { return scene != nullptr; }
void sceneEnd() { scene = nullptr; }
void sceneMood() { if (scene && !scMine) scene = nullptr; }  // something else changed his mood: that wins
static void sceneStep(uint8_t i) {
  scStep = i; scStepAt = millis();
  const XStep& s = scene->s[i];
  uint32_t left = 0; for (int k = i; k < 4; k++) left += scene->s[k].ms;
  scMine = true;
  hasQueued = false;
  if (s.x >= XP_MOOD) setMood((Mood)(s.x - XP_MOOD), left + 60);
  else { if (mood != M_NEUTRAL) setMood(M_NEUTRAL); moodUntil = millis() + left + 60; }
  scMine = false;
  faceEventAt = millis(); for (int k = 0; k < 12; k++) faceFrom[k] = faceS[k].p;      // (wind-up, then the snap)
  if (i == scene->sayStep && scWords[0]) say(scWords, max((uint32_t)1200, left > 1800 ? left - 600 : left)), sayForced = scLoud;
}
void scenePlay(const Scene& s, const char* words = "") {
  if (rem || msgUntil || petHidesFace()) return;
  actFinish(); cardUntil = 0;
  strlcpy(scWords, words ? words : "", sizeof(scWords));
  scLoud = false; sceneProp = 0;
  scene = &s; sceneStep(0);
}
void sceneUpdate() {
  if (!scene) return;
  if (act || rem || page != PG_FACE) { scene = nullptr; return; }
  if (millis() - scStepAt < scene->s[scStep].ms) return;
  if (scStep < 3 && scene->s[scStep + 1].ms) { sceneStep(scStep + 1); return; }
  scene = nullptr;
  if (mood != M_NEUTRAL) { moodUntil = millis() + 1; } else moodUntil = 0;
}

// ------------------------------------------------------------ on his face ----
static void xpBlend(FaceP& f, const Expr& x, float k) {
  const float* m = XP_MOUTHS[x.mouth];
  const FaceP w = { (float)x.ew, (float)x.eh, 20, x.lidT, x.lidA, x.lidB, m[0], m[1], m[2], x.blush, 1, 1 };
  float* a = (float*)&f; const float* b = (const float*)&w;
  for (int i = 0; i < FACE_N; i++) a[i] += (b[i] - a[i]) * k;
}
// Called by animate(): chooses the expression for this frame.
void xpFace(FaceP& tgt) {
  xpNow = XP_NONE; xpHow = 0;
  sceneUpdate();
  if (act || rem || movesBusy()) return;
  if (uint8_t c = careXp()) { xpNow = c; xpHow = 1; }          // (care.h: eating, in the bath...)
  else if (scene) { uint8_t x = scene->s[scStep].x; if (x < XP_MOOD) { xpNow = x; xpHow = 1; } }
  else if (mood == M_NEUTRAL && !touching && page != PG_PLAY && !(pomo == PO_FOCUS && !pomoPaused) && millis() >= yawnUntil) xpNow = xpRestKind(xpHow);
  if (xpNow) xpBlend(tgt, XPS[xpNow], xpHow);
}
void xpLook(float& lx, float& ly) {
  if (!xpNow) return;
  const Expr& x = XPS[xpNow]; float own = scene ? 0.12f : 1 - 0.45f * xpHow;             // how much he still glances about
  lx = lx * own + x.lx * xpHow; ly = ly * own + x.ly * xpHow;
}
void xpBrow(Brow& b) {
  if (!xpNow) return;
  const Expr& x = XPS[xpNow]; b = { x.bOn * xpHow, (float)x.bY, (float)x.bA };
}
void xpFrame(float dt) {                                     // once a frame: hiding, leaning in, trembling
  float X = 0, Y = 0, Z = 1; float t = millis() / 1000.0f;
  const uint8_t mv = xpNow ? XPS[xpNow].mv : 0;
  if (mv == XM_HIDE) { X = -5; Y = 13; } else if (mv == XM_LEAN) { Y = -9; Z = 1.1f; } else if (mv == XM_DRIFT) { X = sinf(t * 0.9f) * 5 * xpHow; Y = (-4 + sinf(t * 0.6f) * 3) * xpHow; }
  float d = min(dt, 0.05f); for (int i = 0; i < 4; i++) { springTo(xmX, X, 9, 0.6f, d / 4); springTo(xmY, Y, 9, 0.55f, d / 4); springTo(xmZ, Z, 10, 0.5f, d / 4); }
  xpLidR = approach(xpLidR, xpNow ? XPS[xpNow].lidR * xpHow : 0, 14, dt);
}
void xpBob(float& bob, float& wob, float t) {
  const uint8_t mv = xpNow ? XPS[xpNow].mv : 0;
  bob += xmY.p; wob += xmX.p;
  if (mv == XM_TREMBLE) wob += sinf(t * 47) * 1.3f; else if (mv == XM_NOD) bob += sinf(t * 2.1f) * 4 - 2; else if (mv == XM_BOUNCE) bob -= fabsf(sinf(t * 10)) * 6;
}
float xpTilt() { return xpNow && XPS[xpNow].mv == XM_TILT ? -7 : 0; }
uint8_t xpKind(int i) { return xpNow && xpHow > 0.6f ? (i ? XPS[xpNow].kr : XPS[xpNow].kl) : 0; }
bool xpBrowSkips(int i) { return !i && xpNow && (XPS[xpNow].ex & XE_BROWR); }

static void archPaint(float cx, float cy) {                  // a happy, closed eye
  float s = petEyeScale(), half = 26 * s;
  epCurve(cx - half, cx + half, 3.6f * s, RGB565(eyeHex()), [=](float x) { float u = (x - cx) / half; return cy + 9 - 15 * s * (1 - u * u); });
}

// His mouth, when it's one of the special shapes. False: draw the ordinary one.
bool xpMouth(float mx, float my, float t) {
  if (!xpNow || xpHow < 0.55f || (ST.mouthStyle != 1 && ST.mouthStyle != 2)) return false;
  const uint8_t m = XPS[xpNow].mouth; if (m < MT_WOBBLE) return false;
  const float s = ST.mouthStyle == 2 ? 0.7f : 1, w = ST.mouthStyle == 2 ? 1.8f : 2.3f; const uint16_t c = RGB565(eyeHex());
  auto curve = [&](float a, float b, std::function<float(float)> f) { epCurve(mx + a * s, mx + b * s, w, c, [&](float x) { return my + s * f(clampf(((x - mx) / s - a) / (b - a), 0, 1)); }); };
  switch (m) {
    case MT_WOBBLE:   curve(-16, 16, [=](float u) { return 1 + 2.7f * sinf(u * 12.566f + t * 5); }); break;
    case MT_SMIRK:    curve(-13, 12, [](float u) { return 3 + 12 * u * (1 - u) - 6 * u * u; }); break;
    case MT_SMIRKBIG: curve(-14, 15, [](float u) { return -1 + 30 * u * (1 - u) - 6 * u * u; }); break;
    case MT_PRESS:    curve(-13, 13, [=](float u) { return 2 + 2.1f * sinf(u * 12.566f) + sinf(t * 31) * 0.5f; }); break;
    case MT_POUT:     curve(-9, 9, [](float u) { return 6 - 20 * u * (1 - u); }); epCurve(mx - 4 * s, mx + 4 * s, 1.5f, mix565(eyeHex(), 0, 0.4f), [=](float) { return my + 11 * s; }); break;
    case MT_TIGHT:    curve(-15, 15, [](float u) { return 12 * u * (1 - u); }); for (int d = -1; d <= 1; d += 2) epEllipse(mx + d * 15.5f * s, my, 1.9f, 4.2f * s, c); break;
    case MT_SIDE:     curve(0, 14, [](float u) { return 3 - 9 * u * (1 - u) - u; }); break;
    case MT_FROWN:    curve(-8, 8, [](float u) { return 4 - 13 * u * (1 - u); }); break;
    case MT_ZIG:      curve(-17, 17, [](float u) { float v = u * 3, f = v - floorf(v); return 3 - 5.5f * (1 - fabsf(2 * f - 1)); }); break;
    case MT_OSMALL:   epEllipse(mx, my + 2, 6.4f * s, 6.4f * s, c); epEllipse(mx, my + 2, 2.7f * s, 2.7f * s, COL_BG); break;
  }
  return true;
}

static void xpStar(float x, float y, float r, uint16_t c) {
  float q = r * 0.24f;
  spr.fillTriangle(x - q, y - q, x + q, y + q, x + r, y, c); spr.fillTriangle(x + q, y - q, x + q, y + q, x + r, y, c); spr.fillTriangle(x - q, y - q, x - q, y + q, x - r, y, c);
  spr.fillTriangle(x - q, y - q, x + q, y - q, x, y - r, c); spr.fillTriangle(x - q, y + q, x + q, y + q, x, y + r, c); spr.fillRect(x - q, y - q, 2 * q, 2 * q, c);
}
// Sweat, crumbs, puffed cheeks and so on. lx, rx, ey: his eyes. mx, my: his mouth.
void xpExtras(float lx, float rx, float ey, float mx, float my, float t) {
  if (!xpNow || xpHow < 0.55f) return;
  const uint16_t ex = XPS[xpNow].ex, C = RGB565(eyeHex());
  if (ex & XE_PUFF) for (int d = -1; d <= 1; d += 2) { float x = mx + d * 74, k = t * 3; for (int i = -10; i <= 10; i++) { float u = i / 10.0f; epEllipse(x + d * (9 * (1 - u * u) - 5 + sinf(k) * 0.8f), my - 3 + u * 11, 1.9f, 1.9f, C); } }
  if (ex & XE_SWEAT) { float u = fmodf(t, 1.5f) / 1.5f, x = rx + 31, y = ey - 50 + u * 17, a = u > 0.6f ? (1 - u) / 0.4f : 1; uint16_t c = RGB565(0x8FDCFF); epEllipse(x, y, 6, 6, c, a); for (int i = 1; i <= 5; i++) epEllipse(x, y - i * 2.4f, 5.5f - i * 1.05f, 3, c, a); }
  if (ex & XE_CRUMB) { static const int8_t P[5][3] = { { -23, 5, 2 }, { -19, 11, 3 }, { 21, 7, 2 }, { 24, 1, 3 }, { 15, 13, 2 } }; for (int i = 0; i < 5; i++) epEllipse(mx + P[i][0], my + P[i][1], P[i][2] + 0.3f, P[i][2] + 0.3f, RGB565(0xD39A5A)); }
  if (ex & XE_SPARK) { static const int16_t P[3][3] = { { 56, 44, 9 }, { 187, 42, 8 }, { 170, 24, 5 } }; for (int i = 0; i < 3; i++) { float k = fabsf(sinf(t * 2.4f + i * 1.1f)); xpStar(P[i][0] + pageX, P[i][1], P[i][2] * (0.35f + 0.65f * k), tft.alphaBlend((uint8_t)(255 * k), COL_GOLD, COL_BG)); } }
  if (ex & XE_DOTS) for (int i = 0; i < 3; i++) epEllipse(106 + i * 14 + pageX, 22, 4, 4, COL_TEXT, 0.25f + 0.75f * fabsf(sinf(t * 2.6f - i * 0.6f)));
  if (ex & XE_NOTE) { float u = fmodf(t, 1.6f) / 1.6f, x = mx + 38 + u * 12, y = my + 14 - u * 26; uint16_t c = tft.alphaBlend((uint8_t)(255 * sinf(u * PI)), COL_GOLD, COL_BG); spr.fillEllipse(x, y, 5, 4, c); spr.fillRect(x + 3, y - 18, 2, 18, c); spr.fillTriangle(x + 4, y - 18, x + 13, y - 13, x + 4, y - 13, c); }
  if (ex & XE_AIR) for (int i = 0; i < 3; i++) { float u = fmodf(t + i * 0.25f, 1.6f) / 1.6f; epEllipse(mx + 13 + u * 26, my + 3 + i * 1.5f, 3 + u * 5, 3 + u * 5, RGB565(0xDFF6FB), 0.7f * (1 - u)); }
  if (ex & XE_SHINE) for (int i = 0; i < 2; i++) { float x = i ? rx : lx; epEllipse(x, ey + 27, 19, 4.2f + sinf(t * 4) * 0.9f, RGB565(0xDFF8FF), 0.9f); epEllipse(x + 10, ey + 11, 5.2f, 5.2f, 0xFFFF, 0.9f); }
  if (ex & XE_TEAR) tearPaint(rx + 8, ey + 44, t, true);
}
