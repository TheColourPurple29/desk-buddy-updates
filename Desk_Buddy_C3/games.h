// ============================================================================
//  games.h - the Play page (Snack Attack, Where's Buddy?, Rock Paper Scissors)
//  and his accessories. Included from Desk_Buddy_C3.ino.
// ============================================================================
#pragma once

// ================================================================== looks ===
void fillHalfDisc(float cx, float cy, float r, uint16_t c) {          // top half of a circle
  const int N = 18;
  for (int i = 0; i < N; i++) {
    float a0 = PI + PI * i / N, a1 = PI + PI * (i + 1) / N;
    spr.fillTriangle(cx, cy, cx + cosf(a0) * r, cy + sinf(a0) * r, cx + cosf(a1) * r, cy + sinf(a1) * r, c);
  }
}

// Drawn over his face. Uses where drawFace() just put his eyes.
void drawAccessory(float t) {
  if (!ST.accessory || act == A_SHADES || mood == M_DIZZY) return;
  float cx = (faceLX + faceRX) / 2, ey = faceEyeY;
  switch (ST.accessory) {
    case 1: {                                                  // bow
      float bx = faceRX + 24, by = ey - 54;
      uint16_t c = RGB565(0xFF5A8C), d = RGB565(0xC23B68);
      spr.fillTriangle(bx, by, bx - 18, by - 12, bx - 18, by + 12, c);
      spr.fillTriangle(bx, by, bx + 18, by - 12, bx + 18, by + 12, c);
      spr.fillCircle(bx, by, 5, d);
      break;
    }
    case 2: {                                                  // party hat
      float by = ey - 44, tip = by - 50, hx = cx + 6;
      spr.fillTriangle(hx - 26, by, hx + 26, by, hx + 4, tip, RGB565(0xB48CFF));
      for (int k = 1; k <= 2; k++) {
        float f = k / 3.0f, y = by - (by - tip) * f, half = 26 * (1 - f);
        spr.fillRect(hx + 4 * f - half, y - 2, half * 2, 4, COL_GOLD);
      }
      spr.fillCircle(hx + 4, tip, 6, RGB565(0xFF5A8C));
      break;
    }
    case 3: {                                                  // cap
      float by = ey - 42;
      fillHalfDisc(cx, by, 58, RGB565(0x2E9BFF));
      spr.fillEllipse(cx + 44, by, 34, 6, RGB565(0x1F6FC0));
      spr.fillCircle(cx, by - 57, 4, RGB565(0x1F6FC0));
      break;
    }
    case 4: {                                                  // glasses
      uint16_t c = COL_TEXT;
      const float gr = ST.look == LK_ORIGINAL ? 40 : 43;            // (the new eyes are a little bigger)
      for (int k = 0; k < 3; k++) { spr.drawCircle(faceLX, ey, gr + k, c); spr.drawCircle(faceRX, ey, gr + k, c); }
      spr.drawFastHLine(faceLX + gr + 1, ey - 6, (faceRX - faceLX) - gr * 2 - 2, c);
      spr.drawFastHLine(faceLX + gr + 1, ey - 5, (faceRX - faceLX) - gr * 2 - 2, c);
      break;
    }
    case 5: {                                                  // flower
      float fx = faceLX - 22, fy = ey - 52;
      for (int k = 0; k < 5; k++) { float a = k * 1.2566f + 0.3f; spr.fillCircle(fx + cosf(a) * 8, fy + sinf(a) * 8, 6, RGB565(0xFFD1EC)); }
      spr.fillCircle(fx, fy, 5, COL_GOLD);
      break;
    }
    default: break;
  }
}

// ================================================================== games ===
enum GameId : uint8_t { G_NONE, G_SNACK, G_HIDE, G_RPS, G_20Q, G_TTT, G_RUN, G_SAYS, G_BOP, G_PAIRS,
                        G_LOOP, G_SIX, G_FOOTY, G_STACK, G_FOUR, G_MAZE };      // (the numbers are used in his memory: only ever add to the end, 16 at most)
#define NGAMES 15
enum GState : uint8_t { GS_RESULT = 1, GS_INTRO = 2, GS_COUNT = 4,                                // the end, how to play, and 3-2-1
                        GS_PLAY = 3,                                            // snack attack running
                        GS_SHOW = 10, GS_HIDE = 11, GS_SHUFFLE = 12, GS_PICK = 13, GS_REVEAL = 14,   // where's buddy
                        GS_CHOOSE = 20, GS_SHAKE = 21, GS_RPS_REVEAL = 22,     // rock paper scissors
                        GS_Q_CAT = 30, GS_Q_THINK = 31, GS_Q_ASK = 32, GS_Q_GUESS = 33,   // 20 questions
                        GS_T_YOU = 40, GS_T_HIM = 41, GS_T_END = 42,           // noughts and crosses
                        GS_R_PLAY = 50, GS_R_DEAD = 51,                        // buddy run
                        GS_S_SHOW = 60, GS_S_INPUT = 61, GS_S_NEXT = 62,       // buddy says
                        GS_B_PLAY = 70,                                         // bug bop
                        GS_P_PLAY = 80, GS_P_END = 81,                         // pairs
                        GS_N_PLAY = 90, GS_N_WAIT = 91, GS_N_FLY = 92, GS_N_END = 93 };   // the six from 3.3
uint8_t  game = G_NONE, gState = 0;
uint32_t gAt = 0, gEnd = 0, gLast = 0;
int      gScore = 0;
bool     gNewBest = false;
uint16_t bestSnack = 0, bestHide = 0, rpsWins = 0, rpsLosses = 0;
uint32_t chewUntil = 0, hotUntil = 0;
static const char* GAME_NAMES[] = { "", "Snack Attack", "Hide and seek", "Rock paper scissors", "20 Questions", "Noughts & crosses", "Buddy Run",
                                    "Buddy Says", "Bug Bop", "Pairs", "Loop the Loop", "Hit for Six", "Footy Flick", "Cake Stack", "Four in a Row", "Marble Maze" };
uint8_t  gMenu = 0;                                         // which game the menu is showing
static const char* GLEVEL_NAMES[] = { "Easy", "Normal", "Hard", "Adaptive" };
#define  GCOUNT_MS 560                                      // each beat of the 3, 2, 1
uint8_t  gStars = 0;                                        // how the last game went: 1 to 3
uint16_t gCombo = 0;                                        // good ones in a row
int gMult() { return gCombo >= 8 ? 3 : gCombo >= 4 ? 2 : 1; }
int8_t   gLevelMove = 0;                                    // adaptive: +1 got harder, -1 got easier, after a game
uint16_t snackGood = 0, snackChillies = 0, snackGot = 0;                  // this round: good snacks offered, chillies eaten
uint8_t  rpsLastYou = 3;                                    // your last move this match (3 = none yet)

// How hard a game is right now, 0 (very easy) to 1 (very hard).
float gameD(uint8_t g) { return gameDiff(g - 1); }

void games2Load();
void games2Save();
void games3Load();
void games4Load();
void gamesLoad() {
  games2Load();
  games3Load();
  games4Load();
  gamesPlayed = prefs.getUInt("gPlay", 0);
  bestSnack   = prefs.getUInt("gSnack", 0);
  bestHide    = prefs.getUInt("gHide", 0);
  rpsWins     = prefs.getUInt("rpsW", 0);
  rpsLosses   = prefs.getUInt("rpsL", 0);
}

void gamesSave() {
  prefs.putUInt("gPlay", gamesPlayed);
  prefs.putUInt("gSnack", bestSnack);
  prefs.putUInt("gHide", bestHide);
  prefs.putUInt("rpsW", rpsWins);
  prefs.putUInt("rpsL", rpsLosses);
}

// A game ended: it counts, and it makes him like you a bit more.
// perf: how well you did, -1 (struggled) to +1 (way too easy) - adaptive difficulty moves with it.
void gameDone(float affectionGain, float perf, int stars = 0) {
  { bool vs = game == G_RPS || game == G_TTT || game == G_FOUR;                          // (soul.h: how he takes it)
    soulGame(game, game == G_TTT ? (gScore == 1 ? 1 : gScore == 2 ? -1 : 0) : perf > 0.01f ? 1 : perf < -0.01f ? -1 : 0, vs, gNewBest); }
  gStars = stars ? stars : perf >= 0.35f ? 3 : perf >= -0.35f ? 2 : 1;
  gamesPlayed++;
  petPlayed();
  gLevelMove = gameRated(game - 1, perf);
  memBond(1.5f);
  affection = clampf(affection + affectionGain, 0, 100);
  prefsDirty = true;
  gamesSave();
  gState = GS_RESULT;
  gAt = millis();
}

void gameQuit() { game = G_NONE; gState = 0; }
bool gameHolds() {                                          // holding means something in these games
  return (game == G_RUN && gState == GS_R_PLAY) || (game == G_FOUR && gState == GS_N_PLAY && tStartY <= 200) || (game == G_MAZE && gState >= GS_N_PLAY);
}

// Hold on the games menu: change the difficulty.
bool gameLongPress() {
  if (page != PG_PLAY || game != G_NONE) return false;
  ST.gameLevel = (ST.gameLevel + 1) % 4;
  settingsSave(); reportLocal = true; reportDone = false;
  static const char* L[] = { "Easy does it!", "Normal it is.", "Hard mode. Bring it!", "I'll match how you play!" };
  say(L[ST.gameLevel]); sayForced = true;
  return true;
}

// ------------------------------------------------------------ snack attack ---
struct Snack { bool on, fly; uint8_t kind; float ang, rad, spd, age, life, fx, fy, fk; };
#define SNACKS 4
#define SNACK_SECS 30
Snack snacks[SNACKS];
uint32_t nextSnack = 0;

void snackXY(const Snack& s, float& x, float& y) { x = 120 + cosf(s.ang) * s.rad; y = 112 + sinf(s.ang) * s.rad; }

void snackStart() {
  for (int i = 0; i < SNACKS; i++) snacks[i].on = false;
  gScore = 0; gNewBest = false;
  gState = GS_PLAY; gAt = millis(); gEnd = gAt + SNACK_SECS * 1000UL;
  snackGood = 0; snackChillies = 0; snackGot = 0; gCombo = 0;
  nextSnack = gAt + 300;
  chewUntil = hotUntil = 0;
}

void snackEat(const Snack& s) {
  uint32_t now = millis();
  if (s.kind == 4) {
    if (gScore > 0) gScore--;
    snackChillies++; gCombo = 0;
    hotUntil = now + 1500;
  } else {
    gCombo++; snackGot++;
    gScore += (s.kind == 5 ? 3 : 1) * gMult();
    petSnack();
    chewUntil = now + 600;
  }
}

void snackUpdate(uint32_t now, float dt) {
  if (gState != GS_PLAY) return;
  if (now >= gEnd) {
    gNewBest = gScore > bestSnack;
    if (gNewBest) { bestSnack = gScore; if (gScore >= 5) memEvent(EV_BEST, G_SNACK, gScore); }
    setMood(M_HAPPY, 2500);
    say(snackGot >= 10 ? "So full! Thank you!" : "Yum!");
    float caught = snackGood ? (float)snackGot / snackGood : 0;    // share of the good snacks you got to him
    gameDone(min(8.0f, 2 + snackGot / 2.0f), clampf((caught - 0.55f) * 2.5f - snackChillies * 0.15f, -1, 1));
    return;
  }
  int count = 0;
  float d = gameD(G_SNACK);                                     // harder: faster, shorter-lived, more chillies
  for (int i = 0; i < SNACKS; i++) if (snacks[i].on) count++;
  if (now > nextSnack && count < (d > 0.4f ? SNACKS : SNACKS - 1)) {
    for (int i = 0; i < SNACKS; i++) if (!snacks[i].on) {
      Snack& s = snacks[i];
      s.on = true; s.fly = false;
      s.kind = random(100) < (long)(8 + 24 * d) ? 4 : random(100) < 6 ? 5 : random(4);
      if (s.kind != 4) snackGood++;
      s.ang = frand(0, 2 * PI); s.rad = frand(86, 100);
      s.spd = frand(0.25f, 0.6f) * (0.6f + 1.5f * d) * (random(2) ? 1 : -1);
      s.age = 0; s.life = frand(4.5f, 6.5f) * (1.0f - 0.45f * d);
      break;
    }
    nextSnack = now + (uint32_t)(frand(700, 1200) * (1.0f - 0.45f * d));
  }
  for (int i = 0; i < SNACKS; i++) {
    Snack& s = snacks[i];
    if (!s.on) continue;
    if (s.fly) {
      s.fk += dt / 0.35f;
      if (s.fk >= 1) { s.on = false; snackEat(s); }
    } else {
      s.ang += s.spd * dt;
      s.age += dt;
      if (s.age > s.life) { s.on = false; if (s.kind != 4) gCombo = 0; }      // it floated away, and the streak with it
    }
  }
}

void snackTap(int16_t x, int16_t y) {
  for (int i = 0; i < SNACKS; i++) {
    Snack& s = snacks[i];
    if (!s.on || s.fly) continue;
    float sx, sy;
    snackXY(s, sx, sy);
    if ((sx - x) * (sx - x) + (sy - y) * (sy - y) < 32 * 32) { s.fly = true; s.fx = sx; s.fy = sy; s.fk = 0; return; }
  }
}

// ----------------------------------------------------------- where's buddy ---
const float SLOT_X[3] = { 56, 120, 184 };
uint8_t  boxSlot[3] = { 0, 1, 2 };                              // which slot each box is in
uint8_t  buddyBox = 0, swapA = 0, swapB = 1, swapsLeft = 0, pickedSlot = 0;
uint16_t swapMs = 500;
bool     foundIt = false;

void hideRound() {
  buddyBox = random(3);
  gState = GS_SHOW; gAt = millis();
}

void hideStart() {
  for (int i = 0; i < 3; i++) boxSlot[i] = i;
  gScore = 0; gNewBest = false;
  hideRound();
}

void hideNextSwap() {
  swapA = random(3);
  swapB = (swapA + 1 + random(2)) % 3;
  gAt = millis();
}

void hideUpdate(uint32_t now) {
  uint32_t e = now - gAt;
  if (gState == GS_SHOW && e > 1400) { gState = GS_HIDE; gAt = now; }
  else if (gState == GS_HIDE && e > 500) {
    float d = gameD(G_HIDE);                                     // harder: more swaps, faster
    swapsLeft = min(18, 2 + (int)(3 * d) + gScore * (1 + (int)(2 * d)));
    swapMs = (uint16_t)max(150, (int)(600 - 250 * d) - gScore * (int)(35 + 25 * d));
    gState = GS_SHUFFLE; hideNextSwap();
  } else if (gState == GS_SHUFFLE && e >= swapMs) {
    uint8_t t = boxSlot[swapA]; boxSlot[swapA] = boxSlot[swapB]; boxSlot[swapB] = t;
    if (--swapsLeft == 0) { gState = GS_PICK; gAt = now; }
    else hideNextSwap();
  } else if (gState == GS_REVEAL && e > 1700) {
    if (foundIt) hideRound();
    else {
      gNewBest = gScore > bestHide;
      if (gNewBest) { bestHide = gScore; if (gScore >= 3) memEvent(EV_BEST, G_HIDE, gScore); }
      gameDone(2 + min(6, gScore), clampf((gScore - 3) / 3.0f, -1, 1));
    }
  }
}

void hideTap(int16_t x) {
  if (gState != GS_PICK) return;
  pickedSlot = x < 88 ? 0 : (x > 152 ? 2 : 1);
  foundIt = boxSlot[buddyBox] == pickedSlot;
  gState = GS_REVEAL; gAt = millis();
  if (foundIt) {
    gScore++;
    setMood(M_HAPPY, 1500);
  } else {
    setMood(M_EXCITED, 1500);
  }
}

// ----------------------------------------------------------------- r-p-s ---
uint8_t rpsYou = 0, rpsMe = 0, rpsScoreYou = 0, rpsScoreMe = 0;

void rpsStart() { rpsScoreYou = rpsScoreMe = 0; rpsLastYou = 3; gState = GS_CHOOSE; gAt = millis(); }

void rpsUpdate(uint32_t now) {
  uint32_t e = now - gAt;
  if (gState == GS_SHAKE && e > 1300) {
    // He's learning your habits: on harder settings he often plays what beats your usual next move.
    float d = gameD(G_RPS);
    int guess = rpsPredict(rpsLastYou);
    if (guess >= 0 && random(1000) < (long)(d * 850)) rpsMe = (guess + 1) % 3;
    else if (d < 0.2f && random(100) < 20) rpsMe = (rpsYou + 2) % 3;       // easy: he lets you win now and then
    else rpsMe = random(3);
    rpsLearn(rpsLastYou, rpsYou);
    rpsLastYou = rpsYou;
    gState = GS_RPS_REVEAL; gAt = now;
    int r = (3 + rpsYou - rpsMe) % 3;                             // 0 draw, 1 you win, 2 he wins
    if (r == 1)      { rpsScoreYou++; setMood(M_SURPRISED, 800); queueMood(M_HAPPY, 1500); }
    else if (r == 2) { rpsScoreMe++;  setMood(M_EXCITED, 1500); }
    else             { setMood(M_CURIOUS, 1200); }
  } else if (gState == GS_RPS_REVEAL && e > 1900) {
    if (rpsScoreYou >= 3 || rpsScoreMe >= 3) {
      bool youWon = rpsScoreYou > rpsScoreMe;
      if (youWon) { rpsWins++; say("You win! Rematch?"); } else { rpsLosses++; say("I win! Good game!"); }
      gameDone(4, youWon ? (rpsScoreMe == 0 ? 1.0f : 0.6f) : (rpsScoreYou == 0 ? -1.0f : -0.6f));
    } else { gState = GS_CHOOSE; gAt = now; }
  }
}

#include "games2.h"
#include "games3.h"
#include "games4.h"
// The finger came up after a slide. True: the game used it, so it isn't a swipe to another page.
bool gameLift(int16_t x, int16_t y0, int dx, int dy) {
  if (page != PG_PLAY || pageAnimStart || gState < GS_N_PLAY) return false;
  if (game == G_FOOTY) return footyFlick(dx, dy) || abs(dx) <= abs(dy) * 1.5f;
  if (game == G_FOUR) return fourLift(x, y0);
  return false;
}

// ------------------------------------------------------------ hooks -------
static bool gameCounts(uint8_t g) { return g == G_SNACK || g == G_RUN || g == G_BOP || g == G_LOOP || g == G_MAZE; }           // the quick ones get a 3, 2, 1
static void gameBegin() {
  gScore = 0; gNewBest = false; gLevelMove = 0; gCombo = 0;
  switch (game) {
    case G_SNACK: snackStart(); break;  case G_HIDE: hideStart(); break;  case G_RPS: rpsStart(); break;
    case G_20Q: gState = GS_Q_CAT; gAt = millis(); break;
    case G_TTT: tttStart(); break;      case G_RUN: runStart(); break;    case G_SAYS: saysStart(); break;
    case G_BOP: bopStart(); break;      case G_PAIRS: pairsStart(); break;
    case G_LOOP: loopStart(); break;    case G_SIX: sixStart(); break;    case G_FOOTY: footyStart(); break;
    case G_STACK: stackStart(); break;  case G_FOUR: fourStart(); break;
#if BUDDY_S3
    case G_MAZE: mazeStart(); break;
#endif
    default: gameQuit(); break;
  }
}
static void gameGo() { if (gameCounts(game)) { gState = GS_COUNT; gAt = millis(); } else gameBegin(); }
void playMenuTap(int16_t x, int16_t y);
bool gameTap(int16_t x, int16_t y) {
  if (page != PG_PLAY) return false;
  int z = x < 80 ? 0 : (x > 160 ? 2 : 1);
  if (game == G_NONE) { playMenuTap(x, y); return true; }
  if (gState == GS_RESULT) { if (millis() - gAt > 700) { if (y > 190 && x >= 120) gameQuit(); else if (y > 190) { gLevelMove = 0; gameGo(); } } return true; }
  if (gState == GS_INTRO) { gameGo(); return true; }
  if (gState == GS_COUNT) return true;
  if (game == G_SNACK) snackTap(x, y);
  else if (game == G_HIDE) hideTap(x);
  else if (game == G_RPS && gState == GS_CHOOSE) { rpsYou = z; gState = GS_SHAKE; gAt = millis(); }
  else if (game == G_20Q) {
    if (gState == GS_Q_CAT) q20Start(z);
    else if (gState == GS_Q_ASK) q20Answer(z);
    else if (gState == GS_Q_GUESS && z != 1) q20Answer(z);
  }
  else if (game == G_TTT) tttTap(x, y);
  else if (game == G_SAYS) saysTap(x, y);
  else if (game == G_BOP) bopTap(x, y);
  else if (game == G_PAIRS) pairsTap(x, y);
  else if (game == G_LOOP) loopTap();
  else if (game == G_SIX) sixTap();
  else if (game == G_STACK) stackTap();
  else if (game == G_FOUR) fourLift(x, y);
  return true;
}

void gameBrain(uint32_t now) {
  float dt = gLast ? min(0.1f, (now - gLast) / 1000.0f) : 0;
  gLast = now;
  if (game && page != PG_PLAY) { gameQuit(); return; }             // left the page: game over, no harm done
  if (!game) return;
  if (gState != GS_RESULT && gState != GS_INTRO) pageLastTouch = now;   // don't time out mid-game
  if (gState == GS_COUNT) { if (now - gAt >= 4 * GCOUNT_MS - 120) gameBegin(); return; }
  if (game >= G_LOOP && gState < GS_N_PLAY) return;                      // not started yet, or over
  if (game == G_SNACK) snackUpdate(now, dt);
  else if (game == G_HIDE) hideUpdate(now);
  else if (game == G_RPS) rpsUpdate(now);
  else if (game == G_20Q && gState == GS_Q_THINK && now - gAt > 900) q20Next();
  else if (game == G_TTT) tttUpdate(now);
  else if (game == G_RUN) runUpdate(now, dt);
  else if (game == G_SAYS) saysUpdate(now);
  else if (game == G_BOP) bopUpdate(now);
  else if (game == G_PAIRS) pairsUpdate(now);
  else if (game == G_LOOP) loopUpdate(now, dt);
  else if (game == G_SIX) sixUpdate(now);
  else if (game == G_FOOTY) footyUpdate(now);
  else if (game == G_STACK) stackUpdate(now, dt);
  else if (game == G_FOUR) fourUpdate(now);
#if BUDDY_S3
  else if (game == G_MAZE) mazeUpdate(now, dt);
#endif
}

void gameFaceOverride(FaceP& tgt) {
  if (page != PG_PLAY || game != G_SNACK || gState != GS_PLAY) return;
  uint32_t now = millis();
  if (now < hotUntil) { tgt = PRESETS[M_GRUMPY]; tgt.blush = 1.0f; tgt.mOpen = 0.8f; tgt.mW = 22; }
  else if (now < chewUntil) { tgt = PRESETS[M_HAPPY]; tgt.lidB = 0.3f; tgt.mOpen = (sinf(now / 55.0f) > 0) ? 0.55f : 0.12f; tgt.mW = 20; }
  else { tgt = PRESETS[M_HAPPY]; tgt.lidB = 0; tgt.mOpen = 0.3f; tgt.mW = 18; }   // mouth open, waiting
}

#include "gameart.h"
void playMenuTap(int16_t x, int16_t y) {
  int pg = gMenu / 4;
  if (x < 46) { gMenu = ((pg + GMENU_PAGES - 1) % GMENU_PAGES) * 4; return; }
  if (x > 194) { gMenu = ((pg + 1) % GMENU_PAGES) * 4; return; }
  if (y >= 188) { gameLongPress(); return; }                                 // the difficulty button
  if (y < 40 || y > 174) return;
  int k = pg * 4 + (y >= 108 ? 2 : 0) + (x >= 120 ? 1 : 0);
  if (k >= GMENU_N) return;
  game = GMENU[k]; gState = GS_INTRO; gAt = millis();
}
void gameOpen(uint8_t g) { for (int i = 0; i < GMENU_N; i++) if (GMENU[i] == g) gMenu = i; game = g; gState = GS_INTRO; gAt = millis(); }
