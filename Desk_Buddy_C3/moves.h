// ============================================================================
//  moves.h (3.1) - he feels it when you move him (S3 board only: it has the sensor).
//  Tilted, upside down, picked up, shaken, dropped, face down, on his side, desk
//  knocked. Also turns the whole picture so that it stays the right way up.
//
//  "motion" in the Serial Monitor prints what the sensor says; the numbers just
//  below are the ones to change if he's too jumpy or doesn't notice things.
//  Included from Desk_Buddy_C3.ino, after eyes.h.
// ============================================================================
#pragma once

Spring mxX = { 0, 0 }, mxY = { 0, 0 }, mxLean = { 0, 0 };    // where his face slides to, and how far he leans to stay level

#if BUDDY_S3
#define FEEL_STILL    0.045f     // less movement than this (in g) counts as lying still
#define FEEL_KNOCK    0.10f      // a short jolt of at least this much is a knock on the desk
#define FEEL_KNOCK_MS 420        // longer than this isn't a knock
#define FEEL_PICK_MS  650        // moving for this long: somebody has picked him up
#define FEEL_FALL     0.40f      // lighter than this: he's falling
#define FEEL_FALL_MS  80
#define FEEL_LAND     2.2f       // landing harder than this hurts
#define FEEL_SHAKE    9.0f
#define FEEL_TURN_MS  400        // held a new way up for this long: turn the picture
#define FEEL_UPSIDE_MS 3600      // hanging upside down for this long before he turns himself round
#define FEEL_BED_MS   45000      // lying on his side for this long is bedtime

enum MoveScene : uint8_t { MX_NONE, MX_PICKED, MX_SETDOWN, MX_RATTLE, MX_FALL, MX_LAND, MX_SPLAT, MX_OW, MX_UPSIDE, MX_FLIP, MX_PEEK, MX_CHECK };
static const char* MX_NAMES[] = { "nothing", "picked up", "set down", "shaken", "falling", "landing", "splat", "ow", "upside down", "turning himself", "peeking", "one eye open" };
MoveScene mx = MX_NONE;
uint32_t mxAt = 0;
uint8_t  mvCheck = 0;                                        // the movement check: 1 = hold me upright, 2 = on my back
static uint32_t mvCheckAt = 0, mvCheckSaid = 0; static bool mvCheckWait = false, mvCheckOops = false;
static float mvDown = 0; static int8_t mvZ = 1; static bool mvKnown = false, mvAngOK = false;       // which way is down, and does + mean "screen up"
static float mvPhi = 0, mvPlane = 0, mvOut = 0, mvOff = 0, mvRest = 0, mvEnv = 0, mvPeak = 0, mvLight = 1;
static bool  mvBurst = false, mvHeld = false, mvDarkOn = false, mvBed = false, mvUpDone = false, mvBooted = false;
static uint32_t mvBurstAt = 0, mvQuietAt = 0, mvRestMs = 0, mvCandAt = 0, mvFallAt = 0, mvFlatAt = 0, mvLiftAt = 0, mvSideAt = 0, mvShookAt = 0, mvTiltAt = 0, mvKnockAt = 0, mvAsleepKnock = 0, mvStillAt = 0;
static uint8_t mvCand = 0, mvAbs = 0, mvHome = 0;            // quarters: being considered, now, and how he usually sits
static float mvTurnV = 0;

bool movesDark()      { return mvDarkOn; }
bool movesResting()   { return mvDarkOn || mvBed; }
bool movesBusy()      { return mx != MX_NONE && mx != MX_SETDOWN; }
bool movesHoldsEyes() { return mx == MX_CHECK || mx == MX_RATTLE || mx == MX_PEEK; }
bool movesTears()     { return mx == MX_OW; }
static float wrap180(float a) { while (a > 180) a -= 360; while (a <= -180) a += 360; return a; }
static void mxGo(MoveScene s) { mx = s; mxAt = millis(); }
static bool mvFace() { return page == PG_FACE && !pageAnimStart && !rem && !msgVisible() && !cardUntil && !petHidesFace() && !(portalOn && millis() > portalHideUntil); }
static void mvSay(const char* s, uint32_t gap, uint32_t& last) { uint32_t n = millis(); if (last && n - last < gap) return; last = n; say(s, 2600); }
static uint32_t saidTilt = 0, saidPick = 0, saidKnock = 0, saidSide = 0, saidUp = 0;

static void mvTurnTo(uint8_t q) {
  s3Quarter = q & 3;
  mvAbs = s3Quarter; mvOff = wrap180(mvPhi - s3Quarter * 90.0f);
  if (!ST.motion) { s3Turn = s3Quarter * 90; mvTurnV = 0; }
}

void movesLoad() {
  mvKnown = prefs.isKey("mvd");
  if (mvKnown) { mvDown = prefs.getFloat("mvd", 0); mvZ = prefs.getUChar("mvz", 1) ? 1 : -1; mvAngOK = true; }
  else if (imuOK) movesCheckStart();
}
void movesPrint() {
  Con.printf("Motion: x=%.2f y=%.2f z=%.2f g | turned %.0f deg, screen %s %.2f | moving %.3f, shake %.1f | %s%s%s | picture turned %u, check %s\n", gx, gy, gz, mvPhi,
             mvOut < 0 ? "down" : "up", fabsf(mvOut), mvEnv, shakeLevel, MX_NAMES[mx], mvHeld ? ", in your hand" : "", mvBed ? ", bedtime" : "", s3Quarter * 90, mvKnown ? "done" : "not done (type: motion check)");
}

// ---- the movement check: two taps, once, so he knows which way is up
void movesCheckStart() {
  if (!imuOK) { Con.println("Motion: no sensor found"); return; }
  mvCheck = 1; mvCheckAt = millis(); mvCheckWait = true; mvCheckOops = false;
  s3Quarter = 0; s3Turn = 0; mvDarkOn = mvBed = false; mxGo(MX_NONE); blTarget = max<int>(BRIGHTNESS, 150);
}
void movesCheckTouch(bool down) {
  if (millis() - mvCheckAt > 90000) { mvCheck = 0; blTarget = BRIGHTNESS; Con.println("Movement check: no tap, using my best guess. It's in Settings > System."); return; }
  if (!down) { mvCheckWait = false; return; }
  if (mvCheckWait) return;
  mvCheckWait = true; mvCheckAt = millis();
  float flat = sqrtf(gx * gx + gy * gy);
  mvCheckOops = false;
  if (mvCheck == 1) {
    if (flat < 0.75f) { mvCheckOops = true; return; }
    mvDown = atan2f(gy, gx); mvCheck = 2;
  } else {
    if (fabsf(gz) < 0.8f) { mvCheckOops = true; return; }
    mvZ = gz > 0 ? 1 : -1; mvKnown = mvAngOK = true; mvCheck = 0; mvBooted = false;
    prefs.putFloat("mvd", mvDown); prefs.putUChar("mvz", mvZ > 0);
    blTarget = BRIGHTNESS; goPage(PG_FACE, 1); setMood(M_HAPPY, 2500); say("Got it. I know which way is up!");
    Con.printf("Movement check: done (down %.2f, screen up %d)\n", mvDown, mvZ);
  }
}
void drawMovesCheck(float t) {
  spr.fillSprite(COL_BG);
  spr.setTextDatum(MC_DATUM); spr.setTextColor(COL_DIM);
  spr.drawString(mvCheck == 1 ? "1 of 2" : "2 of 2", 120, 34, 2);
  spr.setTextColor(COL_TEXT);
  spr.drawString(mvCheck == 1 ? "Hold me upright" : "Lay me on my back", 120, 62, 2);
  float bob = sinf(t * 3) * 2;
  if (mvCheck == 1) {                                        // a little upright him, with an arrow
    spr.fillSmoothCircle(120, 118, 32, COL_BUBBLE, COL_BG);
    for (int d = -1; d <= 1; d += 2) spr.fillSmoothRoundRect(120 + d * 11 - 5, 108, 10, 15, 4, COL_EYE, COL_BUBBLE);
    spr.drawWideLine(174, 134 + bob, 174, 104 + bob, 4, COL_GOLD); spr.drawWideLine(174, 104 + bob, 165, 113 + bob, 4, COL_GOLD); spr.drawWideLine(174, 104 + bob, 183, 113 + bob, 4, COL_GOLD);
  } else {                                                   // lying flat, seen from the side
    spr.fillSmoothRoundRect(82, 126, 76, 14, 6, COL_BUBBLE, COL_BG); spr.fillRect(88, 124, 64, 3, COL_EYE);
    spr.drawWideLine(120, 114 + bob, 120, 90 + bob, 4, COL_GOLD); spr.drawWideLine(120, 90 + bob, 111, 99 + bob, 4, COL_GOLD); spr.drawWideLine(120, 90 + bob, 129, 99 + bob, 4, COL_GOLD);
  }
  spr.setTextColor(mvCheckOops ? COL_GOLD : COL_DIM);
  spr.drawString(mvCheckOops ? (mvCheck == 1 ? "Not quite: more upright" : "Not quite: lay me flat") : (mvCheck == 1 ? "so you can read this" : "screen to the ceiling"), 120, 168, 2);
  spr.setTextColor(COL_TEXT); spr.drawString("then tap me", 120, 194, 2);
}

// ---- what just happened? (50 times a second, right after the sensor is read)
bool lifeKnock();
void lifeDropped();
static void feelKnock() {
  uint32_t now = millis();
  if (!mvFace() || act || mx != MX_NONE || touching || now - mvKnockAt < 900) return;
  mvKnockAt = now;
  Con.println("Motion: knock");
  if (mood == M_ASLEEP && !mvDarkOn) {
    if (mvAsleepKnock && now - mvAsleepKnock < 6000) { mvAsleepKnock = 0; mvBed = false; mvSideAt = now; wakeUp(false); return; }    // twice: all right, he's up
    mvAsleepKnock = now; mxGo(MX_CHECK); return;
  }
  if (lifeKnock()) return;                                   // (the card tower!)
  if (mood != M_NEUTRAL && mood != M_BORED && mood != M_HAPPY && mood != M_SAD) return;
  setMood(M_CURIOUS, 2200); sacX = random(2) ? 15 : -15; sacY = -5; nextSaccade = now + 1500;
  mvSay("Who's there?", 45000, saidKnock);
}
static void feelPicked() {
  mvHeld = true;
  if (!mvFace() || mx == MX_UPSIDE || mx == MX_FALL || mx == MX_RATTLE || mx == MX_SPLAT || mx == MX_OW) return;
  Con.println("Motion: picked up");
  mvBed = false; actFinish(); interacted();
  if (mood == M_DIZZY || mood == M_GRUMPY) return;
  if (mood == M_ASLEEP) { wakeUp(false); return; }
  setMood(M_SURPRISED, 700); queueMood(M_EXCITED, 3500); mxGo(MX_PICKED);
  mvSay("Up we go!", 25000, saidPick);
}
static void feelSetDown(uint32_t heldMs) {
  mvHeld = false;
  if (!mvFace() || mx == MX_UPSIDE || mx == MX_OW || mx == MX_SPLAT || heldMs < 700) return;
  Con.println("Motion: set down");
  mxGo(MX_SETDOWN); mxY.v = 230;
  if (mood == M_EXCITED || mood == M_NEUTRAL || mood == M_SURPRISED) { hasQueued = false; setMood(M_HAPPY, 1800); }
}
static void feelShake() {
  uint32_t now = millis(); bool again = mvShookAt && now - mvShookAt < 20000; mvShookAt = now;
  interacted(); mvBed = false;
  if (rem) return;
  Con.println("Motion: shaken");
  actFinish(); cardUntil = 0; hasQueued = false;
  if (again) { feelSet(FL_SULK, "All that shaking!", 25); mxGo(MX_NONE); setMood(M_GRUMPY, 6000); say("Enough with the shaking!"); return; }
  mxGo(MX_RATTLE); setMood(M_SURPRISED, 6000);
}
static void feelFall() {
  mvBed = false; mxGo(MX_FALL); mvPeak = 0;
  Con.println("Motion: falling!");
  if (page == PG_CLOCK) { page = PG_FACE; pageAnimStart = 0; }
  if (!mvFace()) return;
  actFinish(); interacted(); hasQueued = false;
  setMood(M_SURPRISED, 3000); say("AAAAH!", 1500);
}

void movesUpdate(float dt) {
  uint32_t now = millis();
  if (now < 1200) return;
  const float mag = sqrtf(ax * ax + ay * ay + az * az), dx = ax - gx, dy = ay - gy, dz = az - gz, lin = sqrtf(dx * dx + dy * dy + dz * dz);
  mvEnv = lin > mvEnv ? lin : mvEnv * 0.8f;
  mvPlane = sqrtf(gx * gx + gy * gy); mvOut = gz * mvZ;
  if (!mvAngOK && mvPlane > 0.7f && mvEnv < FEEL_STILL) { mvDown = atan2f(gy, gx); mvAngOK = true; }       // not checked yet: this must be up
  if (mvPlane > 0.3f) mvPhi = wrap180(mvZ * (atan2f(gy, gx) - mvDown) * RAD_TO_DEG);
  if (mvCheck) return;
  if (mazeOn() || hwHolds()) { mvCandAt = mvSideAt = mvQuietAt = now; mvBurst = mvHeld = false; mvFallAt = mvFlatAt = 0; shakeLevel = 0; if (mx != MX_NONE) mxGo(MX_NONE); return; }      // tilting is the game: no turning the picture

  // ---- which way up?
  if (!mvAngOK) { mvCand = 0; }
  mvOff = mvAngOK && mvPlane > 0.3f ? wrap180(mvPhi - s3Quarter * 90.0f) : 0;
  uint8_t cand = mvCand;
  if (mvAngOK && mvPlane > 0.55f) { int r = lroundf(wrap180(mvPhi) / 90.0f); if (fabsf(wrap180(mvPhi - r * 90.0f)) < 36) cand = r & 3; }
  if (cand != mvCand) { mvCand = cand; mvCandAt = now; }
  if (!mvBooted) {                                           // just switched on: no fuss, start the right way up
    if (now < 1800 || mvEnv > FEEL_STILL * 3) return;
    mvBooted = true; mvAbs = mvHome = mvCand; mvStillAt = now;
    if (ST.turn) { s3Quarter = mvCand; s3Turn = s3Quarter * 90; mvOff = wrap180(mvPhi - s3Quarter * 90.0f); }
    mvRest = fabsf(mvOff) < 30 ? mvOff : 0;
  }
  const uint32_t held = now - mvCandAt;
  const bool feel = ST.moves, over = ((mvCand - s3Quarter) & 3) == 2 && mvCand != mvHome, faceOK = mvFace();
  if (!ST.turn && s3Quarter) mvTurnTo(0);

  // ---- falling, and landing
  if (feel && !mvDarkOn) {
    if (mag < FEEL_FALL) { if (!mvFallAt) mvFallAt = now; if (mx != MX_FALL && mx != MX_LAND && now - mvFallAt >= FEEL_FALL_MS) feelFall(); }
    else mvFallAt = 0;
    if (mx == MX_FALL) {
      if (mag > 0.8f) { mxGo(MX_LAND); mvPeak = mag; }
      else if (now - mxAt > 2500) mxGo(MX_NONE);
      return;
    }
    if (mx == MX_LAND) {
      mvPeak = max(mvPeak, mag);
      if (now - mxAt < 120) return;
      mvBurst = false; mvHeld = false; mvQuietAt = now; mvShookAt = 0; shakeLevel = 0;
      if (!mvFace()) mxGo(MX_NONE);
      else if (mvPeak > FEEL_LAND) { mxGo(MX_SPLAT); say("...ow.", 3500); Con.printf("Motion: landed, %.1f g\n", mvPeak); }
      else { mxGo(MX_NONE); setMood(M_EXCITED, 2500); say("Phew. Nice catch!"); }
      return;
    }
  }

  // ---- face down: lights out
  if (feel && mvKnown && mvOut < -0.82f) {
    if (!mvFlatAt) mvFlatAt = now;
    if (!mvDarkOn && now - mvFlatAt > 700 && mvEnv < 0.2f && !timerAlarm() && !touching) {
      Con.println("Motion: face down, lights out");
      mvDarkOn = true; mvHeld = false; mvBurst = false; actFinish(); hasQueued = false; if (page != homePage()) { page = homePage(); pageAnimStart = 0; }
      mxGo(MX_NONE); setMood(M_ASLEEP);
    }
  } else mvFlatAt = 0;
  if (mvDarkOn) {
    if (!feel || mvOut > -0.5f || timerAlarm()) { if (!mvLiftAt) mvLiftAt = now; } else mvLiftAt = 0;
    if (!mvLiftAt || now - mvLiftAt < 160) return;
    mvDarkOn = false; mvLiftAt = 0; mvHeld = true; mvBurst = true; mvBurstAt = now; mvCandAt = now;
    energy = max(energy, 30.0f); interacted(); setMood(M_NEUTRAL); blTarget = BRIGHTNESS;
    mxGo(MX_PEEK); say("Who turned out the lights?");
    return;
  }

  // ---- turning the picture
  if (mvAngOK && !touching && mvCand != s3Quarter && ST.turn) {
    if (over && feel && faceOK && mx != MX_SPLAT && mx != MX_OW && mx != MX_RATTLE) {        // upside down: he hangs there a while first
      if (mx != MX_UPSIDE && held > FEEL_TURN_MS) { Con.println("Motion: upside down"); mvBed = false; if (mood == M_ASLEEP) energy = max(energy, 30.0f); actFinish(); interacted(); hasQueued = false; mxGo(MX_UPSIDE); setMood(M_SURPRISED, 9000); mvSay("The blood's rushing to my... face.", 20000, saidUp); }
      if (mx == MX_UPSIDE && now - mxAt > FEEL_UPSIDE_MS) { mxGo(MX_FLIP); mvTurnTo(mvCand); setMood(M_HAPPY, 3000); }
    } else if (held > FEEL_TURN_MS) {
      bool side = (mvCand - mvHome) & 1, back = mvCand == mvHome;
      mvTurnTo(mvCand); mvSideAt = now;
      Con.printf("Motion: turned the picture to %d\n", s3Quarter * 90);
      if (feel && faceOK && mx != MX_SPLAT && mx != MX_OW && mx != MX_RATTLE) {
        actFinish(); hasQueued = false;
        if (mvBed || (mood == M_ASLEEP && back)) { mvBed = false; wakeUp(false); }
        else if (mood != M_ASLEEP && mood != M_DIZZY && mood != M_GRUMPY) { setMood(M_SURPRISED, 650); queueMood(M_HAPPY, 1500); if (side) mvSay("Comfy.", 20000, saidSide); }
      }
      if (back) mvBed = false;
    }
  }
  if (!ST.turn && feel && faceOK) {                           // the picture stays put, but he still notices
    if (over && mx != MX_UPSIDE && held > FEEL_TURN_MS && !mvUpDone) { mvUpDone = true; actFinish(); mxGo(MX_UPSIDE); setMood(M_SURPRISED, 7000); mvSay("The blood's rushing to my... face.", 20000, saidUp); }
    if (mx == MX_UPSIDE && now - mxAt > 7000) { mxGo(MX_NONE); setMood(M_GRUMPY, 4000); }
    if (!over) mvUpDone = false;
  }
  if (held > FEEL_TURN_MS && mvAbs != mvCand) { mvAbs = mvCand; mvSideAt = now; }
  if (mx == MX_UPSIDE && !over && held > 150) { mxGo(MX_NONE); setMood(M_HAPPY, 2000); }     // put back before he turned round
  if (mx == MX_UPSIDE && page != PG_FACE) mxGo(MX_NONE);

  // ---- shaking
  if (mx == MX_RATTLE) { if (now - mxAt > 700 && (shakeLevel < 4 || now - mxAt > 5000)) { mvShookAt = now; mxGo(MX_NONE); setMood(M_DIZZY, 3500); queueMood(M_GRUMPY, 1500); say("Everything's... spinny."); } }
  else if (feel && shakeLevel > FEEL_SHAKE && mood != M_DIZZY && mx != MX_SPLAT && mx != MX_OW && !(mood == M_GRUMPY && now - moodStart < 2500)) { feelShake(); mvBurst = false; }

  // ---- knocks, being picked up and put down
  if (mvEnv < FEEL_STILL) {
    if (!mvQuietAt) { mvQuietAt = now; if (!mvStillAt) mvStillAt = now; }
    if (mvBurst && now - mvQuietAt > 160) {
      uint32_t len = mvQuietAt - mvBurstAt; mvBurst = false;
      if (feel && !mvHeld && len < FEEL_KNOCK_MS && mvPeak > FEEL_KNOCK && mvRestMs > 1200 && fabsf(mvLight - mvPhi) < 5) feelKnock();
    }
    if (mvHeld && now - mvQuietAt > 700) { if (feel) feelSetDown(mvQuietAt - mvBurstAt + 200); mvHeld = false; }
  } else {
    if (!mvBurst) { mvBurst = true; mvBurstAt = now; mvRestMs = mvQuietAt ? now - mvQuietAt : 0; mvPeak = 0; mvLight = mvPhi; if (mvHeld) mvRestMs = 0; }
    mvPeak = max(mvPeak, lin); mvQuietAt = 0;
    if (feel && !mvHeld && mvEnv > FEEL_STILL * 1.3f && now - mvBurstAt > FEEL_PICK_MS && !touching && mx != MX_RATTLE) feelPicked();
  }

  // ---- lying still: get used to it, or call it a night
  if (mvEnv > FEEL_STILL) mvStillAt = now;
  if (now - mvStillAt > 20000) mvRest = approach(mvRest, fabsf(mvOff) < 40 ? mvOff : 0, 0.5f, dt);
  if (feel && !mvBed && mvAngOK && ((mvAbs - mvHome) & 1) && faceOK && !act && !timerAlarm() && pomo == PO_IDLE) {
    uint32_t from = max(max(mvSideAt, mvStillAt), lastInteraction);
    if (now - from > FEEL_BED_MS + 6000) { mvBed = true; mvSideAt = now; setMood(M_ASLEEP); Con.println("zzz... (on his side)"); }
    else if (now - from > FEEL_BED_MS && mood != M_SLEEPY && mood != M_ASLEEP) { hasQueued = false; setMood(M_SLEEPY, 7000); say("*yawn*"); }
  }
  if (mvBed && (!((mvAbs - mvHome) & 1) || mood != M_ASLEEP)) { mvBed = false; mvSideAt = now; }

  // ---- tilted: say so once he's sure
  float off = wrap180(mvOff - mvRest);
  if (feel && faceOK && !act && fabsf(off) > 14 && fabsf(off) < 60 && mvPlane > 0.5f && mood != M_ASLEEP && mx != MX_UPSIDE) {
    if (!mvTiltAt) mvTiltAt = now;
    if (now - mvTiltAt > 500 && now - mvTiltAt < 540 && (mood == M_NEUTRAL || mood == M_BORED || mood == M_HAPPY || mood == M_EXCITED || mood == M_CURIOUS)) { hasQueued = false; setMood(M_CURIOUS, 2500); mvSay("Whoa, slidey.", 30000, saidTilt); }
  } else mvTiltAt = 0;
  tiltX = tiltY = 0;                                          // (sliding replaces the old "eyes follow the tilt")
}

// ---- once a frame: springs, the swinging picture, and scenes moving on
static void movesFrame(float dt) {
  uint32_t now = millis(), e = now - mxAt;
  if (mx == MX_PICKED && e > 2500) mxGo(MX_NONE);
  if (mx == MX_SETDOWN && e > 900) mxGo(MX_NONE);
  if (mx == MX_FLIP && e > 900) mxGo(MX_NONE);
  if (mx == MX_SPLAT && e > 480) { feelSet(FL_SULK, "You dropped me.", 40); lifeDropped(); mxGo(MX_OW); hasQueued = false; setMood(M_SAD, 9000); }
  if (mx == MX_OW && (e > 9000 || mood != M_SAD)) mxGo(MX_NONE);
  if (mx == MX_PEEK && e > 1700) { mxGo(MX_NONE); setMood(M_HAPPY, 2200); }
  if (mx == MX_CHECK && e > 2300) mxGo(MX_NONE);
  if (mx != MX_NONE && mx != MX_FALL && mx != MX_LAND && mx != MX_RATTLE && page != PG_FACE) mxGo(MX_NONE);

  float X = 0, Y = 0, L = 0; const bool on = ST.moves && page == PG_FACE && !mvCheck && mvAngOK;
  if (on) {
    float off = clampf(wrap180(mvOff - mvRest), -70, 70), a = off * DEG_TO_RAD;
    if (fabsf(off) > 3 && mx != MX_UPSIDE && mx != MX_FLIP && mvPlane > 0.35f && fabsf(s3Turn - s3Quarter * 90) < 200) { X = clampf(sinf(a) * mvPlane * 58, -24, 24); Y = min(6.0f, fabsf(X) * 0.24f); L = clampf(-47 * sinf(a * 0.7f), -13, 13); }
    if (mx == MX_UPSIDE) Y = -22;
    if (mx == MX_PICKED) Y = e < 220 ? 13 : -4;
    if (mx == MX_FALL || mx == MX_LAND) { X = 0; Y = -17; }
    if (mx == MX_SPLAT && e < 130) Y = 30;
    if (mx == MX_RATTLE) { float k = shakeLevel > 4 ? 1 : 0.4f; X = (((now / 55) & 1) ? 16 : -16) * k; Y = (((now / 80) & 1) ? 5 : -5) * k; L = 0; }
  }
  float q = mx == MX_RATTLE ? 45 : mx == MX_SPLAT ? 30 : 13, z = mx == MX_RATTLE ? 0.6f : 0.38f;
  if (!ST.motion) { q = min(q, 14.0f); z = 1; }
  int n = max(1, (int)ceilf(dt / 0.006f)); float h = min(dt, 0.08f) / n;
  float goal = s3Quarter * 90.0f, err = wrap180(goal - s3Turn);
  static uint8_t goingTo = 0; static float dirBias = 0;
  if (goingTo != s3Quarter) { goingTo = s3Quarter; dirBias = err; }
  if (fabsf(fabsf(err) - 180) < 1 && dirBias < 0) err = -fabsf(err);
  for (int i = 0; i < n; i++) {
    springTo(mxX, X, q, z, h); springTo(mxY, Y, q, z, h); springTo(mxLean, L, 11, 0.45f, h);
    if (fabsf(err) > 0.4f || fabsf(mvTurnV) > 4) { mvTurnV += (110 * err - 12.5f * mvTurnV) * h; float d = mvTurnV * h; s3Turn += d; err -= d; }
  }
  if (fabsf(err) <= 0.4f && fabsf(mvTurnV) <= 4) { s3Turn = goal; mvTurnV = 0; }
  float red = mx == MX_UPSIDE && e > 500 ? clampf((e - 500) / 2200.0f, 0, 1) : 0;
  redness = approach(redness, red, red > redness ? 6 : 3.5f, dt);
  float lr = mx == MX_CHECK ? (e < 1700 ? -0.62f : 0) : mx == MX_PEEK ? -0.4f : 0;
  lidRight = approach(lidRight, lr, 14, dt);
}

static bool mvShort() { return mx != MX_NONE && page == PG_FACE && !rem && !act; }
void movesFace(FaceP& tgt) {                                  // his expression while something is happening to him
  if (!mvShort()) return;
  uint32_t e = millis() - mxAt;
  const FaceP scared = { 47, 81, 22, 0, 0, 0, 0, 1.15f, 26, 0, 1, 1 };
  switch (mx) {
    case MX_FALL: case MX_LAND: case MX_RATTLE: tgt = scared; break;
    case MX_SPLAT: tgt = PRESETS[M_NEUTRAL]; tgt.ew = 67; tgt.eh = 19; tgt.er = 9; tgt.mCurve = 0; tgt.mW = 12; break;
    case MX_UPSIDE: if (e > 650) { tgt = PRESETS[M_NEUTRAL]; tgt.ew = 59; tgt.eh = 66; tgt.blush = 1; tgt.mCurve = 0; tgt.mW = 26; } break;
    case MX_FLIP: if (e < 420) tgt = scared; break;
    case MX_PEEK: tgt = PRESETS[M_NEUTRAL]; tgt.lidT = 0.7f; tgt.mCurve = 0.2f; tgt.mW = 12; if (e > 1300) tgt.lidT = 0.3f; break;
    case MX_CHECK: tgt = PRESETS[M_NEUTRAL]; tgt.lidT = 0.93f; tgt.mCurve = 0; tgt.mW = 10; if (e > 1700) tgt.lidT = 1; break;
    default: break;
  }
}
void movesLook(float& lx, float& ly) {
  if (page == PG_FACE && fabsf(mxX.p) > 2) lx = clampf(lx, -27 - mxX.p, 27 - mxX.p);          // sliding uses up the room he has to look around
  if (!mvShort()) return;
  if (mx == MX_RATTLE || mx == MX_SPLAT || mx == MX_UPSIDE) lx = ly = 0;
  if (mx == MX_FALL) { lx = 0; ly = 10; }
  if (mx == MX_CHECK || mx == MX_PEEK) { float e = (millis() - mxAt) / 1000.0f; lx = sinf(e * 4) * 12; ly = mx == MX_PEEK ? 8 : 0; }
}
void movesBrow(Brow& b) {
  if (!mvShort()) return;
  if (mx == MX_FALL || mx == MX_LAND || mx == MX_RATTLE || (mx == MX_FLIP && millis() - mxAt < 420)) b = { 1, -7, -10 };
  else if (mx == MX_UPSIDE && millis() - mxAt > 650) b = { 1, 0, -8 };
  else if (mx == MX_SPLAT || mx == MX_CHECK || mx == MX_PEEK) b.on = 0;
}
void movesBob(float& bob, float& wob) { bob += mxY.p; wob += mxX.p; }

#else                                                        // the C3 board has no motion sensor
bool movesDark()      { return false; }
bool movesResting()   { return false; }
static bool movesBusy()      { return false; }
static bool movesHoldsEyes() { return false; }
static bool movesTears()     { return false; }
static void movesFace(FaceP&) {}
static void movesLook(float&, float&) {}
static void movesBrow(Brow&) {}
static void movesBob(float&, float&) {}
static void movesFrame(float) {}
#endif
