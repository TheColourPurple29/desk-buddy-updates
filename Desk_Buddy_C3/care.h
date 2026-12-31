// ============================================================================
//  care.h (3.5) - looking after him: the care screen, the kitchen, bath, bed and
//  medicine, the stage where he learns tricks, his egg and growing up, his card.
//  The rules are in pet.h, the pictures in petart.h. Included from pet.h.
// ============================================================================
#pragma once

// life.h
uint8_t lifeEgg();                                           // which egg: 0 shy .. 3 bold
bool    lifeBig();                                           // he's busy making something: his face makes room
void    lifeProps(float t);
void    lifeBehind(float t);
uint8_t lifeRoom();                                          // what stands in his room: 0 nothing, else 1 + kind * 4 + stage
int     lifeLikes(uint8_t food);                             // 1 his favourite, -1 can't stand it
bool    lifeKnows(uint8_t bit);
const char* lifePlant();
bool    askShowing();

static inline uint32_t tintHex() { return BG_TINTS[ST.bgTint % 5]; }
static bool feedScene(uint8_t a) { return a == PA_MEAL || a == PA_TREAT || a == PA_BATH || a == PA_MEDICINE; }
bool careBusy() { return feedScene(petAnim) && millis() - petAnimAt < petAnimMs; }
bool petHatching() { return petAnim == PA_HATCH && P.stage == ST_BABY && millis() - petAnimAt < 4400; }
bool petBed() { return ST.petOn && P.lightsOff && mood == M_ASLEEP; }
bool petIll() { return ST.petOn && P.sick && P.stage != ST_EGG && !P.awayFriend; }
static bool bubbleUp() { return millis() < sayUntil && (SHOW_SPEECH || sayForced); }
bool petThinking() {                                         // he needs something, and he's picturing it
  return ST.petOn && P.calling && petNeed() != PN_NONE && page == PG_FACE && mood != M_ASLEEP && !rem && !act && !msgUntil && !cardUntil && !petHidesFace() && !soulBusy() && !askShowing();
}

void careTick(uint32_t now) {
  if (petPend) {                                             // he said what he thinks of it: now he eats it
    if (rem || msgUntil || page != PG_FACE || now - petPendAt > 9000) petPend = PA_NONE;
    else if (!sceneOn()) { uint8_t a = petPend; petPend = PA_NONE; careStart(a, a == PA_MEAL ? 4600 : 4300); }
  }
  if (!feedScene(petAnim)) return;
  if (rem || msgUntil || act || (page != PG_FACE && !pageAnimStart)) { petAnim = PA_NONE; return; }
  uint32_t e = now - petAnimAt;
  if (e >= petAnimMs) {
    uint8_t was = petAnim; petAnim = PA_NONE; moodUntil = now + 1;
    if (was == PA_MEDICINE) { setMood(M_HAPPY, 2200); say("All better!", 1800); }
  }
}

// The expression that goes with what's being done to him.
uint8_t careXp() {
  if (!careBusy()) return XP_NONE;
  uint32_t e = millis() - petAnimAt; float k = (float)e / petAnimMs;
  switch (petAnim) {
    case PA_MEAL: case PA_TREAT: if (e < 500) return XP_STARTLE; if (k > 0.86f) return lifeLikes(petFood) < 0 ? XP_SIDEEYE : XP_PROUD; return (e / 270) & 1 ? XP_MELT : XP_LAUGH;
    case PA_BATH: return k < 0.12f ? XP_STARTLE : k < 0.55f ? XP_MELT : XP_LAUGH;
    default:      return k < 0.4f ? XP_NERVOUS : k < 0.58f ? XP_SULK : XP_PHEW;
  }
}

// ------------------------------------------------------------- his camera ----
// After his face is drawn, the picture of it can be made smaller or moved: a baby is small, a cook needs room for the bowl.
static float fcZ = 1, fcY = 233;                             // how big, and where his middle is (466 grid)
static void camAim() {
  static uint32_t last = 0; uint32_t now = millis(); float dt = (now - last) / 1000.0f; last = now;
  static const float Z[5] = { 0.62f, 0.62f, 0.78f, 0.88f, 1 }, Y[5] = { 259, 259, 247, 245, 233 };
  float z = 1, y = 233;
  if (!rem) {
    if (ST.petOn && ST.petGrowth != 2) { z = Z[min<int>(P.stage, 4)]; y = Y[min<int>(P.stage, 4)]; }
    if (careBusy()) y -= 52;
    else if (lifeBig()) { z = min(z, 0.88f) * 0.62f; y = 142; }
    else if (petThinking() && !bubbleUp()) { z *= 0.8f; y += 40; }
    else if (petIll() && mood != M_ASLEEP) y -= 14;
    else if (petBed()) y -= 8;
  }
  float k = dt > 0.6f ? 1 : 1 - expf(-dt * 8);
  fcZ += (z - fcZ) * k; fcY += (y - fcY) * k;
  if (fabsf(fcZ - z) < 0.002f) fcZ = z;
  if (fabsf(fcY - y) < 0.3f) fcY = y;
}
static inline uint32_t wide(uint16_t v) { uint32_t c = (uint16_t)((v >> 8) | (v << 8)); return (c | c << 16) & 0x07E0F81Fu; }
static inline uint32_t blend5(uint32_t a, uint32_t b, uint32_t f) { return ((a * (32 - f) + b * f) >> 5) & 0x07E0F81Fu; }
template<typename T> static void camRows(T* px, float ox, T bg) {
  const int W = CANVAS_PX; int X0 = max(0, (int)lroundf(ox * EKS)), X1 = min(W, (int)lroundf((ox + 240) * EKS)), Y0 = 0, Y1 = W;
#if BUDDY_S3
  // only where he is now, and where he'll end up: the rest is background before and after
  const int L = X0, R = X1; int ux0, uy0, ux1, uy1;
  if (!spr.usedBox(ux0, uy0, ux1, uy1)) return;
  ux0 = max(ux0, L); ux1 = min(ux1, R); if (ux0 >= ux1) return;
  const float mx = (120 + ox) * EKS, my = fcY * AK * EKS, m0 = 120 * EKS;
  int dx0 = max(L, (int)floorf(mx + (ux0 - mx) * fcZ) - 2), dx1 = min(R, (int)ceilf(mx + (ux1 - mx) * fcZ) + 2), dy0 = max(0, (int)floorf(my + (uy0 - m0) * fcZ) - 2), dy1 = min(W, (int)ceilf(my + (uy1 - m0) * fcZ) + 2);
  if (dx0 >= dx1 || dy0 >= dy1) { dx0 = ux0; dx1 = ux1; dy0 = uy0; dy1 = uy1; }
  X0 = min(ux0, dx0); X1 = max(ux1, dx1); Y0 = min(uy0, dy0); Y1 = max(uy1, dy1);
  spr.mark(X0, Y0, X1, Y1);
  const int lx = max(L, X0 - 2), rx = min(R, X1 + 2);
#else
  const int lx = X0, rx = X1;
#endif
  static int16_t xi[CANVAS_PX]; static uint8_t xf[CANVAS_PX]; static T line[CANVAS_PX];
  const float cx = (120 + ox) * EKS, cy = fcY * AK * EKS, mid = 120 * EKS, r = 1 / fcZ;
  for (int x = X0; x < X1; x++) { float s = cx + (x + 0.5f - cx) * r - 0.5f; int i = (int)floorf(s); xi[x] = i < lx || i + 1 >= rx ? -1 : i; xf[x] = (uint8_t)((s - i) * 32); }
  auto one = [&](int y) {
    float s = mid + (y + 0.5f - cy) * r - 0.5f; int j = (int)floorf(s); uint32_t fy = (uint32_t)((s - j) * 32);
    T* out = px + y * W;
    if (j < 0 || j + 1 >= W) { for (int x = X0; x < X1; x++) out[x] = bg; return; }
    const T *a = px + j * W, *b = a + W;
    for (int x = X0; x < X1; x++) {
      int i = xi[x]; if (i < 0) { line[x] = bg; continue; }
      T p = a[i], q = a[i + 1], u = b[i], v = b[i + 1];
      if (sizeof(T) == 1 || (p == q && u == v && p == u)) { line[x] = p; continue; }
      uint32_t f = xf[x], c = blend5(blend5(wide(p), wide(q), f), blend5(wide(u), wide(v), f), fy); c |= c >> 16; c &= 0xFFFF;
      line[x] = (T)((c >> 8) | (c << 8));
    }
    memcpy(out + X0, line + X0, (X1 - X0) * sizeof(T));
  };
  // it's done in place: start where a row lands on itself, and work outwards, so nothing is read after it's been written over
  int turn = fcZ > 0.999f ? (cy < mid ? 0 : W) : (int)clampf(ceilf((cy - mid * fcZ) / (1 - fcZ)), 0, W);
  turn = (int)clampf((float)turn, (float)Y0, (float)Y1);
  for (int y = turn; y < Y1; y++) one(y);
  for (int y = turn - 1; y >= Y0; y--) one(y);
#if BUDDY_S3
  if (ox == 0) spr.settled(swap16((uint16_t)bg), dx0, dy0, dx1, dy1);
#endif
}
static void camMove(float ox, uint16_t bg) {
  if (fcZ > 0.999f && fabsf(fcY - 233) < 0.5f) return;
  void* p = spr.getPointer(); if (!p) return;
  if (spr.getColorDepth() == 8) camRows((uint8_t*)p, ox, (uint8_t)to332(bg)); else camRows((uint16_t*)p, ox, (uint16_t)swap16(bg));
}

// ----------------------------------------------- his face, and what's on it ---
static float formNow = 1;                                    // 1, or a bit smaller when he wears something
static bool wearing() {
  if (!ST.petOn || ST.petGrowth == 2 || rem || petBed() || petIll() || (petAnim == PA_BATH && careBusy())) return false;
  if (sceneOn() && sceneProp && !lifeBig()) return false;     // (something's above his head)
  if (act == A_HEADPHONES || act == A_SHADES || act == A_SCARF || act == A_LOADING) return false;
  return !ST.accessory || (P.stage == ST_ADULT && P.form == PF_STAR);
}
static bool formOn() { return wearing() && P.stage == ST_ADULT && ST.petGrowth == 0 && P.form; }
static float bedLight = 1; static uint32_t bedAt = 0;        // the night scene fades down by itself

void petBefore(float ox, float t) {                          // before his face is drawn
  camAim();
  static uint32_t last = 0; uint32_t now = millis(); float dt = min(0.1f, (now - last) / 1000.0f); last = now;
  formNow = approach(formNow, formOn() ? 0.86f : 1, 8, dt);
  formZ = formNow; eyeDrop = (1 - formNow) * 60; petTint = petIll() ? 0x6FDCB0 : 0;
  aOx = ox;
  if (petBed()) { if (!bedAt) bedAt = now | 1; bedLight = approach(bedLight, now - bedAt > 90000 ? 0 : 1, 0.7f, dt); pBedBack(t, bedLight); }
  else { bedAt = 0; bedLight = 1; }
  if (ox == 0) lifeBehind(t);
}
static void petWorn(float t) {
  const float hx = ((faceLX + faceRX) / 2 - 120 - aOx) / AK, hy = (faceEyeY - LOOK_EYE_Y) / AK, z = formNow * fcZ;
  auto place = [&]() { float x = 233 + hx * fcZ, y = fcY + ((1 - formNow) * 128 + hy) * fcZ; tf(x - 233 * z, y - 233 * z, z); };
  place();
  if (petIll() && mood != M_ASLEEP) {
    wIceBag(); const float mx = (faceMX - aOx) / AK, my = faceMY / AK; tf(233 + (mx - 233) * fcZ, fcY + (my - 233) * fcZ, fcZ);
    tLine(14, 6, 116, 52, 18, 0xFFFFFF); tLine(30, 13, 96, 43, 6, 0xE5484D); tDot(120, 54, 15, 0xE5484D);
  }
  if (petAnim == PA_BATH && careBusy()) { float k = clampf((millis() - petAnimAt - 900) / 700.0f, 0, 1); if (k > 0) pFoamHat(233 + hx * 0.7f, -60 + 100 * k); }
  if (!wearing()) return;
  const uint32_t c = eyeHex();
  if (P.stage == ST_BABY) wShell(lifeEgg());
  else if (P.stage == ST_KID) { wTuft(aMix(c, 0x003A5A, 0.15f), false); wPlaster(392, 120, 24); }
  else if (P.stage == ST_TEEN) wPhones();
  else if (formOn()) switch (P.form) {
    case PF_STAR: wStars(t); break;
    case PF_BRAINY: wGlasses(); wCap(); break;
    case PF_SPORTY: wBand(t); wSweat(t); break;
    case PF_CHILL: wBeanie(); break;
    default: wTuft(aMix(c, 0x003A5A, 0.15f), true); wPlaster(392, 124, 24); tEll(96, 262, 24, 11, 0x8A5A34, -18, 0.75f); tEll(372, 300, 18, 9, 0x8A5A34, 0, 0.75f); break;
  }
}

static void petFeedDraw(float t) {
  const uint32_t e = millis() - petAnimAt; const float k = clampf((float)e / petAnimMs, 0, 1), in = clampf(e / 350.0f, 0, 1), drop = (1 - in) * 120 + clampf((k - 0.93f) / 0.07f, 0, 1) * 160;
  const uint32_t bg = tintHex();
  switch (petAnim) {
    case PA_MEAL: case PA_TREAT: {
      const bool bowl = petFood == FD_RAMEN, plate = petFood == FD_ROAST || petFood == FD_GREENS; float left = 1 - clampf((k - 0.12f) / 0.7f, 0, 1);
      if (bowl || plate) { aRect(0, 404 + drop, 466, 70, 0x8A5A34); aRect(0, 402 + drop, 466, 8, 0xB57A4C); }
      if (bowl) {
        pRamen(233, 382 + drop, 1.5f, left);
        for (int i = 0; i < 3 && left > 0.2f; i++) { float u = fmodf(t * 0.6f + i * 0.33f, 1), y = 336 + drop - u * 40, x = 306 + i * 16; uint32_t c = aMix(bg, 0xFFFFFF, 0.5f * sinf(u * PI)); aLine(x, y, x - 5, y - 12, 5, c); aLine(x - 5, y - 12, x + 3, y - 26, 5, c); }
        break;
      }
      const float y = (plate ? 372 : 356) + drop, s = plate ? 1.7f : 1.55f;
      if (plate) aEll(233, 408 + drop, 84, 13, 0xF2F5F7);
      if (left > 0.04f) {
        pFood(petFood, 233, y, s, bg);
        static const int8_t B[6][3] = { { -34, -14, 18 }, { -38, 8, 17 }, { -12, -30, 20 }, { -14, 22, 21 }, { 12, -20, 24 }, { 16, 16, 26 } };
        int bites = (int)((1 - left) * 7); for (int i = 0; i < min(bites, 6); i++) aDot(233 + B[i][0], y + B[i][1] * (plate ? 0.8f : 1), B[i][2], bg);
        if (plate) aEll(233, 408 + drop, 84, 13, 0xF2F5F7);
        const uint32_t crumb = petFood == FD_GREENS ? 0x4AA552 : petFood == FD_APPLE ? 0xF6E3B8 : 0xD9A066;
        if (bites) for (int i = 0; i < 3; i++) { float u = fmodf(t * 1.1f + i * 0.33f, 1); if (u < 0.85f) aDot(194 + i * 40, y + 20 + u * 44, 4.5f * (1 - u * 0.5f), crumb); }
      }
      break;
    }
    case PA_BATH: pBath(t, min(clampf(e / 700.0f, 0, 1), clampf((1 - k) * 8, 0, 1))); break;
    default: { float m = k < 0.42f ? 1 - clampf((k - 0.08f) / 0.3f, 0, 1) : clampf((k - 0.56f) / 0.12f, 0, 1); m = m * m * (3 - 2 * m); if (m < 0.99f) pSpoon(256 + 210 * m, 330 + 90 * m, 1.35f); break; }
  }
}

// After his face: what he wears, messes, what he's eating, making or thinking about.
void petFaceExtras(float ox, float t) {
  formZ = 1; eyeDrop = 0;
  camMove(ox, petBed() ? aC(0x141A3D) : COL_BG);
  aOx = ox; epBegin();
  if (ST.petOn && !petHidesFace()) {
    if (petBed()) pBedFront(t, bedLight); else petWorn(t);
    if (ox == 0 && careBusy()) petFeedDraw(t);
    if (!petBed() && !lifeBig() && !careBusy()) {
      static const int16_t AT[3][2] = { { 120, 418 }, { 338, 424 }, { 226, 446 } }; static const float S[3] = { 1.3f, 1.1f, 0.8f };
      const int n = min<int>(P.poops, bubbleUp() ? 2 : 3);
      for (int i = 0; i < n; i++) { pPoo(AT[i][0], AT[i][1], S[i]); if (i < 2) { pSmell(AT[i][0] - 6 + i * 12, AT[i][1] - 62 * S[i], t + i); pFly(AT[i][0] + 20, AT[i][1] - 78 * S[i], t + i * 2); } }
    }
    if (ox == 0 && petThinking() && !bubbleUp()) {
      pThought(338, 78, 1.15f, t); const float y = 82 + sinf(t * 2.6f) * 3;
      switch (petNeed()) {
        case PN_MEDICINE: pIcon(IC_MED, 338, y, 0.8f, 0xFFFFFF); break;
        case PN_FOOD: if (lifeKnows(1)) { for (int f = 0; f < FOODS; f++) if (lifeLikes(f) > 0) pFood(f, 338, y, 0.85f, 0xFFFFFF); } else pIcon(IC_FOOD, 338, y, 0.82f, 0xFFFFFF); break;
        case PN_SLEEP: pIcon(IC_BED, 338, y, 0.8f, 0xFFFFFF); break;
        case PN_PLAY: pIcon(IC_PLAY, 338, y, 0.85f, 0xFFFFFF); break;
        default: pIcon(IC_WASH, 338, y, 0.95f, 0xFFFFFF); break;
      }
    }
  }
  petTint = 0;
  if (ox == 0) lifeProps(t);
}

// The egg, hatching, or the empty room when he's away.
static void eggScene(float t) {
  const uint32_t e = millis() - petAnimAt; const float k = P.stageH / STAGE_HOURS[ST_EGG]; const uint8_t crack = k > 0.85f ? 2 : k > 0.6f ? 1 : 0;
  const float wig = petAnim == PA_REFUSE && e < 1200 ? sinf(e / 45.0f) * 9 : sinf(t * (crack ? 11 : 1.7f)) * (crack ? 3 + crack : 2.5f) * (crack && fmodf(t, 3) > 1.2f ? 0 : 1);
  pNest(233, 344, 1); pEgg(233 + wig, 262, 1.25f, lifeEgg(), crack, crack ? 0.35f + 0.65f * fabsf(sinf(t * 1.9f)) : 0);
  aShape(110, 356, [](float x) { float u = (x - 233) / 123; return 372 - 16 * sqrtf(max(0.0f, 1 - u * u)); }, [](float x) { float u = (x - 233) / 123; return 380 + 28 * sqrtf(max(0.0f, 1 - u * u)); }, 0x6B4A24); pNest(233, 372, 1);
}
void drawPetScene(float ox, float t) {
  aOx = ox; epBegin();
  if (P.awayFriend) {                                        // a note on the board
    aFill(0x6B4A34); for (int i = 0; i < 4; i++) aRect(0, 110 + i * 116, 466, 4, 0x55392A);
    tf(233, 210, 1, -4); tQuad(-135, -118, 135, -118, 135, 96, -135, 96, 0xFFF3C4); tDot(0, -106, 12, 0xE5484D); tDot(-4, -110, 4, 0xFFB3B6);
    aText(227, 152, "Gone to stay", 0x4A3520, 4); aText(230, 196, "with a friend.", 0x4A3520, 4);
    char b[24]; snprintf(b, sizeof(b), "love, %s", buddyName); aText(188, 262, b, 0x8A5A10, 2); aBud(322, 286, 0.5f, BM_HAPPY);
    pBtn(233, 372, 214, "Call him home", 0xFFD34D, 0x16202B); return;
  }
  aFill(0x101C22);
  if (petHatching()) { float e = (millis() - petAnimAt) / 1000.0f; pNest(233, 360, 1); pHatch(233, 262, lifeEgg(), e, t); pNest(233, 392, 1); static const int16_t S[4][2] = { { 70, 120 }, { 396, 130 }, { 92, 240 }, { 380, 250 } }; for (int i = 0; i < 4; i++) pTwinkle(S[i][0], S[i][1], 16, t * 2.6f + i); return; }
  eggScene(t);
  float k = P.stageH / STAGE_HOURS[ST_EGG];
  if (!bubbleUp()) aText(233, 432, k > 0.85f ? "Any moment now..." : "Tap to keep it warm", 0xB9C7D0, 2);
}

// ---------------------------------------------------------- the care screen ---
struct CareSpot { int16_t x, y; uint8_t r, icon, act; };
static const CareSpot SPOTS[8] = { { 233, 53, 46, IC_FOOD, CA_MEAL }, { 413, 233, 46, IC_PLAY, CA_STATS }, { 233, 413, 46, IC_WASH, CA_BATH }, { 53, 233, 46, IC_BED, CA_LIGHTS },
                                   { 360, 106, 36, IC_TRAIN, CA_TRAIN }, { 360, 360, 36, IC_MED, CA_MEDICINE }, { 106, 106, 36, IC_BOOKS, CA_MEMORIES }, { 106, 360, 36, IC_COG, CA_SETTINGS } };
static bool spotOn(uint8_t i) { return i == 1 ? GAMES_ON : careAvailable(SPOTS[i].act); }
static uint8_t spotOf(uint8_t a) { return a == CA_MEAL || a == CA_TREAT ? 0 : a == CA_TIDY || a == CA_BATH ? 2 : a == CA_LIGHTS ? 3 : a == CA_TRAIN ? 4 : a == CA_MEDICINE ? 5 : 9; }
static uint8_t weatherSky() { return !wx.valid ? 0 : isRainCode(wx.code) ? 2 : wx.code >= 3 ? 1 : 0; }

static void drawCareMenu(float t) {
  epBegin();
  const bool live = ST.petOn && !P.awayFriend && P.stage != ST_EGG, night = isNight() || petBed();
  pRoom(night, weatherSky());
  if (!ST.petOn || live) {
    const uint8_t has = lifeRoom();
    if (has && (has - 1) / 4 == 0) { tf(142 - 233 * 0.34f, 318 - 480 * 0.34f, 0.34f); if ((has - 1) % 4) pPlantTop((has - 1) % 4, t); pPot(!((has - 1) % 4), ""); }
    else if (has && (has - 1) / 4 == 1) { tf(150 - 196 * 0.24f, 300 - 380 * 0.24f, 0.24f); pUke((has - 1) % 4 == 1); }
    else if (has) { tf(150 - 233 * 0.2f, 318 - 480 * 0.2f, 0.2f); pCards((has - 1) % 4, 0, (has - 1) % 4 == 2); }
    if (live && P.poops) { pPoo(296, 328, 0.6f); if (P.poops > 1) pPoo(176, 340, 0.5f); }
    const uint8_t n = live ? petNeed() : PN_NONE; const bool zz = mood == M_ASLEEP, hungry = n == PN_FOOD, grub = live && (P.clean < 25);
    if (live && P.sick) budCol = 0x7FDCC0;
    const float x = 218, y = 324, s = P.stage == ST_BABY ? 0.72f : P.stage == ST_KID ? 0.86f : 1.02f; auto X = [=](float v) { return x + v * s; }; auto Y = [=](float v) { return y + v * s; };
    aBud(x, y - (zz ? 0 : fabsf(sinf(t * 1.2f)) * 1.5f), s, zz ? BM_SLEEP : n == PN_FOOD || (live && P.sick) ? BM_SAD : grub ? BM_GRIM : BM_SMILE, hungry ? 3 : 0, hungry ? -5 : 0);
    budCol = 0;
    if (grub) { aEll(X(-20), Y(-80), 9 * s, 6 * s, 0x6B4A2A); aEll(X(27), Y(-22), 9 * s, 6 * s, 0x6B4A2A); aEll(X(4), Y(-15), 8 * s, 4 * s, 0x6B4A2A); }
    if (live && P.sick) { aRect(X(-22), Y(-110), 44 * s, 20 * s, 0x8FD0F5, 9 * s); aRect(X(-7), Y(-116), 14 * s, 9 * s, 0x5B92F2, 3 * s); aLine(X(9), Y(-31), X(32), Y(-41), 5 * s, 0xFFFFFF); aDot(X(33), Y(-41), 4 * s, 0xE5484D); }
    if (zz) {
      aShape(X(-45), X(60), [=](float q) { float u = (q - X(-45)) / (105 * s); return Y(-80) - 36 * s * sinf(clampf(u * 1.18f, 0, 1) * PI * 0.72f + 0.2f); }, [=](float q) { float u = (q - X(-45)) / (105 * s); return Y(-82) + (u > 0.8f ? (u - 0.8f) * 60 * s : 0); }, 0x7A6CF0);
      aDot(X(60), Y(-72), 8 * s, 0xFFFFFF); aText(X(66), Y(-98) - fmodf(t * 8, 12), "z", 0xFFFFFF, 2);
    }
    if (n != PN_NONE && !zz) { pThought(298, 180, 0.82f, t); const float q = 183 + sinf(t * 2.6f) * 3; pIcon(n == PN_MEDICINE ? IC_MED : n == PN_FOOD ? IC_FOOD : n == PN_SLEEP ? IC_BED : n == PN_PLAY ? IC_PLAY : IC_WASH, 298, q, 0.6f, 0xFFFFFF); }
  } else if (P.awayFriend) { aRect(172, 176, 122, 92, 0xFFF3C4, 5); aDot(233, 184, 6, 0xE5484D); aText(233, 212, "At a", 0x4A3520, 2); aText(233, 240, "friend's", 0x4A3520, 2); }
  else { pNest(233, 306, 0.6f); pEgg(233 + sinf(t * 1.7f) * 2, 258, 0.68f, lifeEgg(), 0, 0); }
  // round the edge: what he needs, and what you can do about it
  const float V[4] = { P.hunger, P.fun, P.clean, energy }; const uint8_t want = live ? spotOf(careIdx) : 9;
  for (int i = 0; i < 8; i++) {
    const CareSpot& s = SPOTS[i]; const bool on = spotOn(i); aDimK = on ? 1 : 0.34f;
    if (i < 4) { bool low = live && on && V[i] < 25; uint32_t c = gaugeC(V[i]); pGauge(s.x, s.y, s.r, 8, live && on ? V[i] : 0, live && on ? (low ? aMix(0x33454F, c, 0.6f + 0.4f * sinf(t * 6)) : c) : 0x33454F); }
    else aDot(s.x, s.y, s.r, 0x1B2A33);
    pIcon(s.icon, s.x, s.y, s.r / (i < 4 ? 44.0f : 46.0f), 0x1B2A33); aDimK = 1;
    if (on && ((i == 5 && P.sick) || (i == want && millis() - careWantAt < 8000)) && sinf(t * 6) > -0.3f) { aSlX = s.x * AK - 120; aSlY = s.y * AK - 120; aSlice((s.r - 4) * AK, (s.r + 3) * AK, 0, TWO_PI, 0, 36, i == 5 ? 0xFF5A4A : 0xFFD34D); aSlX = aSlY = 0; }
  }
  if (millis() < careMsgUntil) aPill(233, 330, careMsg);
}
static void careBath() {                                     // one tap: tidied up, and washed
  if (P.poops) { P.poops = 0; P.xp += 2; }
  memBond(0.5f); P.clean = 100; P.baths++; P.xp += 2; lifeNote(DL_BATH, 0, 0);
  petGoFace(); careStart(PA_BATH, 6200); petDirty = true;
}
static void careMenuTap(int16_t x, int16_t y) {
  const float X = x / AK, Y = y / AK; int hit = -1; float best = 60 * 60;
  for (int i = 0; i < 8; i++) { float d = (X - SPOTS[i].x) * (X - SPOTS[i].x) + (Y - SPOTS[i].y) * (Y - SPOTS[i].y); if (d < best) { best = d; hit = i; } }
  careMsgUntil = 0;
  if (hit < 0) {                                             // his room: his card, or the egg
    if (!ST.petOn) petNote("Pet mode is off");
    else if (P.awayFriend || P.stage == ST_EGG) { petFaceTap(); if (P.stage != ST_EGG) petGoFace(); }
    else careMode = CM_STATS;
    return;
  }
  const uint8_t a = SPOTS[hit].act;
  if (hit == 6) { careMode = CM_BOOKS; return; }
  if (hit == 7) { menuOpen(); return; }
  if (hit == 1) { if (!GAMES_ON) { petNote("Games are switched off"); return; } careMode = CM_MENU; game = G_NONE; goPage(PG_PLAY, -1); return; }
  if (!ST.petOn) { petNote("Pet mode is off"); return; }
  if (P.awayFriend) { petNote("Call him home first"); return; }
  if (P.stage == ST_EGG) { petNote("He hasn't hatched yet"); return; }
  if (!careAvailable(a)) { petNote(a == CA_MEDICINE ? "He's feeling fine" : a == CA_TRAIN && P.stage < ST_KID ? "He's too little to train" : "Switched off in Settings"); return; }
  if (hit == 0) careMode = CM_FOOD; else if (hit == 2) careBath(); else careDo(a);
}

// ------------------------------------------------------------- the kitchen ----
static void drawKitchen() {
  epBegin(); aFill(0x1F3D36); aText(233, 50, "What's for dinner?", 0xFFFFFF, 2);
  for (int i = 0; i < FOODS; i++) {
    const float x = 109 + (i % 3) * 124, y = 142 + (i / 3) * 142; const uint32_t bg = i > 2 ? 0x7A3F63 : 0x35594F;
    aDot(x, y, 54, bg); pFood(i, x, y, 1.3f, bg); aText(x, y + 71, FOOD_NAMES[i], 0xFFFFFF, 2);
    const int l = lifeLikes(i);
    if (l > 0 && lifeKnows(1)) { pHeart(x + 39, y - 38, 20, 0x1F3D36); pHeart(x + 39, y - 38, 15, 0xFF3D68); }
    if (l < 0 && lifeKnows(2)) { aDot(x + 39, y - 38, 16, 0x16202B); aDot(x + 34, y - 43, 2.4f, 0xFFFFFF); aDot(x + 44, y - 43, 2.4f, 0xFFFFFF); aLine(x + 32, y - 31, x + 39, y - 35, 3, 0xFFFFFF); aLine(x + 39, y - 35, x + 46, y - 31, 3, 0xFFFFFF); }
  }
  aText(233, 418, "Meals on top,", 0xBCD3CB, 2); aText(233, 443, "treats below", 0xBCD3CB, 2);
}
static void kitchenTap(int16_t x, int16_t y) {
  const float X = x / AK, Y = y / AK;
  if (Y < 78 || Y > 398) { careMode = CM_MENU; return; }
  doFood((uint8_t)(clampf((X - 47) / 124, 0, 2) + (Y > 236 ? 3 : 0)));
}

// ---------------------------------------------------------------- his card ----
static const char* stageText(char* b, size_t n) {
  if (ST.petGrowth == 2) { snprintf(b, n, "Level %d", petLevel()); return b; }
  if (P.stage == ST_ADULT && P.form) snprintf(b, n, "%s adult", FORM_NAMES[min<int>(P.form, 5)]); else strlcpy(b, STAGE_NAMES[min<int>(P.stage, 4)], n);
  return b;
}
static void aLeft(float x, float y, const char* s, uint32_t c, uint8_t f) { spr.setTextDatum(ML_DATUM); spr.setTextColor(aC(c)); spr.drawString(s, ax_(x), ay_(y), f); spr.setTextDatum(MC_DATUM); }
static void drawCard35(float t) {
  char b[40]; epBegin(); aFill(0x27306B); aRect(56, 82, 354, 300, 0xF6ECD2, 20); aRect(56, 82, 354, 48, 0x00A9C4, 20); aRect(56, 108, 354, 22, 0x00A9C4); aText(233, 107, "BUDDY LICENCE", 0xFFFFFF, 2);
  aRect(76, 146, 112, 122, 0xFFD9A8, 8); aBud(132, 262, 0.98f, BM_HAPPY);
  aLeft(204, 164, buddyName, 0x16202B, spr.textWidth(buddyName, 4) > 100 ? 2 : 4); aLeft(204, 196, stageText(b, sizeof(b)), 0x6A4A10, 2);
  const uint32_t days = (timeOK && P.birthEpoch && time(nullptr) > (time_t)P.birthEpoch) ? (time(nullptr) - P.birthEpoch) / 86400 + 1 : 1;
  snprintf(b, sizeof(b), "Age %lu day%s", (unsigned long)days, days == 1 ? "" : "s"); aLeft(204, 226, b, 0x3A3F4A, 2);
  snprintf(b, sizeof(b), "Weighs %.1f kg", P.weight); aLeft(204, 254, b, 0x3A3F4A, 2);
  snprintf(b, sizeof(b), "Tricks: %d of %d", learnedTricks(), TRICKS); aLeft(78, 288, b, 0x5F5030, 2);
  for (int i = 0; i < TRICKS; i++) {
    const float x = 104 + i * 51.5f; const bool on = P.trickSkill[i] >= 100; aDot(x, 334, 21, on ? 0xFFC63D : 0xDCCFAE);
    if (on) aStar(x, 335, 14, 0, 0xA86A00); else aText(x, 336, "?", 0x7A6C4C, 2);
  }
  snprintf(b, sizeof(b), "Generation %u", P.generation); aText(233, 410, b, 0xC9D0F5, 2);
}

// ------------------------------------------------------------ on the stage ----
static void drawTraining(float t) {
  epBegin(); pStage();
  char b[40]; const float k = (millis() - trAt) / 1000.0f, X = 233, FY = 366, S = 1.7f, M = FY - 54 * S;
  if (trLearned) {
    aBud(X, FY - fabsf(sinf(t * 7)) * 16, S, BM_HAPPY); const float y = FY - fabsf(sinf(t * 7)) * 16;
    aTri(X + 32, y - 44, X + 62, y - 44, X + 47, y - 16, 0xE5484D); aDot(X + 47, y - 8, 19, 0xFFC63D); aDot(X + 47, y - 8, 12, 0xFFDF85); aConfetti(t, 0x00E5FF);
    snprintf(b, sizeof(b), "%s learned!", TRICK_NAMES[trTrick]); aBigFit(b, X, 74, 34, 270, 0xFFD34D, 0.2f, 5, 0x3A0F2A); aText(X, 430, "Tap to see it", 0xFFFFFF, 2); return;
  }
  const bool trying = !trJudged && k < 1.3f; float x = X, y = FY, up = -HALF_PI; uint8_t m = BM_HAPPY; bool turned = false;
  if (trGood) {
    if (trying) switch (trTrick) {
      case 0: up += TWO_PI * clampf(k / 1.05f, 0, 1); turned = true; m = BM_OPEN; break;
      case 1: y -= fabsf(sinf(k * 6)) * 84; break;
      case 2: m = BM_WINK; break;
      case 3: x += sinf(k * TWO_PI / 1.3f) * 92; up += sinf(k * TWO_PI / 1.3f) * 1.95f; turned = true; break;
      case 4: x += sinf(k * 9) * 34; y -= fabsf(sinf(k * 18)) * 16; break;
      default: m = BM_OPEN; for (int i = 0; i < 3; i++) { tf(); pNote(330 + i * 26, 236, 0xFFD34D, t * 1.5f, i * 0.33f, false); } break;
    }
    else { y -= fabsf(sinf(t * 7)) * 12; if (trJudged) { static const int16_t R[4][3] = { { 120, 392, 60 }, { 170, 410, 80 }, { 300, 408, -70 }, { 350, 390, -50 } }; for (int i = 0; i < 4; i++) pRose(R[i][0], R[i][1], R[i][2]); for (int i = 0; i < 3; i++) { float u = fmodf(t / 1.5f + i * 0.4f, 1); pRose(i == 1 ? 350 : 116 + i * 14, 30 + u * 350, 30); } } }
  } else {                                                   // a fumble
    const float f = clampf((k - 0.65f) / 0.35f, 0, 1); m = BM_O; if (trJudged) { up += 1.48f; } else { up += f * f * 1.48f; if (k < 0.65f) x += sinf(k * 30) * 9; }
    turned = up > -HALF_PI + 0.02f; if (turned) y += 12 * (trJudged ? 1 : f);
  }
  if (turned) { const float fall = trGood ? 0 : (up + HALF_PI) / 1.48f; aBudR(x + fall * 26, M + (y - FY) + fall * 26, S, up, m == BM_OPEN ? BM_OPEN : BM_SMILE); } else aBud(x, y, S, m);
  if (!trGood && !trying) for (int i = 0; i < 3; i++) pTwinkle(312 + i * 32, 236 - (i & 1) * 16, 12, t * 3 + i);
  if (trJudged) {
    if (trGood) { snprintf(b, sizeof(b), "%s!", TRICK_NAMES[trTrick]); aBig(b, X, 66, 34, 0xFFD34D, 0.2f, 5, 0x3A0F2A); } else aText(X, 66, "Meant to do that.", 0xFFFFFF, 2);
    snprintf(b, sizeof(b), "%s: %d%% learned", TRICK_NAMES[trTrick], P.trickSkill[trTrick]); aPill(X, 424, b, 0x3A0F2A); return;
  }
  snprintf(b, sizeof(b), "%s!", TRICK_NAMES[trTrick]); aBig(b, X, 58, 34, 0xFFD34D, 0.2f, 5, 0x3A0F2A);
  for (int i = 0; i < 5; i++) aDot(177 + i * 28, 101, 8, i <= trRound ? 0xFFD34D : 0x7A3A5A);
  if (!trying) { aText(X, 128, "Did he do it?", 0xFFFFFF, 2); pBtn(154, 418, 108, "Nope", 0x5A2440, 0xFFFFFF); pBtn(312, 418, 108, "Yes!", 0x4BD183, 0x0F2A1A); }
}
