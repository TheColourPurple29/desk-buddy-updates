// ============================================================================
//  menu.h (3.0) - the settings menu on Buddy's own screen.
//    dial    six groups round the rim, and a phone button in the middle
//    list    a group's settings, three at a time; switches flip when tapped
//    edit    one value, with - and + and Done
//    pick    pictures of each choice, four at a time (eyes, clocks, hats...)
//    try     one choice shown large, moving, with the rest of his look: Keep or Back
//  Every picture is Buddy himself drawing with that setting and then shrunk, so
//  what you see is what you get. Nothing changes until Done or Keep.
//  Each group's phone button shows a code for the same group (eyelab.h).
// ============================================================================
#pragma once
static inline uint16_t crtDim(uint16_t v, uint8_t lvl);     // (further down the main sketch)

enum MenuView : uint8_t { MV_DIAL, MV_LIST, MV_EDIT, MV_PICK, MV_TRY, MV_FULL, MV_SURE };
static uint8_t mvView = MV_DIAL, mvGroup = 0, mvPage = 0, mvItem = 0, mvK = 0, mvTile = 0;
uint8_t crtHold = 0;                                        // 1 = no TV effect over the choices, 2 = on for this drawing

static const uint8_t MG_LOOKS[] = { SI_LOOK, SI_LAB, SI_EYE, SI_STYLE, SI_PUPILS, SI_PUPILCOL, SI_MOUTH, SI_MOTION, SI_BG, SI_ACC, SI_CRT };
static const uint8_t MG_PET[]   = { SI_PET, SI_NAME, SI_CHAR, SI_ASKS, SI_DIFF, SI_PACE, SI_GROWTH, SI_HATCH, SI_MEMCHAT, SI_FEED, SI_CLEAN, SI_SLEEP, SI_TRAIN, SI_RESTART };
static const uint8_t MG_FOCUS[] = { SI_FOCUS, SI_SHORT, SI_LONG, SI_EVERY, SI_WATER, SI_MOVE, SI_GRASS, SI_SPEECH };
static const uint8_t MG_CLOCK[] = { SI_CLOCK, SI_CHOME, SI_CSKIN, SI_CWX, SI_C24, SI_TIMERPG };
static const uint8_t MG_PLAY[]  = { SI_SPORTS, SI_BOARD, SI_GAMES };
static const uint8_t MG_SYS[]   = { SI_BRIGHT, SI_WIFI, SI_UPDATES,
#if BUDDY_S3
                                    SI_HW, SI_BATTERY, SI_FEEL, SI_TURN, SI_FEELCHK,
#endif
};
// Icons: strokes in a 24 x 24 box. 99 = lift the pen; 98, x, y, r = a circle.
static const int8_t IC_EYE[]   = { 2,12, 5,8, 9,5, 12,5, 15,5, 19,8, 22,12, 19,16, 15,19, 12,19, 9,19, 5,16, 2,12, 98,12,12,3, 97 };
static const int8_t IC_HEART[] = { 12,20, 7,16, 4,12, 4,8, 6,5, 9,5, 12,7, 15,5, 18,5, 20,8, 20,12, 17,16, 12,20, 97 };
static const int8_t IC_CLOCK[] = { 98,12,12,9, 12,7, 12,12, 15,14, 97 };
static const int8_t IC_DIGIT[] = { 4,5, 20,5, 20,19, 4,19, 4,5, 99, 8,9, 8,15, 99, 12,9, 16,9, 16,15, 12,15, 12,9, 97 };
static const int8_t IC_CUP[]   = { 7,4, 17,4, 17,9, 15,13, 12,14, 9,13, 7,9, 7,4, 99, 12,14, 12,19, 99, 8,20, 16,20, 99, 7,6, 4,6, 5,9, 7,10, 99, 17,6, 20,6, 19,9, 17,10, 97 };
static const int8_t IC_WIFI[]  = { 4,10, 8,7, 12,6, 16,7, 20,10, 99, 7,13, 9,12, 12,11, 15,12, 17,13, 99, 10,17, 12,16, 14,17, 99, 12,20, 12,20, 97 };
static const int8_t IC_PHONE[] = { 7,2, 17,2, 18,4, 18,20, 17,22, 7,22, 6,20, 6,4, 7,2, 99, 11,19, 13,19, 97 };

struct MenuGroup { const char* name; const char* path; const uint8_t* items; uint8_t n; const int8_t* icon; uint16_t col; uint8_t x, y; };
static const MenuGroup MG[6] = {
  { "Looks",  "#looks",  MG_LOOKS, sizeof(MG_LOOKS), IC_EYE,   RGB565(0xFF7EC8), 120, 29 },
  { "Pet",    "#pet",    MG_PET,   sizeof(MG_PET),   IC_HEART, RGB565(0xFF5A4A), 190, 68 },
  { "Focus",  "#focus",  MG_FOCUS, sizeof(MG_FOCUS), IC_CLOCK, RGB565(0xFFD34D), 190, 153 },
  { "Clock",  "#clock",  MG_CLOCK, sizeof(MG_CLOCK), IC_DIGIT, RGB565(0x7FD4FF), 120, 192 },
  { "Play",   "#play",   MG_PLAY,  sizeof(MG_PLAY),  IC_CUP,   RGB565(0x46D18A), 50, 153 },
  { "System", "#system", MG_SYS,   sizeof(MG_SYS),   IC_WIFI,  RGB565(0xC5D0D6), 50, 68 },
};
static const uint16_t MC_KEY = RGB565(0x1E2A33), MC_ON = RGB565(0x1F9D62), MC_OFF = RGB565(0x55646E), MC_RING = RGB565(0x33434E);

// ------------------------------------------------------- settings with choices ---
static const uint16_t MN_FOCUS[]  = { 10, 15, 20, 25, 30, 35, 40, 45, 50, 60, 75, 90 };
static const uint16_t MN_SHORT[]  = { 2, 3, 5, 7, 10, 15 };
static const uint16_t MN_LONG[]   = { 10, 15, 20, 25, 30, 45 };
static const uint16_t MN_EVERY[]  = { 2, 3, 4, 5, 6 };
static const uint16_t MN_WATER[]  = { 0, 30, 45, 60, 90, 120, 180, 240 };
static const uint16_t MN_GRASS[]  = { 0, 60, 120, 180, 240, 360, 480 };

static const uint16_t* menuNums(uint8_t si, uint8_t& n) {
  #define MN(a) { n = sizeof(a) / sizeof(a[0]); return a; }
  switch (si) {
    case SI_FOCUS: MN(MN_FOCUS)
    case SI_SHORT: MN(MN_SHORT)
    case SI_LONG:  MN(MN_LONG)
    case SI_EVERY: MN(MN_EVERY)
    case SI_WATER: case SI_MOVE: MN(MN_WATER)
    case SI_GRASS: MN(MN_GRASS)
    default: n = 0; return nullptr;
  }
  #undef MN
}
static bool menuIsLook(uint8_t si) { return si == SI_LOOK || si == SI_CHAR || si == SI_BOARD || si == SI_EYE || si == SI_STYLE || si == SI_PUPILS || si == SI_PUPILCOL || si == SI_MOUTH || si == SI_MOTION || si == SI_BG || si == SI_ACC || si == SI_CRT || si == SI_CSKIN; }
static bool menuIsOpen(uint8_t si) { return si == SI_WIFI || si == SI_UPDATES || si == SI_LAB || si == SI_SPORTS || si == SI_NAME || si == SI_BATTERY || si == SI_FEELCHK || si == SI_RESTART || si == SI_HW || si == SI_BRIGHT; }

static uint8_t menuCount(uint8_t si) {
  uint8_t n;
  if (menuNums(si, n)) return n;
  switch (si) {
    case SI_EYE: return sizeof(EYE_PRESETS) / 4;
    case SI_STYLE: return 9;
    case SI_BOARD: return SB_COUNT;
    case SI_CHAR: case SI_PUPILS: case SI_MOUTH: case SI_BG: case SI_CSKIN: return 5;
    case SI_PUPILCOL: return sizeof(PUPIL_PRESETS) / 4;
    case SI_MOTION: return 2;
    case SI_ACC: return 6;
    case SI_CRT: case SI_DIFF: case SI_PACE: case SI_GROWTH: case SI_ASKS: return 3;
    case SI_GAMES: case SI_LOOK: return 4;
    default: return 0;
  }
}
static uint16_t menuNumNow(uint8_t si) {
  switch (si) {
    case SI_FOCUS: return ST.focusMin;   case SI_SHORT: return ST.shortMin;  case SI_LONG: return ST.longMin;  case SI_EVERY: return ST.longEvery;
    case SI_WATER: return ST.waterMin;   case SI_MOVE: return ST.moveMin;    case SI_GRASS: return ST.grassMin; default: return ST.brightness;
  }
}
static int menuGet(uint8_t si) {                            // which choice is on now (-1 = a colour of your own)
  uint8_t n; const uint16_t* v = menuNums(si, n);
  if (v) { int b = 0; for (int i = 1; i < n; i++) if (abs((int)v[i] - (int)menuNumNow(si)) < abs((int)v[b] - (int)menuNumNow(si))) b = i; return b; }
  switch (si) {
    case SI_EYE:      for (int i = 0; i < (int)(sizeof(EYE_PRESETS) / 4); i++) if (EYE_PRESETS[i] == (ST.eyeColor & 0xFFFFFF)) return i; return -1;
    case SI_PUPILCOL: for (int i = 0; i < (int)(sizeof(PUPIL_PRESETS) / 4); i++) if (PUPIL_PRESETS[i] == (ST.pupilColor & 0xFFFFFF)) return i; return -1;
    case SI_STYLE: return ST.eyeStyle;      case SI_PUPILS: return ST.pupils;    case SI_MOUTH: return ST.mouthStyle;  case SI_MOTION: return ST.motion ? 0 : 1;
    case SI_BG: return ST.bgTint;           case SI_ACC: return ST.accessory;    case SI_CRT: return ST.crt;           case SI_CSKIN: return ST.clockSkin;
    case SI_DIFF: return ST.petDifficulty;  case SI_PACE: return ST.petPace;     case SI_GROWTH: return ST.petGrowth;  case SI_ASKS: return ST.asks;
    case SI_GAMES: return ST.gameLevel;    case SI_LOOK: return ST.look;    case SI_BOARD: return ST.scoreLook;    case SI_CHAR: return ST.character;
    default: return 0;
  }
}
static void menuSet(uint8_t si, uint8_t k) {                // only changes ST: saving is up to the caller
  uint8_t n; const uint16_t* v = menuNums(si, n);
  switch (si) {
    case SI_FOCUS: ST.focusMin = v[k]; break;    case SI_SHORT: ST.shortMin = v[k]; break;  case SI_LONG: ST.longMin = v[k]; break;   case SI_EVERY: ST.longEvery = v[k]; break;
    case SI_WATER: ST.waterMin = v[k]; break;    case SI_MOVE: ST.moveMin = v[k]; break;    case SI_GRASS: ST.grassMin = v[k]; break;
    case SI_EYE: ST.eyeColor = EYE_PRESETS[k]; break;
    case SI_PUPILCOL: ST.pupilColor = PUPIL_PRESETS[k]; if (!ST.pupils) ST.pupils = 2; break;      // (a pupil colour needs pupils)
    case SI_STYLE: ST.eyeStyle = k; break;       case SI_PUPILS: ST.pupils = k; break;      case SI_MOUTH: ST.mouthStyle = k; break;  case SI_MOTION: ST.motion = k ? 0 : 1; break;
    case SI_BG: ST.bgTint = k; break;            case SI_ACC: ST.accessory = k; break;      case SI_CRT: ST.crt = k; break;           case SI_CSKIN: ST.clockSkin = k; break;
    case SI_DIFF: ST.petDifficulty = k; break;   case SI_PACE: ST.petPace = k; break;       case SI_GROWTH: ST.petGrowth = k; break;  case SI_ASKS: ST.asks = k; break;
    case SI_GAMES: ST.gameLevel = k; break;      case SI_LOOK: ST.look = k; break;      case SI_BOARD: ST.scoreLook = k; break;    case SI_CHAR: ST.character = k; break;
    default: break;
  }
}
static const char* menuName(uint8_t si, uint8_t k, char* b, size_t n) {   // the name of a choice
  Settings keep = ST;
  menuSet(si, k);
  const char* s = setValue(si, b, n);
  ST = keep;
  return s;
}
static void menuCommit(uint8_t si, uint8_t k) {
  menuSet(si, k);
  uint32_t now = millis();
  if (si == SI_GROWTH && k == 2) P.stage = ST_ADULT;        // levels: he's his normal grown-up self
  if (si == SI_WATER) nextWater = now + ST.waterMin * 60000UL;
  if (si == SI_MOVE)  nextMove  = now + ST.moveMin * 60000UL;
  if (si == SI_GRASS) nextGrass = now + ST.grassMin * 60000UL;
  settingsChangedHere();
  petDirty = true;
}

// ------------------------------------------------------------- the pictures ---
static const float TW = 82, TH = 55;                         // one picture, in Buddy's 240 coordinates
static inline int mpx(float v) { return (int)lroundf(v * EKS); }
struct Thumbs {
  uint8_t* mem; uint8_t done, si, pg, minute; Settings with;   // with: his other settings when they were drawn
#if !BUDDY_S3
  uint16_t pal[4][16]; uint8_t palN[4];
#endif
};
static Thumbs th;

static size_t thumbBytes() {                                // the S3 has room for full colour; the C3 keeps 16 colours a picture
#if BUDDY_S3
  return (size_t)mpx(TW) * mpx(TH) * 2;
#else
  return (size_t)mpx(TW) * mpx(TH) / 2 + 1;
#endif
}
static bool thumbsAlloc() {
  if (th.mem) return true;
  th.done = 0;
#if BUDDY_S3
  th.mem = (uint8_t*)heap_caps_malloc(thumbBytes() * 4, MALLOC_CAP_SPIRAM);
#else
  if (ESP.getMaxAllocHeap() < 20000) return false;          // leave room for the network
  th.mem = (uint8_t*)malloc(thumbBytes() * 4);
#endif
  return th.mem != nullptr;
}
static void thumbsFree() { if (th.mem) { free(th.mem); th.mem = nullptr; } th.done = 0; }

static inline uint16_t cvPx(int x, int y) {
  int i = y * CANVAS_PX + x;
  return epSlim ? from332(epBuf[i]) : swap16(((uint16_t*)epBuf)[i]);
}
static uint16_t cvAvg(float x, float y, float r) {          // the average of a small patch, r pixels across
  int R = 0, G = 0, B = 0;
  for (int k = 0; k < 4; k++) {
    int px = (int)(x + r * ((k & 1) ? 0.75f : 0.25f)), py = (int)(y + r * ((k & 2) ? 0.75f : 0.25f));
    uint16_t c = cvPx(min(max(px, 0), CANVAS_PX - 1), min(max(py, 0), CANVAS_PX - 1));
    R += c >> 11; G += (c >> 5) & 63; B += c & 31;
  }
  return ((R + 2) >> 2) << 11 | ((G + 2) >> 2) << 5 | ((B + 2) >> 2);
}
#if !BUDDY_S3
static int thumbNear(uint8_t t, uint16_t c, int& dist) {     // the closest of a picture's colours
  const uint16_t* p = th.pal[t];
  int best = 0; dist = 9999;
  for (int k = 0; k < th.palN[t]; k++) {
    int d = abs((c >> 11) - (p[k] >> 11)) * 2 + abs(((c >> 5) & 63) - ((p[k] >> 5) & 63)) + abs((c & 31) - (p[k] & 31)) * 2;
    if (d < dist) { dist = d; best = k; if (!d) break; }
  }
  return best;
}
#endif
static void thumbPut(uint8_t t, int i, uint16_t c) {
#if BUDDY_S3
  ((uint16_t*)(th.mem + thumbBytes() * t))[i] = c;
#else
  int d, best = thumbNear(t, c, d);
  uint8_t& b = th.mem[thumbBytes() * t + i / 2];
  b = (i & 1) ? (b & 0x0F) | best << 4 : (b & 0xF0) | best;
#endif
}
static inline uint16_t thumbGet(uint8_t t, int i) {
#if BUDDY_S3
  return ((uint16_t*)(th.mem + thumbBytes() * t))[i];
#else
  uint8_t b = th.mem[thumbBytes() * t + i / 2];
  return th.pal[t][(i & 1) ? b >> 4 : b & 15];
#endif
}

// His pose while a picture is drawn: looking straight ahead, calm. Everything goes back afterwards.
struct Pose { FaceP f; Mood m; Act a; Rem r; float lx, ly, tl, fs, ms, e[6], b[2], hd, ht, lr, red; Brow br; };
static Pose poseTake() {
  Pose p = { face, mood, act, rem, lookX, lookY, tilt, faceShiftX, mouthShiftX, { eyeX[0].p, eyeX[1].p, eyeY[0].p, eyeY[1].p, eyeSq[0].p, eyeSq[1].p }, { eyeBlink[0], eyeBlink[1] }, headX.p, headTilt.p, lidRight, redness, brow };
  return p;
}
static void poseSet(const Pose& p) {
  face = p.f; mood = p.m; act = p.a; rem = p.r; lookX = p.lx; lookY = p.ly; tilt = p.tl; faceShiftX = p.fs; mouthShiftX = p.ms;
  for (int i = 0; i < 2; i++) { eyeX[i].p = p.e[i]; eyeY[i].p = p.e[2 + i]; eyeSq[i].p = p.e[4 + i]; eyeBlink[i] = p.b[i]; }
  headX.p = p.hd; headTilt.p = p.ht; lidRight = p.lr; redness = p.red; brow = p.br;
}
static void poseCalm() { Pose p; memset(&p, 0, sizeof(p)); p.f = PRESETS[M_NEUTRAL]; p.m = M_NEUTRAL; p.a = A_NONE; p.r = R_NONE; poseSet(p); }
// For the two "Movement" pictures: the same glance from side to side, springy or plain.
static void poseGlance(bool lively, float t) {
  float u = fmodf(t, 1.6f), from = fmodf(t, 3.2f) < 1.6f ? -15 : 15, q = lively ? 1 - expf(-u * 7) * cosf(u * 21) : 1 - expf(-u * 9);
  float x = from - 2 * from * q;
  lookX = headX.p = x;
  for (int i = 0; i < 2; i++) { eyeX[i].p = x; if (lively) eyeSq[i].p = clampf(0.34f * expf(-u * 6) * cosf(u * 26), -0.2f, 0.34f); }
  if (lively) { tilt = headTilt.p = x * 0.3f; }
}

static void menuPaint(uint8_t si, float t) {                // the real thing, full size
  spr.fillSprite(COL_BG);
  epBegin();
  if (si == SI_BOARD) { boardPreview(t); return; }
  if (si == SI_CSKIN) {
    bool ok = timeOK; struct tm was = now_tm;
    if (!ok) { memset(&now_tm, 0, sizeof(now_tm)); now_tm.tm_hour = 10; now_tm.tm_min = 9; now_tm.tm_sec = 24; now_tm.tm_mday = 26; now_tm.tm_mon = 11; now_tm.tm_year = 126; now_tm.tm_wday = 6; }
    switch (ST.clockSkin) {
      case 1: skinDial(120, t); break;
      case 2: skinBuddy(120, t); break;
      case 3: skinMinimal(120, t); break;
      case 4: skinFlip(120, t); break;
      default: skinClassic(120, t); break;
    }
    now_tm = was;
    return;
  }
  pageX = 0;
  if (si == SI_CHAR) {                                       // his everyday face, or how he'd say hello
    const uint8_t n = xpNow; const float h = xpHow, l = xpLidR; const Spring x = xmX, y = xmY, z = xmZ; const Brow b = brow;
    soulPreview(t, mvView != MV_PICK);
    drawFace(t); drawAccessory(t);
    xpNow = n; xpHow = h; xpLidR = l; xmX = x; xmY = y; xmZ = z; brow = b;
    return;
  }
  drawFace(t);
  drawAccessory(t);
}

static void thumbDraw(uint8_t t, uint8_t k, float time) {
  Settings keep = ST; Pose was = poseTake();
  bool clock = mvItem == SI_CSKIN || mvItem == SI_BOARD || mvItem == SI_CHAR;      // (round pictures)
  menuSet(mvItem, k); applyLooks();
  poseCalm();
  if (mvItem == SI_MOTION) poseGlance(k == 0, time);
  if (mvItem == SI_LOOK) face.blush = 0.9f;                  // (the cheeks are part of the look)
  menuPaint(mvItem, clock ? 1 : 0);                          // (at 1 second the Buddy clock has his eyes open)
  int h = mpx(TH), w = clock ? h : mpx(TW);
  float sw = clock ? 240 : mvItem == SI_ACC ? 216 : mvItem == SI_MOTION ? 236 : 188, r = sw * EKS / w;            // how much of him to show
  float sx = (120 - sw / 2) * EKS, sy = (clock || mvItem == SI_ACC ? 0 : mvItem == SI_MOTION ? 26 : 47) * EKS;
#if !BUDDY_S3
  uint8_t& n = th.palN[t];                                  // choose the 16 colours: a coarse look over the picture, less fussy until they fit
  for (int fuss = 4; ; fuss += 3) {
    n = 0; bool full = false;
    for (int j = 1; j < h && !full; j += 2)
      for (int i = 1 + (j & 2) / 2; i < w; i += 3) {
        uint16_t c = cvAvg(sx + i * r, sy + j * r, r); int d;
        thumbNear(t, c, d);
        if (n && d <= fuss) continue;
        if (n >= 16) { full = true; break; }
        th.pal[t][n++] = c;
      }
    if (!full) break;
  }
#endif
  for (int j = 0; j < h; j++)
    for (int i = 0; i < w; i++) {
      uint16_t c = cvAvg(sx + i * r, sy + j * r, r);
      if (ST.crt && !clock && j % 3 == 0) c = ST.crt == 2 ? (c >> 1) & 0x7BEF : c - ((c >> 2) & 0x39E7);
      thumbPut(t, j * w + i, c);
    }
  poseSet(was); ST = keep; applyLooks();
}

static void thumbBlit(uint8_t t, float x, float y, bool clock) {
  int h = mpx(TH), w = clock ? h : mpx(TW), X = mpx(x), Y = mpx(y);
  float r = clock ? h / 2.0f : mpx(11);
  if (!epBegin()) return;
#if BUDDY_S3
  spr.mark(X, Y, X + w, Y + h);
#endif
  for (int j = 0; j < h; j++) {
    float d = max(r - j - 0.5f, j + 0.5f - (h - r));
    int in = d > 0 ? (int)ceilf(r - sqrtf(max(0.0f, r * r - d * d))) : 0;             // rounded corners
    for (int i = in; i < w - in; i++) if (X + i >= 0 && X + i < CANVAS_PX && Y + j < CANVAS_PX) epPut(X + i, Y + j, thumbGet(t, j * w + i), 32);
  }
}

// ---- the big one: shrink the canvas into the circle at the top of the screen
static const float TRY_D = 158, TRY_X = 41, TRY_Y = 6;
template<typename T> static void menuShrink(T* px, uint16_t bgc) {
  const int W = CANVAS_PX, D = mpx(TRY_D), X = mpx(TRY_X), Y = mpx(TRY_Y);
  const float r = (float)W / D;
  const T bg = sizeof(T) == 1 ? (T)to332(bgc) : (T)swap16(bgc);
#if BUDDY_S3
  spr.mark(0, 0, W, W);
#endif
  for (int j = 0; j < D; j++)                               // into the corner first: it never writes over what it still has to read
    for (int i = 0; i < D; i++) {
      uint16_t c = cvAvg(i * r, j * r, r);
      px[j * W + i] = sizeof(T) == 1 ? (T)to332(c) : (T)swap16(c);
    }
  for (int j = D - 1; j >= 0; j--) {                        // then across to its place, from the bottom up
    T* row = px + (j + Y) * W;
    memmove(row + X, px + j * W, D * sizeof(T));
    float d = j + 0.5f - D / 2.0f;
    int in = (int)ceilf(D / 2.0f - sqrtf(max(0.0f, D * D / 4.0f - d * d)));
    for (int i = 0; i < X + in; i++) row[i] = bg;
    for (int i = X + D - in; i < W; i++) row[i] = bg;
    if (ST.crt && mvItem == SI_CRT && sizeof(T) == 2 && ((j / (W > 240 ? 2 : 1)) & 1)) for (int i = X + in; i < X + D - in; i++) row[i] = (T)crtDim((uint16_t)row[i], ST.crt == 2 ? 2 : 1);
  }
  for (int i = 0; i < Y * W; i++) px[i] = bg;
  for (int i = (Y + D) * W; i < W * W; i++) px[i] = bg;
#if BUDDY_S3
  spr.settled(bgc, X, Y, X + D, Y + D);
#endif
}

static bool mvReady = false;                                // the large preview is already on the canvas
static Settings mvReal;
static bool     mvIn = false;
void menuTry(bool on) {                                     // while a look is being tried, he moves and is drawn with it; it's never saved
  if (on && careMode == CM_SETTINGS && page == PG_CARE && (mvView == MV_TRY || mvView == MV_FULL)) { mvReal = ST; menuSet(mvItem, mvK); applyLooks(); mvIn = true; }
  else if (!on && mvIn) { ST = mvReal; applyLooks(); mvIn = false; }
}

// Before the page is drawn: anything that needs the whole canvas.
void menuPreview(float t) {
  mvReady = false;
  if (careMode != CM_SETTINGS) return;
  if (mvView == MV_PICK && th.mem) {
    if (th.si != mvItem || th.pg != mvPage || (mvItem == SI_CSKIN && th.minute != now_tm.tm_min) || memcmp(&th.with, &ST, sizeof(ST))) {
      th.si = mvItem; th.pg = mvPage; th.minute = now_tm.tm_min; memcpy(&th.with, &ST, sizeof(ST)); th.done = 0; mvTile = 0;
    }
    int n = min(4, menuCount(mvItem) - mvPage * 4);
    if (mvTile < n) { thumbDraw(mvTile, mvPage * 4 + mvTile, t); th.done |= 1 << mvTile; mvTile++; }      // one a frame
    else if (mvItem == SI_MOTION) mvTile = 0;               // these two keep moving
  } else if (mvView == MV_TRY || mvView == MV_FULL) mvReady = true;
}

// ------------------------------------------------------------------ drawing ---
static void menuIcon(const int8_t* p, float cx, float cy, float s, uint16_t c, uint16_t bg, float w = 2) {
  float px = 0, py = 0; bool pen = false;
  while (*p != 97) {
    if (*p == 99) { pen = false; p++; continue; }
    if (*p == 98) {
      float x = cx + (p[1] - 12) * s, y = cy + (p[2] - 12) * s, r = p[3] * s;
      for (int k = 0; k < 12; k++) { float a = k * PI / 6, b = a + PI / 6; spr.drawWideLine(x + cosf(a) * r, y + sinf(a) * r, x + cosf(b) * r, y + sinf(b) * r, w, c, bg); }
      p += 4; pen = false; continue;
    }
    float x = cx + (p[0] - 12) * s, y = cy + (p[1] - 12) * s;
    if (pen) spr.drawWideLine(px, py, x, y, w, c, bg);
    px = x; py = y; pen = true; p += 2;
  }
}
static void menuTitle(const char* s, float X, float y, bool back) {
  spr.setTextDatum(MC_DATUM); spr.setTextColor(COL_GOLD);
  float w = spr.textWidth(s, 2);
  spr.drawString(s, X + (back ? 7 : 0), y, 2);
  if (back) { float x = X - w / 2 - 6; spr.drawWideLine(x + 4, y - 5, x - 1, y, 2, COL_GOLD, COL_BG); spr.drawWideLine(x - 1, y, x + 4, y + 5, 2, COL_GOLD, COL_BG); }
}
static void menuArrow(float x, float y, float s, bool left, uint16_t c) { float d = left ? 1 : -1; spr.fillTriangle(x + d * s * 0.6f, y - s, x + d * s * 0.6f, y + s, x - d * s * 0.6f, y, c); }
static void menuFoot(float X, float y, bool more) {
  uint16_t c = more ? COL_EYE : tft.alphaBlend(50, COL_EYE, COL_BG);
  menuArrow(X - 50, y, 6, true, c); menuArrow(X + 50, y, 6, false, c);
  spr.fillSmoothRoundRect(X - 23, y - 15, 46, 30, 15, COL_EYE, COL_BG);
  menuIcon(IC_PHONE, X, y, 0.85f, COL_BG, COL_EYE, 2);
}
static void menuPill(float x, float y, float w, float h, const char* s, uint16_t fill, uint16_t ink) {
  spr.fillSmoothRoundRect(x, y, w, h, h / 2, fill, COL_BG);
  spr.setTextDatum(MC_DATUM); spr.setTextColor(ink); spr.drawString(s, x + w / 2, y + h / 2 + 1, 2);
}
static int menuPages() { return mvView == MV_PICK ? (menuCount(mvItem) + 3) / 4 : (MG[mvGroup].n + 2) / 3; }

static void drawMenuDial(float X) {
  for (int i = 0; i < 6; i++) {
    float x = X - 120 + MG[i].x, y = MG[i].y;
    spr.fillSmoothCircle(x, y, 21, MC_KEY, COL_BG);
    menuIcon(MG[i].icon, x, y, 0.96f, MG[i].col, MC_KEY);
    spr.setTextColor(COL_TEXT); spr.drawString(MG[i].name, x, y + 31, 2);
  }
  spr.fillSmoothCircle(X, 120, 32, COL_EYE, COL_BG);
  menuIcon(IC_PHONE, X, 111, 1.0f, COL_BG, COL_EYE);
  spr.setTextColor(COL_BG); spr.drawString("Phone", X, 134, 2);
}

static void drawMenuList(float X) {
  const MenuGroup& g = MG[mvGroup];
  menuTitle(g.name, X, 23, true);
  char b[32];
  for (int r = 0; r < 3; r++) {
    int i = mvPage * 3 + r;
    if (i >= g.n) break;
    uint8_t si = g.items[i];
    float y = 44 + r * 48;
    spr.fillSmoothRoundRect(X - 98, y, 196, 43, 13, MC_KEY, COL_BG);
    spr.setTextDatum(ML_DATUM); spr.setTextColor(COL_TEXT);
    spr.drawString(SET_LABELS[si], X - 85, y + 22, 2);
    if (menuCount(si) || menuIsOpen(si)) {
      const char* v = setValue(si, b, sizeof(b));
      char s[24]; strlcpy(s, v, sizeof(s));
      int room = 166 - spr.textWidth(SET_LABELS[si], 2);
      while (strlen(s) > 3 && spr.textWidth(s, 2) > room) { size_t l = strlen(s); s[l - 1] = 0; if (l > 3) s[l - 2] = '.'; }   // (a long Wi-Fi name)
      spr.setTextColor(COL_EYE); spr.drawString(s, X + 85 - spr.textWidth(s, 2), y + 22, 2);
    } else {
      bool on = setIsOn(si);
      spr.fillSmoothRoundRect(X + 48, y + 11, 37, 21, 10, on ? MC_ON : MC_OFF, MC_KEY);
      spr.fillSmoothCircle(on ? X + 74 : X + 58, y + 21, 7, TFT_WHITE, on ? MC_ON : MC_OFF);
    }
    spr.setTextDatum(MC_DATUM);
  }
  menuFoot(X, 212, menuPages() > 1);
}

static void drawMenuEdit(float X) {
  char b[32];
  uint8_t n; const uint16_t* v = menuNums(mvItem, n);
  menuTitle(SET_LABELS[mvItem], X, 38, false);
  spr.fillSmoothCircle(X - 86, 111, 23, MC_KEY, COL_BG); spr.fillSmoothCircle(X + 86, 111, 23, MC_KEY, COL_BG);
  bool lo = v && mvK == 0, hi = v && mvK + 1 >= n;
  spr.drawWideLine(X - 94, 111, X - 78, 111, 3, lo ? MC_OFF : COL_EYE, MC_KEY);
  spr.drawWideLine(X + 78, 111, X + 94, 111, 3, hi ? MC_OFF : COL_EYE, MC_KEY); spr.drawWideLine(X + 86, 103, X + 86, 119, 3, hi ? MC_OFF : COL_EYE, MC_KEY);
  const char* unit = "";
  char big[12] = "";
  if (v) {
    uint16_t m = v[mvK];
    if (mvItem == SI_EVERY) { snprintf(big, sizeof(big), "%u", m); unit = "focuses"; }
    else if (m && mvItem >= SI_WATER && m % 60 == 0) { snprintf(big, sizeof(big), "%u", m / 60); unit = m == 60 ? "hour" : "hours"; }
    else if (m)                  { snprintf(big, sizeof(big), "%u", m); unit = "minutes"; }
  }
  spr.setTextColor(COL_TEXT);
  if (big[0]) spr.drawString(big, X, 111, 6);
  else {
    const char* s = menuName(mvItem, mvK, b, sizeof(b));
    spr.drawString(s, X, 111, spr.textWidth(s, 4) <= 118 ? 4 : 2);
    if (!v) { static char of[12]; snprintf(of, sizeof(of), "%d of %d", mvK + 1, menuCount(mvItem)); unit = of; }
  }
  spr.setTextColor(COL_DIM); spr.drawString(unit, X, 151, 2);
  menuPill(X - 40, 178, 80, 36, "Done", COL_EYE, COL_BG);
}

static void drawMenuPick(float X) {
  char b[32];
  bool clock = mvItem == SI_CSKIN || mvItem == SI_BOARD || mvItem == SI_CHAR;
  int n = menuCount(mvItem), now = menuGet(mvItem), top = n < 3 ? 70 : 36;
  menuTitle(SET_LABELS[mvItem], X, 19, true);
  for (int i = 0; i < 4; i++) {
    int k = mvPage * 4 + i;
    if (k >= n) break;
    bool lone = !(i & 1) && k == n - 1;                     // an odd one out sits in the middle
    float cx = lone ? X : X + ((i & 1) ? 45 : -45), y = top + (i / 2) * 78, w = clock ? TH : TW;
    if (th.done >> i & 1) thumbBlit(i, cx - w / 2, y, clock);
    uint16_t c = k == now ? COL_EYE : MC_RING;
    for (int q = 0; q < 2; q++) {
      if (clock) spr.drawCircle(cx - 0.5f, y + TH / 2 - 0.5f, TH / 2 - q, c);
      else spr.drawRoundRect(cx - w / 2 + q, y + q, w - 2 * q, TH - 2 * q, 11 - q, c);
    }
    spr.setTextColor(k == now ? COL_EYE : COL_TEXT);
    spr.drawString(menuName(mvItem, k, b, sizeof(b)), cx, y + TH + 10, 2);
  }
  menuFoot(X, 209, menuPages() > 1);
}

static void drawMenuTry(float X, float t) {
  char b[32];
  if (mvReady && X > 119.5f && X < 120.5f) {
    bool calm = mvItem != SI_CSKIN && mvItem != SI_BOARD && mood != M_NEUTRAL && mood != M_HAPPY && mood != M_CURIOUS && mood != M_BORED;
    Pose was = poseTake();
    menuTry(true);
    if (calm) poseCalm(); else { act = A_NONE; rem = R_NONE; }
    menuPaint(mvItem, t);
    if (mvView == MV_FULL) { if (ST.crt) { uint8_t h = crtHold; crtHold = 2; crtApply(); crtHold = h; } }
    else if (epSlim) menuShrink((uint8_t*)epBuf, mvReal.bgTint < 5 ? RGB565(BG_TINTS[mvReal.bgTint]) : 0);
    else menuShrink((uint16_t*)epBuf, mvReal.bgTint < 5 ? RGB565(BG_TINTS[mvReal.bgTint]) : 0);
    menuTry(false);
    poseSet(was);
    if (mvView == MV_FULL) return;
    spr.drawCircle(X - 0.5f, TRY_Y + TRY_D / 2 - 0.5f, TRY_D / 2, MC_RING);
  }
  spr.setTextDatum(MC_DATUM);
  menuArrow(X - 99, 120, 10, true, COL_EYE); menuArrow(X + 99, 120, 10, false, COL_EYE);
  spr.setTextColor(COL_TEXT); spr.drawString(menuName(mvItem, mvK, b, sizeof(b)), X, 176, 2);
  menuPill(X - 64, 189, 61, 32, "Back", MC_KEY, COL_TEXT);
  menuPill(X + 3, 189, 61, 32, "Keep", COL_EYE, COL_BG);
}

static void drawMenuSure(float X) {
  menuTitle("Start over", X, 38, false);
  spr.setTextColor(COL_TEXT);
  spr.drawString("Buddy goes back to being", X, 78, 2);
  spr.drawString("an egg. His pet stats and", X, 98, 2);
  spr.drawString("tricks start again.", X, 118, 2);
  spr.setTextColor(COL_DIM); spr.drawString("hold the red button to do it", X, 146, 2);
  menuPill(X - 72, 168, 61, 34, "Back", MC_KEY, COL_TEXT);
  menuPill(X - 5, 168, 77, 34, "Start over", COL_TOMATO, COL_BG);
}

void drawMenu(float X, float t) {
  spr.setTextDatum(MC_DATUM);
  switch (mvView) {
    case MV_LIST: drawMenuList(X); break;
    case MV_EDIT: drawMenuEdit(X); break;
    case MV_PICK: drawMenuPick(X); break;
    case MV_TRY: case MV_FULL: drawMenuTry(X, t); break;
    case MV_SURE: drawMenuSure(X); break;
    default: drawMenuDial(X); break;
  }
}

// --------------------------------------------------------------------- taps ---
void menuOpen() { careMode = CM_SETTINGS; mvView = MV_DIAL; }

static void menuOpenPick(uint8_t si) {
  mvItem = si;
  int k = max(0, menuGet(si));
  mvPage = k / 4;
  if (thumbsAlloc()) mvView = MV_PICK;
  else { mvK = k; mvView = MV_TRY; }                        // no memory for the pictures just now: straight to trying them on
}
static void menuBackToList() {
  thumbsFree();
  blTarget = BRIGHTNESS;
  mvView = MV_LIST; mvPage = 0;
  for (int i = 0; i < MG[mvGroup].n; i++) if (MG[mvGroup].items[i] == mvItem) mvPage = i / 3;
}
static void menuStep(int d) {                               // the next page, or the next choice
  if (mvView == MV_LIST || mvView == MV_PICK) { int p = menuPages(); mvPage = (mvPage + p + d) % p; return; }
  int n = menuCount(mvItem); uint8_t nn;
  if (mvView == MV_EDIT && menuNums(mvItem, nn)) mvK = constrain((int)mvK + d, 0, n - 1);     // numbers stop at the ends
  else mvK = (mvK + n + d) % n;
}
static void menuPhone() { labUiOpen(MG[mvGroup].path, MG[mvGroup].name); }

bool menuTap(int16_t x, int16_t y) {
  switch (mvView) {
    case MV_DIAL: {
      int dx = x - 120, dy = y - 120;
      if (dx * dx + dy * dy < 36 * 36) { labUiOpen("", "All settings"); return true; }
      int best = 0, bd = 99999;
      for (int i = 0; i < 6; i++) { int ex = x - MG[i].x, ey = y - (MG[i].y + 7), d = ex * ex + ey * ey; if (d < bd) { bd = d; best = i; } }
      if (bd < 42 * 42) { mvGroup = best; mvPage = 0; mvView = MV_LIST; }
      return true;
    }
    case MV_LIST: {
      if (y < 42) { mvView = MV_DIAL; return true; }
      if (y >= 190) { if (x < 95) menuStep(-1); else if (x > 145) menuStep(1); else menuPhone(); return true; }
      int i = mvPage * 3 + (y - 42) / 48;
      if (y >= 186 || i >= MG[mvGroup].n) return true;
      uint8_t si = MG[mvGroup].items[i];
      mvItem = si;
      if (si == SI_RESTART) mvView = MV_SURE;
      else if (menuIsLook(si)) menuOpenPick(si);
      else if (menuCount(si)) { mvK = max(0, menuGet(si)); mvView = MV_EDIT; }
      else setChange(si);
      return true;
    }
    case MV_EDIT:
      if (y >= 168) { menuCommit(mvItem, mvK); menuBackToList(); }
      else if (y > 60 && x < 80) menuStep(-1);
      else if (y > 60 && x > 160) menuStep(1);
      return true;
    case MV_PICK: {
      if (y < 34) { menuBackToList(); return true; }
      if (y >= 192) { if (x < 95) menuStep(-1); else if (x > 145) menuStep(1); else menuPhone(); return true; }
      int n = menuCount(mvItem), top = n < 3 ? 70 : 36;
      if (y < top) return true;
      int i = min(1, (y - top) / 78) * 2, k = mvPage * 4 + i;
      if (k != n - 1 && x >= 120) k++;                      // (an odd one out takes the whole row)
      if (k < n) { mvK = k; mvView = MV_TRY; if (mood == M_ASLEEP) wakeUp(false); }
      return true;
    }
    case MV_TRY:
      if (y >= 184) {
        if (x >= 120) menuCommit(mvItem, mvK);
        if (th.mem || thumbsAlloc()) { mvPage = mvK / 4; mvView = MV_PICK; } else menuBackToList();
      }
      else if (x < 44) menuStep(-1);
      else if (x > 196) menuStep(1);
      else if (y < 166) mvView = MV_FULL;
      return true;
    case MV_FULL: mvView = MV_TRY; return true;
    default:                                                // MV_SURE: the red button needs a hold
      if (y >= 160 && x < 112) menuBackToList();
      return true;
  }
}

bool menuLong() {                                           // hold = back one step, nothing kept
  switch (mvView) {
    case MV_DIAL: careMode = CM_MENU; break;
    case MV_LIST: mvView = MV_DIAL; break;
    case MV_FULL: mvView = MV_TRY; break;
    case MV_TRY:  if (th.mem) { mvPage = mvK / 4; mvView = MV_PICK; } else menuBackToList(); break;
    case MV_SURE: if (tX >= 115 && tY >= 160 && tY < 210) { mvView = MV_DIAL; menuStartOver(); } else menuBackToList(); break;
    default:      menuBackToList(); break;
  }
  return true;
}

bool menuSwipe(int dir) {                                   // dir 1 = on to the next
  if (page != PG_CARE || careMode != CM_SETTINGS || mvView == MV_DIAL || mvView == MV_SURE) return false;
  menuStep(dir);
  return true;
}

void menuBrain(uint32_t now) {
  bool here = page == PG_CARE && careMode == CM_SETTINGS;
  bool lab = page == PG_CARE && careMode == CM_LAB;
  crtHold = here && mvItem == SI_CRT && (mvView == MV_PICK || mvView == MV_TRY || mvView == MV_FULL) ? 1 : 0;
  static bool wasHere = false, wasLab = false;
  if (here && now - lastInteraction > 5000 && now - pageLastTouch < 5000) lastInteraction = now;    // he stays awake while you choose
  if (wasHere && !here) thumbsFree();
  if ((wasHere || wasLab) && page != PG_CARE) {              // swiped away, or timed out: next time starts at the dial
    if (careMode == CM_SETTINGS || careMode == CM_LAB) careMode = CM_MENU;
    mvView = MV_DIAL;
    blTarget = mood == M_ASLEEP ? SLEEP_BRIGHTNESS : BRIGHTNESS;
  }
  if (here && !wasHere && mvView == MV_PICK && !thumbsAlloc()) menuBackToList();    // back from the code
  wasHere = here; wasLab = lab;
}

// His face, small, anywhere on the screen (466 grid), in whatever mood suits.
static void miniFace(Mood m, float z, float y, float ox, float t, float lx = 0, float ly = 0, float lids = -1) {
  Pose was = poseTake(); const float z0 = fcZ, y0 = fcY, fz = formZ, ed = eyeDrop, px = pageX; const uint32_t tint = petTint;
  poseCalm(); face = PRESETS[m]; mood = m; if (lids >= 0) face.lidT = lids;
  for (int i = 0; i < 2; i++) { eyeX[i].p = lx; eyeY[i].p = ly; eyeBlink[i] = was.b[i]; }
  lookX = lx; lookY = ly; headX.p = lx * 0.6f; formZ = 1; eyeDrop = 0; petTint = 0; pageX = ox;
  drawFace(t);
  poseSet(was); fcZ = z; fcY = y; camMove(ox, COL_BG);
  fcZ = z0; fcY = y0; formZ = fz; eyeDrop = ed; petTint = tint; pageX = px; aOx = ox; spr.setTextDatum(MC_DATUM); epBegin();
}
