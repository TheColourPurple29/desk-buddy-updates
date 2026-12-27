// ============================================================================
//  gameart.h (3.2) - what the games look like: every scene, with Buddy in it.
//  The rules are in games.h, games2.h and games3.h. Positions are in the
//  466 x 466 grid of the approved drawings (see art.h).
// ============================================================================
#pragma once

static const float GK = 466.0f / 240;                        // the rules think in 240, the scenes in 466

// ------------------------------------------------------------------ things ---
static void gCookie(float x, float y, float s, bool gold = false) {
  aDot(x, y + 2 * s, 24 * s, gold ? 0xB97A10 : 0x9B5F2C); aDot(x, y - 1 * s, 23 * s, gold ? 0xFFD34D : 0xD39A5A);
  static const int8_t C[5][2] = { { -9, -8 }, { 8, -4 }, { -2, 8 }, { 10, 9 }, { -12, 5 } };
  for (int i = 0; i < 5; i++) aDot(x + C[i][0] * s, y + C[i][1] * s, 4 * s, gold ? 0xFFF6D0 : 0x5A3418);
}
static void gDonut(float x, float y, float s, uint32_t hole) {
  aDot(x, y + 1 * s, 25 * s, 0xC98B4F); aDot(x, y - 2 * s, 23 * s, 0xFF7EC8); aDot(x, y, 9 * s, hole);
  aLine(x - 16 * s, y - 6 * s, x - 11 * s, y - 9 * s, 3.4f * s, 0xFFFFFF); aLine(x + 3 * s, y - 17 * s, x + 9 * s, y - 15 * s, 3.4f * s, 0xFFFFFF); aLine(x + 15 * s, y + 3 * s, x + 13 * s, y + 9 * s, 3.4f * s, 0xFFFFFF); aLine(x - 8 * s, y + 13 * s, x - 2 * s, y + 15 * s, 3.4f * s, 0xFFFFFF);
}
static void gApple(float x, float y, float s) {
  aLine(x, y - 12 * s, x + 5 * s, y - 25 * s, 4 * s, 0x6B4423); aEll(x + 12 * s, y - 20 * s, 9 * s, 4.5f * s, 0x4EC46A);
  aDot(x - 8 * s, y + 2 * s, 16 * s, 0xE5392F); aDot(x + 8 * s, y + 2 * s, 16 * s, 0xE5392F); aEll(x - 11 * s, y - 4 * s, 4 * s, 7 * s, 0xF49A92);
}
static void gBerry(float x, float y, float s) { aDot(x, y, 18 * s, 0x6B5BFF); aDot(x - 6 * s, y - 6 * s, 5 * s, 0xC8C2FF); aTri(x - 8 * s, y - 17 * s, x + 8 * s, y - 17 * s, x, y - 8 * s, 0x4EC46A); }
static void gChilli(float x, float y, float s) {
  static const int8_t P[5][3] = { { -14, -6, 10 }, { -6, 0, 9 }, { 3, 6, 8 }, { 13, 9, 6 }, { 22, 9, 3 } };
  aLine(x - 18 * s, y - 13 * s, x - 26 * s, y - 22 * s, 6 * s, 0x3F9E52);
  for (int i = 0; i < 4; i++) spr.drawWedgeLine(ax_(x + P[i][0] * s), ay_(y + P[i][1] * s), ax_(x + P[i + 1][0] * s), ay_(y + P[i + 1][1] * s), P[i][2] * s * AK, P[i + 1][2] * s * AK, aC(0xE8302A), aC(0xE8302A));
  aEll(x - 16 * s, y - 9 * s, 4 * s, 2.4f * s, 0xFF9A90);
}
static void gSnack(uint8_t kind, float x, float y, float s, uint32_t bg) {
  switch (kind) { case 0: gCookie(x, y, s); break; case 1: gApple(x, y, s); break; case 2: gDonut(x, y, s, bg); break; case 3: gBerry(x, y, s); break; case 5: gCookie(x, y, s * 1.1f, true); aSpark(x + 20 * s, y - 20 * s, 11 * s, 0xFFFFFF); break; default: gChilli(x, y, s * 1.1f); break; }
}
static void gBug(float x, float y, float s, uint32_t c, bool flat = false) {
  const uint32_t ink = 0x12382A, dk = aMix(c, 0x000000, 0.35f);
  if (flat) { aEll(x, y + 14 * s, 30 * s, 8 * s, c); return; }
  for (int d = -1; d <= 1; d += 2) { aLine(x + d * 18 * s, y - 6 * s, x + d * 32 * s, y - 14 * s, 3.5f * s, ink); aLine(x + d * 18 * s, y + 6 * s, x + d * 34 * s, y + 6 * s, 3.5f * s, ink); aLine(x + d * 16 * s, y + 16 * s, x + d * 28 * s, y + 26 * s, 3.5f * s, ink); aLine(x + d * 6 * s, y - 26 * s, x + d * 14 * s, y - 38 * s, 3 * s, ink); }
  aEll(x, y + 4 * s, 21 * s, 24 * s, c); aLine(x, y - 16 * s, x, y + 27 * s, 2.5f * s, ink);
  for (int d = -1; d <= 1; d += 2) { aDot(x + d * 10 * s, y + 4 * s, 4 * s, dk); aDot(x + d * 8 * s, y + 17 * s, 3.5f * s, dk); }
  aDot(x, y - 20 * s, 13 * s, ink); aDot(x - 5 * s, y - 22 * s, 5 * s, 0xFFFFFF); aDot(x + 6 * s, y - 22 * s, 5 * s, 0xFFFFFF); aDot(x - 4 * s, y - 21 * s, 2.2f * s, 0); aDot(x + 6 * s, y - 21 * s, 2.2f * s, 0);
}
static void gFlower(float x, float y, float s) {
  aLine(x, y + 6 * s, x, y + 38 * s, 5 * s, 0x2F7D3B);
  for (int i = 0; i < 5; i++) { float a = i * 1.2566f; aDot(x + sinf(a) * 13 * s, y - cosf(a) * 13 * s, 10 * s, 0xFF8FD0); }
  aDot(x, y, 9 * s, 0xFFD34D);
}
static void gCrate(float x, float y, float s, float lid) {   // lid: 0 shut .. 1 wide open
  aEll(x, y + 36 * s, 48 * s, 9 * s, 0x5A3A22);
  aRect(x - 42 * s, y - 32 * s, 84 * s, 68 * s, 0xC1824A, 7 * s); aRect(x - 42 * s, y - 32 * s, 84 * s, 13 * s, 0xDBA066, 6 * s); aRect(x - 7 * s, y - 32 * s, 14 * s, 68 * s, 0xE7BD86);
  aRect(x - 36 * s, y + 8 * s, 20 * s, 20 * s, 0xA56A37, 3 * s); aBig("?", x - 26 * s, y + 18 * s, 12 * s, 0xF3D9B4, 0.18f);
  if (lid < 0.05f) aRect(x - 47 * s, y - 40 * s, 94 * s, 13 * s, 0xA56A37, 5 * s);
  else { float a = lid * 0.9f; aLine(x - 42 * s, y - 36 * s, x - 42 * s + cosf(a) * 84 * s * (1 - lid * 0.45f), y - 36 * s - sinf(a) * 84 * s * (1 - lid * 0.45f), 11 * s, 0xA56A37); }
}
static void gHand(uint8_t k, float x, float y, float s) {    // rock, paper, scissors
  if (k == 0) { aEll(x, y + 10 * s, 44 * s, 36 * s, 0x7F8D97); aEll(x - 6 * s, y + 2 * s, 38 * s, 30 * s, 0xA9B6BE); aEll(x - 16 * s, y - 8 * s, 14 * s, 8 * s, 0xD3DCE1); }
  else if (k == 1) { aRect(x - 32 * s, y - 40 * s, 64 * s, 80 * s, 0xF7F9FB, 7 * s); for (int i = 0; i < 4; i++) aRect(x - 20 * s, y - 24 * s + i * 15 * s, 40 * s, 4 * s, 0x9FB4C4); }
  else {
    aRing(x - 20 * s, y + 36 * s, 12 * s, 8 * s, 0xFF5A4A); aRing(x + 20 * s, y + 36 * s, 12 * s, 8 * s, 0xFF5A4A);
    aLine(x - 14 * s, y + 24 * s, x + 22 * s, y - 40 * s, 11 * s, 0xD0DEE7); aLine(x + 14 * s, y + 24 * s, x - 22 * s, y - 40 * s, 11 * s, 0xEEF6FA); aDot(x, y, 4 * s, 0x5B6B75);
  }
}
static void gTuft(float x, float y, uint32_t c) { aLine(x, y, x - 6, y - 11, 4, c); aLine(x, y, x, y - 14, 4, c); aLine(x, y, x + 6, y - 11, 4, c); }
static void gHeart(float x, float y, float r, uint32_t c) { aDot(x - r * 0.48f, y - r * 0.25f, r * 0.55f, c); aDot(x + r * 0.48f, y - r * 0.25f, r * 0.55f, c); aTri(x - r * 0.98f, y, x + r * 0.98f, y, x, y + r, c); aRect(x - r * 0.5f, y - r * 0.2f, r, r * 0.3f, c); }
static void gCard(float x, float y, float w, float h) { aRect(x, y, w, h, 0xE7556B, 10); aRect(x + 6, y + 6, w - 12, h - 12, 0xFFD0D6, 7); aRect(x + 8.5f, y + 8.5f, w - 17, h - 17, 0xE7556B, 6); aSpark(x + w / 2, y + h / 2, w * 0.25f, 0xFFD0D6); }

// ------------------------------------------------------ shared: menu, intro ---
struct GameInfo { uint32_t bg; const char *how1, *how2; };
static const GameInfo GINFO[] = {
  { 0, "", "" },
  { 0x4B2A63, "Tap the food to feed me.", "Streaks count double!" },
  { 0x8A1E2A, "Watch which box I'm in,", "then find me!" },
  { 0x174A7C, "Pick one. First to three!", "I learn your habits..." },
  { 0x12525E, "Think of something.", "I'll guess what it is." },
  { 0x24463A, "Three in a row wins.", "Your 4th rubs out your 1st." },
  { 0x5A3A8A, "Tap to jump. Hold for higher.", "Coins make me quick!" },
  { 0x1D2A3A, "Watch the shapes light up,", "then tap them in order." },
  { 0x3F7F34, "Bop the bugs, not the flowers.", "Gold ones are worth three!" },
  { 0x1F5B4A, "Turn over two cards at once.", "Find all the pairs!" },
  { 0x27306B, "Tap to hop to the planet", "and back. Miss the spikes!" },
  { 0x2F7D46, "Tap when the ball", "meets the ring!" },
  { 0x35509A, "Flick it through the big", "sticks. Mind the wind!" },
  { 0xC4587E, "Tap to drop each layer.", "The overhang gets cut off!" },
  { 0x1F4FA8, "Slide to pick, lift to drop.", "Four in a row wins!" },
  { 0x7A4A22, "Tip me to roll to the star.", "Don't fall down the holes!" },
};
static void gBest(uint8_t g, char* b, size_t n) {
  b[0] = 0;
  switch (g) {
    case G_SNACK: if (bestSnack) snprintf(b, n, "Best: %u", bestSnack); break;
    case G_HIDE:  if (bestHide) snprintf(b, n, "Best: %u in a row", bestHide); break;
    case G_RPS:   if (rpsWins + rpsLosses) snprintf(b, n, "You %u - %u me", rpsWins, rpsLosses); break;
    case G_20Q:   if (q20Got + q20Missed) snprintf(b, n, "I got %u, you stumped me %u", q20Got, q20Missed); break;
    case G_TTT:   if (tttW + tttL + tttD) snprintf(b, n, "You %u - %u me", tttW, tttL); break;
    case G_RUN:   if (bestRun) snprintf(b, n, "Best: %u", bestRun); break;
    case G_SAYS:  if (bestSays) snprintf(b, n, "Best: %u in a row", bestSays); break;
    case G_BOP:   if (bestBop) snprintf(b, n, "Best: %u", bestBop); break;
    case G_PAIRS: for (int i = 2; i >= 0; i--) if (bestPairs[i]) { snprintf(b, n, "Best: %u turns", bestPairs[i]); break; } break;
    case G_LOOP:  if (NB.loop) snprintf(b, n, "Best: %u", NB.loop); break;
    case G_SIX:   if (NB.six) snprintf(b, n, "Best: %u runs", NB.six); break;
    case G_FOOTY: if (NB.footy) snprintf(b, n, "Best: %u", NB.footy); break;
    case G_STACK: if (NB.stack) snprintf(b, n, "Best: %u layers", NB.stack); break;
    case G_FOUR:  if (NB.fourW + NB.fourL + NB.fourD) snprintf(b, n, "You %u - %u me", NB.fourW, NB.fourL); break;
    case G_MAZE:  if (NB.maze) snprintf(b, n, "Best: %u stars", NB.maze); break;
    default: break;
  }
}
static void gBall(float x, float y, float r, float spin); static void gBat(float x, float y, float deg, float s); static void gFooty(float x, float y, float s, float a); static void gLayer(float x, float y, float w, uint8_t c); static void gDisc(float x, float y, bool you, bool lit);
static void gIcon(uint8_t g, float x, float y, float s, float t) {            // about 80 wide at s = 1
  const uint32_t bg = GINFO[g].bg;
  switch (g) {
    case G_SNACK: gCookie(x, y, 1.2f * s); break;
    case G_HIDE:  aBud(x, y + 4 * s, 0.5f * s, BM_SMILE); gCrate(x, y + 14 * s, 0.66f * s, 0); break;
    case G_RPS:   gHand(2, x, y - 4 * s, 0.66f * s); break;
    case G_20Q:   aEll(x, y - 4 * s, 34 * s, 28 * s, 0xFFFFFF); aTri(x - 18 * s, y + 14 * s, x - 2 * s, y + 20 * s, x - 20 * s, y + 32 * s, 0xFFFFFF); aBig("?", x, y - 4 * s, 30 * s, bg, 0.2f); break;
    case G_TTT:   for (int k = -1; k <= 1; k += 2) { aLine(x + k * 10 * s, y - 30 * s, x + k * 10 * s, y + 30 * s, 3.5f * s, 0xF2F5EE); aLine(x - 30 * s, y + k * 10 * s, x + 30 * s, y + k * 10 * s, 3.5f * s, 0xF2F5EE); }
                  aLine(x - 27 * s, y - 27 * s, x - 15 * s, y - 15 * s, 4.5f * s, 0xFFE14D); aLine(x - 15 * s, y - 27 * s, x - 27 * s, y - 15 * s, 4.5f * s, 0xFFE14D); aRing(x, y, 7 * s, 4 * s, 0x7FE9F7); aLine(x + 27 * s, y + 27 * s, x + 15 * s, y + 15 * s, 4.5f * s, 0xFFE14D); aLine(x + 15 * s, y + 27 * s, x + 27 * s, y + 15 * s, 4.5f * s, 0xFFE14D); break;
    case G_RUN:   aBud(x - 8 * s, y + 28 * s - fabsf(sinf(t * 4)) * 14 * s, 0.5f * s, BM_OPEN, 4, 0); aLine(x - 36 * s, y + 30 * s, x + 36 * s, y + 30 * s, 4 * s, 0x5FC487); aEll(x + 28 * s, y + 24 * s, 9 * s, 8 * s, 0xB9B4C6); break;
    case G_SAYS:  { static const uint32_t C[4] = { 0xFF4B40, 0x3DA5FF, 0x2EE07A, 0xFFC21A }; for (int p = 0; p < 4; p++) aDot(x + ((p == 1 || p == 2) ? 16 : -16) * s, y + (p >= 2 ? 16 : -16) * s, 14 * s, ((int)(t * 2) % 4) == p ? C[p] : aMix(C[p], bg, 0.45f)); break; }
    case G_BOP:   gBug(x, y + 4 * s, 0.95f * s, 0xFFC21A); break;
    case G_PAIRS: gCard(x - 34 * s, y - 24 * s, 36 * s, 48 * s); aRect(x + 1 * s, y - 24 * s, 36 * s, 48 * s, 0xFFF8EA, 6 * s); gHeart(x + 19 * s, y, 11 * s, 0xFF5A6E); break;
    case G_LOOP:  aDot(x, y, 36 * s, 0x6F7CF0); aDot(x, y, 31 * s, bg); aDot(x, y, 14 * s, 0xEE9A5C); aDot(x - 4 * s, y - 4 * s, 9 * s, 0xFFC98A); { float a = t * 1.6f; aDot(x + cosf(a) * 23 * s, y + sinf(a) * 23 * s, 8 * s, ST.eyeColor & 0xFFFFFF); aSpark(x + cosf(a + 2.6f) * 23 * s, y + sinf(a + 2.6f) * 23 * s, 8 * s, 0xFFD34D); } break;
    case G_SIX:   gBat(x + 22 * s, y + 38 * s, -28, 0.55f * s); gBall(x + 14 * s, y - 18 * s, 10 * s, t * 3); break;
    case G_FOOTY: for (int d = -1; d <= 1; d += 2) { aRect(x + d * 14 * s - 2.5f * s, y - 36 * s, 5 * s, 66 * s, 0xFFFFFF); aRect(x + d * 32 * s - 2.5f * s, y - 16 * s, 5 * s, 46 * s, 0xFFFFFF); } gFooty(x, y - 2 * s, 0.62f * s, 0.5f); break;
    case G_STACK: aRect(x - 34 * s, y + 24 * s, 68 * s, 5 * s, 0xFFFFFF, 2); for (int i = 0; i < 3; i++) { static const uint32_t C[3] = { 0xFF8FB8, 0x8A5A3A, 0xFFF1D6 }; float w = (54 - i * 8) * s, yy = y + (8 - i * 17) * s; aRect(x - w / 2 + (i == 1 ? 3 : 0), yy, w, 17 * s, C[i], 4 * s); aRect(x - w / 2 + (i == 1 ? 3 : 0), yy, w, 6 * s, aMix(C[i], 0xFFFFFF, 0.6f), 3 * s); } aDot(x, y - 32 * s, 6 * s, 0xE5392F); break;
    case G_FOUR:  aRect(x - 36 * s, y - 28 * s, 72 * s, 56 * s, 0x5B92F2, 9 * s); for (int i = 0; i < 6; i++) { static const uint8_t C[6] = { 0, 2, 1, 1, 1, 2 }; float X = x + (i % 3 - 1) * 22 * s, Y = y + (i / 3 ? 13 : -12) * s; aDot(X, Y, 9.5f * s, C[i] == 0 ? 0x163A7E : C[i] == 1 ? 0xFFC63D : (ST.eyeColor & 0xFFFFFF)); } break;
    case G_MAZE:  aDot(x, y, 36 * s, 0xC98745); aDot(x, y, 31 * s, 0xE8C48F); aDot(x, y, 22 * s, 0xC98745); aDot(x, y, 17 * s, 0xE8C48F); aRect(x - 6 * s, y - 24 * s, 12 * s, 10 * s, 0xE8C48F); aSpark(x, y, 11 * s, 0xF09A00); { float a = 1.57f + sinf(t * 1.5f) * 0.9f; aDot(x + cosf(a) * 26.5f * s, y + sinf(a) * 26.5f * s, 5 * s, ST.eyeColor & 0xFFFFFF); } break;
    default: break;
  }
}
static const uint8_t GMENU[] = { G_LOOP, G_SIX, G_FOOTY, G_STACK, G_FOUR,
#if BUDDY_S3
                                 G_MAZE,
#endif
                                 G_SNACK, G_HIDE, G_BOP, G_RUN, G_TTT, G_RPS, G_SAYS, G_PAIRS, G_20Q };
#define GMENU_N ((int)sizeof(GMENU))
#define GMENU_PAGES ((GMENU_N + 3) / 4)
static const char* gShortName(uint8_t g) { return g == G_RPS ? "Rock paper" : g == G_TTT ? "Noughts" : GAME_NAMES[g]; }
static void gLevelText(uint8_t g, char* b, size_t n) { if (ST.gameLevel == 3 && g && g != G_20Q) snprintf(b, n, "Level %d", gameLevelNum(g - 1)); else strlcpy(b, GLEVEL_NAMES[ST.gameLevel % 4], n); }

void drawPlayMenu() {
  const float t = millis() / 1000.0f; char b[40];
  aFill(0x101820); aText(233, 58, "Pick a game", 0xFFD34D, 2);
  const int likes = (int)roundf(affection / 20.0f);           // how much he likes you
  for (int i = 0; i < 5; i++) gHeart(233 + (i - 2) * 24, 27, 9, i < likes ? 0xFF3D68 : 0x3A2430);
  const int pg = gMenu / 4;
  for (int i = 0; i < 4; i++) {
    int k = pg * 4 + i; if (k >= GMENU_N) break;
    uint8_t g = GMENU[k]; float x = i & 1 ? 238 : 94, y = i & 2 ? 214 : 84;
    aRect(x, y, 134, 122, GINFO[g].bg, 22); gIcon(g, x + 67, y + 50, 0.92f, t);
    aText(x + 67, y + 106, gShortName(g), 0xFFFFFF, 1);
  }
  aTri(66, 194, 66, 230, 42, 212, 0x7FE9F7); aTri(400, 194, 400, 230, 424, 212, 0x7FE9F7);
  for (int i = 0; i < GMENU_PAGES; i++) aDot(233 + (i - (GMENU_PAGES - 1) / 2.0f) * 18, 354, i == pg ? 6 : 4.5f, i == pg ? 0x00E5FF : 0x5B6B78);
  aRect(140, 372, 186, 38, 0x24323C, 19); snprintf(b, sizeof(b), "%s", GLEVEL_NAMES[ST.gameLevel % 4]); aText(233, 391, b, 0xFFFFFF, 2);
}
static void drawIntro(float t) {
  char b[44]; const uint32_t bg = GINFO[game].bg;
  aFill(bg); aDot(233, 180, 128, aMix(bg, 0xFFFFFF, 0.1f));
  aBigFit(GAME_NAMES[game], 233, 66, 27, 330, 0xFFFFFF, 0.2f);
  gIcon(game, 233, 176, 1.9f, t);
  aText(233, 288, GINFO[game].how1, 0xFFFFFF, 2); aText(233, 322, GINFO[game].how2, 0xFFE27A, 2);
  gBest(game, b, sizeof(b)); char l[16]; gLevelText(game, l, sizeof(l)); char c[64]; snprintf(c, sizeof(c), b[0] ? "%s   %s" : "%s%s", l, b); aText(233, 354, c, aMix(bg, 0xFFFFFF, 0.65f), 1);
  float p = 1 + 0.04f * sinf(t * 5); aRect(233 - 68 * p, 396 - 22 * p, 136 * p, 44 * p, 0xFFFFFF, 22); aText(233, 397, "Play", 0x16202B, 2);
}
static void drawCount() {                                    // 3, 2, 1
  uint32_t e = millis() - gAt; int n = e / GCOUNT_MS; float k = (e % GCOUNT_MS) / (float)GCOUNT_MS;
  aFill(0x0F6B70); aDot(233, 233, 200, 0x158A90); aDot(233, 233, 146, 0x1BA6AC);
  static const char* C[4] = { "3", "2", "1", "GO!" }; if (n > 3) n = 3;
  float z = k < 0.2f ? 0.6f + k * 2.6f : 1.12f - (k - 0.2f) * 0.15f;
  aBig(C[n], 233, 190, (n == 3 ? 92 : 122) * z, 0xFFFFFF, 0.2f, 7, 0x0A4448);
  float hop = sinf(min(1.0f, k * 1.7f) * PI) * 22; for (int s = -1; s <= 1; s += 2) aArm(233 + s * 50, 356 - hop, 233 + s * 88, 312 - hop * 1.4f, 1.1f);
  aBud(233, 416 - hop, 1.15f, BM_OPEN);
}
// line1: how it went. line2: the best, or all-time.
void drawResult(const char* line1, const char* line2) {
  const float t = (millis() - gAt) / 1000.0f;
  aFill(0x1D2F6B); aRays(233, 250, t * 0.4f, 0x2A4290);
  if (gStars == 3) aConfetti(t + 1, 0x00E5FF);
  static const int16_t S[3][4] = { { 132, 122, 42, -14 }, { 233, 96, 54, 0 }, { 334, 122, 42, 14 } };
  for (int i = 0; i < 3; i++) {
    float z = clampf((t - 0.15f - i * 0.28f) * 5, 0, 1); z = z < 1 ? z * 1.25f : 1;
    aStar(S[i][0], S[i][1], S[i][2] * 0.96f, S[i][3], 0x46588F); if (i < gStars && z > 0) aStar(S[i][0], S[i][1], S[i][2] * z, S[i][3], 0xFFD34D);
  }
  aBigFit(line1, 233, 192, 34, 350, 0xFFFFFF, 0.2f);
  if (gNewBest) { char b[48]; snprintf(b, sizeof(b), "New best! %s", line2); aText(233, 234, b, 0xFFD34D, 2); } else aText(233, 234, line2, 0xB9C6EE, 2);
  if (ST.gameLevel == 3 && gLevelMove) { char b[32]; snprintf(b, sizeof(b), gLevelMove > 0 ? "Getting harder! Level %d" : "Going easier: level %d", gameLevelNum(game - 1)); aText(233, 260, b, gLevelMove > 0 ? 0x7CFF9B : 0x7FE9F7, 1); }
  aBud(233, 384 - (gStars > 1 ? fabsf(sinf(t * 4.5f)) * 14 : 0), 1.08f, gStars == 3 ? BM_HAPPY : gStars == 2 ? BM_HAPPY : BM_SMILE);
  aRect(120, 390, 108, 44, 0xFFFFFF, 22); aText(174, 412, "Again", 0x16202B, 2);
  aRect(238, 390, 108, 44, 0x3A529E, 22); aText(292, 412, "Games", 0xFFFFFF, 2);
}

// ------------------------------------------------------------ snack attack ---
static void drawSnackGame(float t) {
  const uint32_t now = millis(); char b[12];
  if (gState == GS_RESULT) { snprintf(b, sizeof(b), "%d", gScore); char l[28]; snprintf(l, sizeof(l), "%d POINTS", gScore); snprintf(b, sizeof(b), "Best: %u", bestSnack); drawResult(l, gNewBest ? "Yum!" : b); return; }
  aFill(0x3A1F4D); aDot(233, 260, 222, 0x4B2A63);
  float lx = 0, ly = 0, nd = 1e9f; bool open = false;
  for (int i = 0; i < SNACKS; i++) {                         // he watches the closest one
    const Snack& s = snacks[i]; if (!s.on) continue;
    if (s.fly) { open = true; nd = 0; lx = clampf((s.fx - 120) / 14, -6, 6); ly = clampf((s.fy - 150) / 14, -6, 5); continue; }
    float x, y; snackXY(s, x, y); float d = fabsf(x - 120) + fabsf(y - 100); if (s.kind != 4 && d < nd) { nd = d; lx = clampf((x - 120) / 14, -6, 6); ly = clampf((y - 150) / 14, -6, 5); }
  }
  bool hot = now < hotUntil, chew = now < chewUntil; float wob = hot ? sinf(t * 40) * 4 : 0, sq = chew ? sinf(now / 45.0f) * 3 : 0;
  if (hot) budCol = 0xFF6A4A;
  aBud(233 + wob, 420 + sq, 2.4f, hot ? BM_X : open ? BM_OPEN : chew ? (sinf(now / 55.0f) > 0 ? BM_HAPPY : BM_SMILE) : BM_SMILE, lx, ly);
  budCol = 0;
  if (hot) for (int i = 0; i < 3; i++) { float k = fmodf(t * 1.4f + i * 0.33f, 1); aDot(233 + (i - 1) * 46, 180 - k * 70, 8 + k * 12, aMix(0xE8E0EE, 0x3A1F4D, k)); }
  for (int i = 0; i < SNACKS; i++) {
    const Snack& s = snacks[i]; if (!s.on) continue; float x, y;
    if (s.fly) { float k = s.fk * s.fk; x = s.fx * GK + (233 - s.fx * GK) * k; y = s.fy * GK + (346 - s.fy * GK) * k; gSnack(s.kind, x, y, 1.15f - 0.6f * s.fk, 0x4B2A63); }
    else { snackXY(s, x, y); float f = clampf((s.life - s.age) / 0.6f, 0, 1), in = min(1.0f, s.age * 5); gSnack(s.kind, x * GK, y * GK + sinf(t * 3 + i) * 4, (0.45f + 0.7f * f) * in, 0x4B2A63); }
  }
  aTimeRing((gEnd - now) / (SNACK_SECS * 1000.0f), 0x59E08A);
  snprintf(b, sizeof(b), "%d", gScore); aBig(b, 233, 78, 40, 0xFFFFFF, 0.2f, 5, 0x2A1438);
  if (gMult() > 1) { snprintf(b, sizeof(b), "x%d", gMult()); aPill(320, 78, b, 0xFF5A6E); }
}

// ---------------------------------------------------------- hide and seek ---
static void drawHideGame(float t) {
  char b[24];
  if (gState == GS_RESULT) { snprintf(b, sizeof(b), "FOUND %d", gScore); char c[24]; snprintf(c, sizeof(c), "Best: %u in a row", bestHide); drawResult(gScore ? b : "TRICKED YOU!", gNewBest ? "Eagle eyes!" : c); return; }
  uint32_t e = millis() - gAt;
  aFill(0x2A1033); aTri(233, -30, 40, 380, 426, 380, 0x4A2F4A);
  aRect(0, 320, 466, 146, 0xB9783F); for (int i = 0; i < 3; i++) aRect(0, 356 + i * 36, 466, 3, 0x8F5A2C); aEll(233, 352, 190, 34, 0xC58A54);
  float k = gState == GS_SHUFFLE ? clampf(e / (float)swapMs, 0, 1) : 0; k = k * k * (3 - 2 * k);
  // the peek: if you wait, his lid lifts for a moment
  float peek = 0; if (gState == GS_PICK && e > 5000) { uint32_t q = (e - 5000) % 4000; if (q < 700) peek = sinf(q / 700.0f * PI) * 0.3f; }
  for (int pass = 0; pass < 3; pass++)                       // back to front
    for (int i = 0; i < 3; i++) {
      float x = SLOT_X[boxSlot[i]], y = 0; int layer = 1;
      if (gState == GS_SHUFFLE && (i == swapA || i == swapB)) { int o = i == swapA ? swapB : swapA; x += (SLOT_X[boxSlot[o]] - x) * k; y = (i == swapA ? -1 : 1) * sinf(PI * k) * 20; layer = i == swapA ? 0 : 2; }
      if (layer != pass) continue;
      x *= GK; y = 324 + y * GK * 0.9f; const bool his = i == buddyBox;
      float up = 0;                                          // how far he's out of his box
      if (his) { if (gState == GS_SHOW) up = e > 1100 ? 1 - (e - 1100) / 300.0f : 1; else if (gState == GS_REVEAL) up = min(1.0f, e / 160.0f); else if (gState == GS_PICK) up = peek; }
      float shake = gState == GS_REVEAL && !foundIt && boxSlot[i] == pickedSlot ? sinf(t * 30) * 4 : 0;
      if (up > 0.02f) aBud(x, y + 46 - 74 * up, 0.76f, up < 0.5f ? BM_SMILE : gState == GS_REVEAL && !foundIt ? BM_HAPPY : BM_HAPPY, peek ? sinf(t * 6) * 4 : 0, 0);
      float lid = his ? up : gState == GS_REVEAL && boxSlot[i] == pickedSlot ? min(1.0f, e / 160.0f) : 0;
      gCrate(x + shake, y, 1.12f, lid);
    }
  for (int s = 0; s < 2; s++) {                              // curtains
    auto Q = [&](float v) { return s ? 466 - v : v; };
    aTri(Q(0), 0, Q(150), 0, Q(0), 330, 0xA3202F); aTri(Q(150), 0, Q(0), 330, Q(112), 110, 0xA3202F); aTri(Q(112), 110, Q(0), 330, Q(56), 230, 0xA3202F);
    for (int i = 0; i < 3; i++) aLine(Q(30 + i * 36), 0, Q(10 + i * 20), 230 - i * 50, 9, 0x7C1522);
  }
  aRect(0, 0, 466, 26, 0x7C1522);
  const char* top = gState == GS_SHOW ? "Watch me..." : gState == GS_PICK ? "Which box?" : gState == GS_REVEAL ? (foundIt ? "Found me!" : "Not that one!") : nullptr;
  if (top) aPill(233, 92, top); else { snprintf(b, sizeof(b), "Round %d", gScore + 1); aPill(233, 92, b); }
  snprintf(b, sizeof(b), "Found: %d", gScore); aPill(233, 420, b, 0x6B4423);
}

// ------------------------------------------------------ rock paper scissors ---
static void drawRpsGame(float t) {
  char b[24], c[36];
  if (gState == GS_RESULT) { bool w = rpsScoreYou > rpsScoreMe; snprintf(b, sizeof(b), w ? "YOU WIN %d-%d" : "I WIN %d-%d", max(rpsScoreYou, rpsScoreMe), min(rpsScoreYou, rpsScoreMe)); snprintf(c, sizeof(c), "All time: you %u, me %u", rpsWins, rpsLosses); drawResult(b, c); return; }
  const uint32_t O = 0xC2501A, B = 0x174A7C;
  aFill(B); aTri(0, 0, 466, 0, 466, 466, O); aLine(-6, -6, 472, 472, 9, 0xFFFFFF);
  for (int i = 0; i < 3; i++) { aDot(206 + i * 27, 46, 9, i < rpsScoreMe ? 0xFFD34D : 0x8D3A13); aDot(206 + i * 27, 392, 9, i < rpsScoreYou ? 0xFFD34D : 0x2B5F92); }
  uint32_t e = millis() - gAt;
  if (gState == GS_CHOOSE) {
    aBud(318, 206, 1.05f, BM_SMILE, -5, 4);
    for (int i = 0; i < 3; i++) { float x = 109 + i * 124, y = 296; aDot(x, y, 53, 0xFFFFFF); aDot(x, y, 48, 0x24323C); gHand(i, x, y - 4, 0.72f); }
    aPill(100, 196, "You", 0x0F3560);
  } else if (gState == GS_SHAKE) {
    float bob = -fabsf(sinf(e / 1000.0f * 7.5f)) * 30;
    aBud(330, 236, 1.3f, BM_GRIM); gHand(0, 236, 176 + bob, 0.9f); gHand(0, 138, 318 + bob, 1.15f);
    aBig(e < 430 ? "ROCK" : e < 860 ? "PAPER" : "SCISSORS", 233, 346, 36, 0xFFFFFF, 0.21f, 5, 0x0B2A4A);
  } else {
    int r = (3 + rpsYou - rpsMe) % 3; float z = 1 + 0.06f * sinf(t * 7), pop = min(1.0f, e / 140.0f);
    aBud(332, 236 - (r == 2 ? fabsf(sinf(t * 7)) * 12 : 0), 1.3f, r == 2 ? BM_HAPPY : r == 1 ? BM_O : BM_SMILE);
    gHand(rpsMe, 228, 170, 0.9f * pop); gHand(rpsYou, 138, 306, 1.2f * pop); aText(120, 214, "You", 0xFFFFFF, 2);
    aBigFit(r == 1 ? "YOU WIN!" : r == 2 ? "I WIN!" : "DRAW!", 316, 322, 30 * z, 236, 0xFFFFFF, 0.21f, 5, r == 1 ? 0x0B2A4A : 0x7A2C08);
  }
}

// ------------------------------------------------------------ 20 questions ---
static void gBubble(const char* s, uint8_t f, uint32_t ink = 0x16202B) {
  aRect(66, 60, 334, 142, 0xFFFFFF, 56); aTri(206, 198, 262, 198, 236, 232, 0xFFFFFF);
  static char l[4][44]; int n = wrapText(s, 2, 152, l, 4);
  if (f == 4 && n == 1 && spr.textWidth(l[0], 4) <= 150) { aText(233, 131, l[0], ink, 4); return; }
  for (int i = 0; i < n; i++) aText(233, 131 + (i - (n - 1) / 2.0f) * 35, l[i], ink, 2);
}
static void drawQ20Game(float t) {
  char b[64], c[36];
  if (gState == GS_RESULT) {
    if (gScore) { snprintf(b, sizeof(b), "%s!", Q20_T[qCat][qGuess].name); snprintf(c, sizeof(c), "I got it in %d question%s", gScore, gScore == 1 ? "" : "s"); }
    else { strlcpy(b, "STUMPED ME!", sizeof(b)); snprintf(c, sizeof(c), "Me %u - you %u", q20Got, q20Missed); }
    drawResult(b, c); return;
  }
  aFill(0x12323A); aDot(233, 330, 170, 0x17414B);
  if (gState == GS_Q_CAT) {
    gBubble("Think of something... Which is it?", 2);
    static const uint32_t K[3] = { 0x8A5A2C, 0x2C7A44, 0x2A6A9A };
    for (int i = 0; i < 3; i++) aDot(109 + i * 124, 300, 54, K[i]);
    aDot(109, 306, 17, 0xFFE3BC); for (int k = 0; k < 4; k++) aDot(109 + (k - 1.5f) * 15, 278 - (k == 1 || k == 2 ? 8 : 0), 7.5f, 0xFFE3BC);
    aLine(233, 332, 233, 296, 5, 0xBFF0C4); aEll(220, 290, 18, 11, 0x8BE09A); aEll(246, 280, 18, 11, 0x8BE09A); aDot(233, 268, 9, 0x8BE09A);
    aTri(331, 292, 383, 292, 357, 332, 0x9FDCFF); aTri(343, 272, 371, 272, 383, 292, 0xDFF4FF); aTri(343, 272, 331, 292, 383, 292, 0xDFF4FF);
    for (int i = 0; i < 3; i++) aText(109 + i * 124, 372, Q20_CATS[i], 0xFFFFFF, 1);
    aBud(233, 456, 0.62f, BM_SMILE, 0, -5);
    return;
  }
  const bool guess = gState == GS_Q_GUESS, think = gState == GS_Q_THINK;
  if (think) { snprintf(b, sizeof(b), "Hmm%.*s", 1 + ((int)(t * 4)) % 3, "..."); gBubble(b, 4); }
  else if (guess) { const char* nm = Q20_T[qCat][qGuess].name; snprintf(b, sizeof(b), "%s%s%s?", qRemembered ? "Your favourite, " : "Is it ", q20Article(nm), nm); gBubble(b, 4, 0x0B6E7E); }
  else gBubble(Q20_Q[qCat][qCur], 4);
  float r = sinf(t * 2.1f) * 5;
  aBud(233 + r, 410, 1.5f, think ? BM_GRIM : guess ? BM_HAPPY : BM_O, think ? sinf(t * 2.6f) * 6 : 0, -7);
  if (!think) {
    aDot(76, 300, 46, 0xE5483D); aText(76, 301, "No", 0xFFFFFF, 4); aDot(390, 300, 46, 0x1F9D55); aText(390, 301, "Yes", 0xFFFFFF, 4);
    if (!guess) aPill(233, 426, "Not sure? Tap me", 0x0B2228, 0xFFFFFF, 1);
  }
  snprintf(c, sizeof(c), "%d of 20", min(20, qNum + 1)); aText(233, 38, c, 0x8FD6DE, 2);
}

// ------------------------------------------------------ noughts and crosses ---
static void drawTttGame(float t) {
  char b[40];
  if (gState == GS_RESULT) { snprintf(b, sizeof(b), "You %u - %u me", tttW, tttL); drawResult(gScore == 1 ? "YOU WIN!" : gScore == 2 ? "I WIN!" : "A DRAW!", b); return; }
  const uint32_t W = 0xF2F5EE, bg = 0x24463A;
  aFill(bg); aEll(140, 130, 120, 36, 0x2B4E41); aEll(330, 340, 130, 40, 0x2B4E41);
  aLine(184, 92, 181, 372, 7, 0xDCE4DA); aLine(284, 91, 287, 374, 7, 0xDCE4DA); aLine(82, 184, 384, 181, 7, 0xDCE4DA); aLine(82, 284, 384, 287, 7, 0xDCE4DA);
  int fade = tttFading();
  for (int i = 0; i < 9; i++) if (tb[i]) {
    float x = 134 + (i % 3) * 100, y = 134 + (i / 3) * 100, k = i == fade ? 0.55f + 0.4f * sinf(t * 5) : 0;
    if (tb[i] == 1) { uint32_t c = aMix(W, bg, k); aLine(x - 28, y - 27, x + 27, y + 28, 9, c); aLine(x + 28, y - 28, x - 28, y + 26, 9, c); } else aRing(x, y, 30, 9, aMix(0x7FE9F7, bg, k));
  }
  if (gState == GS_T_END && tWinLine >= 0) {
    const uint8_t* L = TLINES[tWinLine]; float x0 = 134 + (L[0] % 3) * 100, y0 = 134 + (L[0] / 3) * 100, x1 = 134 + (L[2] % 3) * 100, y1 = 134 + (L[2] / 3) * 100, k = min(1.0f, (millis() - gAt) / 350.0f);
    aLine(x0, y0, x0 + (x1 - x0) * k, y0 + (y1 - y0) * k, 13, 0xFFE14D);
  }
  bool end = gState == GS_T_END;
  aBud(416, 330 - (end && gScore == 2 ? fabsf(sinf(t * 7)) * 14 : 0), 0.7f, end ? (gScore == 2 ? BM_HAPPY : gScore == 1 ? BM_O : BM_SMILE) : gState == GS_T_HIM ? BM_GRIM : BM_SMILE, -6, 0);
  aPill(233, 58, end ? (gScore == 1 ? "You got me!" : gScore == 2 ? "Three in a row!" : "Let's call it a draw") : gState == GS_T_HIM ? "Hmm, my turn..." : fade >= 0 && tb[fade] == 1 ? "The faint one goes next" : "Your turn", 0x16302A, 0xFFE14D);
  snprintf(b, sizeof(b), "You %u - %u %s", tttW, tttL, buddyName); aText(233, 412, b, 0xB8CCC0, 1);
}

// --------------------------------------------------------------- buddy run ---
static uint32_t skyMix(const uint32_t* c, float k) { k = fmodf(k, 4); int i = (int)k; return aMix(c[i], c[(i + 1) % 4], k - i); }
static void drawRunGame(float t) {
  char b[32];
  if (gState == GS_RESULT) { snprintf(b, sizeof(b), "%d POINTS", gScore); char c[24]; snprintf(c, sizeof(c), "Best: %u", bestRun); drawResult(b, gNewBest ? "What a run!" : c); return; }
  static const uint32_t TOP[4] = { 0x4FA8E8, 0x34367F, 0x0B1030, 0x3A4C9A }, DUSK[4] = { 0xD8F1FA, 0xF6A06B, 0x23306A, 0xF7B6A0 }, HILL[4] = { 0x7FB6C8, 0x6A3F8F, 0x1B2350, 0x7A6AA8 }, HIL2[4] = { 0x5C9AA8, 0x4C2D73, 0x141A3E, 0x5A4C8C }, GR[4] = { 0x3F9A5C, 0x2C6B57, 0x173B38, 0x35805A };
  const float day = runDist / 2600.0f, G = RUN_GROUND * GK;
  aGrad(0, G + 4, skyMix(TOP, day), skyMix(DUSK, day));
  float part = fmodf(day, 4), sx = fmodf(part + 0.5f, 2) / 2;                                   // sun and moon take turns
  aDot(60 + 346 * sx, 230 - 110 * sinf(sx * PI), 34, part > 1.5f && part < 3.5f ? 0xF1F4FF : 0xFFE9A8);
  if (part > 1.4f && part < 3.2f) for (int i = 0; i < 18; i++) aRect((i * 97) % 466, 40 + (i * 53) % 150, 3, 3, 0xFFFFFF);
  for (int i = 0; i < 6; i++) { float x = i * 110 - fmodf(runDist * 0.16f, 110); aTri(x - 90, G, x, G - 116 - (i * 37) % 30, x + 90, G, skyMix(HILL, day)); }
  for (int i = 0; i < 7; i++) { float x = i * 90 - fmodf(runDist * 0.4f, 90); aTri(x - 70, G, x, G - 62, x + 70, G, skyMix(HIL2, day)); }
  aRect(0, G, 466, 466 - G, skyMix(GR, day)); aRect(0, G, 466, 12, aMix(skyMix(GR, day), 0xBFFFC8, 0.4f));
  for (int i = 0; i < 6; i++) { float x = i * 86 - fmodf(runDist * GK, 86); gTuft(x, G + 2, aMix(skyMix(GR, day), 0xBFFFC8, 0.25f)); aEll(x + 30, G + 44 + (i % 3) * 18, 14, 4, aMix(skyMix(GR, day), 0x000000, 0.2f)); }
  for (int i = 0; i < RUN_COINS; i++) if (runCoin[i].on) { float x = runCoin[i].x * GK, y = G - runCoin[i].y * GK, w = 12 * (0.35f + 0.65f * fabsf(cosf(t * 4 + i))); aEll(x, y, w + 1.5f, 13.5f, 0xE09A1A); aEll(x, y, w, 12, 0xFFD34D); }
  for (int i = 0; i < RUN_OBS; i++) {
    const RunOb& o = runOb[i]; if (!o.on) continue;
    float x = o.x * GK, w = o.w * GK, h = o.h * GK;
    if (o.bird) { float y = G - (o.alt + o.h / 2) * GK, f = sinf(t * 16) * 14; aTri(x + w * 0.3f, y, x + w * 0.7f, y, x + w * 0.45f, y - f, 0x7A2230); aEll(x + w / 2, y, w * 0.42f, 9, 0xE8504A); aDot(x + w * 0.12f, y - 3, 8, 0xE8504A); aTri(x - w * 0.12f, y - 2, x + 2, y - 6, x + 2, y + 2, 0xFFC21A); aDot(x + w * 0.1f, y - 5, 2.2f, 0); }
    else { aTri(x - 3, G + 2, x + w * 0.22f, G - h * 0.86f, x + w * 0.5f, G + 2, 0x8F8A9C); aTri(x + w * 0.5f, G + 2, x + w * 0.8f, G - h * 0.9f, x + w + 3, G + 2, 0x7D788C); aTri(x + w * 0.1f, G + 2, x + w * 0.5f, G - h, x + w * 0.9f, G + 2, 0x9D98AC); aTri(x + w * 0.22f, G + 2, x + w * 0.22f + 2, G - h * 0.84f, x + w * 0.52f, G - h, 0xB9B4C6); }
  }
  bool air = runY > 1; aEll(RUN_X * GK, G + 5, 24 - min(14.0f, runY * 0.3f), 5, aMix(skyMix(GR, day), 0x000000, 0.35f));
  aBud(RUN_X * GK, G + 3 - runY * GK, RUN_S, runDead ? BM_X : air ? BM_OPEN : BM_SMILE, runDead ? 0 : 5, 0, air || runDead ? 0 : sinf(t * 22));
  if (millis() < runX2 && !runDead) for (int i = 0; i < 3; i++) aLine(RUN_X * GK - 46 - i * 9, G - 18 - i * 14 - runY * GK, RUN_X * GK - 78 - i * 9, G - 18 - i * 14 - runY * GK, 4, 0xFFFFFF);
  snprintf(b, sizeof(b), "%d", gScore); aBig(b, 233, 78, 42, 0xFFFFFF, 0.2f, 5, aMix(skyMix(TOP, day), 0x000000, 0.55f));
  if (millis() < runX2) aPill(330, 78, "x2", 0xFF5A6E); else if (runPurse) for (int i = 0; i < 5; i++) aDot(306 + i * 14, 78, 5, i < runPurse ? 0xFFD34D : aMix(skyMix(TOP, day), 0x000000, 0.3f));
}

// -------------------------------------------------------------- buddy says ---
static void saysShape(int p, float x, float y, float s, uint32_t c) {
  switch (p) {
    case 0: aDot(x, y + 10 * s, 24 * s, c); aTri(x - 21 * s, y - 1 * s, x + 21 * s, y - 1 * s, x, y - 40 * s, c); break;          // drop
    case 1: gHeart(x, y, 34 * s, c); break;
    case 2: aSpark(x, y, 44 * s, c); aDot(x, y, 13 * s, c); break;
    default: aDot(x, y, 34 * s, c); break;                                                                          // moon: the bite is added by the caller
  }
}
static void drawSaysGame(float t) {
  char b[32];
  if (gState == GS_RESULT) { snprintf(b, sizeof(b), "%d IN A ROW", gScore); char c[24]; snprintf(c, sizeof(c), "Best: %u", bestSays); drawResult(b, gNewBest ? "What a memory!" : c); return; }
  aFill(0x0B1016);
  static const int A0[4] = { 2, 3, 0, 1 }; static const int16_t P[4][2] = { { 122, 122 }, { 344, 122 }, { 344, 344 }, { 122, 344 } };
  for (int p = 0; p < 4; p++) {
    bool lit = saysLit == p; uint32_t c = lit ? SAYS_RGB[p] : aMix(SAYS_RGB[p], 0x0B1016, 0.6f), in = lit ? 0xFFFFFF : aMix(SAYS_RGB[p], 0xFFFFFF, 0.35f);
    const float a = HALF_PI * A0[p];
    if (lit) aSlice(48, 118, a, a + HALF_PI, 2.5f, 16, 0xFFFFFF);
    aSlice(50, lit ? 116 : 115, a, a + HALF_PI, lit ? 4.5f : 3.5f, 16, c);
    float s = lit ? 1.15f : 1; saysShape(p, P[p][0], P[p][1], s, in); if (p == 3) aDot(P[p][0] - 14 * s, P[p][1] - 8 * s, 28 * s, c);
  }
  float lx = 0, ly = 0; if (saysLit >= 0) { lx = (saysLit == 1 || saysLit == 2) ? 7 : -7; ly = saysLit >= 2 ? 6 : -6; }
  aBud(233, 270 - (gState == GS_S_NEXT ? fabsf(sinf(t * 9)) * 12 : 0), 0.9f, gState == GS_S_NEXT ? BM_HAPPY : gState == GS_S_INPUT ? BM_SMILE : BM_O, lx, ly);
  if (gState == GS_S_INPUT) { snprintf(b, sizeof(b), "Your go: %d", saysLen - saysPos); aText(233, 292, b, 0xFFD34D, 1); } else aText(233, 292, gState == GS_S_NEXT ? "Yes!" : "Watch...", 0x9FB0BC, 1);
}

// ----------------------------------------------------------------- bug bop ---
static void drawBopGame(float t) {
  char b[32]; const uint32_t now = millis();
  if (gState == GS_RESULT) { snprintf(b, sizeof(b), "%d POINTS", gScore); char c[24]; snprintf(c, sizeof(c), "Best: %u", bestBop); drawResult(b, gNewBest ? "Bug champion!" : c); return; }
  aFill(0x7CC85C); for (int i = 0; i < 22; i++) gTuft((i * 113) % 450 + 8, (i * 71) % 440 + 24, 0x62AC47);
  for (int i = 0; i < BOP_HOLES; i++) {
    float x, y; bopXY(i, x, y); x *= GK; y = y * GK + 22;
    aEll(x, y, 48, 20, 0x5B3A1E); aEll(x, y + 3, 41, 15, 0x2E1C0C);
    if (bop[i].kind) {
      float up = clampf((now - bop[i].upAt) / 120.0f, 0, 1) * clampf((int32_t)(bop[i].downAt - now) / 120.0f, 0, 1), yy = y + 22 - 38 * up;
      switch (bop[i].kind) {
        case 2: gFlower(x, yy - 18, 0.95f); break;
        case 3: gBug(x, yy, 0.98f, 0xFFC21A, bop[i].hit); if (!bop[i].hit) aSpark(x + 32, yy - 32, 10 + 3 * sinf(t * 9), 0xFFFFFF); break;
        case 4: gBug(x, yy, 1.02f, bop[i].hits ? 0xFF7A4A : 0x8FA3B4, bop[i].hit); if (!bop[i].hits) { aEll(x, yy - 30, 17, 11, 0xC9D6E0); aRect(x - 19, yy - 27, 38, 5, 0x7F93A4, 2); } break;
        default: gBug(x, yy, 0.94f, i % 2 ? 0x46D18A : 0xFF7A4A, bop[i].hit); break;
      }
      // the near edge of the hole hides whatever is still inside
      for (int k = 0; k < 9; k++) { float u = (k - 4) / 4.5f, w = 48 * 2 / 9.0f; float ed = y + 15 * sqrtf(max(0.0f, 1 - u * u)); aRect(x - 48 + k * w, ed, w + 0.5f, y + 60 - ed, 0x7CC85C); }
      aEll(x, y + 17, 34, 4, 0x8A5C33);
    }
  }
  if (now - bopHitAt < 220) { float k = (now - bopHitAt) / 220.0f, a = 0.9f - k * 1.2f, x = bopHitX * GK + 30, y = bopHitY * GK + 34, X = x - sinf(a) * 74 + 26, Y = y - cosf(a) * 74; aLine(x + 26, y, X, Y, 13, 0xB9783F); float nx = cosf(a), ny = -sinf(a); aLine(X - nx * 26, Y - ny * 26, X + nx * 26, Y + ny * 26, 40, 0xFF5A6E); aLine(X - nx * 28 - sinf(a) * 10, Y - ny * 28 - cosf(a) * 10, X + nx * 28 - sinf(a) * 10, Y + ny * 28 - cosf(a) * 10, 9, 0xFF97A4); }
  aTimeRing((int32_t)(gEnd - now) / (BOP_SECS * 1000.0f), 0xFFFFFF);
  snprintf(b, sizeof(b), "%d", gScore); aBig(b, 233, 58, 34, 0xFFFFFF, 0.2f, 5, 0x2F6B2A);
  if (gMult() > 1) { snprintf(b, sizeof(b), "x%d", gMult()); aPill(312, 62, b, 0xFF5A6E); }
}

// ------------------------------------------------------------------- pairs ---
static const char* PACKS[3] = { "Buddies", "Snacks", "Sky" };
static void pairPicture(uint8_t pack, uint8_t k, float x, float y, float s) {                   // about 70 tall at s = 1
  if (pack == 0) { static const uint32_t C[8] = { 0x00E5FF, 0xFF7EC8, 0x7CFF6B, 0xFFB000, 0xB48CFF, 0xFF6A5A, 0xFFFFFF, 0x4A7BFF }; static const uint8_t M[8] = { BM_SMILE, BM_HAPPY, BM_O, BM_GRIM, BM_OPEN, BM_X, BM_HAPPY, BM_SMILE }; budCol = C[k & 7]; aBud(x, y + 32 * s, 0.62f * s, M[k & 7]); budCol = 0; return; }
  if (pack == 1) {
    switch (k & 7) {
      case 0: gCookie(x, y, s); break; case 1: gApple(x, y + 4 * s, s); break; case 2: gDonut(x, y, s, 0xFFF8EA); break; case 3: gChilli(x, y, s); break; case 4: gBerry(x, y, s); break;
      case 5: aTri(x - 15 * s, y - 2 * s, x + 15 * s, y - 2 * s, x, y + 30 * s, 0xD39A5A); aDot(x, y - 10 * s, 17 * s, 0xFF9AC8); aDot(x, y - 28 * s, 5 * s, 0xE5392F); break;                    // ice cream
      case 6: aTri(x - 28 * s, y + 16 * s, x + 28 * s, y + 16 * s, x + 28 * s, y - 14 * s, 0xFFD34D); aRect(x - 28 * s, y + 6 * s, 56 * s, 16 * s, 0xFFC21A); aDot(x + 8 * s, y + 10 * s, 5 * s, 0xD99A10); aDot(x - 10 * s, y + 14 * s, 4 * s, 0xD99A10); aDot(x + 20 * s, y, 4 * s, 0xD99A10); break;   // cheese
      default: aRect(x - 24 * s, y + 2 * s, 48 * s, 22 * s, 0xFF8FB8, 5 * s); aRect(x - 24 * s, y - 8 * s, 48 * s, 13 * s, 0xFFF1D6, 6 * s); aRect(x - 2 * s, y - 24 * s, 4 * s, 16 * s, 0x5CC8FF); aDot(x, y - 28 * s, 4 * s, 0xFFB000); aRect(x - 24 * s, y - 8 * s, 48 * s, 3 * s, 0xE8C79A); break;    // cake
    }
    return;
  }
  switch (k & 7) {
    case 0: aDot(x, y, 17 * s, 0xFFB000); for (int i = 0; i < 8; i++) { float a = i * PI / 4; aLine(x + cosf(a) * 23 * s, y + sinf(a) * 23 * s, x + cosf(a) * 30 * s, y + sinf(a) * 30 * s, 5 * s, 0xFFB000); } break;
    case 1: aDot(x, y, 25 * s, 0x5B7BD8); aDot(x + 11 * s, y - 7 * s, 21 * s, 0xFFF8EA); break;
    case 2: aStar(x, y, 28 * s, 0, 0xFFC21A); break;
    case 3: aDot(x, y, 18 * s, 0xE07A4A); aLine(x - 32 * s, y + 9 * s, x + 32 * s, y - 9 * s, 6 * s, 0xB48CFF); aDot(x, y - 6 * s, 14 * s, 0xE07A4A); break;
    case 4: aDot(x - 13 * s, y + 5 * s, 13 * s, 0x8FB4D0); aDot(x + 14 * s, y + 5 * s, 12 * s, 0x8FB4D0); aDot(x, y - 5 * s, 17 * s, 0x8FB4D0); aRect(x - 14 * s, y + 5 * s, 29 * s, 12 * s, 0x8FB4D0); break;
    case 5: aTri(x + 6 * s, y - 32 * s, x - 18 * s, y + 6 * s, x + 4 * s, y + 6 * s, 0xF0A000); aTri(x - 6 * s, y + 32 * s, x + 18 * s, y - 6 * s, x - 4 * s, y - 6 * s, 0xF0A000); break;
    case 6: aDot(x, y + 7 * s, 17 * s, 0x2E9BE8); aTri(x - 15 * s, y, x + 15 * s, y, x, y - 28 * s, 0x2E9BE8); break;
    default: aTri(x, y - 32 * s, x - 13 * s, y - 8 * s, x + 13 * s, y - 8 * s, 0xE5392F); aRect(x - 13 * s, y - 9 * s, 26 * s, 28 * s, 0xD5DEE6, 4 * s); aDot(x, y + 2 * s, 6 * s, 0x2E9BE8); aTri(x - 9 * s, y + 19 * s, x + 9 * s, y + 19 * s, x, y + 34 * s, 0xFFB000); break;          // rocket
  }
}
static void drawPairsGame(float t) {
  char b[40];
  if (gState == GS_RESULT) { snprintf(b, sizeof(b), "%d TURNS", gScore); char c[24]; snprintf(c, sizeof(c), "Best: %u turns", bestPairs[prSize]); drawResult(b, gNewBest ? "Sharp as a tack!" : c); return; }
  aFill(0x1F5B4A); aDot(233, 233, 216, 0x27705B);
  const uint32_t now = millis();
  for (int i = 0; i < prN; i++) {
    float x, y; prXY(i, 120, x, y); x *= GK; y *= GK; const float w = PR_CELL * GK, cx = x + w / 2;
    bool up = prDone[i] || i == prA || i == prB; float turn = 1;                                // the card turning over
    if (i == prA && now - prAAt < 180) turn = (now - prAAt) / 180.0f; if (i == prB && now - gAt < 180) turn = (now - gAt) / 180.0f;
    float k = fabsf(1 - 2 * turn); bool face = up && turn >= 0.5f; if (!up) k = 1;
    if (prDone[i] && gState == GS_P_END) y -= fabsf(sinf(t * 7 + i * 0.5f)) * 10;
    if (k < 0.96f) { aRect(cx - w / 2 * k, y, w * k, w, face ? 0xFFF8EA : 0xE7556B, 6); continue; }
    aRect(x + 3, y + 4, w, w, 0x174638, 11);
    if (face) { aRect(x, y, w, w, prDone[i] ? 0xCDE8D6 : 0xFFF8EA, 11); pairPicture(prPack, prCard[i], cx, y + w / 2, w / 76); } else gCard(x, y, w, w);
  }
  snprintf(b, sizeof(b), "Turn %u", prTurns + (prB >= 0 || gState == GS_P_END ? 0 : 1)); aPill(233, prRows == 4 ? 50 : 72, b, 0x174638);
  aPill(233, prRows == 4 ? 426 : 404, PACKS[prPack % 3], 0x174638, 0xCDE8D6, 1);
}

#include "gameart2.h"
void drawGameScene(float t) {
  if (game == G_NONE) { drawPlayMenu(); return; }
  if (gState == GS_INTRO) { drawIntro(t); return; }
  if (gState == GS_COUNT) { drawCount(); return; }
  switch (game) {
    case G_SNACK: drawSnackGame(t); break;  case G_HIDE: drawHideGame(t); break;  case G_RPS: drawRpsGame(t); break;
    case G_20Q: drawQ20Game(t); break;      case G_TTT: drawTttGame(t); break;    case G_RUN: drawRunGame(t); break;
    case G_SAYS: drawSaysGame(t); break;    case G_BOP: drawBopGame(t); break;    default: drawPairsGame(t); break;
    case G_LOOP: drawLoopGame(t); break;    case G_SIX: drawSixGame(t); break;    case G_FOOTY: drawFootyGame(t); break;
    case G_STACK: drawStackGame(t); break;  case G_FOUR: drawFourGame(t); break;
#if BUDDY_S3
    case G_MAZE: drawMazeGame(t); break;
#endif
  }
}
void drawPlayPage(float ox, float t) {
  epBegin(); aOx = ox;
  drawGameScene(t);
  aOx = 0;
  if (game == G_NONE) drawPageDots(ox, PG_PLAY);
}
