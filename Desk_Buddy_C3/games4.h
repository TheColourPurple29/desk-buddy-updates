// ============================================================================
//  games4.h (3.3) - six new games, the rules:
//    * Loop the Loop: he runs round the rim, tap to hop to the planet and back
//    * Hit for Six:   tap when the ball meets the ring
//    * Footy Flick:   flick the ball through the big sticks, mind the wind
//    * Cake Stack:    drop each layer, the overhang gets sliced off
//    * Four in a Row: drop discs against Buddy
//    * Marble Maze:   tilt him to roll to the star (S3 board only)
//  Positions here are in the drawings' 466 grid. What they look like: gameart2.h
//  Included from games.h.
// ============================================================================
#pragma once

#define TK (466.0f / 240)                                   // from touch (240) to the drawings' grid (466)
struct NewBests { uint16_t loop, six, footy, stack, maze, fourW, fourL, fourD; } NB = { 0, 0, 0, 0, 0, 0, 0, 0 };
void games4Load() { prefs.getBytes("new6", &NB, sizeof(NB)); }
void games4Save() { prefs.putBytes("new6", &NB, sizeof(NB)); }

// a word that pops up over the game
char     gPop[14] = ""; uint32_t gPopAt = 0, gPopCol = 0xFFFFFF;
static void gShout(const char* s, uint32_t c = 0xFFFFFF) { strlcpy(gPop, s, sizeof(gPop)); gPopAt = millis(); gPopCol = c; }
static bool newBest(uint16_t& best, int worth) { gNewBest = gScore > best; if (gNewBest) { best = gScore; if (gScore >= worth) memEvent(EV_BEST, game, gScore); } games4Save(); return gNewBest; }

// ============================================================== Loop the Loop
#define LOOP_N 22
struct LoopIt { uint8_t kind; float a; uint32_t born; };       // kind: 0 none, 1 rim spike, 2 planet spike, 3 rim star, 4 planet star
LoopIt loopIt[LOOP_N];
float    loopA = 0, loopW = 0, loopNext = 0, loopLane = 0;    // angle run so far, speed, where the next spike goes, 0 rim .. 1 planet
uint8_t  loopTo = 0, loopLast = 0;
static void loopPut(uint8_t k, float a) { for (int i = 0; i < LOOP_N; i++) if (!loopIt[i].kind) { loopIt[i] = { k, a, millis() }; return; } }

void loopStart() {
  for (int i = 0; i < LOOP_N; i++) loopIt[i].kind = 0;
  loopA = 0; loopW = 1.25f + 0.75f * gameD(G_LOOP); loopNext = 2.4f; loopLane = 0; loopTo = 0; loopLast = 1; gPopAt = 0;
  gState = GS_N_PLAY; gAt = millis();
}
void loopTap() { if (gState == GS_N_PLAY) loopTo = !loopTo; }
void loopUpdate(uint32_t now, float dt) {
  if (gState == GS_N_END) {
    if (now - gAt < 1200) return;
    float want = 90 + 60 * gameD(G_LOOP);
    newBest(NB.loop, 50);
    setMood(gScore > want ? M_EXCITED : M_DIZZY, 1800); say(gScore > want ? "Round and round!" : "I'm all dizzy!");
    gameDone(min(7.0f, 2 + gScore / 25.0f), clampf((gScore - want) / (want * 0.7f), -1, 1));
    return;
  }
  loopW = min(5.0f, loopW + dt * (0.035f + 0.02f * gameD(G_LOOP)));       // quicker and quicker
  loopA += loopW * dt;
  float go = dt / 0.27f; loopLane = loopTo ? min(1.0f, loopLane + go) : max(0.0f, loopLane - go);
  while (loopNext < loopA + 4.2f) {                          // new things appear most of a lap ahead, and never where he can't get through
    bool same = random(100) < 38; uint8_t k = same ? loopLast : 3 - loopLast;
    loopPut(k, loopNext);
    if (same && random(100) < 45) loopPut(k, loopNext + (k == 1 ? 0.14f : 0.3f));       // a double
    if (random(100) < 62) for (int i = -1; i <= 1; i++) loopPut(k == 1 ? 4 : 3, loopNext + i * 0.22f);  // stars on the safe side
    loopLast = k;
    loopNext += 0.62f + loopW * 0.30f + frand(0, 0.55f);
  }
  for (int i = 0; i < LOOP_N; i++) {
    LoopIt& it = loopIt[i]; if (!it.kind) continue;
    float d = it.a - loopA; bool rim = it.kind & 1;
    float off = rim ? loopLane : 1 - loopLane;               // 0 = he's in its lane
    if (it.kind <= 2) {
      if (fabsf(d) < (rim ? 0.085f : 0.2f) && off < 0.24f) { gState = GS_N_END; gAt = now; gShout("OUCH!", 0xFFB0A8); return; }
      if (d < -0.35f && it.born) { it.born = 0; gScore++; }
    } else if (fabsf(d) < (rim ? 0.14f : 0.26f) && off < 0.5f) { it.kind = 0; gScore++; continue; }
    if (d < -0.9f) it.kind = 0;
  }
}

// ================================================================ Hit for Six
#define SIX_BALLS 12
#define SIX_OUTS  3
uint8_t  sixBall = 0, sixOuts = 0, sixCurve = 0; int8_t sixRes = 0, sixSide = 1; bool sixSwung = false;
uint32_t sixT = 1200, sixSwungAt = 0; float sixSwing = 0;
void sixDeliver() {
  float d = gameD(G_SIX);
  gState = GS_N_WAIT; gAt = millis(); sixSwung = false; sixRes = 0;
  sixT = (uint32_t)(frand(1050, 1450) * (1.0f - 0.42f * d));
  sixCurve = random(100) < (long)(20 + 60 * d) ? random(3) : 0;      // 0 straight, 1 swings, 2 a slower ball
  sixSwing = random(2) ? 44 : -44;
}
void sixStart() { sixBall = sixOuts = 0; gPopAt = 0; sixDeliver(); }
void sixSettle(int8_t res) {
  sixRes = res; sixBall++; gState = GS_N_FLY; gAt = millis(); sixSide = random(2) ? 1 : -1;
  if (res < 0) { sixOuts++; gShout("BOWLED!", 0xFFB0A8); setMood(M_EXCITED, 900); }
  else { gScore += res; gShout(res == 6 ? "SIX!" : res == 4 ? "FOUR!" : res == 2 ? "TWO" : "ONE", res >= 4 ? 0xFFD34D : 0xFFFFFF); if (res == 6) setMood(M_SURPRISED, 900); }
}
void sixTap() {
  if (gState != GS_N_PLAY || sixSwung) return;
  uint32_t now = millis(); sixSwung = true; sixSwungAt = now;
  float d = gameD(G_SIX), e = fabsf((float)(int32_t)(now - gAt) - (float)sixT);
  if (e < 50 - 22 * d) sixSettle(6); else if (e < 95 - 38 * d) sixSettle(4); else if (e < 140 - 48 * d) sixSettle(2); else if (e < 185 - 55 * d) sixSettle(1);
}
void sixUpdate(uint32_t now) {
  uint32_t e = now - gAt;
  if (gState == GS_N_WAIT && e > 850) { gState = GS_N_PLAY; gAt = now; }
  else if (gState == GS_N_PLAY && e > sixT + 260) sixSettle(-1);
  else if (gState == GS_N_FLY && e > 1250) {
    if (sixBall < SIX_BALLS && sixOuts < SIX_OUTS) { sixDeliver(); return; }
    newBest(NB.six, 20);
    setMood(M_HAPPY, 2000); say(gScore >= 40 ? "What an innings!" : gScore >= 20 ? "Good knock!" : "Owzat! My turn to bat?");
    gameDone(min(7.0f, 2 + gScore / 8.0f), clampf((gScore / (float)SIX_BALLS - 3.2f) / 2.0f, -1, 1));
  }
}

// ================================================================ Footy Flick
#define FOOTY_KICKS 10
uint8_t footyKick = 0, footyG = 0, footyB = 0, footyRow = 0; int8_t footyWind = 0, footyRes = 0; float footyX = 233, footyAim = 0;
static int footyMult() { return footyRow >= 3 ? 3 : footyRow >= 2 ? 2 : 1; }
void footySetUp() {
  float d = gameD(G_FOOTY); int most = 1 + (int)(6 * d) + footyKick / 3;
  footyWind = random(-most, most + 1); gState = GS_N_PLAY; gAt = millis();
}
void footyStart() { footyKick = footyG = footyB = footyRow = 0; gPopAt = 0; footySetUp(); }
// A flick, in touch pixels. False: too short or not upwards, so it wasn't a kick.
bool footyFlick(int dx, int dy) {
  if (gState != GS_N_PLAY || dy > -22) return false;
  footyAim = clampf(dx / (float)-dy, -1.6f, 1.6f);
  footyX = 233 + footyAim * 205 + footyWind * (14 + 10 * gameD(G_FOOTY));
  float m = fabsf(footyX - 233);
  footyRes = m < 47 ? 6 : m < 131 ? 1 : 0;
  gState = GS_N_FLY; gAt = millis(); footyKick++;
  return true;
}
void footyUpdate(uint32_t now) {
  if (gState == GS_N_FLY && now - gAt > 850) {
    gState = GS_N_END; gAt = now;
    float m = fabsf(footyX - 233);
    if (footyRes == 6) { gScore += 6 * footyMult(); footyRow++; footyG++; gShout("GOAL!", 0xFFD34D); setMood(M_EXCITED, 900); }
    else { footyRow = 0; if (footyRes) { gScore++; footyB++; gShout(m < 58 ? "POSTER!" : "BEHIND"); } else gShout("MISSED!", 0xFFB0A8); }
  } else if (gState == GS_N_END && now - gAt > 1100) {
    if (footyKick < FOOTY_KICKS) { footySetUp(); return; }
    newBest(NB.footy, 30);
    setMood(M_HAPPY, 2000); say(footyG >= 8 ? "Sign them up!" : footyG >= 4 ? "Great kicking!" : "That wind! Not your fault.");
    gameDone(min(7.0f, 2 + footyG / 2.0f), clampf((footyG - 6.0f) / 3.0f, -1, 1));
  }
}

// ================================================================= Cake Stack
#define STACK_KEEP 12
struct Layer { float x, w; uint8_t c; };
Layer    stk[STACK_KEEP];                                    // the last dozen layers, the rest are off the bottom
int      stackN = 0; float stackX = 0, stackW = 0, stackT = 0, stackCam = 0, stackCutX = 0, stackCutW = 0; uint32_t stackCutAt = 0; uint8_t stackRow = 0;
static Layer& stackAt(int i) { return stk[i % STACK_KEEP]; }
static float stackSpeed() { return (150 + 150 * gameD(G_STACK)) * (1 + min(stackN, 40) * 0.028f); }       // across the screen, per second
void stackStart() {
  stackN = 1; stackAt(0) = { 218, 210, 0 }; stackW = 210; stackT = 0; stackCam = 0; stackCutAt = 0; stackRow = 0; gPopAt = 0;
  gState = GS_N_PLAY; gAt = millis(); stackX = 105;
}
void stackTap() { if (gState == GS_N_PLAY) { gState = GS_N_FLY; gAt = millis(); } }
void stackLand() {
  Layer& u = stackAt(stackN - 1); float off = stackX - u.x, tol = 7 - 2.5f * gameD(G_STACK);
  uint32_t now = millis(); uint8_t c = stackN % 3;
  if (fabsf(off) >= (u.w + stackW) / 2 - 2) { gState = GS_N_END; gAt = now; stackCutX = stackX; stackCutW = stackW; stackCutAt = now; gShout("SPLAT!", 0xFFFFFF); return; }
  float x = stackX, w = stackW;
  if (fabsf(off) < tol) {                                    // spot on: nothing lost, and a run of them wins some back
    x = u.x; w = u.w; stackRow++;
    if (stackRow >= 3) w = min(210.0f, w + 10);
    gShout(stackRow >= 3 ? "WOW!" : "PERFECT!", 0xFF5A6E);
  } else {
    stackRow = 0;
    float l = max(u.x - u.w / 2, stackX - stackW / 2), r = min(u.x + u.w / 2, stackX + stackW / 2);
    w = r - l; x = (l + r) / 2; stackCutW = stackW - w; stackCutX = off > 0 ? r + stackCutW / 2 : l - stackCutW / 2; stackCutAt = now;
  }
  stackN++; stackAt(stackN - 1) = { x, w, c }; stackW = w; gScore = stackN - 1;
  stackT = random(2) ? 0 : 1; gState = GS_N_PLAY; gAt = now;
}
void stackUpdate(uint32_t now, float dt) {
  float cam = max(0, stackN - 5) * 40.0f; stackCam += (cam - stackCam) * min(1.0f, dt * 7);
  if (gState == GS_N_PLAY) {
    stackT += stackSpeed() * dt / 226; float u = fmodf(stackT, 2); stackX = 105 + 226 * (u < 1 ? u : 2 - u);
  } else if (gState == GS_N_FLY && now - gAt > 170) stackLand();
  else if (gState == GS_N_END && now - gAt > 1300) {
    float want = 8 + 10 * gameD(G_STACK);
    newBest(NB.stack, 10);
    setMood(M_HAPPY, 2000); say(gScore >= 20 ? "That's a wedding cake!" : gScore >= 8 ? "Can I eat it now?" : "Still tastes good!");
    gameDone(min(7.0f, 2 + gScore / 3.0f), clampf((gScore - want) / 7, -1, 1));
  }
}

// ============================================================== Four in a Row
// Each side's discs are bits: column * 7 + row, row 0 at the bottom, and every column's 7th bit stays empty.
uint64_t fourMe = 0, fourYou = 0; uint8_t fourH[7]; int8_t fourCol = 3, fourRow = 0, fourWho = 1; bool fourFirst = false, fourLine = false;
uint8_t  fourWin[4]; static uint32_t fourNodes = 0;
static bool four4(uint64_t b) { static const uint8_t D[4] = { 1, 7, 6, 8 }; for (int i = 0; i < 4; i++) { uint64_t m = b & (b >> D[i]); if (m & (m >> (2 * D[i]))) return true; } return false; }
static uint64_t fourBit(int c, int r) { return 1ULL << (c * 7 + r); }
static int fourCount(uint64_t v) { int n = 0; while (v) { v &= v - 1; n++; } return n; }
static uint64_t fourSpots(uint64_t p, uint64_t all) {        // empty holes that would finish a line for p
  uint64_t r = (p << 1) & (p << 2) & (p << 3); static const uint8_t D[3] = { 7, 6, 8 };
  for (int i = 0; i < 3; i++) { int d = D[i]; uint64_t q = (p << d) & (p << 2 * d); r |= q & (p << 3 * d); r |= q & (p >> d); q = (p >> d) & (p >> 2 * d); r |= q & (p << d); r |= q & (p >> 3 * d); }
  uint64_t board = 0; for (int c = 0; c < 7; c++) board |= 63ULL << (c * 7);
  return r & board & ~all;
}
static int fourLook(uint64_t a, uint64_t b, int left, int depth, int lo, int hi) {      // how good it is for a, who moves next
  static const uint8_t ORDER[7] = { 3, 2, 4, 1, 5, 0, 6 };
  fourNodes++;
  if (!left) return 0;
  if (!depth || fourNodes > 30000) { const uint64_t all = a | b, mid = 63ULL << 21; return 5 * (fourCount(fourSpots(a, all)) - fourCount(fourSpots(b, all))) + 2 * (fourCount(a & mid) - fourCount(b & mid)); }
  int best = -9999;
  for (int i = 0; i < 7; i++) {
    int c = ORDER[i]; if (fourH[c] >= 6) continue;
    uint64_t m = a | fourBit(c, fourH[c]); int v;
    if (four4(m)) v = 1000 + left;
    else { fourH[c]++; v = -fourLook(b, m, left - 1, depth - 1, -hi, -lo); fourH[c]--; }
    if (v > best) best = v;
    if (v > lo) lo = v;
    if (lo >= hi) break;
  }
  return best;
}
static int fourLeft() { int n = 42; for (int c = 0; c < 7; c++) n -= fourH[c]; return n; }
int fourThink() {
  float d = gameD(G_FOUR); int left = fourLeft(), pick = -1, best = -99999; fourNodes = 0;
  if (random(100) < (long)(60 - 110 * d)) { int c, k = 0; do c = random(7); while (fourH[c] >= 6 && ++k < 60); if (fourH[c] < 6) return c; }       // easy: his mind wanders
  const int depth = 1 + (int)(6 * d);
  for (int i = 0; i < 7; i++) {
    static const uint8_t ORDER[7] = { 3, 2, 4, 1, 5, 0, 6 };
    int c = ORDER[i]; if (fourH[c] >= 6) continue;
    uint64_t m = fourMe | fourBit(c, fourH[c]); int v;
    if (four4(m)) return c;
    fourH[c]++; fourNodes = 0; v = -fourLook(fourYou, m, left - 1, depth, -20000, 20000); fourH[c]--;
    v = v * 4 + random(6);
    if (v > best) { best = v; pick = c; }
  }
  return pick;
}
void fourTurn(int8_t who) { fourWho = who; gState = who ? GS_N_PLAY : GS_N_WAIT; gAt = millis(); }
void fourStart() { fourMe = fourYou = 0; memset(fourH, 0, sizeof(fourH)); fourLine = false; fourCol = 3; gPopAt = 0; fourFirst = !fourFirst; fourTurn(fourFirst); }
void fourDrop(int c) { if (c < 0 || c > 6 || fourH[c] >= 6) { gShout("FULL!"); return; } fourCol = c; fourRow = fourH[c]; gState = GS_N_FLY; gAt = millis(); }
static int fourColAt(int16_t x) { return (int)clampf(roundf((x * TK - 86) / 49), 0, 6); }
bool fourLift(int16_t x, int16_t y0) { if (gState != GS_N_PLAY || y0 > 200) return false; fourDrop(fourColAt(x)); return true; }      // the finger came up
static void fourFindLine(uint64_t b) {
  static const uint8_t D[4] = { 1, 7, 6, 8 };
  for (int i = 0; i < 49; i++) for (int k = 0; k < 4; k++) { bool ok = true; for (int j = 0; j < 4 && ok; j++) { int q = i + j * D[k]; ok = q < 49 && (b >> q & 1); } if (ok) { for (int j = 0; j < 4; j++) fourWin[j] = i + j * D[k]; fourLine = true; return; } }
}
void fourUpdate(uint32_t now) {
  if (gState == GS_N_WAIT && now - gAt > 750) { int c = fourThink(); if (c < 0) c = 0; fourDrop(c); }
  else if (gState == GS_N_FLY && now - gAt > 120u + (6 - fourRow) * 55u) {
    uint64_t& b = fourWho ? fourYou : fourMe; b |= fourBit(fourCol, fourRow); fourH[fourCol]++;
    if (four4(b)) { fourFindLine(b); gState = GS_N_END; gAt = now; setMood(fourWho ? M_SURPRISED : M_EXCITED, 1500); }
    else if (!fourLeft()) { gState = GS_N_END; gAt = now; }
    else fourTurn(!fourWho);
  } else if (gState == GS_N_END && now - gAt > 1900) {
    float perf = 0; gScore = 42 - fourLeft();
    if (!fourLine) { NB.fourD++; say("A draw! Rematch?"); }
    else if (fourWho) { NB.fourW++; perf = 0.8f; say("You got me!"); }
    else { NB.fourL++; perf = -0.8f; say("Four in a row! I win!"); }
    games4Save(); gameDone(4, perf);
  }
}

// ================================================================ Marble Maze
#if BUDDY_S3
#define MAZE_SECS 75
#define MAZE_WALL 6.5f
#define MAZE_RIM  212.0f
uint8_t mazeRings = 2, mazeHoles = 2; float mazeR[3], mazeGap[3], mazeGapHalf[3], mazeHX[5], mazeHY[5], mazeX = 0, mazeY = 0, mazeVX = 0, mazeVY = 0, mazeB = 18, mazeP0 = 0, mazeTX = 0, mazeTY = 0;
static float angGap(float a, float b) { float d = fmodf(a - b, TWO_PI); if (d > PI) d -= TWO_PI; if (d < -PI) d += TWO_PI; return d; }
// Which way he's tipped: sideways, and towards or away from you. Works from any starting angle, flat on your hand or upright.
static void mazeFeel(float& side, float& pitch) {
  float flat = sqrtf(gx * gx + gy * gy), a = flat > 0.02f ? mvZ * (atan2f(gy, gx) - mvDown) - s3Quarter * HALF_PI : 0;
  side = clampf(flat * sinf(a), -1, 1); pitch = atan2f(flat * cosf(a), gz * mvZ);
}
static void mazeHome() { mazeX = 0; mazeY = MAZE_RIM - mazeB - 3; mazeVX = mazeVY = 0; }
void mazeBuild() {
  bool big = gScore >= 2; mazeRings = big ? 3 : 2; mazeB = big ? 14 : 18;
  static const float R2[2] = { 150, 84 }, R3[3] = { 166, 112, 60 };
  float at = HALF_PI + (random(2) ? 1 : -1) * frand(1.6f, 3.0f);        // the way in: well away from where he starts
  for (int i = 0; i < mazeRings; i++) { mazeR[i] = big ? R3[i] : R2[i]; mazeGap[i] = at; mazeGapHalf[i] = (mazeB * 1.95f + MAZE_WALL + 3) / mazeR[i]; at += (random(2) ? 1 : -1) * frand(1.5f, 3.0f); }
  mazeHoles = min(5, 1 + gScore + (int)(2 * gameD(G_MAZE)));
  for (int h = 0; h < mazeHoles; h++) {                       // holes sit against a wall, so there's always a way past
    int lane = h % 2 && !big ? 1 : (big ? h % 2 : 0); float out = (lane ? mazeR[lane - 1] - MAZE_WALL : MAZE_RIM), r = out - 7, a = 0; int k = 0; bool ok;
    do { a = frand(0, TWO_PI); ok = (lane || fabsf(angGap(a, HALF_PI)) > 0.55f) && fabsf(angGap(a, mazeGap[lane])) > 0.55f && (!lane || fabsf(angGap(a, mazeGap[lane - 1])) > 0.65f); for (int j = 0; j < h; j++) if (hypotf(mazeHX[j] - r * cosf(a), mazeHY[j] - r * sinf(a)) < 70) ok = false; } while (!ok && ++k < 60);
    if (!ok) { mazeHoles = h; break; }
    mazeHX[h] = r * cosf(a); mazeHY[h] = r * sinf(a);
  }
  mazeHome();
}
void mazeStart() { gPopAt = 0; float s; mazeFeel(s, mazeP0); mazeBuild(); gState = GS_N_PLAY; gAt = millis(); gEnd = gAt + MAZE_SECS * 1000UL; }
static void mazeBounce(float nx, float ny, float push) { mazeX += nx * push; mazeY += ny * push; float v = mazeVX * nx + mazeVY * ny; if (v < 0) { mazeVX -= 1.3f * v * nx; mazeVY -= 1.3f * v * ny; } }
void mazeUpdate(uint32_t now, float dt) {
  if (gState == GS_N_FLY) { if (now - gAt > 600) { mazeHome(); gState = GS_N_PLAY; gAt = now; } }                      // down a hole: back to the start
  else if (gState == GS_N_WAIT) { if (now - gAt > 900) { mazeBuild(); gState = GS_N_PLAY; gAt = now; } }               // got the star: next maze
  if ((int32_t)(now - gEnd) >= 0) {
    float want = 2 + 2 * gameD(G_MAZE);
    newBest(NB.maze, 3);
    setMood(M_HAPPY, 2000); say(gScore >= 4 ? "Steady hands!" : gScore ? "Whee! Again?" : "Wobbly! Let's try again.");
    gameDone(min(7.0f, 2 + gScore * 1.2f), clampf((gScore - want) / 2, -1, 1));
    return;
  }
  if (gState != GS_N_PLAY) return;
  float s = 0, p = 0;
  if (imuOK) { mazeFeel(s, p); p = angGap(p, mazeP0); p = sinf(clampf(p, -1.2f, 1.2f)); }
  if (touching) { float dx = tX * TK - 233 - mazeX, dy = tY * TK - 233 - mazeY, l = max(40.0f, hypotf(dx, dy)); s = dx / l * 0.45f; p = dy / l * 0.45f; }      // or lead him with a finger
  mazeTX = s; mazeTY = p;
  const int N = 6; const float h = dt / N;
  for (int k = 0; k < N; k++) {
    mazeVX += s * 1150 * h; mazeVY += p * 1150 * h;
    float drag = 1 - 1.1f * h; mazeVX *= drag; mazeVY *= drag;
    float v = hypotf(mazeVX, mazeVY); if (v > 520) { mazeVX *= 520 / v; mazeVY *= 520 / v; }
    mazeX += mazeVX * h; mazeY += mazeVY * h;
    float r = max(0.01f, hypotf(mazeX, mazeY)), ux = mazeX / r, uy = mazeY / r;
    if (r > MAZE_RIM - mazeB) mazeBounce(-ux, -uy, r - (MAZE_RIM - mazeB));
    for (int i = 0; i < mazeRings; i++) {
      r = max(0.01f, hypotf(mazeX, mazeY)); ux = mazeX / r; uy = mazeY / r;
      float d = r - mazeR[i], reach = mazeB + MAZE_WALL; if (fabsf(d) >= reach) continue;
      if (fabsf(angGap(atan2f(mazeY, mazeX), mazeGap[i])) > mazeGapHalf[i]) { float side = d >= 0 ? 1 : -1; mazeBounce(ux * side, uy * side, reach - fabsf(d)); continue; }
      for (int e = -1; e <= 1; e += 2) {                     // in the gap: the ends of the wall are round
        float a = mazeGap[i] + e * mazeGapHalf[i], cx = cosf(a) * mazeR[i], cy = sinf(a) * mazeR[i], dx = mazeX - cx, dy = mazeY - cy, l = max(0.01f, hypotf(dx, dy));
        if (l < reach) mazeBounce(dx / l, dy / l, reach - l);
      }
    }
  }
  for (int i = 0; i < mazeHoles; i++) if (hypotf(mazeX - mazeHX[i], mazeY - mazeHY[i]) < 14) { mazeVX = mazeHX[i]; mazeVY = mazeHY[i]; gState = GS_N_FLY; gAt = now; gShout("WHOOPS!", 0xFFFFFF); return; }
  if (hypotf(mazeX, mazeY) < 27) { gScore++; gEnd += 6000; if (gEnd - now > MAZE_SECS * 1000UL) gEnd = now + MAZE_SECS * 1000UL; gState = GS_N_WAIT; gAt = now; gShout("STAR!", 0xFFD34D); }
}
bool mazeOn() { return game == G_MAZE && page == PG_PLAY && gState != GS_RESULT && gState != GS_INTRO; }
#endif

bool gameHere(uint8_t g) { return g >= 1 && g <= NGAMES && (BUDDY_S3 || g != G_MAZE); }        // can this board play it?
