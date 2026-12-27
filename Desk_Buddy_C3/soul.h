// ============================================================================
//  soul.h (3.4) - who he is, and what he feels.
//    * Character: shy or bold, dreamy or cheeky. It grows out of how you two get
//      on, a little a day at most, or you choose one (Settings > Pet > Character).
//    * Feelings that last, each with a reason that really happened. Yellow dots
//      mean something's on his mind: tap them and he tells you.
//    * Low moods fade by themselves (two hours at most). He never minds that you
//      were busy or away.
//  His expressions are in express.h. Included from Desk_Buddy_C3.ino, after asks.h.
//  Serial Monitor: "soul", "soul shy|cheeky|dreamy|bold 60", "feel proud|sulk|down|touched|glad|nervous|none".
// ============================================================================
#pragma once
void lifeJson(JsonDocument& d);

enum CharKind : uint8_t { CH_SHY, CH_CHEEKY, CH_DREAMY, CH_BOLD };
static const char* CHAR_NAMES[5] = { "Let him grow", "Shy", "Cheeky", "Dreamy", "Bold" };      // the setting (0 = grows)
const char* CHAR_NAMES_(uint8_t i) { return CHAR_NAMES[i % 5]; }
#define SOUL_VER 1
#define SOUL_DAY_MAX 4.0f                                    // the most he can change in one day, out of 100

struct Soul {
  uint8_t ver, feel, asked, loveDay;
  float bold, cheek;                                         // -100 shy .. 100 bold, -100 dreamy .. 100 cheeky
  float dayB, dayC; uint32_t day;                            // how much he's changed today
  uint32_t feelEnd, feelFrom;                                // clock time (0 = not known)
  uint8_t youWon, heWon;                                     // games in a row
  char why[44];
};
Soul SL = { SOUL_VER, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "" };
static bool soulDirty = false; static uint32_t soulSavedAt = 0;
static uint32_t feelMs = 0, feelLen = 1; static uint8_t feelPets = 0;      // when the feeling ends (this session's clock)
static uint8_t wu = 0; static uint32_t wuAt = 0;             // "what's up?": 1 telling, 2 asking
static uint8_t soulNext = 0; static uint32_t soulNextAt = 0; // a scene waiting for him to be on his face: 1 he won, 2 you won, 3 sorry
static uint32_t snackAt = 0;
void soulSave() { prefs.putBytes("soul", &SL, sizeof(SL)); soulDirty = false; soulSavedAt = millis(); }

// ----------------------------------------------------------------- scenes ----
static const Scene SC_ARRIVE[4] = {
  { { { XP_SHYAWAY, 1500 }, { XP_SHYPEEK, 1200 }, { XP_SHYSMILE, 2600 }, { 0, 0 } }, 2 },
  { { { XP_SIDEEYE, 1100 }, { XP_WINK, 1300 }, { XP_CHEEK, 2200 }, { 0, 0 } }, 1 },
  { { { XP_DREAM, 1500 }, { XP_DREAMHAPPY, 3400 }, { 0, 0 }, { 0, 0 } }, 1 },
  { { { XP_MOOD + M_EXCITED, 2400 }, { XP_BOLDGRIN, 2500 }, { 0, 0 }, { 0, 0 } }, 0 } };
static const Scene SC_PET[4] = {
  { { { XP_STARTLE, 600 }, { XP_MELT, 3300 }, { XP_SHYSMILE, 1500 }, { 0, 0 } }, 1 },
  { { { XP_MOOD + M_HAPPY, 1900 }, { XP_PROUD, 2400 }, { 0, 0 }, { 0, 0 } }, 1 },
  { { { XP_MELT, 4200 }, { XP_DREAMHAPPY, 1500 }, { 0, 0 }, { 0, 0 } }, 0 },
  { { { XP_LAUGH, 1700 }, { XP_MOOD + M_LOVE, 2800 }, { 0, 0 }, { 0, 0 } }, 0 } };
static const Scene SC_HEWON[4] = {
  { { { XP_STARTLE, 1000 }, { XP_GLANCE, 2200 }, { XP_SHYSMILE, 1700 }, { 0, 0 } }, 1 },
  { { { XP_HOLD, 1500 }, { XP_LAUGH, 2000 }, { XP_WINK, 1600 }, { 0, 0 } }, 1 },
  { { { XP_THINK, 1700 }, { XP_MOOD + M_SURPRISED, 900 }, { XP_DREAMHAPPY, 2600 }, { 0, 0 } }, 1 },
  { { { XP_MOOD + M_EXCITED, 1900 }, { XP_PROUD, 2900 }, { 0, 0 }, { 0, 0 } }, 0 } };
static const Scene SC_YOUWON[4] = {
  { { { XP_SHYPEEK, 1300 }, { XP_SHYSMILE, 2600 }, { 0, 0 }, { 0, 0 } }, 1 },
  { { { XP_SIDEEYE, 1500 }, { XP_INNOCENT, 2600 }, { 0, 0 }, { 0, 0 } }, 1 },
  { { { XP_THINK, 1700 }, { XP_DREAMHAPPY, 2600 }, { 0, 0 }, { 0, 0 } }, 1 },
  { { { XP_MOOD + M_SURPRISED, 800 }, { XP_BOLDGRIN, 2900 }, { 0, 0 }, { 0, 0 } }, 1 } };
static const Scene SC_POKE[4] = {
  { { { XP_STARTLE, 800 }, { XP_SHYAWAY, 1700 }, { XP_SHYPEEK, 1700 }, { 0, 0 } }, 0 },
  { { { XP_SNAP, 450 }, { XP_SIDEEYE, 2300 }, { XP_CHEEK, 1200 }, { 0, 0 } }, 1 },
  { { { XP_DREAM, 1300 }, { XP_MOOD + M_CURIOUS, 2200 }, { 0, 0 }, { 0, 0 } }, 1 },
  { { { XP_MOOD + M_SURPRISED, 450 }, { XP_BOLDGRIN, 3000 }, { 0, 0 }, { 0, 0 } }, 1 } };
static const char* const SAYS_ARRIVE[4][4] = { { "oh... hi", "you came back", "um... hello", "hi. I tidied up" }, { "Miss me?", "Look who it is!", "I touched nothing.", "Finally! Snacks?" },
                                               { "Is it today already?", "Oh! You're real.", "I was a cloud.", "Hello from far away" }, { "THERE you are!", "Best part of my day!", "YOU! HELLO!", "Let's DO this!" } };
static const char* const SAYS_PET[4][4]    = { { "you can keep going...", "that's nice", "...thank you", "oh. wow" }, { "Took you long enough.", "I allow this.", "Left a bit. Perfect.", "I know, I'm soft." },
                                               { "mmm... clouds", "floating...", "so warm...", "don't wake me" }, { "More! MORE!", "I LOVE this!", "Yes! Best human!", "Again! AGAIN!" } };
static const char* const SAYS_HEWON[4][4]  = { { "I won? Sorry!", "was that okay?", "you nearly had it", "oh... I did it?" }, { "Best of 50?", "Too easy.", "Want a head start?", "I wasn't even trying." },
                                               { "Oh! Was that me?", "I won? How?", "Huh. Nice.", "I was thinking of soup" }, { "CHAMPION!", "I'm UNSTOPPABLE!", "Did you SEE that?!", "Again! Right now!" } };
static const char* const SAYS_YOUWON[4][4] = { { "you're so good at this", "that was fun", "well played...", "can we go again?" }, { "I let you win.", "The sun was in my eyes", "My foot slipped.", "Rigged. Clearly." },
                                               { "Did we finish?", "You won? Lovely.", "I was watching a bird", "Oh, it was a game" }, { "REMATCH!", "WOW! Teach me!", "Next one's MINE!", "That was AMAZING!" } };
static const char* const SAYS_POKE[4][4]   = { { "eep!", "oh! hi", "you startled me", "...yes?" }, { "That all you've got?", "Do that again. Dare you.", "Careful. I'm art.", "Boop yourself!" },
                                               { "...hm?", "Me? Oh. Yes. Me.", "Was that the wind?", "I felt a thing" }, { "Ha! Do it again!", "High five!", "BOOP!", "I'm READY!" } };
// things that aren't about one character
static const Scene SC_TELLLOW= { { { XP_SULKPEEK, 900 }, { XP_SORRYUP, 3300 }, { 0, 0 }, { 0, 0 } }, 1 };
static const Scene SC_TELLGOOD = { { { XP_THINK, 800 }, { XP_PROUD, 3600 }, { 0, 0 }, { 0, 0 } }, 1 };
static const Scene SC_FORGIVE = { { { XP_TOUCHED, 1500 }, { XP_MOOD + M_HAPPY, 3200 }, { 0, 0 }, { 0, 0 } }, 1 };
static const Scene SC_PHEW   = { { { XP_NERVOUS, 900 }, { XP_PHEW, 2400 }, { XP_GLAD, 1400 }, { 0, 0 } }, 1 };
static const Scene SC_SORRY  = { { { XP_SORRY, 1900 }, { XP_SORRYUP, 3000 }, { 0, 0 }, { 0, 0 } }, 1 };
static const Scene SC_HMPH   = { { { XP_SULKPEEK, 1300 }, { XP_SULK, 1800 }, { 0, 0 }, { 0, 0 } }, 0 };
static const Scene SC_JOY    = { { { XP_TOUCHED, 2200 }, { XP_JOY, 2600 }, { 0, 0 }, { 0, 0 } }, 1 };
static const Scene SC_FIGHT  = { { { XP_DROOP, 1400 }, { XP_DROOP2, 1600 }, { XP_SNAP, 1200 }, { XP_DROOP, 1500 } }, 2 };
static const Scene SC_FIB    = { { { XP_FIBL, 1100 }, { XP_FIBR, 1000 }, { XP_FIBL, 700 }, { XP_FIBR, 1200 } }, 0 };
static const Scene SC_HOLD   = { { { XP_HOLD, 2600 }, { XP_LAUGH, 1900 }, { 0, 0 }, { 0, 0 } }, 1 };
static const Scene SC_INNO   = { { { XP_INNOCENT, 2600 }, { XP_INNOPEEK, 900 }, { XP_INNOCENT, 1500 }, { 0, 0 } }, 1 };
static const Scene SC_BLUSH  = { { { XP_GLANCE, 2600 }, { XP_SHYPEEK, 1300 }, { 0, 0 }, { 0, 0 } }, 0 };
static const Scene SC_PROUD  = { { { XP_PROUD, 3200 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, 0 };
static const Scene SC_THINK  = { { { XP_THINK, 2300 }, { XP_GLAD, 2200 }, { 0, 0 }, { 0, 0 } }, 1 };
static const Scene SC_NERV   = { { { XP_NERVOUS, 2000 }, { XP_PHEW, 1800 }, { 0, 0 }, { 0, 0 } }, 1 };

// ------------------------------------------------------------- who he is -----
static float soulLean() { return max(fabsf(SL.bold), fabsf(SL.cheek)); }
uint8_t charKind() {
  if (ST.character) return (ST.character - 1) & 3;
  static bool onBold = false;                                // (doesn't flicker when the two are level)
  if (fabsf(SL.bold) > fabsf(SL.cheek) + 6) onBold = true; else if (fabsf(SL.cheek) > fabsf(SL.bold) + 6) onBold = false;
  return onBold ? (SL.bold < 0 ? CH_SHY : CH_BOLD) : (SL.cheek < 0 ? CH_DREAMY : CH_CHEEKY);
}
float charW() { return ST.character ? 1 : clampf(soulLean() / 60.0f, 0, 1); }       // how much of a character he's become
const char* charText(char* b, size_t n) {
  float w = charW(); const char* k = CHAR_NAMES[charKind() + 1];
  char low[10]; strlcpy(low, k, sizeof(low)); low[0] = tolower(low[0]);
  if (ST.character) strlcpy(b, k, n); else if (w < 0.2f) strlcpy(b, "Still deciding", n); else snprintf(b, n, "%s %s", w < 0.5f ? "A bit" : w < 0.85f ? "Mostly" : "Very", low);
  return b;
}
// Something happened that shapes him: up to SOUL_DAY_MAX a day in each direction.
void charNudge(float b, float c) {
  uint32_t d = timeOK ? todayNum() : millis() / 86400000UL + 1;
  if (d != SL.day) { SL.day = d; SL.dayB = SL.dayC = 0; }
  float nb = clampf(SL.dayB + b, -SOUL_DAY_MAX, SOUL_DAY_MAX), nc = clampf(SL.dayC + c, -SOUL_DAY_MAX, SOUL_DAY_MAX);
  SL.bold = clampf(SL.bold + nb - SL.dayB, -100, 100); SL.cheek = clampf(SL.cheek + nc - SL.dayC, -100, 100);
  SL.dayB = nb; SL.dayC = nc; soulDirty = true;
}
void charHatch() {                                           // a new buddy: born leaning one way
  SL.bold = frand(-14, 14); SL.cheek = frand(-14, 14);
  if (random(2)) SL.bold += SL.bold < 0 ? -16 : 16; else SL.cheek += SL.cheek < 0 ? -16 : 16;
  SL.feel = 0; SL.youWon = SL.heWon = 0; soulSave();
  Con.printf("Soul: hatched, bold %.0f cheeky %.0f\n", SL.bold, SL.cheek);
}
void soulLoad() {
  Soul t; size_t n = prefs.getBytesLength("soul");
  if (n == sizeof(t) && prefs.getBytes("soul", &t, n) == n && t.ver == SOUL_VER) { SL = t; SL.why[sizeof(SL.why) - 1] = 0; }
  else if (memFresh && !MEM.daysTogether) charHatch();
  else {                                                     // he's known you a while: start from how you've treated him
    uint32_t games = 0; for (int i = 0; i < NGAMES; i++) games += playedOf(i);
    float d = max(1, (int)MEM.daysTogether), g = games / d, p = petsTotal / d;
    SL.cheek = clampf(g * 9 - 12, -30, 48); SL.bold = clampf(p * 4 - 14 + MEM.bond / 40, -30, 44);
    if (soulLean() < 22) { if (fabsf(SL.cheek) >= fabsf(SL.bold)) SL.cheek = SL.cheek < 0 ? -22 : 22; else SL.bold = SL.bold < 0 ? -22 : 22; }
    soulSave();
  }
  char b[24]; Con.printf("[boot] character: %s (bold %.0f, cheeky %.0f)\n", charText(b, sizeof(b)), SL.bold, SL.cheek);
}

void soulBackup(JsonDocument& d) { char b[24]; snprintf(b, sizeof(b), "%d,%d", (int)SL.bold, (int)SL.cheek); d["soul"] = b; }
void soulRestore(const char* s) { int b, c; if (sscanf(s, "%d,%d", &b, &c) == 2) { SL.bold = clampf(b, -100, 100); SL.cheek = clampf(c, -100, 100); soulSave(); } }

// ------------------------------------------------------- feelings that last ---
bool feelOn()  { return SL.feel != FL_NONE; }
bool feelLow() { return SL.feel == FL_SULK || SL.feel == FL_DOWN || SL.feel == FL_NERVOUS; }
static const char* FEEL_NAMES[] = { "calm", "proud", "touched", "in a good mood", "sulking", "a bit down", "nervous" };
void feelClear() { SL.feel = FL_NONE; SL.why[0] = 0; wu = 0; soulSave(); }
void feelSet(uint8_t f, const char* why, uint16_t mins) {
  if (f == FL_NONE) { feelClear(); return; }
  if (feelOn() && SL.feel == f && !strcmp(SL.why, why)) return;
  if (f >= FL_SULK) mins = min(mins, (uint16_t)120);        // low moods: two hours at most
  SL.feel = f; SL.asked = 0; strlcpy(SL.why, why, sizeof(SL.why)); feelPets = 0; wu = 0;
  feelLen = mins * 60000UL; feelMs = millis() + feelLen;
  SL.feelFrom = timeOK ? (uint32_t)time(nullptr) : 0; SL.feelEnd = timeOK ? SL.feelFrom + mins * 60UL : 0;
  soulSave();
  Con.printf("Feels: %s, because \"%s\" (%u min)\n", FEEL_NAMES[f], why, mins);
}
static bool dotsShow() { return feelOn() && !SL.asked && !wu && page == PG_FACE && mood != M_ASLEEP && !rem && !act && !msgUntil && !cardUntil && !petHidesFace() && !askShowing() && !careBusy() && !petThinking(); }

uint8_t xpRestKind(float& how) {                             // his everyday face
  how = 0;
  if (page != PG_FACE) return XP_NONE;
  uint32_t now = millis();
  if (petIll()) { how = 1; return XP_DOWN; }
  if (wu == 2) { how = 1; return SL.feel == FL_NERVOUS ? XP_NERVOUS : XP_SORRYUP; }
  if (feelLow()) {
    how = 0.62f + 0.38f * clampf((int32_t)(feelMs - now) / (float)feelLen, 0, 1);
    if (SL.feel == FL_SULK) return now % 9000 < 1500 ? XP_SULKPEEK : XP_SULK;
    if (SL.feel == FL_NERVOUS) { if (now % 8000 > 2600) how = 0.5f; return XP_NERVOUS; }
    return XP_DOWN;
  }
  float w = charW();
  if (feelOn() && (w < 0.4f || now % 20000 < 8000)) { how = 0.85f; return XP_GLAD; }
  if (w < 0.12f) return XP_NONE;
  static const uint8_t REST[4] = { XP_SHY, XP_CHEEK, XP_DREAM, XP_BOLD };
  how = w; return REST[charKind()];
}

// ------------------------------------------------------- how he reacts -------
static bool charActs() { return random(100) < (long)(30 + 65 * charW()); }              // the more character, the more often it shows
static const char* soulWords(const char* const (*t)[4], int chance = 100) { static uint8_t last = 9; uint8_t i = random(4); if (i == last) i = (i + 1) % 4; last = i; return random(100) < chance ? t[charKind()][i] : ""; }
bool soulArrive(const char* words) {               // you sit down, or come back
  if (feelLow() || page != PG_FACE || !charActs()) return false;
  scenePlay(SC_ARRIVE[charKind()], words ? words : soulWords(SAYS_ARRIVE)); return sceneOn();
}
bool soulPoke() {
  if (feelLow()) { scenePlay(SC_HMPH, SL.feel == FL_SULK ? (random(2) ? "Hmph." : "...") : ""); return sceneOn(); }
  if (page != PG_FACE || !charActs()) return false;
  scenePlay(SC_POKE[charKind()], soulWords(SAYS_POKE, 60)); return sceneOn();
}
static void soulForgive() {
  bool nerv = SL.feel == FL_NERVOUS, sulk = SL.feel == FL_SULK;
  feelClear();
  uint32_t d = timeOK ? todayNum() : 0;
  if (!d || SL.loveDay != (uint8_t)d) { SL.loveDay = (uint8_t)d; if (d) memEvent(EV_CHEER, 0, 0); memBond(2); soulDirty = true; }
  charNudge(0.6f, 0);                                       // being looked after makes him braver
  scenePlay(nerv ? SC_PHEW : SC_FORGIVE, nerv ? "That's better." : sulk ? "OK. You're forgiven." : "Thanks. I needed that.");
  for (int i = 0; i < 3; i++) spawn(P_HEART, frand(70, 170), frand(150, 190), frand(-10, 10), frand(-45, -30), 1.5f, 6);
}
bool soulPet() {
  static uint32_t from = 0; static uint8_t n = 0; uint32_t now = millis();
  charNudge(0.35f, 0);
  if (page != PG_FACE) return false;
  if (feelLow()) { if (++feelPets >= 3) soulForgive(); else { feelMs -= min((uint32_t)900000, (uint32_t)max((int32_t)0, (int32_t)(feelMs - now))); scenePlay(SC_HMPH, feelPets == 1 ? "...I'm still cross." : "...okay, that's nice."); if (SL.feel != FL_SULK) strlcpy(scWords, "...that helps.", sizeof(scWords)), say(scWords); } return true; }
  if (now - from > 600000) { from = now; n = 0; }
  if (++n == 6 && !feelOn()) { feelSet(FL_TOUCHED, "You gave me so many pets.", 180); scenePlay(SC_JOY, "I'm so lucky."); SL.asked = 1; return true; }
  if (!charActs()) return false;
  scenePlay(SC_PET[charKind()], soulWords(SAYS_PET, 75)); return sceneOn();
}
void soulCross() { charNudge(-0.8f, 0); if (random(100) < 55) { soulNext = 3; soulNextAt = millis() + 6000; } }      // poked until he snapped: he may say sorry

// A game against him, or a new best together. won: 1 you, -1 him, 0 nobody.
void soulGame(uint8_t g, int won, bool versus, bool best) {
  lifeGame(g, won, versus);
  charNudge(0, 0.7f);
  char b[44];
  if (versus) {
    if (won > 0) { SL.youWon++; SL.heWon = 0; } else if (won < 0) { SL.heWon++; SL.youWon = 0; }
    if (won) { soulNext = won > 0 ? 2 : 1; soulNextAt = millis(); }
    soulDirty = true;
    if (SL.youWon == 3) { feelSet(FL_SULK, "You beat me 3 times.", 80); SL.youWon = 0; soulNext = 0; }
    if (SL.heWon == 3)  { feelSet(FL_PROUD, "I beat you 3 times!", 240); SL.heWon = 0; }
  } else if (best && playedOf(g - 1) > 2 && !feelLow()) { snprintf(b, sizeof(b), "Our best %s!", gameShort(g - 1)); feelSet(FL_PROUD, b, 180); }
}
bool soulSleepy() { if (page != PG_FACE || random(100) > 34) return false; scenePlay(SC_FIGHT, mayMutter() ? "I'm awake!" : ""); return sceneOn(); }
void soulThunder() { lifeNote(DL_THUNDER, 0, 0); if (charW() > 0.3f && (charKind() == CH_SHY || charKind() == CH_DREAMY) && !feelLow()) feelSet(FL_NERVOUS, "That thunder was loud.", 20); }
void soulSnack() { snackAt = millis(); if (!snackAt) snackAt = 1; }

static void idlePlay(const Scene& s, const char* words) { scenePlay(s, words[0] && mayMutter() ? words : ""); }
// Something small he does on his own. False: he does one of his older little things.
bool soulIdle() {
  if (wu) return true;
  if (page != PG_FACE || (pomo == PO_FOCUS && !pomoPaused)) return false;
  int r = random(100);
  if (snackAt && millis() - snackAt < 900000UL && r < 25) { snackAt = 0; scenePlay(SC_FIB, "What cookie?"); return true; }
  if (feelLow()) { if (r < 25 && SL.feel == FL_SULK) idlePlay(SC_HMPH, "Hmph."); else if (r < 25 && SL.feel == FL_NERVOUS) idlePlay(SC_NERV, ""); return true; }      // (no humming while he's low)
  if (feelOn() && r < 30) { idlePlay(SL.feel == FL_TOUCHED ? SC_JOY : SC_PROUD, ""); return true; }
  if (r > 25 + (int)(35 * charW())) return false;
  bool k = random(2);
  switch (charKind()) {
    case CH_SHY:    if (k) idlePlay(SC_BLUSH, random(3) ? "" : "were you looking at me?"); else idlePlay(SC_THINK, random(3) ? "" : "can I tell you something?"); break;
    case CH_CHEEKY: if (k) idlePlay(SC_HOLD, random(2) ? "Nothing! Nothing." : ""); else idlePlay(SC_INNO, random(2) ? "It was like that before." : ""); break;
    case CH_DREAMY: idlePlay(SC_THINK, random(3) == 0 ? "What was I doing?" : random(2) ? "Do clouds get tired?" : ""); break;
    default:        if (k) idlePlay(SC_PROUD, random(2) ? "I'm having a GREAT day" : ""); else idlePlay(SC_POKE[CH_BOLD], random(2) ? "Look at ME!" : ""); break;
  }
  return sceneOn();
}

// ---- "what's up?"
bool soulTap(int16_t x, int16_t y) {
  if (wu == 1) return true;                                  // (let him finish)
  if (wu == 2) {
    if (y < 150) return true;
    if (x < 120) soulForgive();
    else { wu = 0; SL.asked = 1; soulDirty = true; say("OK.", 1200); }
    return true;
  }
  if (!dotsShow() || x < 145 || y > 85) return false;
  actFinish();
  bool low = feelLow();
  wu = 1; wuAt = millis(); interacted();
  scenePlay(low ? SC_TELLLOW : SC_TELLGOOD, SL.why);
  scLoud = true;                                             // (you asked, so it shows even with speech bubbles off)
  memBond(0.5f);
  return true;
}
void soulStop() { wu = 0; }
bool soulBusy() { return wu || sceneOn() || careBusy(); }                  // in the middle of saying something
void soulLoud() { scLoud = true; if (sayUntil > millis()) sayForced = true; }

void soulBrain(uint32_t now) {
  static bool restored = false;
  if (!restored && feelOn() && !feelMs) {                    // a feeling from before he was switched off
    if (!SL.feelEnd) { SL.feel = FL_NONE; restored = true; }
    else if (timeOK) { restored = true; uint32_t t = (uint32_t)time(nullptr); if (t >= SL.feelEnd || SL.feelEnd - t > 6 * 3600UL) feelClear(); else { feelMs = now + (SL.feelEnd - t) * 1000UL; feelLen = max((uint32_t)1, SL.feelEnd - SL.feelFrom) * 1000UL; } }
    else feelMs = 0;
  }
  if (feelOn() && feelMs && (int32_t)(now - feelMs) >= 0) { Con.printf("Feels: not %s any more\n", FEEL_NAMES[SL.feel]); feelClear(); }
  if (wu && page != PG_FACE) wu = 0;
  if (wu == 1 && (!sceneOn() || now - wuAt > 9000)) {        // he's told you
    if (feelLow()) { wu = 2; wuAt = now; sayUntil = 0; } else { wu = 0; SL.asked = 1; soulDirty = true; }
  }
  if (wu == 2 && now - wuAt > 15000) { wu = 0; SL.asked = 1; soulDirty = true; }      // no answer is fine too
  if (wu == 2) { lastInteraction = now; if (mood != M_NEUTRAL && mood != M_ASLEEP && !moodUntil) setMood(M_NEUTRAL); }
  if (soulNext && now - soulNextAt > 90000) soulNext = 0;
  if (soulNext && (int32_t)(now - soulNextAt) >= 0 && page == PG_FACE && !pageAnimStart && !sceneOn() && !wu && !rem && !act && !msgUntil && !partyOn() && mood != M_ASLEEP && mood != M_GRUMPY && !touching) {
    uint8_t k = soulNext; soulNext = 0;
    if (feelLow() && k != 3) return;
    if (k == 3) scenePlay(SC_SORRY, "Sorry I was grumpy.");
    else scenePlay(k == 1 ? SC_HEWON[charKind()] : SC_YOUWON[charKind()], soulWords(k == 1 ? SAYS_HEWON : SAYS_YOUWON));
  }
  if (soulDirty && now - soulSavedAt > 120000) soulSave();
}

// ------------------------------------------------------------ on screen ------
void drawSoul(float ox, float t) {                           // the yellow dots, or the two buttons
  if (dotsShow() && !sceneOn() && mood != M_CURIOUS) {
    float y = 37 + sinf(t * 2.2f) * 1.5f, x = 182 + ox; const uint16_t c = COL_GOLD;
    spr.fillSmoothCircle(x, y, 15, c, COL_BG); spr.fillTriangle(x - 12, y + 8, x - 3, y + 14, x - 16, y + 20, c);
    for (int i = -1; i <= 1; i++) spr.fillCircle(x + i * 7, y - (fmodf(t * 1.6f + 0.2f * (1 - i), 1.4f) < 0.3f ? 2 : 0), 2, RGB565(0x16202B));
  }
  if (wu == 2 && ox == 0) {
    spr.fillSmoothRoundRect(36, 178, 82, 30, 15, COL_GOLD, COL_BG); spr.fillSmoothRoundRect(124, 178, 78, 30, 15, RGB565(0x2A3A45), COL_BG);
    spr.setTextDatum(MC_DATUM); spr.setTextColor(RGB565(0x16202B)); spr.drawString("Cheer up", 77, 193, 2); spr.setTextColor(COL_TEXT); spr.drawString("Not now", 163, 193, 2);
  }
}
static void whoFace(float X, float Y, uint8_t k) {           // a tiny portrait
  const uint32_t c = ST.eyeColor & 0xFFFFFF; const uint8_t rest[5] = { XP_CALM, XP_SHY, XP_CHEEK, XP_DREAM, XP_BOLD }; const Expr& e = XPS[rest[k]];
  const float z = 0.34f;
  for (int d = -1; d <= 1; d += 2) {
    float x = X + (d * 47 + e.lx) * z, w = e.ew * 1.06f * z, h = e.eh * 1.07f * z, top = clampf(e.lidT + (d > 0 ? e.lidR : 0), 0, 1) * h, y = Y + e.ly * z;
    if (e.blush > 0.3f) epEllipse(X + d * 74 * z, Y + 57 * z, 8, 4, RGB565(ST.blushColor & 0xFFFFFF), e.blush * 0.7f);
    spr.fillRoundRect(x - w / 2, y - h / 2 + top, w, h - top, min(w, h - top) * 0.32f, RGB565(c)); epEllipse(x - w * 0.2f, y - h * 0.25f + top * 0.62f, w * 0.17f, h * 0.1f, 0xFFFF, 0.95f);
    if (e.bOn && (d > 0 || !(e.ex & XE_BROWR))) epCurve(x - 18 * z, x + 18 * z, 1.1f, mix565(c, 0xFFFFFF, 0.2f), [=](float q) { float u = (q - x) / (18 * z); return y - h / 2 - 9 * z + e.bY * 0.6f * z - 3.6f * z * (1 - u * u) + tanf(e.bA * DEG_TO_RAD) * 18 * z * (d > 0 ? -1 : 1) * u; });
  }
  epCurve(X - 5, X + 5, 1.1f, RGB565(c), [=](float q) { float u = (q - X) / 5; return Y + 58 * z + 2.4f * (1 - u * u) - (e.mouth == MT_SMIRK ? u * 1.6f : 0); });
}
static void whoBar(float X, float y, const char* l, const char* r, float k) {
  spr.setTextColor(COL_TEXT); spr.setTextDatum(ML_DATUM); spr.drawString(l, X - 84, y - 12, 2); spr.drawString(r, X + 84 - spr.textWidth(r, 2), y - 12, 2);
  spr.fillRoundRect(X - 84, y, 168, 6, 3, RGB565(0x26343D)); spr.fillSmoothCircle(X - 84 + 168 * clampf(k, 0.04f, 0.96f), y + 3, 7, COL_EYE, COL_BG);
}
void drawWho(float X) {                                      // the page after "Us"
  char b[52]; epBegin();
  whoFace(X, 38, charW() < 0.2f ? 0 : charKind() + 1);
  spr.setTextDatum(MC_DATUM); spr.setTextColor(COL_TEXT); spr.drawString(charText(b, sizeof(b)), X, 86, 4);
  float bo = SL.bold, ch = SL.cheek; if (ST.character) { uint8_t k = charKind(); bo = k == CH_SHY ? -90 : k == CH_BOLD ? 90 : 0; ch = k == CH_DREAMY ? -90 : k == CH_CHEEKY ? 90 : 0; }
  whoBar(X, 124, "Shy", "Bold", (bo + 100) / 200); whoBar(X, 160, "Dreamy", "Cheeky", (ch + 100) / 200);
  spr.setTextDatum(MC_DATUM); spr.setTextColor(COL_GOLD); snprintf(b, sizeof(b), "Today: %s", FEEL_NAMES[SL.feel]); spr.drawString(b, X, 186, 2);
  if (feelOn()) { spr.setTextColor(COL_DIM); spr.drawString(SL.why, X, 203, spr.textWidth(SL.why, 2) > 128 ? 1 : 2); }
}

// The pictures in Settings: his everyday face, or (on the big one) how he'd greet you.
struct SoulPose { FaceP f; float lx, ly, lid, y, z; };
void soulPreview(float t, bool live) {
  static SoulPose p; static float was = -9; static const uint8_t rest[5] = { XP_CALM, XP_SHY, XP_CHEEK, XP_DREAM, XP_BOLD };
  uint8_t x = rest[ST.character % 5];
  if (live && ST.character) {
    const Scene& s = SC_ARRIVE[ST.character - 1]; uint32_t all = 1500, u; for (int i = 0; i < 4; i++) all += s.s[i].ms;
    u = (uint32_t)(t * 1000) % all; for (int i = 0; i < 4 && u < all - 1500; i++) { if (u < s.s[i].ms) { x = s.s[i].x; break; } u -= s.s[i].ms; if (i == 3 || !s.s[i + 1].ms) break; }
  }
  FaceP f = x >= XP_MOOD ? PRESETS[x - XP_MOOD] : PRESETS[M_NEUTRAL]; const Expr& e = XPS[x >= XP_MOOD ? XP_CALM : x];
  if (x < XP_MOOD) xpBlend(f, e, 1);
  float dt = t - was, k = !live || dt < 0 || dt > 0.5f ? 1 : 1 - expf(-dt * 13); if (live) was = t;
  const SoulPose w = { f, (float)e.lx, (float)e.ly, e.lidR, e.mv == XM_HIDE ? 13.0f : e.mv == XM_LEAN ? -9.0f : 0, e.mv == XM_LEAN ? 1.1f : 1 };
  float* a = (float*)&p; const float* b = (const float*)&w; for (int i = 0; i < (int)(sizeof(p) / sizeof(float)); i++) a[i] += (b[i] - a[i]) * k;
  face = p.f; lookX = headX.p = p.lx; lookY = headY.p = p.ly; for (int i = 0; i < 2; i++) { eyeX[i].p = p.lx; eyeY[i].p = p.ly; eyeBlink[i] = 0; }
  xpLidR = p.lid; xmX.p = 0; xmY.p = p.y; xmZ.p = p.z; headTilt.p = tilt = 0; xpNow = x >= XP_MOOD ? XP_CALM : x; xpHow = 1;
  brow = { (float)e.bOn, (float)e.bY, (float)e.bA };
}

bool soulSerial(const String& c) {
  if (c.startsWith("feel ")) {
    static const char* W[] = { "none", "proud", "touched", "glad", "sulk", "down", "nervous" }; static const char* Y[] = { "", "Our team won!", "You gave me so many pets.", "It's a good day.", "You beat me 3 times.", "We lost by one.", "That thunder was loud." };
    for (int i = 0; i < 7; i++) if (c.substring(5) == W[i]) { feelSet(i, Y[i], 60); return true; }
    return false;
  }
  if (!c.startsWith("soul")) return false;
  for (int i = 1; i < 5; i++) { String n = CHAR_NAMES[i]; n.toLowerCase(); int p = c.indexOf(n.c_str()); if (p > 0) { float v = c.substring(p + n.length()).toInt(); if (v <= 0) v = 60; SL.bold = i == 1 ? -v : i == 4 ? v : 0; SL.cheek = i == 3 ? -v : i == 2 ? v : 0; soulSave(); } }
  char b[24]; Con.printf("Character: %s (bold %.0f, cheeky %.0f, today %+.1f %+.1f). Feels %s%s%s\n", charText(b, sizeof(b)), SL.bold, SL.cheek, SL.dayB, SL.dayC, FEEL_NAMES[SL.feel], SL.why[0] ? ": " : "", SL.why);
  return true;
}
