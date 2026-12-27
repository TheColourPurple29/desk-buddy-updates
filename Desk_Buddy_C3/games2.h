// ============================================================================
//  games2.h - more games for the Play page:
//    * 20 Questions: think of something, he asks yes/no questions and guesses
//    * Noughts and crosses: he gets smarter on harder settings
//    * Buddy Run: jump over the rocks, like the no-internet dinosaur game
//  Included from games.h.
// ============================================================================
#pragma once
#include "q20_data.h"

// all-time stats (saved with the other game stats, and backed up with his memories)
uint16_t q20Got = 0, q20Missed = 0, tttW = 0, tttL = 0, tttD = 0, bestRun = 0;
uint8_t  q20Recent[8] = { 0 };                  // what you've thought of lately: cat * 64 + thing + 1

void games2Load() {
  q20Got = prefs.getUInt("q20G", 0); q20Missed = prefs.getUInt("q20M", 0);
  tttW = prefs.getUInt("tttW", 0); tttL = prefs.getUInt("tttL", 0); tttD = prefs.getUInt("tttD", 0);
  bestRun = prefs.getUInt("bRun", 0);
  prefs.getBytes("q20R", q20Recent, sizeof(q20Recent));
}
void games2Save() {
  prefs.putUInt("q20G", q20Got); prefs.putUInt("q20M", q20Missed);
  prefs.putUInt("tttW", tttW); prefs.putUInt("tttL", tttL); prefs.putUInt("tttD", tttD);
  prefs.putUInt("bRun", bestRun);
  prefs.putBytes("q20R", q20Recent, sizeof(q20Recent));
}

// ================================================================ 20 Questions
static const char* Q20_CATS[3] = { "Animal", "Vegetable", "Mineral" };
uint8_t  qCat = 0, qNum = 0;
uint32_t qAsked = 0;
int16_t  qPen[Q20_MAXT];                        // how badly each thing fits your answers (lower = likelier)
int8_t   qCur = -1;                             // the question being asked
int8_t   qGuess = -1;                           // the thing being guessed
bool     qRemembered = false;                   // his guess is something you've picked before

bool q20Has(uint8_t t, uint8_t q) { return (Q20_T[qCat][t].yes >> q) & 1; }

void q20Think() { gState = GS_Q_THINK; gAt = millis(); }

void q20Start(uint8_t cat) {
  qCat = cat % 3; qNum = 0; qAsked = 0; qCur = -1; qGuess = -1;
  for (int t = 0; t < Q20_NT[qCat]; t++) {
    qPen[t] = 0;
    for (int k = 0; k < 8; k++) if (q20Recent[k] == qCat * 64 + t + 1) qPen[t] = -1;   // he remembers your favourites
  }
  q20Think();
}

void q20YouWin() {
  q20Missed++; games2Save();
  setMood(M_SURPRISED, 1000); queueMood(M_HAPPY, 2000);
  say("You stumped me!");
  gScore = 0;
  gameDone(4, 0, 3);
}

// Pick the next question (the one that splits the likely things most evenly), or make a guess.
void q20Next() {
  int nt = Q20_NT[qCat], nq = Q20_NQ[qCat];
  int pm = 10000;
  for (int t = 0; t < nt; t++) if (qPen[t] < pm) pm = qPen[t];
  if (pm >= 500 || qNum >= 20) { q20YouWin(); return; }
  int near = 0, best = -1;
  for (int t = 0; t < nt; t++) {
    if (qPen[t] <= pm + 1) near++;
    if (qPen[t] == pm && (best < 0 || random(3) == 0)) best = t;
  }
  int bestQ = -1, bestS = 0;
  for (int q = 0; q < nq; q++) {
    if (qAsked & (1UL << q)) continue;
    int yes = 0, no = 0;
    for (int t = 0; t < nt; t++) {
      int w = qPen[t] <= pm + 1 ? 4 : (qPen[t] <= pm + 3 ? 1 : 0);
      if (!w) continue;
      if (q20Has(t, q)) yes += w; else no += w;
    }
    int sc = min(yes, no) * 4 + random(3);
    if (sc > bestS) { bestS = sc; bestQ = q; }
  }
  if (qNum >= 19 || bestQ < 0 || bestS < 4 || (near == 1 && qNum >= 5)) {
    qGuess = best; qCur = -1;
    qRemembered = qPen[best] < 0 || (qPen[best] & 1);
    gState = GS_Q_GUESS; gAt = millis();
    setMood(M_CURIOUS, 1500);
  } else {
    qCur = bestQ; qGuess = -1;
    gState = GS_Q_ASK; gAt = millis();
  }
}

void q20Answer(uint8_t a) {                     // 0 no, 1 not sure, 2 yes
  if (gState == GS_Q_ASK && qCur >= 0) {
    qAsked |= 1UL << qCur;
    qNum++;
    if (a != 1) for (int t = 0; t < Q20_NT[qCat]; t++) if (q20Has(t, qCur) != (a == 2)) qPen[t] += 2;
    q20Think();
  } else if (gState == GS_Q_GUESS && qGuess >= 0) {
    qNum++;
    if (a == 2) {                               // he got it!
      for (int k = 7; k > 0; k--) q20Recent[k] = q20Recent[k - 1];
      q20Recent[0] = qCat * 64 + qGuess + 1;
      q20Got++; games2Save();
      setMood(M_EXCITED, 2500);
      say(qRemembered ? "I knew it! You like that one!" : "I got it!");
      gScore = qNum;
      gameDone(5, 0, qNum > 14 ? 3 : qNum > 8 ? 2 : 1);
    } else if (a == 0) {
      qPen[qGuess] = 1000;
      setMood(M_CURIOUS, 1200);
      q20Think();
    }
  }
}

const char* q20Article(const char* n) {
  if (!strcmp(n, "water") || !strcmp(n, "sand") || !strcmp(n, "gold") || !strcmp(n, "ice") || !strcmp(n, "grass") ||
      !strcmp(n, "rice") || !strcmp(n, "wheat") || !strcmp(n, "tea") || !strcmp(n, "coffee") || !strcmp(n, "paper") ||
      !strcmp(n, "wood") || !strcmp(n, "cotton") || !strcmp(n, "soap") || !strcmp(n, "lego") || !strcmp(n, "peas") ||
      !strcmp(n, "garlic") || !strcmp(n, "corn") || !strcmp(n, "broccoli") || !strcmp(n, "lettuce") ||
      !strcmp(n, "scissors") || !strcmp(n, "glasses") || !strcmp(n, "headphones")) return "";
  return strchr("aeiou", n[0]) ? "an " : "a ";
}

// ========================================================= noughts & crosses
int8_t  tb[9];                                  // 0 empty, 1 you (X), 2 him (O)
bool    tYouStart = true;
int8_t  tWinLine = -1;
int8_t  tQ[2][3];                               // each side's marks, oldest first (3.2: only three stay on the board)
uint8_t tQn[2] = { 0, 0 }, tMoves = 0;
static const uint8_t TLINES[8][3] = { {0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6} };

int tttWinner(const int8_t* b, int8_t* line = nullptr) {
  for (int i = 0; i < 8; i++) {
    int8_t a = b[TLINES[i][0]];
    if (a && a == b[TLINES[i][1]] && a == b[TLINES[i][2]]) { if (line) *line = i; return a; }
  }
  for (int i = 0; i < 9; i++) if (!b[i]) return 0;
  return 3;                                     // draw
}

// Put a mark down; with three already there, that side's oldest comes off. Returns the cell that was cleared, or -1.
static int tttPut(int8_t* b, int8_t q[2][3], uint8_t* n, int side, int cell) {     // side: 0 you, 1 him
  int gone = -1;
  if (n[side] == 3) { gone = q[side][0]; b[gone] = 0; q[side][0] = q[side][1]; q[side][1] = q[side][2]; n[side] = 2; }
  q[side][n[side]++] = cell; b[cell] = side + 1;
  return gone;
}
static int tttThink(int8_t* b, int8_t q[2][3], uint8_t* n, int side, int depth, int lo, int hi) {       // how good this is for whoever moves next
  int w = tttWinner(b);
  if (w == side + 1) return 50 + depth;
  if (w) return -50 - depth;
  if (!depth) return 0;
  for (int i = 0; i < 9; i++) if (!b[i]) {
    int8_t B[9], Q[2][3]; uint8_t N[2]; memcpy(B, b, 9); memcpy(Q, q, 6); memcpy(N, n, 2);
    tttPut(B, Q, N, side, i);
    int v = -tttThink(B, Q, N, 1 - side, depth - 1, -hi, -lo);
    if (v > lo) lo = v;
    if (lo >= hi) break;
  }
  return lo;
}
int tttFading() {                                 // the mark that comes off with the next move, or -1
  int side = gState == GS_T_YOU ? 0 : gState == GS_T_HIM ? 1 : -1;
  return side >= 0 && tQn[side] == 3 ? tQ[side][0] : -1;
}

void tttStart() {
  memset(tb, 0, sizeof(tb)); tWinLine = -1; tQn[0] = tQn[1] = 0; tMoves = 0;
  gState = tYouStart ? GS_T_YOU : GS_T_HIM; gAt = millis();
  tYouStart = !tYouStart;
}

void tttEnd() {
  int w = tttWinner(tb, &tWinLine);
  gState = GS_T_END; gAt = millis();
  if (!w) w = 3;                                // round and round: call it a draw
  if (w == 1)      { tttW++; setMood(M_SURPRISED, 900); queueMood(M_HAPPY, 1500); }
  else if (w == 2) { tttL++; setMood(M_EXCITED, 1500); }
  else             { tttD++; setMood(M_CURIOUS, 1200); }
  gScore = w;
  games2Save();
}

void tttHimMove() {
  float d = gameD(G_TTT);
  int pick = -1;
  int filled = 0; for (int i = 0; i < 9; i++) if (tb[i]) filled++;
  if (filled == 0) {                                            // first move: no need to think it all through
    static const int8_t OPEN[5] = { 4, 0, 2, 6, 8 };
    pick = OPEN[random(5)];
  } else if (random(1000) < (long)((0.3f + 0.7f * d) * 1000)) {   // a proper think
    int best = -1000;
    const int deep = filled < 4 ? 4 : d > 0.6f ? 7 : 5;
    for (int i = 0; i < 9; i++) if (!tb[i]) {
      int8_t B[9], Q[2][3]; uint8_t N[2]; memcpy(B, tb, 9); memcpy(Q, tQ, 6); memcpy(N, tQn, 2);
      tttPut(B, Q, N, 1, i); int s = -tttThink(B, Q, N, 0, deep, -1000, 1000);
      if (s > best || (s == best && random(2))) { best = s; pick = i; }
    }
  } else {
    int empty[9], n = 0;
    for (int i = 0; i < 9; i++) if (!tb[i]) empty[n++] = i;
    if (n) pick = empty[random(n)];
  }
  if (pick >= 0) { tttPut(tb, tQ, tQn, 1, pick); tMoves++; }
  if (tttWinner(tb) || tMoves >= 40) tttEnd(); else { gState = GS_T_YOU; gAt = millis(); }
}

void tttTap(int16_t x, int16_t y) {
  if (gState != GS_T_YOU) return;
  int cx = (x - 43) / 51.5f, cy = (y - 43) / 51.5f;
  if (x < 43 || y < 43 || cx > 2 || cy > 2) return;
  int i = cy * 3 + cx;
  if (tb[i]) return;
  tttPut(tb, tQ, tQn, 0, i); tMoves++;
  if (tttWinner(tb)) tttEnd(); else { gState = GS_T_HIM; gAt = millis(); }
}

void tttUpdate(uint32_t now) {
  if (gState == GS_T_HIM && now - gAt > 700) tttHimMove();
  else if (gState == GS_T_END && now - gAt > 2200) {
    float perf = gScore == 1 ? 1.0f : (gScore == 3 ? 0.3f : -0.8f);
    gameDone(gScore == 1 ? 3 : 4, perf, gScore == 1 ? 3 : gScore == 3 ? 2 : 1);
  }
}

// ================================================================ Buddy Run
struct RunOb { bool on, bird; float x, w, h, alt; bool passed; };
#define RUN_OBS 4
RunOb runOb[RUN_OBS];
float runY = 0, runVy = 0, runSpeed = 0, runDist = 0, runNext = 0, runCloud = 0;
bool  runDead = false;
const float RUN_GROUND = 171, RUN_X = 62, RUN_S = 0.66f;
struct RunCoin { bool on; float x, y; };
#define RUN_COINS 6
RunCoin  runCoin[RUN_COINS];
uint8_t  runPurse = 0;                           // coins towards the next double-score burst
uint32_t runX2 = 0, runHoldAt = 0;               // double score until; jump held since
bool     runHeld = false;

void runStart() {
  for (int i = 0; i < RUN_OBS; i++) runOb[i].on = false;
  for (int i = 0; i < RUN_COINS; i++) runCoin[i].on = false;
  runPurse = 0; runX2 = 0; runHeld = touching;
  runY = 0; runVy = 0; runDist = 0; runDead = false; gScore = 0; gNewBest = false;
  runSpeed = 120 + 110 * gameD(G_RUN);
  runNext = 260;
  gState = GS_R_PLAY; gAt = millis();
}


void runUpdate(uint32_t now, float dt) {
  if (gState == GS_R_DEAD) {
    if (now - gAt > 1300) {
      gNewBest = gScore > bestRun;
      if (gNewBest) { bestRun = gScore; if (gScore >= 5) memEvent(EV_BEST, G_RUN, gScore); }
      games2Save();
      float d = gameD(G_RUN), target = 8 + 18 * d;
      gameDone(min(6.0f, 2 + gScore / 4.0f), clampf((gScore - target) / max(3.0f, target * 0.6f), -1, 1));
    }
    return;
  }
  if (gState != GS_R_PLAY) return;
  float d = gameD(G_RUN);
  runSpeed = min(360.0f, 120 + 110 * d + gScore * (3 + 3 * d));
  // jumping: a tap is a hop, holding goes higher (straight from the finger, so there's no delay)
  if (touching && !runHeld && runY <= 0.5f) { runVy = 350; runHoldAt = now; }
  runHeld = touching;
  if (runHeld && runHoldAt && now - runHoldAt < 170) runVy = max(runVy, 350.0f);
  else runHoldAt = 0;
  runVy -= 1450 * dt;
  runY = max(0.0f, runY + runVy * dt);
  if (runY == 0 && runVy < 0) runVy = 0;
  runDist += runSpeed * dt;
  runCloud += runSpeed * 0.15f * dt;
  // new rocks and birds
  runNext -= runSpeed * dt;
  if (runNext <= 0) {
    for (int i = 0; i < RUN_OBS; i++) if (!runOb[i].on) {
      RunOb& o = runOb[i];
      o.on = true; o.passed = false; o.x = 250;
      o.bird = gScore >= 5 && d > 0.3f && random(100) < (long)(15 + 30 * d);
      if (o.bird) { o.w = 18; o.h = 10; o.alt = random(2) ? 12 : 50; }   // low ones: jump; high ones: stay down
      else { o.w = 12 + random(3) * 5; o.h = 16 + random(3) * 6 + (d > 0.6f ? 4 : 0); o.alt = 0; }
      break;
    }
    runNext = runSpeed * frand(0.85f, 1.6f) * (1.15f - 0.3f * d) + 30;
    if (random(100) < 45) {                                     // an arc of coins over whatever's coming
      int n = 0; for (int i = 0; i < RUN_COINS && n < 3; i++) if (!runCoin[i].on) { runCoin[i].on = true; runCoin[i].x = 238 + n * 19; runCoin[i].y = n == 1 ? 62 : 55; n++; }
    }
  }
  for (int i = 0; i < RUN_COINS; i++) {
    RunCoin& c = runCoin[i];
    if (!c.on) continue;
    c.x -= runSpeed * dt;
    if (c.x < -12) { c.on = false; continue; }
    if (fabsf(c.x - RUN_X) < 19 && fabsf(c.y - (runY + 17)) < 23) {
      c.on = false; gScore += now < runX2 ? 2 : 1;
      if (now >= runX2 && ++runPurse >= 5) { runPurse = 0; runX2 = now + 8000; }
    }
  }
  for (int i = 0; i < RUN_OBS; i++) {
    RunOb& o = runOb[i];
    if (!o.on) continue;
    o.x -= runSpeed * dt;
    if (o.x + o.w < 0) { o.on = false; continue; }
    if (!o.passed && o.x + o.w < RUN_X - 14) { o.passed = true; gScore += now < runX2 ? 2 : 1; }
    // crash? (his body is about 30 wide and 32 tall, feet at runY)
    float bl = RUN_X - 11, br = RUN_X + 11, bb = runY + 3, bt = runY + 29;
    float ol = o.x + 2, orr = o.x + o.w - 2, ob = o.alt, ot = o.alt + o.h - 2;
    if (br > ol && bl < orr && bt > ob && bb < ot) {
      runDead = true; gState = GS_R_DEAD; gAt = now;
      setMood(M_DIZZY, 1500);
    }
  }
}
