// ============================================================================
//  games3.h - and three more for the Play page:
//    * Buddy Says: watch the colours light up, then tap them back in order
//    * Bug Bop: bop the bugs when they pop up (not the flowers!)
//    * Pairs: turn over two cards at a time and find the matching pairs
//  Included from games.h.
// ============================================================================
#pragma once

uint16_t bestSays = 0, bestBop = 0;
uint8_t  bestPairs[3] = { 0, 0, 0 };            // fewest turns, for each board size (0 = not done yet)

void games3Load() {
  bestSays = prefs.getUInt("bSays", 0); bestBop = prefs.getUInt("bBop", 0);
  prefs.getBytes("bPairs", bestPairs, sizeof(bestPairs));
}
void games3Save() {
  prefs.putUInt("bSays", bestSays); prefs.putUInt("bBop", bestBop);
  prefs.putBytes("bPairs", bestPairs, sizeof(bestPairs));
}

// =================================================================== Buddy Says
static const uint32_t SAYS_RGB[4] = { 0xFF3B30, 0x3DA5FF, 0x2EE07A, 0xFFC21A };   // top-left, top-right, bottom-right, bottom-left
uint8_t  saysSeq[40], saysLen = 0, saysPos = 0;
int8_t   saysLit = -1;
uint32_t saysLitUntil = 0;
uint16_t saysOnMs = 500;

void saysPlayback() { saysPos = 0; gState = GS_S_SHOW; gAt = millis() + 500; saysLit = -1; }

void saysStart() {
  float d = gameD(G_SAYS);
  saysOnMs = (uint16_t)(620 - 360 * d);
  saysLen = d > 0.55f ? 2 : 1;
  for (int i = 0; i < saysLen; i++) saysSeq[i] = random(4);
  gScore = 0; gNewBest = false;
  saysPlayback();
}

void saysEnd() {
  gNewBest = gScore > bestSays;
  if (gNewBest) { bestSays = gScore; if (gScore >= 5) memEvent(EV_BEST, G_SAYS, gScore); }
  games3Save();
  float d = gameD(G_SAYS), target = 4 + 6 * d;
  setMood(M_SURPRISED, 900); queueMood(M_HAPPY, 1500);
  say(gScore >= 6 ? "Wow, what a memory!" : "Oops! Again?");
  gameDone(min(6.0f, 2 + gScore / 2.0f), clampf((gScore - target) / 3.0f, -1, 1));
}

void saysUpdate(uint32_t now) {
  if (gState == GS_S_SHOW) {
    if ((int32_t)(now - gAt) < 0) return;
    uint32_t step = saysOnMs + saysOnMs / 2;
    uint32_t e = now - gAt;
    int i = e / step;
    if (i >= saysLen) { gState = GS_S_INPUT; gAt = now; saysPos = 0; saysLit = -1; return; }
    saysLit = (e % step) < saysOnMs ? saysSeq[i] : -1;
  } else if (gState == GS_S_INPUT) {
    if (now > saysLitUntil) saysLit = -1;
    if (now - gAt > 5000) saysEnd();                         // too slow
  } else if (gState == GS_S_NEXT && now - gAt > 700) {
    if (saysLen < sizeof(saysSeq)) saysSeq[saysLen++] = random(4);
    saysPlayback();
  }
}

void saysTap(int16_t x, int16_t y) {
  if (gState != GS_S_INPUT) return;
  int dx = x - 120, dy = y - 120;
  if (dx * dx + dy * dy < 40 * 40) return;                    // the middle is him, not a colour
  int pad = dy < 0 ? (dx < 0 ? 0 : 1) : (dx > 0 ? 2 : 3);
  saysLit = pad; saysLitUntil = millis() + 220;
  if (pad != saysSeq[saysPos]) { saysEnd(); return; }
  gAt = millis();
  if (++saysPos >= saysLen) {
    gScore = saysLen;
    gState = GS_S_NEXT; gAt = millis();
    if (saysLen % 5 == 0) setMood(M_EXCITED, 1200);
  }
}

// ===================================================================== Bug Bop
#define BOP_HOLES 7
#define BOP_SECS 30
struct BopHole { uint8_t kind; uint32_t upAt, downAt; bool hit; uint8_t hits; };      // kind: 0 empty, 1 bug, 2 flower, 3 gold bug, 4 armoured bug
BopHole bop[BOP_HOLES];
uint16_t bopBugs = 0, bopFlowers = 0, bopGot = 0;
uint32_t bopHitAt = 0; float bopHitX = 0, bopHitY = 0;           // where the hammer is
uint32_t bopNext = 0;

void bopXY(int i, float& x, float& y) {
  if (i == 0) { x = 120; y = 124; return; }
  float a = (i - 1) * PI / 3 - PI / 2;
  x = 120 + cosf(a) * 68; y = 124 + sinf(a) * 64;
}

void bopStart() {
  for (int i = 0; i < BOP_HOLES; i++) bop[i].kind = 0;
  gScore = 0; gNewBest = false; bopBugs = 0; bopFlowers = 0; bopGot = 0; gCombo = 0;
  gState = GS_B_PLAY; gAt = millis(); gEnd = gAt + BOP_SECS * 1000UL; bopNext = gAt + 600;
}

void bopUpdate(uint32_t now) {
  if (gState != GS_B_PLAY) return;
  float d = gameD(G_BOP);
  if (now >= gEnd) {
    gNewBest = gScore > bestBop;
    if (gNewBest) { bestBop = gScore; if (gScore >= 10) memEvent(EV_BEST, G_BOP, gScore); }
    games3Save();
    setMood(M_HAPPY, 2000);
    say(bopGot >= 15 ? "Bug champion!" : "Phew, bugs gone!");
    float caught = bopBugs ? (float)bopGot / bopBugs : 0;
    gameDone(min(7.0f, 2 + bopGot / 3.0f), clampf((caught - 0.6f) * 2.5f - bopFlowers * 0.2f, -1, 1));
    return;
  }
  for (int i = 0; i < BOP_HOLES; i++) if (bop[i].kind && now >= bop[i].downAt) { if (!bop[i].hit && bop[i].kind != 2) gCombo = 0; bop[i].kind = 0; }
  if (now >= bopNext) {
    int tries = 0, h;
    do { h = random(BOP_HOLES); } while (bop[h].kind && ++tries < 10);
    if (!bop[h].kind) {
      bop[h].kind = random(100) < (long)(10 + 15 * d) ? 2 : random(100) < 8 ? 3 : random(100) < (long)(6 + 22 * d) ? 4 : 1;
      bop[h].upAt = now; bop[h].hit = false; bop[h].hits = 0;
      bop[h].downAt = now + (uint32_t)(frand(1100, 1600) * (1.0f - 0.55f * d));
      if (bop[h].kind == 4) bop[h].downAt += 550;                 // (it takes two)
      if (bop[h].kind == 3) bop[h].downAt -= 150;
      if (bop[h].kind != 2) bopBugs++;
    }
    bopNext = now + (uint32_t)(frand(650, 1050) * (1.0f - 0.5f * d));
  }
}

void bopTap(int16_t x, int16_t y) {
  if (gState != GS_B_PLAY) return;
  for (int i = 0; i < BOP_HOLES; i++) {
    if (!bop[i].kind || bop[i].hit) continue;
    float hx, hy; bopXY(i, hx, hy);
    if ((hx - x) * (hx - x) + (hy - y) * (hy - y) < 30 * 30) {
      bopHitAt = millis(); bopHitX = hx; bopHitY = hy;
      if (bop[i].kind == 4 && !bop[i].hits) { bop[i].hits = 1; return; }      // the helmet comes off
      bop[i].hit = true; bop[i].downAt = millis() + 250;
      if (bop[i].kind != 2) { gCombo++; bopGot++; gScore += (bop[i].kind == 3 ? 3 : bop[i].kind == 4 ? 2 : 1) * gMult(); }
      else { bopFlowers++; gCombo = 0; if (gScore) gScore--; }
      return;
    }
  }
}

// ======================================================================= Pairs
uint8_t  prCols = 4, prRows = 3, prN = 12, prSize = 1;      // size 0 = 4x2, 1 = 4x3, 2 = 4x4
uint8_t  prCard[16];                                         // symbol on each card
bool     prDone[16];
int8_t   prA = -1, prB = -1;                                 // the two turned over right now
uint16_t prTurns = 0;
uint8_t  prPack = 0;                                         // which pictures
uint32_t prAAt = 0;
int prCell() { return prRows == 4 ? 36 : 42; }
const int PR_GAP = 4;
#define PR_CELL prCell()

void prXY(int i, float X, float& x, float& y) {
  float w = prCols * PR_CELL + (prCols - 1) * PR_GAP, h = prRows * PR_CELL + (prRows - 1) * PR_GAP;
  x = X - w / 2 + (i % prCols) * (PR_CELL + PR_GAP);
  y = 124 - h / 2 + (i / prCols) * (PR_CELL + PR_GAP);
}

void pairsStart() {
  float d = gameD(G_PAIRS);
  prSize = d < 0.35f ? 0 : (d < 0.7f ? 1 : 2);
  prCols = 4; prRows = prSize + 2; prN = prCols * prRows;
  static uint8_t nextPack = random(3); prPack = nextPack++ % 3;
  uint8_t pic[8]; for (int i = 0; i < 8; i++) pic[i] = i;                       // a different handful of pictures each time
  for (int i = 7; i > 0; i--) { int j = random(i + 1); uint8_t t = pic[i]; pic[i] = pic[j]; pic[j] = t; }
  for (int i = 0; i < prN; i++) { prCard[i] = pic[i / 2]; prDone[i] = false; }
  for (int i = prN - 1; i > 0; i--) { int j = random(i + 1); uint8_t t = prCard[i]; prCard[i] = prCard[j]; prCard[j] = t; }
  prA = prB = -1; prTurns = 0; gScore = 0; gNewBest = false;
  gState = GS_P_PLAY; gAt = millis();
}

void pairsTap(int16_t x, int16_t y) {
  if (gState != GS_P_PLAY || prB >= 0) return;
  for (int i = 0; i < prN; i++) {
    float cx, cy; prXY(i, 120, cx, cy);
    if (x >= cx - 2 && x < cx + PR_CELL + 2 && y >= cy - 2 && y < cy + PR_CELL + 2) {
      if (prDone[i] || i == prA) return;
      if (prA < 0) { prA = i; prAAt = millis(); return; }
      prB = i; prTurns++; gAt = millis();
      return;
    }
  }
}

void pairsUpdate(uint32_t now) {
  if (gState == GS_P_END) {
    if (now - gAt > 1200) {
      uint8_t& best = bestPairs[prSize];
      gNewBest = !best || prTurns < best;
      if (gNewBest) best = (uint8_t)min<int>(prTurns, 255);
      games3Save();
      gScore = prTurns;
      int pairs = prN / 2;
      float target = pairs * 1.8f;
      gameDone(min(6.0f, 2 + pairs / 2.0f), clampf((target - prTurns) / (pairs * 0.8f), -1, 1));
    }
    return;
  }
  if (gState != GS_P_PLAY || prB < 0) return;
  if (prCard[prA] == prCard[prB]) {
    if (now - gAt > 350) {
      prDone[prA] = prDone[prB] = true;
      prA = prB = -1;
      bool all = true; for (int i = 0; i < prN; i++) if (!prDone[i]) all = false;
      if (all) { gState = GS_P_END; gAt = now; setMood(M_EXCITED, 2000); say("All matched!"); }
    }
  } else if (now - gAt > 900) prA = prB = -1;                // not a pair: turn them back over
}
