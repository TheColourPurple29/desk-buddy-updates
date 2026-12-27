// ============================================================================
//  memory.h - his long-term memory of you.
//    * Remembers the day you met, the days you've spent together, your streaks,
//      when you usually arrive, his milestones (hatching, growing up, tricks,
//      best scores...), your rock-paper-scissors habits and his game levels.
//    * Builds a "bond" with you over weeks, which never resets.
//    * Talks about it: greets you each day, notices when you've been away,
//      celebrates anniversaries, and now and then remembers something you did.
//    * Survives updates (it only ever grows, older memories still load), and
//      is backed up to the PC relay, so a wiped or brand-new board remembers you.
//  Included from Desk_Buddy_C3.ino.
// ============================================================================
#pragma once

struct MemEvent { uint32_t epoch; uint8_t type, a; uint16_t b; };
#define MEM_EVENTS 40
#define MEM_VER 1

// New fields only ever go on the END of this, so older saved memories still load.
struct Memory {
  uint16_t ver, size;
  uint32_t metEpoch;
  uint32_t lastDay;                 // the last day (days since 1970, local) he saw you
  uint16_t daysTogether, streak, bestStreak, flags;
  float    bond, bondToday;
  uint32_t bondDay;
  uint8_t  skill[8], bestLevel[8];  // adaptive game skill 0-100, highest level reached (room for 8 games)
  uint16_t rps[4][3];               // your rock-paper-scissors habits: [your last move, 3 = none][your next move]
  uint16_t played[8];               // games played, by game
  float    arriveAvg;               // when you usually turn up (minutes after midnight)
  uint16_t arriveN;
  uint8_t  evCount, evHead;
  MemEvent ev[MEM_EVENTS];
  uint32_t restoreTok;              // the last relay restore he's done
  // added in 2.1: room for games 9 to 16
  uint8_t  skillX[8], bestLevelX[8];
  uint16_t playedX[8];
};

Memory MEM;
// per-game values, whichever array they live in
uint8_t&  skillOf(uint8_t g)     { g %= 16; return g < 8 ? MEM.skill[g] : MEM.skillX[g - 8]; }
uint8_t&  bestLevelOf(uint8_t g) { g %= 16; return g < 8 ? MEM.bestLevel[g] : MEM.bestLevelX[g - 8]; }
uint16_t& playedOf(uint8_t g)    { g %= 16; return g < 8 ? MEM.played[g] : MEM.playedX[g - 8]; }
bool memDirty = false, memFresh = false;
uint32_t memSavedAt = 0, memBackupAt = 0;

// milestone flags
#define MF_D7    0x0001
#define MF_D30   0x0002
#define MF_D100  0x0004
#define MF_D365  0x0008
#define MF_S3    0x0010
#define MF_S7    0x0020
#define MF_S30   0x0040
#define MF_FIRSTGAME 0x0080

// relay backup / restore (handed between the main loop and the network task)
#define MEM_OUT 6400
char* memOut = nullptr;             // JSON waiting to go to the relay
volatile bool memOutReady = false, memBackupReq = false;
char* memIn = nullptr;              // JSON that came back from the relay (only while it's being restored)
volatile bool memInReady = false, memWantRestore = false;
volatile uint32_t memRestoreTok = 0;    // the relay's restore button counter

static const char* BOND_NAMES[] = { "New friends", "Friends", "Good friends", "Close friends", "Best friends", "Inseparable" };
static const float BOND_AT[]    = { 0, 30, 100, 250, 500, 1000 };

// ------------------------------------------------------------- basics ------
int bondLevel() { int l = 0; for (int i = 0; i < 6; i++) if (MEM.bond >= BOND_AT[i]) l = i; return l; }

// days since 1970 for a calendar date (so day gaps work across months and years)
int32_t daysFromCivil(int y, unsigned m, unsigned d) {
  y -= m <= 2;
  const int32_t era = (y >= 0 ? y : y - 399) / 400;
  const unsigned yoe = (unsigned)(y - era * 400);
  const unsigned doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
  const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
  return era * 146097 + (int32_t)doe - 719468;
}
uint32_t todayNum() { return (uint32_t)daysFromCivil(now_tm.tm_year + 1900, now_tm.tm_mon + 1, now_tm.tm_mday); }

void memDefaultsInto(Memory& m) {
  memset(&m, 0, sizeof(m));
  m.ver = MEM_VER; m.size = sizeof(m);
  for (int i = 0; i < 8; i++) { m.skill[i] = 30; m.skillX[i] = 30; }
}
void memDefaults() { memDefaultsInto(MEM); }

void memSave() {
  MEM.size = sizeof(MEM);
  prefs.putBytes("mem", &MEM, sizeof(MEM));
  memDirty = false;
  memSavedAt = millis();
}

void memLoad() {
  memDefaults();
  size_t n = prefs.getBytesLength("mem");
  if (n >= 8) {
    Memory tmp = MEM;                                     // anything newer than what was saved keeps its default
    if (n > sizeof(tmp)) n = sizeof(tmp);
    if (prefs.getBytes("mem", &tmp, n) == n && tmp.ver >= 1) { MEM = tmp; MEM.ver = MEM_VER; }
    if (MEM.evCount > MEM_EVENTS) MEM.evCount = MEM_EVENTS;
    if (MEM.evHead >= MEM_EVENTS) MEM.evHead = 0;
    Con.printf("[boot] memory: %u days together, bond %.0f (%s), %u memories\n", MEM.daysTogether, MEM.bond,
               BOND_NAMES[bondLevel()], MEM.evCount);
  } else {
    memFresh = true;                                      // nothing yet: first boot, or a wiped board
    if (firstSeen) MEM.metEpoch = firstSeen;              // updating from 1.9 or older: he already knows you
    memDirty = true;
  }
}

void memEvent(uint8_t type, uint8_t a, uint16_t b) {
  MemEvent& e = MEM.ev[MEM.evHead];
  e.epoch = timeOK ? (uint32_t)time(nullptr) : 0;
  e.type = type; e.a = a; e.b = b;
  MEM.evHead = (MEM.evHead + 1) % MEM_EVENTS;
  if (MEM.evCount < MEM_EVENTS) MEM.evCount++;
  memDirty = true;
  memBackupAt = 0;                                        // back up soon after anything worth remembering
  Con.printf("Memory: new event %u (%u, %u)\n", type, a, b);
  lifeEvent(type, a, b);
}

int memEventCount() { return MEM.evCount; }

// i = 0 is the newest
const MemEvent* memEventAt(int i) {
  if (i < 0 || i >= MEM.evCount) return nullptr;
  return &MEM.ev[(MEM.evHead + MEM_EVENTS - 1 - i) % MEM_EVENTS];
}

// Getting closer. A day's gain is capped, so the bond is built over time, not in one sitting.
void memBond(float x) {
  uint32_t d = timeOK ? todayNum() : 0;
  if (d != MEM.bondDay) { MEM.bondDay = d; MEM.bondToday = 0; }
  float room = 25 - MEM.bondToday;
  if (room <= 0) return;
  x = min(x, room);
  int before = bondLevel();
  MEM.bond += x; MEM.bondToday += x;
  memDirty = true;
  int after = bondLevel();
  if (after > before) {
    memEvent(EV_BOND, after, 0);
    char b[44]; snprintf(b, sizeof(b), "I think we're %s now!", BOND_NAMES[after]);
    sayMem(b);
    setMood(M_LOVE, 3000);
    for (int i = 0; i < 4; i++) spawn(P_HEART, frand(70, 170), frand(150, 190), frand(-10, 10), frand(-45, -30), 1.6f, 6);
  }
}

// ---------------------------------------------------------- game levels ----
float gameDiff(uint8_t g) {                               // g: 0 snack, 1 hide, 2 rps
  switch (ST.gameLevel) {
    case 0:  return 0.1f;
    case 1:  return 0.4f;
    case 2:  return 0.75f;
    default: return skillOf(g) / 100.0f;
  }
}
int gameLevelNum(uint8_t g) { return min(10, 1 + skillOf(g) / 10); }

// After a game: adaptive difficulty follows how you did. Returns +1 harder, -1 easier, 0 same level.
int8_t gameRated(uint8_t g, float perf) {
  g %= 16;
  playedOf(g)++;
  if (!(MEM.flags & MF_FIRSTGAME)) { MEM.flags |= MF_FIRSTGAME; memEvent(EV_FIRSTGAME, g, 0); }
  memDirty = true;
  if (ST.gameLevel != 3 || g == G_20Q - 1) return 0;          // (20 Questions has no difficulty)
  int before = gameLevelNum(g);
  skillOf(g) = (uint8_t)clampf(skillOf(g) + perf * 12, 0, 100);
  int after = gameLevelNum(g);
  if (after > bestLevelOf(g)) {
    bestLevelOf(g) = after;
    if (after >= 4) memEvent(EV_LEVEL, g, after);
  }
  return after > before ? 1 : (after < before ? -1 : 0);
}

int rpsPredict(uint8_t last) {                            // your most likely next move, or -1 if he can't tell yet
  last = min<uint8_t>(last, 3);
  uint16_t* r = MEM.rps[last];
  uint16_t tot = r[0] + r[1] + r[2];
  if (tot < 3) return -1;
  int best = 0;
  for (int i = 1; i < 3; i++) if (r[i] > r[best] || (r[i] == r[best] && random(2))) best = i;
  return best;
}

void rpsLearn(uint8_t last, uint8_t mv) {
  last = min<uint8_t>(last, 3);
  uint16_t* r = MEM.rps[last];
  if (r[0] + r[1] + r[2] > 60000) for (int i = 0; i < 3; i++) r[i] /= 2;   // keep the habit table fresh
  r[mv % 3]++;
  memDirty = true;
}

// --------------------------------------------------------- what he says ----
const char* monthName(int m) { static const char* M[] = { "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec" }; return M[m % 12]; }

void memDate(uint32_t ep, char* out, size_t n) {
  if (!ep) { strlcpy(out, "A while ago", n); return; }
  time_t t = ep; struct tm tm; localtime_r(&t, &tm);
  if (timeOK && tm.tm_year == now_tm.tm_year) snprintf(out, n, "%d %s", tm.tm_mday, monthName(tm.tm_mon));
  else snprintf(out, n, "%d %s %d", tm.tm_mday, monthName(tm.tm_mon), tm.tm_year + 1900);
}

const char* gameShort(uint8_t g) { return GAME_NAMES[(g % NGAMES) + 1]; }

// The line on his Memories page for an event (his point of view).
void memText(const MemEvent& e, char* out, size_t n) {
  switch (e.type) {
    case EV_MET:       snprintf(out, n, "The day we met!"); break;
    case EV_HATCH:     snprintf(out, n, e.a > 1 ? "I hatched (again)!" : "I hatched!"); break;
    case EV_GREW:      snprintf(out, n, "I grew into a %s", STAGE_NAMES[min<int>(e.a, 4)]); break;
    case EV_FORM:      snprintf(out, n, "I grew up a %s buddy", FORM_NAMES[min<int>(e.a, 5)]); break;
    case EV_TRICK:     snprintf(out, n, "I learned to %s", TRICK_NAMES[e.a % TRICKS]); break;
    case EV_BEST:      snprintf(out, n, "New best: %u in %s", e.b, gameShort(e.a - 1)); break;
    case EV_LEVEL:     snprintf(out, n, "%s: level %u!", gameShort(e.a), e.b); break;
    case EV_NAME:      snprintf(out, n, "You gave me a new name"); break;
    case EV_DAYS:      snprintf(out, n, "%u days together", e.b); break;
    case EV_STREAK:    snprintf(out, n, "%u days in a row with you", e.b); break;
    case EV_HOME:      snprintf(out, n, "You called me home"); break;
    case EV_NEWEGG:    snprintf(out, n, "A new egg (generation %u)", e.a); break;
    case EV_BOND:      snprintf(out, n, "We became %s", BOND_NAMES[min<int>(e.a, 5)]); break;
    case EV_FIRSTGAME: snprintf(out, n, "Our first game: %s", gameShort(e.a)); break;
    case EV_CHEER:     snprintf(out, n, "You asked, and cheered me up"); break;
    case EV_RESTORED:  snprintf(out, n, "I remembered you after a reset"); break;
    case EV_MISSED:    snprintf(out, n, "You came back after %u days", e.b); break;
    default:           snprintf(out, n, "Something nice happened"); break;
  }
}

// Something he says when he's reminded of an event.
bool memReminisce(const MemEvent& e, char* out, size_t n) {
  switch (e.type) {
    case EV_MET:    snprintf(out, n, "I still remember the day we met."); return true;
    case EV_HATCH:  snprintf(out, n, "Remember when I hatched? So tiny!"); return true;
    case EV_GREW:   snprintf(out, n, "Remember when I became a %s?", STAGE_NAMES[min<int>(e.a, 4)]); return true;
    case EV_FORM:   snprintf(out, n, "I'm glad I grew up %s.", FORM_NAMES[min<int>(e.a, 5)]); return true;
    case EV_TRICK:  snprintf(out, n, "Remember teaching me %s?", TRICK_NAMES[e.a % TRICKS]); return true;
    case EV_BEST:   snprintf(out, n, "Our best %s was %u!", gameShort(e.a - 1), e.b); return true;
    case EV_STREAK: snprintf(out, n, "You came %u days in a row once!", e.b); return true;
    case EV_HOME:   snprintf(out, n, "Thanks for calling me home."); return true;
    case EV_BOND:   snprintf(out, n, "I'm so glad we're %s.", BOND_NAMES[min<int>(e.a, 5)]); return true;
    case EV_FIRSTGAME: snprintf(out, n, "Remember our first %s?", gameShort(e.a)); return true;
    case EV_CHEER:  snprintf(out, n, "Remember when you cheered me up?"); return true;
    case EV_MISSED: snprintf(out, n, "I missed you that time you were away."); return true;
    default: return false;
  }
}

// ------------------------------------------------------- daily rhythm ------
char memGreet[48] = "";                                    // waits until he's awake and on his face
uint32_t nextReminisce = 0;

void memQueue(const char* s) { strlcpy(memGreet, s, sizeof(memGreet)); }

void memCelebrate() {
  if (memGreet[0]) feelSet(FL_GLAD, memGreet, 240);
  setMood(M_EXCITED, 3000);
  for (int i = 0; i < 10; i++) spawn(P_SPARK, frand(30, 210), frand(30, 200), 0, frand(-14, -4), frand(0.6f, 1.2f), frand(4, 9));
}

bool lifeLateJoke();
void memNewDay(uint32_t today) {
  const uint32_t before = MEM.lastDay;
  uint32_t gap = MEM.lastDay ? today - MEM.lastDay : 0;
  MEM.lastDay = today;
  MEM.daysTogether++;
  MEM.streak = (gap == 1) ? MEM.streak + 1 : 1;
  if (MEM.streak > MEM.bestStreak) MEM.bestStreak = MEM.streak;
  if (!MEM.metEpoch) MEM.metEpoch = (uint32_t)time(nullptr);
  memDirty = true;
  memBond(4);

  // when you usually turn up
  float mins = now_tm.tm_hour * 60 + now_tm.tm_min;
  bool early = false, late = false;
  if (MEM.arriveN >= 5) { early = mins < MEM.arriveAvg - 60; late = mins > MEM.arriveAvg + 90; }
  MEM.arriveAvg = MEM.arriveN ? MEM.arriveAvg * 0.85f + mins * 0.15f : mins;
  if (MEM.arriveN < 60000) MEM.arriveN++;
  lifeNewDay(today, before, late);

  char b[48];
  uint16_t D = MEM.daysTogether;
  struct { uint16_t d, f; } DAYS[] = { { 7, MF_D7 }, { 30, MF_D30 }, { 100, MF_D100 }, { 365, MF_D365 } };
  for (auto& m : DAYS) if (D >= m.d && !(MEM.flags & m.f)) {
    MEM.flags |= m.f;
    memEvent(EV_DAYS, 0, m.d);
    snprintf(b, sizeof(b), m.d == 365 ? "A whole year together!!" : "It's our %u days together!", m.d);
    memQueue(b); memCelebrate(); memBond(10);
    return;
  }
  struct { uint16_t s, f; } STR[] = { { 3, MF_S3 }, { 7, MF_S7 }, { 30, MF_S30 } };
  for (auto& m : STR) if (MEM.streak >= m.s && !(MEM.flags & m.f)) {
    MEM.flags |= m.f;
    memEvent(EV_STREAK, 0, m.s);
    snprintf(b, sizeof(b), "%u days in a row! Yay!", m.s);
    memQueue(b); memCelebrate(); memBond(5);
    return;
  }
  // a month or a year since the day you met
  if (MEM.metEpoch && MEM.daysTogether > 1) {
    time_t mt = MEM.metEpoch; struct tm met; localtime_r(&mt, &met);
    if (met.tm_mday == now_tm.tm_mday && (met.tm_mon != now_tm.tm_mon || met.tm_year != now_tm.tm_year)) {
      int months = (now_tm.tm_year - met.tm_year) * 12 + (now_tm.tm_mon - met.tm_mon);
      if (months % 12 == 0) snprintf(b, sizeof(b), "Happy %d year friend-iversary!", months / 12);
      else snprintf(b, sizeof(b), "We met %d month%s ago today!", months, months == 1 ? "" : "s");
      memQueue(b); memCelebrate();
      return;
    }
  }
  if (gap >= 2) {
    memEvent(EV_MISSED, 0, gap);
    snprintf(b, sizeof(b), "You're back! I missed you for %lu days!", (unsigned long)gap);
    memQueue(b);
    return;
  }
  if (early) { memQueue("You're early today!"); return; }
  if (late)  { if (!lifeLateJoke()) memQueue("Late start today?"); return; }
  if (D > 1) {
    if (random(2)) snprintf(b, sizeof(b), "Day %u together!", D);
    else if (now_tm.tm_hour < 12) snprintf(b, sizeof(b), "Good morning! Day %u!", D);
    else snprintf(b, sizeof(b), "Hi again! Day %u!", D);
    memQueue(b);
  }
}

bool memYouAreHere() {
  if (!timeOK || isNight()) return false;
  if (ST.presence && rd.ok && pcKnown) return !away;
  return millis() - lastInteraction < 300000;
}

// Saying something from memory: shown even when speech bubbles are off (Memory chat setting).
void sayMem(const char* s) {
  say(s, 4500);
  sayForced = ST.memChat;
}

void memBrain(uint32_t now) {
  static uint32_t lastCheck = 0;
  if (now - lastCheck > 20000) {
    lastCheck = now;
    if (memYouAreHere()) {
      uint32_t t = todayNum();
      if (t != MEM.lastDay) memNewDay(t);
    }
    // his bond keeps how much he likes you from ever dropping too far
    float floorA = min(50.0f, MEM.bond / 20.0f);
    if (affection < floorA) affection = floorA;
  }

  bool idle = (page == PG_FACE || page == homePage()) && mood != M_ASLEEP && !rem && !act && !msgUntil && !cardUntil && !petHidesFace() && now > sayUntil && !soulBusy();
  if (memGreet[0] && idle && ST.memChat) {
    char g[48]; strlcpy(g, memGreet, sizeof(g)); memGreet[0] = 0;
    if (!soulArrive(g)) { sayMem(g); setMood(M_HAPPY, 2500); }
    else soulLoud();                                         // (memory chat shows even with speech bubbles off)
    return;
  }
  if (!ST.memChat) memGreet[0] = 0;

  // now and then, he remembers something
  if (!nextReminisce) nextReminisce = now + random(20, 40) * 60000UL;
  if (ST.memChat && idle && now > nextReminisce && memYouAreHere() && (mood == M_NEUTRAL || mood == M_HAPPY || mood == M_BORED)) {
    nextReminisce = now + random(45, 100) * 60000UL;
    char b[48];
    bool said = false;
    for (int tries = 0; tries < 6 && !said && MEM.evCount; tries++) {
      const MemEvent* e = memEventAt(random(MEM.evCount));
      if (e && (!e->epoch || time(nullptr) - (time_t)e->epoch > 3600)) said = memReminisce(*e, b, sizeof(b));
    }
    if (!said) {
      int fav = 0; for (int i = 1; i < NGAMES; i++) if (playedOf(i) > playedOf(fav)) fav = i;
      int k = random(3);
      if (k == 0 && playedOf(fav) >= 3) snprintf(b, sizeof(b), "%s is our favourite!", gameShort(fav));
      else if (k == 1 && MEM.daysTogether > 1) snprintf(b, sizeof(b), "%u days together so far!", MEM.daysTogether);
      else if (bondLevel() >= 2) snprintf(b, sizeof(b), "I like being %s.", BOND_NAMES[bondLevel()]);
      else snprintf(b, sizeof(b), "I'm glad you're here.");
    }
    sayMem(b);
    setMood(M_HAPPY, 2000);
  }

  if (memDirty && now - memSavedAt > 60000) memSave();
  // back up to the relay every half hour (sooner after a new memory), and whenever the relay asks
  if (RELAY_ON && rd.ok && !memOutReady && (memBackupReq || !memBackupAt || now - memBackupAt > 1800000UL)) {
    memBackupReq = false;
    memBackupAt = now;
    memBuildBackup();
  }
}

// ----------------------------------------------------- relay backup --------
static void hexOut(const void* p, size_t n, String& s) {
  static const char* H = "0123456789abcdef";
  const uint8_t* b = (const uint8_t*)p;
  s.reserve(s.length() + n * 2);
  for (size_t i = 0; i < n; i++) { s += H[b[i] >> 4]; s += H[b[i] & 15]; }
}
static size_t hexIn(const char* h, void* p, size_t max) {
  uint8_t* b = (uint8_t*)p; size_t n = 0;
  auto v = [](char c) -> int { return c >= '0' && c <= '9' ? c - '0' : (c >= 'a' && c <= 'f' ? c - 'a' + 10 : (c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1)); };
  while (h[0] && h[1] && n < max) { int a = v(h[0]), c = v(h[1]); if (a < 0 || c < 0) break; b[n++] = (a << 4) | c; h += 2; }
  return n;
}

void lifeBackup(JsonDocument& d); void lifeRestore(const char* s);
void soulBackup(JsonDocument& d); void soulRestore(const char* s);
void memBuildBackup() {
  if (memDirty) memSave();
  if (P.ver) petSave();
  JsonDocument d;
  d["v"] = DESK_BUDDY_VERSION; d["name"] = buddyName;
  d["aff"] = affection; d["pets"] = petsTotal; d["first"] = firstSeen;
  d["gPlay"] = gamesPlayed; d["gSnack"] = bestSnack; d["gHide"] = bestHide; d["rpsW"] = rpsWins; d["rpsL"] = rpsLosses;
  d["bSays"] = bestSays; d["bBop"] = bestBop;
  { char pr[8]; snprintf(pr, sizeof(pr), "%u,%u,%u", bestPairs[0], bestPairs[1], bestPairs[2]); d["bPairs"] = pr; }
  { char pr[60]; snprintf(pr, sizeof(pr), "%u,%u,%u,%u,%u,%u,%u,%u", NB.loop, NB.six, NB.footy, NB.stack, NB.maze, NB.fourW, NB.fourL, NB.fourD); d["new6"] = pr; }
  soulBackup(d);
  lifeBackup(d);
  d["q20G"] = q20Got; d["q20M"] = q20Missed; d["tttW"] = tttW; d["tttL"] = tttL; d["tttD"] = tttD; d["bRun"] = bestRun;
  d["days"] = MEM.daysTogether; d["bond"] = BOND_NAMES[bondLevel()]; d["bondPts"] = (int)MEM.bond;
  d["streak"] = MEM.streak; d["bestStreak"] = MEM.bestStreak;
  String h; hexOut(&MEM, sizeof(MEM), h); d["mem"] = h;
  String hp; hexOut(&P, sizeof(P), hp); d["pet"] = hp; d["petv"] = PET_VER;
  JsonArray ev = d["ev"].to<JsonArray>();                  // readable copy, for the relay page
  char date[20], txt[48];
  for (int i = 0; i < MEM.evCount; i++) {
    const MemEvent* e = memEventAt(i);
    memDate(e->epoch, date, sizeof(date)); memText(*e, txt, sizeof(txt));
    JsonArray row = ev.add<JsonArray>(); row.add(date); row.add(txt);
  }
  if (!memOut) memOut = (char*)malloc(MEM_OUT);
  if (!memOut) return;                                     // (no room just now: next time)
  size_t n = serializeJson(d, memOut, MEM_OUT);
  if (n > 0 && n < MEM_OUT - 1) memOutReady = true; else { free(memOut); memOut = nullptr; }
}

// A backup came back from the relay (new board, wiped board, or you pressed Restore).
void memApplyRestore() {
  JsonDocument d;
  if (!memIn || deserializeJson(d, (const char*)memIn)) { Con.println("Memory: couldn't read the backup"); return; }
  const char* mh = d["mem"] | "";
  if (!mh[0]) { Con.println("Memory: the relay has no backup yet"); return; }
  Memory tmp; memDefaultsInto(tmp);
  size_t n = hexIn(mh, &tmp, sizeof(tmp));
  if (n < 8 || tmp.ver < 1) { Con.println("Memory: backup looks wrong, ignored"); return; }
  if (tmp.evCount > MEM_EVENTS) tmp.evCount = MEM_EVENTS;
  if (tmp.evHead >= MEM_EVENTS) tmp.evHead = 0;
  uint32_t tok = MEM.restoreTok;
  MEM = tmp; MEM.ver = MEM_VER; MEM.size = sizeof(MEM);
  MEM.restoreTok = max(tok, (uint32_t)memRestoreTok);
  const char* ph = d["pet"] | "";
  if (ph[0] && (d["petv"] | 0) == PET_VER) {
    PetState pt = P;
    if (hexIn(ph, &pt, sizeof(pt)) >= 8 && pt.ver == PET_VER) { P = pt; energy = clampf(P.energy, 5, 100); petSave(); }
  }
  const char* nm = d["name"] | "";
  if (nm[0]) strlcpy(buddyName, nm, sizeof(buddyName));
  affection = d["aff"] | affection;
  petsTotal = d["pets"] | petsTotal;
  firstSeen = d["first"] | firstSeen;
  gamesPlayed = d["gPlay"] | gamesPlayed; bestSnack = d["gSnack"] | bestSnack; bestHide = d["gHide"] | bestHide;
  rpsWins = d["rpsW"] | rpsWins; rpsLosses = d["rpsL"] | rpsLosses;
  q20Got = d["q20G"] | q20Got; q20Missed = d["q20M"] | q20Missed;
  tttW = d["tttW"] | tttW; tttL = d["tttL"] | tttL; tttD = d["tttD"] | tttD; bestRun = d["bRun"] | bestRun;
  games2Save();
  bestSays = d["bSays"] | bestSays; bestBop = d["bBop"] | bestBop;
  soulRestore(d["soul"] | "");
  lifeRestore(d["life"] | "");
  { unsigned v[8]; if (sscanf(d["new6"] | "", "%u,%u,%u,%u,%u,%u,%u,%u", v, v + 1, v + 2, v + 3, v + 4, v + 5, v + 6, v + 7) == 8) { NB.loop = v[0]; NB.six = v[1]; NB.footy = v[2]; NB.stack = v[3]; NB.maze = v[4]; NB.fourW = v[5]; NB.fourL = v[6]; NB.fourD = v[7]; } }
  { unsigned a = 0, b = 0, c = 0; if (sscanf(d["bPairs"] | "", "%u,%u,%u", &a, &b, &c) == 3) { bestPairs[0] = a; bestPairs[1] = b; bestPairs[2] = c; } }
  games3Save();
  games4Save();
  gamesSave();
  memEvent(EV_RESTORED, 0, 0);
  memSave();
  savePrefs(true);
  memFresh = false;
  char b[48]; snprintf(b, sizeof(b), "I remember you! %u days together!", MEM.daysTogether);
  memQueue(b);
  memCelebrate();
  Con.printf("Memory: restored from the relay backup (%u days, %u memories)\n", MEM.daysTogether, MEM.evCount);
}

// ------------------------------------------------- the Memories page -------
uint8_t memIdx = 0;                                       // 0 = summary, 1.. = events, newest first

void drawMemories(float X) {
  spr.setTextDatum(MC_DATUM);
  char b[48], date[20];
  int total = 2 + MEM.evCount;
  if (memIdx >= total) memIdx = 0;
  if (memIdx == 0) {
    spr.setTextColor(COL_GOLD); spr.drawString("Us", X, 34, 2);
    int lvl = bondLevel();
    for (int i = 0; i < 5; i++) drawHeart(X + (i - 2) * 22, 62, 5, i < lvl ? COL_HEART : tft.alphaBlend(60, COL_HEART, COL_BG));
    spr.setTextColor(COL_TEXT); spr.drawString(BOND_NAMES[lvl], X, 90, 4);
    if (lvl < 5) {                                         // progress to the next level
      float k = (MEM.bond - BOND_AT[lvl]) / (BOND_AT[lvl + 1] - BOND_AT[lvl]);
      spr.drawRoundRect(X - 50, 110, 100, 6, 3, RGB565(0x2A3640));
      spr.fillRoundRect(X - 49, 111, max(2, (int)(98 * clampf(k, 0, 1))), 4, 2, COL_HEART);
    }
    spr.setTextColor(COL_DIM);
    snprintf(b, sizeof(b), "%u day%s together", MEM.daysTogether, MEM.daysTogether == 1 ? "" : "s");
    spr.drawString(b, X, 134, 2);
    snprintf(b, sizeof(b), "Streak %u (best %u)", MEM.streak, MEM.bestStreak);
    spr.drawString(b, X, 154, 2);
    if (MEM.metEpoch) { memDate(MEM.metEpoch, date, sizeof(date)); snprintf(b, sizeof(b), "Met on %s", date); spr.drawString(b, X, 174, 1); }
    spr.drawString("tap right to see who he is", X, 196, 1);
    return;
  }
  if (memIdx == 1) { drawWho(X); return; }                 // (soul.h)
  const MemEvent* e = memEventAt(memIdx - 2);
  if (!e) return;
  memDate(e->epoch, date, sizeof(date));
  spr.setTextColor(COL_GOLD); spr.drawString(date, X, 50, 2);
  memText(*e, b, sizeof(b));
  static char l[3][44];
  int n = wrapText(b, 4, 180, l, 3);
  uint8_t f = 4;
  if (n > 2) { n = wrapText(b, 2, 190, l, 3); f = 2; }
  spr.setTextColor(COL_TEXT);
  for (int i = 0; i < n; i++) spr.drawString(l[i], X, 112 + i * (f == 4 ? 28 : 20) - (n - 1) * (f == 4 ? 14 : 10), f);
  drawHeart(X, 160, 6, COL_HEART);
  snprintf(b, sizeof(b), "%d / %d", memIdx - 1, MEM.evCount);
  spr.setTextColor(COL_DIM); spr.drawString(b, X, 190, 1);
  spr.drawString("hold to go back", X, 204, 1);
}

// --------------------------------------------------------- serial ----------
void memPrint() {
  Con.printf("Memory: %u days together, streak %u (best %u), bond %.0f = %s, usually here at %02d:%02d\n",
             MEM.daysTogether, MEM.streak, MEM.bestStreak, MEM.bond, BOND_NAMES[bondLevel()],
             (int)MEM.arriveAvg / 60, (int)MEM.arriveAvg % 60);
  Con.printf("Game levels (%s):", GLEVEL_NAMES[ST.gameLevel % 4]);
  for (int g = 0; g < NGAMES; g++) Con.printf(" %s %d%s", gameShort(g), gameLevelNum(g), g < NGAMES - 1 ? "," : "\n");
  char date[20], txt[48];
  for (int i = 0; i < MEM.evCount; i++) { const MemEvent* e = memEventAt(i); memDate(e->epoch, date, sizeof(date)); memText(*e, txt, sizeof(txt)); Con.printf("  %s: %s\n", date, txt); }
}
