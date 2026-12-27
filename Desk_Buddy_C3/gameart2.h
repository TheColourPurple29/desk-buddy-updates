// ============================================================================
//  gameart2.h (3.3) - what the six new games look like. Rules: games4.h.
//  Positions are in the 466 x 466 grid of the approved drawings (see art.h).
//  Included from gameart.h.
// ============================================================================
#pragma once

static void gShoutDraw(float x, float y, float h, uint32_t edge) {             // the word that pops up
  uint32_t e = millis() - gPopAt; if (!gPopAt || e > 950) return;
  float z = e < 120 ? 0.5f + e / 170.0f : e < 220 ? 1.2f - (e - 120) / 500.0f : 1; aBigFit(gPop, x, y - e * 0.012f, h * z, 330, gPopCol, 0.21f, h * 0.13f, edge);
}
// Buddy at any angle, about 90 x 100 at s = 1. cx, cy: his middle. up: which way his head points, in radians.
static void aBudR(float cx, float cy, float s, float up, uint8_t m, float look = 0, float step = 0) {
  const float ux = cosf(up), uy = sinf(up), rx = -uy, ry = ux;
  auto X = [&](float a, float b) { return cx + (rx * a + ux * b) * s; }; auto Y = [&](float a, float b) { return cy + (ry * a + uy * b) * s; };
  auto L = [&](float a, float b, float c, float d, float w, uint32_t col) { aLine(X(a, b), Y(a, b), X(c, d), Y(c, d), w * s, col); };
  const uint32_t c = ST.eyeColor & 0xFFFFFF, foot = aMix(c, 0x003A5A, 0.5f), ink = aLuma(c) < 70 ? 0xF2F8FA : 0x05252D;
  for (int d = -1; d <= 1; d += 2) L(d * 20 - 4, -46 + max(0.0f, step * d) * 8, d * 20 + 4, -46 + max(0.0f, step * d) * 8, 15, foot);
  for (int d = -1; d <= 1; d++) L(d * 16, -14, d * 16, 14, 60, aMix(c, 0x003A5A, 0.12f));
  L(-15, 20, 15, 20, 44, c); L(-20, 33, 2, 33, 8, aMix(c, 0xFFFFFF, 0.65f));
  for (int d = -1; d <= 1; d += 2) {
    aDot(X(d * 33, -14), Y(d * 33, -14), 7 * s, aMix(c, 0xFF5A8C, 0.75f));
    float e = d * 19 + look;
    if (m == BM_X) { L(e - 8, -2, e + 8, 16, 5, ink); L(e + 8, -2, e - 8, 16, 5, ink); } else { L(e, 0, e, 12, 16, ink); aDot(X(e - 2, 11), Y(e - 2, 11), 4 * s, ink == 0x05252D ? 0xFFFFFF : 0x05252D); }
  }
  if (m == BM_OPEN) { aDot(X(look * 0.5f, -23), Y(look * 0.5f, -23), 9 * s, ink); aDot(X(look * 0.5f, -26), Y(look * 0.5f, -26), 5 * s, 0xFF6F96); } else L(-7, -23, 7, -23, 5, ink);
}
static void gLevelStars(uint32_t c, int n) { for (int i = 0; i < n; i++) aRect((i * 137) % 466, (i * 89) % 466, 2 + i % 3, 2 + i % 3, aMix(c, 0xFFFFFF, 0.3f + (i % 4) * 0.2f)); }

// -------------------------------------------------------------- loop the loop
static void loopSpike(float a, float r0, float r1, float z) {
  float w = 0.062f * 212 / r0, ca = cosf(a), sa = sinf(a), r = r0 + (r1 - r0) * z;
  aTri(233 + cosf(a - w) * r0, 233 + sinf(a - w) * r0, 233 + cosf(a + w) * r0, 233 + sinf(a + w) * r0, 233 + ca * r, 233 + sa * r, 0xFF5A6E);
  aTri(233 + ca * r0, 233 + sa * r0, 233 + cosf(a + w) * r0, 233 + sinf(a + w) * r0, 233 + ca * r, 233 + sa * r, 0xD93A52);
}
static void drawLoopGame(float t) {
  char b[32]; const uint32_t now = millis();
  if (gState == GS_RESULT) { snprintf(b, sizeof(b), "%d POINTS", gScore); char c[24]; snprintf(c, sizeof(c), "Best: %u", NB.loop); drawResult(b, gNewBest ? "Out of this world!" : c); return; }
  aFill(0x151A3D); gLevelStars(0x151A3D, 46);
  aSlice(109.5f, 119.5f, 0, TWO_PI, 0, 60, 0x6F7CF0); aSlice(108.4f, 109.8f, 0, TWO_PI, 0, 60, 0xA9B2FF);
  for (int i = 0; i < LOOP_N; i++) {
    const LoopIt& it = loopIt[i]; if (!it.kind) continue;
    float a = it.a + HALF_PI, z = clampf((it.a - loopA + 0.9f) / 0.3f, 0, 1) * clampf((4.2f - (it.a - loopA)) / 0.35f, 0, 1);      // they grow in ahead and shrink behind
    if (it.kind == 1) loopSpike(a, 214, 182, z); else if (it.kind == 2) loopSpike(a, 70, 103, z);
    else { float r = it.kind == 3 ? 178 : 118; aSpark(233 + cosf(a) * r, 233 + sinf(a) * r, (12 + 2 * sinf(t * 6 + i)) * z, 0xFFD34D); }
  }
  aDot(233, 233, 74, 0xC4562F); aDot(229, 228, 68, 0xDC7A45); aDot(219, 215, 50, 0xEE9A5C); aEll(202, 252, 15, 9, 0xB04A28); aEll(264, 262, 12, 8, 0xB04A28); aEll(256, 194, 9, 6, 0xC96A3C);
  snprintf(b, sizeof(b), "%d", gScore); aBig(b, 233, 233, 42, 0xFFFFFF, 0.2f, 5, 0x8A3A1C);
  float k = loopLane * loopLane * (3 - 2 * loopLane), th = loopA + HALF_PI, s = 0.62f, rc = 207 - 54 * s + (78 + 54 * s - (207 - 54 * s)) * k, up = th + PI * (1 - k), hop = loopLane > 0.02f && loopLane < 0.98f;
  bool dead = gState == GS_N_END; float cx = 233 + cosf(th) * rc, cy = 233 + sinf(th) * rc;
  if (dead) { float e = min(1.0f, (now - gAt) / 900.0f); up += e * 9; cy += (e * e * 260 - sinf(e * PI) * 60); }
  aBudR(cx, cy, s, up, dead ? BM_X : hop ? BM_OPEN : BM_SMILE, -6 + 12 * k, hop || dead ? 0 : sinf(t * 20));
  if (dead) gShoutDraw(233, 120, 44, 0x5A1626);
}

// ---------------------------------------------------------------- hit for six
static void gBall(float x, float y, float r, float spin) { aDot(x, y, r, 0xC0242C); aLine(x - r * 0.7f * cosf(spin), y - r * 0.7f * sinf(spin), x + r * 0.7f * cosf(spin), y + r * 0.7f * sinf(spin), max(2.0f, r * 0.2f), 0xFFD9D9); }
static void gBat(float x, float y, float deg, float s) {      // x, y: the hands
  float a = deg * DEG_TO_RAD, dx = sinf(a), dy = -cosf(a);
  aLine(x, y, x + dx * 44 * s, y + dy * 44 * s, 13 * s, 0x26313B);
  aLine(x + dx * 58 * s, y + dy * 58 * s, x + dx * 142 * s, y + dy * 142 * s, 34 * s, 0xE9C27C); aLine(x + dx * 60 * s - dy * -9 * s, y + dy * 60 * s + dx * -9 * s, x + dx * 138 * s - dy * -9 * s, y + dy * 138 * s + dx * -9 * s, 6 * s, 0xF7DFAE);
}
static void drawSixGame(float t) {
  char b[40]; const uint32_t now = millis(); const float e = now - gAt;
  if (gState == GS_RESULT) { snprintf(b, sizeof(b), "%d OFF %d", gScore, sixBall); char c[40]; snprintf(c, sizeof(c), sixOuts >= SIX_OUTS ? "All out! Best: %u" : "Best: %u", NB.six); drawResult(b, gNewBest ? "Hit of the summer!" : c); return; }
  const bool fly = gState == GS_N_FLY, party = fly && sixRes >= 4;
  aRect(0, 0, 466, 90, 0x6CC3EE); aRect(0, 86, 466, 80, 0x27496B);
  static const uint32_t C[5] = { 0xF2C84B, 0xE5584F, 0x3F7FC4, 0xFFFFFF, 0x38A169 };
  for (int i = 0; i < 132; i++) { float y = 94 + fmodf(i * 0.618f, 1) * 62; if (party) y -= fabsf(sinf(t * 9 + i)) * 7; aRect((i * 173 + (i % 5) * 31) % 462, y, 7, 7, C[i % 5]); }
  aRect(0, 164, 466, 306, 0x4CA64C); aEll(233, 330, 300, 120, 0x5AB95A);
  aTri(204, 170, 262, 170, 134, 466, 0xE3C991); aTri(262, 170, 332, 466, 134, 466, 0xE3C991); aLine(214, 206, 254, 206, 5, 0xFFFFFF); aLine(156, 420, 310, 420, 5, 0xFFFFFF);
  float run = gState == GS_N_WAIT ? clampf(e / 850, 0, 1) : 1;                                  // the bowler trots in
  budCol = 0xFF9A3D; float by = 176 + 30 * run;
  if (run < 1) aArm(233 + 20, by - 26, 233 + 34, by - 26 - 26 * run, 0.5f);
  aBud(233, by, 0.38f + 0.12f * run, fly && sixRes < 0 ? BM_HAPPY : fly && sixRes >= 4 ? BM_O : BM_GRIM, 0, 0, run < 1 ? sinf(t * 22) : 0); budCol = 0;
  aDot(233, 372, 46, 0xFFFFFF, 0.30f); aDot(233, 372, 30, 0x59FF8A, 0.45f);
  for (int k = 0; k < 3; k++) aRect(212 + k * 17, 424, 7, 42, 0xF4E3B8, 3);                     // the stumps, low in front
  float bx = 233, byy = 372, r = 14;
  if (gState == GS_N_WAIT) { bx = 233 + 34; byy = by - 26 - 26 * run; r = 5; }
  else if (gState == GS_N_PLAY) {
    float u = e / (float)sixT, v = sixCurve == 2 ? u * (0.62f + 0.38f * u) : u; v = powf(max(0.0f, v), 1.35f);
    bx = 236 + (233 - 236) * v + (sixCurve == 1 ? sinf(min(1.0f, u) * PI) * sixSwing : 0); byy = 176 + 196 * v - fabsf(sinf(min(1.0f, v) * PI * 1.5f)) * 16 * (1 - min(1.0f, v)); r = 5 + 12 * min(1.3f, v);
  } else if (sixRes < 0) { byy = 440; r = 0; for (int k = 0; k < 3; k++) { float p = min(1.0f, e / 600); aLine(215 + k * 17 + (k - 1) * 90 * p, 430 - sinf(p * PI) * 90, 215 + k * 17 + (k - 1) * 120 * p, 460 - sinf(p * PI) * 70, 7, 0xF4E3B8); } }
  else {
    float p = min(1.0f, e / 900);
    if (sixRes == 6) { bx = 233 + sixSide * 170 * p; byy = 372 - 400 * p + (p > 0.8f ? (p - 0.8f) * 100 : 0); r = 17 * (1 - 0.72f * p); }
    else { float far = sixRes == 4 ? 1 : 0.62f; bx = 233 + sixSide * 215 * p * far; byy = 372 - 200 * p * far; r = 16 * (1 - 0.6f * p); }
  }
  uint32_t sw = now - sixSwungAt; float deg = 34; if (sixSwung) deg = sw < 90 ? 34 - 108 * sw / 90.0f : sw < 420 ? -74 : min(34.0f, -74 + (sw - 420) * 0.35f);
  if (gState == GS_N_PLAY || gState == GS_N_WAIT) { gBall(bx, byy, r, t * 12); gBat(312, 446, deg, 1); } else { gBat(312, 446, deg, 1); if (r > 1) gBall(bx, byy, r, t * 16); }
  if (party) for (int i = 0; i < 8; i++) { float a = i * 0.785f + t, q = e / 1250 * 150 + 40; aSpark(233 + cosf(a) * q, 230 + sinf(a) * q * 0.7f, 13, 0xFFD34D); }
  snprintf(b, sizeof(b), "%d off %d", gScore, sixBall); aPill(233, 52, b);
  for (int i = 0; i < SIX_OUTS; i++) aDot(209 + i * 24, 82, 6, i < sixOuts ? 0xFF5A6E : 0x9FD8F2);
  if (fly) gShoutDraw(233, 262, sixRes >= 4 ? 62 : 44, 0x16324A);
  else if (gState == GS_N_PLAY && sixSwung) aPill(233, 268, sixSwungAt - gAt < sixT ? "Too early!" : "Too late!", 0xFF5A6E);
}

// ---------------------------------------------------------------- footy flick
static void gPost(float x, float h, float w) { aRect(x - w / 2, 300 - h, w, h, 0xFFFFFF, 3); aRect(x + w * 0.15f, 300 - h, w * 0.28f, h, 0xC9D6E2); aRect(x - w * 0.8f, 268, w * 1.6f, 34, 0xE5392F, 5); }
static void gFooty(float x, float y, float s, float a) {
  float c = cosf(a), n = sinf(a); auto L = [&](float p, float q, float u, float v, float w, uint32_t col) { aLine(x + (p * c - q * n) * s, y + (p * n + q * c) * s, x + (u * c - v * n) * s, y + (u * n + v * c) * s, w * s, col); };
  L(0, -13, 0, 13, 33, 0xA82A22); L(0, -17, 0, 17, 22, 0xC8372F); L(0, -14, 0, 10, 3, 0xFFFFFF); for (int i = 0; i < 3; i++) L(-6, -8 + i * 8, 6, -8 + i * 8, 3, 0xFFFFFF);
}
static void drawFootyGame(float t) {
  char b[40]; const uint32_t now = millis(); const float e = now - gAt;
  if (gState == GS_RESULT) { snprintf(b, sizeof(b), "%d POINTS", gScore); char c[44]; if (gNewBest) snprintf(c, sizeof(c), "%u goals, %u behinds", footyG, footyB); else snprintf(c, sizeof(c), "%u.%u   Best: %u", footyG, footyB, NB.footy); drawResult(b, c); return; }
  aGrad(0, 254, 0x27407F, 0xF0A26B); aRect(0, 252, 466, 218, 0x3B8F46);
  for (int i = 0; i < 3; i++) { float x = 40 + i * 160, d = 40 - i * 40; aTri(x, 252, x + 76, 252, x + 76 - d, 466, 0x4A9A54); aTri(x, 252, x + 76 - d, 466, x - 36 - d, 466, 0x4A9A54); }
  aLine(40, 300, 136, 286, 5, 0xFFFFFF); aLine(136, 286, 330, 286, 5, 0xFFFFFF); aLine(330, 286, 426, 300, 5, 0xFFFFFF);
  const bool done = gState == GS_N_END, goal = done && footyRes == 6, behind = done && footyRes == 1;
  if (goal || behind) for (int d = goal ? -1 : 1; d <= 1; d += 2) { float w = sinf(t * 16 + (goal ? d : 0)) * 14; aArm(233 + d * 18, 276, 233 + d * 40, 254, 0.5f); aLine(233 + d * 40, 260, 233 + d * 44, 214, 4, 0xE0B67A); aTri(233 + d * 44, 214, 233 + d * 44, 238, 233 + d * 76, 224 + w, 0xFFFFFF); }
  aBud(233, 300, 0.46f, goal ? BM_HAPPY : done && !footyRes ? BM_O : BM_OPEN, clampf((footyX - 233) / 20, -5, 5) * (gState != GS_N_PLAY));
  aRect(212, 249, 42, 5, 0xFFFFFF, 2); aRect(220, 239, 26, 12, 0xFFFFFF, 4);                    // the umpire's hat
  const float kx = gState == GS_N_PLAY ? 0 : min(1.0f, e / 850);
  float bx = 233, byy = 410, s = 1, a = 0; bool front = true;
  if (gState != GS_N_PLAY) {
    float p = done ? 1 : kx; bx = 233 + (233 + footyAim * 205 - 233) * p + (footyX - (233 + footyAim * 205)) * p * p; byy = 410 - 282 * p - sinf(p * PI) * 52; s = 1 - 0.62f * p; a = p * 15; front = p < 0.86f;
    if (done) { byy = 128 - e * 0.09f; s = max(0.12f, 0.38f - e * 0.0003f); a = 15 + e * 0.012f; }
  }
  if (!front && byy > -30) gFooty(bx, byy, s, a);
  gPost(182, 214, 12); gPost(284, 214, 12); gPost(102, 142, 11); gPost(364, 142, 11);
  if (gState == GS_N_PLAY && touching) {                     // while you line it up: where it would go with no wind
    int dx = tX - tStartX, dy = tY - tStartY;
    if (dy < -10) { float m = clampf(dx / (float)-dy, -1.6f, 1.6f); for (int i = 1; i < 12; i++) { float p = i / 12.0f; aDot(233 + m * 205 * p, 410 - 282 * p - sinf(p * PI) * 52, 4 - p * 1.5f, 0xFFFFFF); } }
  }
  if (gState == GS_N_PLAY) byy += fabsf(sinf(t * 3)) * -5;
  if (front) { if (gState == GS_N_PLAY) aEll(233, 442, 22, 5, 0x2C6E36); gFooty(bx, byy, s, a); }
  // the wind
  float w = footyWind, l = 14 + fabsf(w) * 6; if (footyWind) { float d = w > 0 ? 1 : -1; aLine(233 - d * l, 88, 233 + d * l, 88, 6, 0xFFD34D); aLine(233 + d * l, 88, 233 + d * (l - 13), 77, 6, 0xFFD34D); aLine(233 + d * l, 88, 233 + d * (l - 13), 99, 6, 0xFFD34D); snprintf(b, sizeof(b), "Wind %d", abs(footyWind)); } else strlcpy(b, "No wind", sizeof(b));
  aPill(233, 52, b);
  snprintf(b, sizeof(b), "%u.%u", footyG, footyB); aPill(118, 386, b, 0x16202B, 0xFFD34D); snprintf(b, sizeof(b), "%d left", FOOTY_KICKS - footyKick); if (footyMult() > 1) { snprintf(b, sizeof(b), "x%d", footyMult()); aPill(346, 386, b, 0xFF5A6E); } else aPill(346, 386, b);
  if (gState == GS_N_PLAY && !footyKick) aText(233, 342, "Flick me!", 0xFFFFFF, 2);
  if (done) gShoutDraw(233, 176, goal ? 58 : 42, 0x1B2B57);
}

// ----------------------------------------------------------------- cake stack
static const uint32_t CAKE[3] = { 0xFF8FB8, 0x8A5A3A, 0xFFF1D6 };
static void gLayer(float x, float y, float w, uint8_t c) {    // y: its top
  const uint32_t base = CAKE[c % 3], ice = aMix(base, 0xFFFFFF, c % 3 == 2 ? 0.7f : 0.5f); if (w < 2 || y > 480 || y < -50) return;
  aRect(x - w / 2, y, w, 40.5f, base, min(8.0f, w / 3)); aRect(x - w / 2, y, w, 13, ice, min(6.0f, w / 3));
  int n = max(1, (int)(w / 48)); if (w > 26) for (int k = 0; k < n; k++) aDot(x - w / 2 + (k + 0.5f) * w / n, y + 13, 8, ice);
  if (c % 3 == 2) aRect(x - w / 2 + 3, y + 30, w - 6, 4, 0xF0A8B4);
}
static void drawStackGame(float t) {
  char b[32]; const uint32_t now = millis(); const float e = now - gAt;
  if (gState == GS_RESULT) { snprintf(b, sizeof(b), "%d LAYERS", gScore); char c[24]; snprintf(c, sizeof(c), "Best: %u", NB.stack); drawResult(b, gNewBest ? "Tallest yet!" : c); return; }
  float up = clampf(stackCam / 1200, 0, 1); aGrad(0, 466, aMix(0xFFE3B0, 0x5A6BC8, up), aMix(0xFFC7A6, 0xF7B0C8, up));          // the higher it gets, the bluer
  const float T = 404 + stackCam;
  if (T < 466) { aRect(0, T, 466, 466 - T + 1, 0xB9724A); aRect(0, T, 466, 7, 0xD08C62); }
  if (T < 480) { aEll(218, T, 140, 15, 0xFFFFFF); }
  if (stackCam > 4) { for (int d = -1; d <= 1; d += 2) aLine(382 + d * 26, 412, 382 + d * 30, 470, 7, 0x8F5A2C); aRect(340, 406, 84, 9, 0xB9783F, 4); aLine(355, 438, 409, 438, 6, 0x8F5A2C); }      // he's on a stool now
  for (int i = max(0, stackN - STACK_KEEP); i < stackN; i++) { const Layer& l = stackAt(i); float y = 360 - i * 40 + stackCam; if (i == stackN - 1 && gState == GS_N_PLAY && e < 140) y += sinf(e / 140 * PI) * 5; gLayer(l.x, y, l.w, l.c); }
  const float top = 360 - (stackN - 1) * 40 + stackCam, my = 360 - (stackN - 1) * 40 + max(0, stackN - 5) * 40 - 72;
  if (gState == GS_N_PLAY || gState == GS_N_FLY) {
    float y = gState == GS_N_FLY ? my + (top - 40 - my) * min(1.0f, e / 170) * min(1.0f, e / 170) : my;
    gLayer(stackX, y, stackW, stackN % 3); aDot(stackX, y - 10, 12, 0xE5392F); aDot(stackX - 4, y - 14, 3.5f, 0xFFB8B0); aLine(stackX + 2, y - 20, stackX + 13, y - 34, 4, 0x3F7D3F);
  }
  if (stackCutAt && now - stackCutAt < 900 && stackCutW > 1) { float f = (now - stackCutAt) / 1000.0f; gLayer(stackCutX + (stackCutX > 218 ? 1 : -1) * f * 60, top + (gState == GS_N_END ? -40 : 0) + f * f * 900, stackCutW, (stackN + (gState == GS_N_END ? 0 : 2)) % 3); }
  bool end = gState == GS_N_END, fine = now - gPopAt < 700 && !end;
  aBud(382, 408 - (fine ? fabsf(sinf(t * 12)) * 10 : 0), 0.8f, end ? BM_O : fine ? BM_HAPPY : BM_OPEN, clampf((stackX - 382) / 40, -6, 0), -6);
  snprintf(b, sizeof(b), gScore == 1 ? "%d layer" : "%d layers", gScore); aPill(233, 54, b);
  if (end) gShoutDraw(233, 200, 54, 0x658F9F); else if (fine && gPopAt) aPill(96, min(300.0f, top + 14) - (now - gPopAt) * 0.02f, gPop, 0xFF5A6E);
}

// -------------------------------------------------------------- four in a row
static void gDisc(float x, float y, bool you, bool lit = false) {
  uint32_t c = you ? 0xFFC63D : (ST.eyeColor & 0xFFFFFF); if (lit) c = aMix(c, 0xFFFFFF, 0.45f);
  aDot(x, y, 18, c); aDot(x, y, 13.7f, aMix(c, 0x000000, 0.2f)); aDot(x, y, 11.3f, c);
  if (!you) { uint32_t ink = aLuma(c) < 70 ? 0xF2F8FA : 0x05252D; aRect(x - 6.5f, y - 5, 4.5f, 9, ink, 2); aRect(x + 2, y - 5, 4.5f, 9, ink, 2); }
}
static void drawFourGame(float t) {
  char b[40]; const uint32_t now = millis(); const float e = now - gAt;
  if (gState == GS_RESULT) { snprintf(b, sizeof(b), "You %u - %u me", NB.fourW, NB.fourL); drawResult(!fourLine ? "A DRAW!" : fourWho ? "YOU WIN!" : "I WIN!", b); return; }
  auto X = [](int c) { return 86.0f + c * 49; }; auto Y = [](int r) { return 134.0f + (5 - r) * 45; };
  aFill(0x0F2747); gLevelStars(0x0F2747, 18);
  aRect(50, 106, 366, 284, 0x2F6FE0, 26); aRect(56, 110, 354, 12, 0x5B92F2, 6);
  for (int c = 0; c < 7; c++) for (int r = 0; r < 6; r++) {
    uint64_t m = fourBit(c, r); if (fourMe & m) continue; if (fourYou & m) continue;
    aDot(X(c), Y(r), 18, 0x0F2747);
  }
  if (gState == GS_N_FLY) {                                  // it drops behind the board, so the board is drawn again over it
    float k = min(1.0f, e / (120.0f + (6 - fourRow) * 55)), y = 80 + (Y(fourRow) - 80) * k * k;
    gDisc(X(fourCol), y, fourWho);
    const uint16_t col = aC(0x2F6FE0); const int n = BUDDY_S3 ? 38 : 20; const float w = 38.0f / n;
    for (int i = 0; i < n; i++) {
      float x = X(fourCol) - 19 + i * w, dx = x + w / 2 - X(fourCol), h = fabsf(dx) < 18 ? sqrtf(324 - dx * dx) : 0, y0 = 106;
      for (int r = 5; r >= -1; r--) { float y1 = r < 0 ? 390 : Y(r) - h; if (y1 > y0 && y0 < y + 20 && y1 > y - 20) spr.fillRect(ax_(x), ay_(y0), w * AK + 0.3f, (y1 - y0) * AK, col); if (r >= 0) y0 = Y(r) + h; }
    }
  }
  for (int c = 0; c < 7; c++) for (int r = 0; r < 6; r++) {
    uint64_t m = fourBit(c, r); bool you = fourYou & m; if (!you && !(fourMe & m)) continue;
    bool lit = false; if (gState == GS_N_END && fourLine) for (int k = 0; k < 4; k++) if (fourWin[k] == c * 7 + r) lit = sinf(t * 12) > 0;
    gDisc(X(c), Y(r), you, lit);
  }
  if (gState == GS_N_PLAY) { int c = touching && tStartY <= 200 ? fourColAt(tX) : fourCol; float y = 80 + sinf(t * 4) * 3; gDisc(X(c), y, true); if (touching && tStartY <= 200) aTri(X(c) - 8, 100, X(c) + 8, 100, X(c), 110, 0xFFC63D); }
  bool end = gState == GS_N_END;
  aBud(233, 466 + (end && !fourWho && fourLine ? -fabsf(sinf(t * 8)) * 12 : 0), 0.72f, end ? (!fourLine ? BM_SMILE : fourWho ? BM_O : BM_HAPPY) : gState == GS_N_WAIT ? BM_GRIM : BM_SMILE, gState == GS_N_WAIT ? sinf(t * 5) * 6 : clampf((X(fourCol) - 233) / 26, -6, 6), -6);
  aPill(233, 40, end ? (!fourLine ? "It's a draw" : fourWho ? "You got me!" : "Four in a row!") : gState == GS_N_WAIT || !fourWho ? "Hmm..." : "Your turn", end || (fourWho && gState != GS_N_WAIT) ? 0xFFC63D : 0x24425F, end || (fourWho && gState != GS_N_WAIT) ? 0x16202B : 0xFFFFFF);
  if (gPopAt && now - gPopAt < 900 && !strcmp(gPop, "FULL!")) gShoutDraw(233, 240, 44, 0x0F2747);
}

// ---------------------------------------------------------------- marble maze
#if BUDDY_S3
static void drawMazeGame(float t) {
  char b[32]; const uint32_t now = millis(); const float e = now - gAt;
  if (gState == GS_RESULT) { snprintf(b, sizeof(b), gScore == 1 ? "%d STAR" : "%d STARS", gScore); char c[24]; snprintf(c, sizeof(c), "Best: %u", NB.maze); drawResult(b, gNewBest ? "Smooth rolling!" : c); return; }
  aFill(0x8A5528); aDot(233, 233, 214, 0xE8C48F);
  for (int i = 0; i < 6; i++) { float y = 76 + i * 63, w = sqrtf(max(0.0f, 205.0f * 205 - (y - 233) * (y - 233))); aLine(233 - w, y, 233, y + (i % 2 ? 9 : -9), 3, 0xD9AF74); aLine(233, y + (i % 2 ? 9 : -9), 233 + w, y, 3, 0xD9AF74); }
  for (int i = 0; i < mazeHoles; i++) { aDot(233 + mazeHX[i], 233 + mazeHY[i], 19, 0x5A3818); aDot(233 + mazeHX[i], 234.5f + mazeHY[i], 16, 0x120A04); }
  aSpark(233, 233, 30 + 3 * sinf(t * 5), 0xF09A00); aSpark(233, 233, 21 + 3 * sinf(t * 5), 0xFFD34D);
  aSlice(MAZE_RIM * AK, 113.5f, 0, TWO_PI, 0, 64, 0x6B3F1C);
  const float tx = mazeTX * 4, ty = mazeTY * 4 + 3;          // shadows lean with the tilt
  if (gState != GS_N_FLY) aDot(233 + mazeX + tx * 1.4f, 233 + mazeY + ty * 1.6f, mazeB, 0xB08850);
  for (int pass = 0; pass < 3; pass++) for (int i = 0; i < mazeRings; i++) {
    float r = mazeR[i] * AK, a0 = mazeGap[i] + mazeGapHalf[i], a1 = mazeGap[i] - mazeGapHalf[i] + TWO_PI, w = MAZE_WALL * AK; int n = 14 + (int)(mazeR[i] / 4);
    uint32_t c = pass == 0 ? 0x5B3516 : pass == 1 ? 0xC98745 : 0xE9B877; aSlX = pass ? 0 : tx * AK; aSlY = pass ? 0 : ty * AK;
    if (pass < 2) { aSlice(r - w, r + w, a0, a1, 0, n, c); aDot(233 + cosf(a0) * mazeR[i] + (pass ? 0 : tx), 233 + sinf(a0) * mazeR[i] + (pass ? 0 : ty), MAZE_WALL, c); aDot(233 + cosf(a1) * mazeR[i] + (pass ? 0 : tx), 233 + sinf(a1) * mazeR[i] + (pass ? 0 : ty), MAZE_WALL, c); }
    else aSlice(r - w * 0.1f, r + w * 0.5f, a0, a1, 0, n, c);
    aSlX = aSlY = 0;
  }
  float x = 233 + mazeX, y = 233 + mazeY, r = mazeB; bool hole = gState == GS_N_FLY, star = gState == GS_N_WAIT;
  if (hole) { float k = min(1.0f, e / 350); x += (mazeVX - mazeX) * k; y += (mazeVY - mazeY) * k; r *= 1 - k; }
  if (star) y -= fabsf(sinf(e / 140)) * 14;
  if (r > 1.5f) {                                            // the marble is him
    uint32_t c = ST.eyeColor & 0xFFFFFF, ink = aLuma(c) < 70 ? 0xF2F8FA : 0x05252D; float lx = clampf(mazeVX / 60, -4, 4), ly = clampf(mazeVY / 60, -4, 4), k = r / 18;
    aDot(x, y, r, aMix(c, 0x003A5A, 0.35f)); aDot(x - 1 * k, y - 1.5f * k, r * 0.9f, c); aEll(x - 6 * k, y - 10 * k, 5 * k, 3 * k, 0xFFFFFF, 0.85f);
    for (int d = -1; d <= 1; d += 2) if (star) aLine(x + d * 6 * k - 3 * k, y, x + d * 6 * k + 3 * k, y - 2 * k, 2.6f * k, ink); else aRect(x + d * 6 * k - 2.6f * k + lx * k, y - 5 * k + ly * k, 5.2f * k, 10 * k, ink, 2.5f * k);
  }
  aTimeRing(clampf((int32_t)(gEnd - now) / (MAZE_SECS * 1000.0f), 0, 1), 0x59E08A);
  snprintf(b, sizeof(b), "%d", gScore); float w = 54; aRect(233 - w / 2, 14, w, 34, 0x3A220F, 17); aStar(220, 31, 11, 0, 0xFFD34D); aText(246, 32, b, 0xFFFFFF, 2);
  gShoutDraw(233, star ? 150 : 140, 40, 0x3A220F);
  if (!gScore && gState == GS_N_PLAY && e < 2600) aPill(233, 330, imuOK ? "Tip me to roll" : "Lead me with your finger", 0x3A220F);
}
#endif
