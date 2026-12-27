// ============================================================================
//  life.h (3.5) - a life of his own.
//    * Projects: a sunflower, the ukulele, a card tower. One at a time, about a
//      week each. They only move on days you're together, so nothing is ever
//      lost because you were away.
//    * Opinions: a favourite food, game, weather and colour, one food he can't
//      stand, and one silly fear. Picked once and kept, updates included. You
//      find them out by being with him.
//    * A diary, from what really happened: the last 30 pages.
//    * Jokes between the two of you, from real events. A couple a week at most.
//  Pictures: petart.h. Included from Desk_Buddy_C3.ino, after soul.h.
//  Serial Monitor: "life", "life next" (a day passes), "life show", "life joke", "life fear".
// ============================================================================
#pragma once

#define LIFE_VER   1
#define DIARY_MAX  30
#define KN_FOOD 1                                            // what you've found out
#define KN_HATE 2
#define KN_GAME 4
#define KN_SKY  8
#define KN_COL  16
#define KN_FEAR 32

struct DiaryPage { uint32_t day; uint8_t n, k[3], a[3], pad; uint16_t b[3]; };
struct Life {
  uint8_t  ver, egg, fav, hate, game, sky, col, fear, known;
  uint8_t  proj, stage, on, days, nextIn, fell;              // on: 0 a quiet spell, 1 making it, 2 finished and on show
  uint8_t  jokeLast, dropped, late, eaten;
  uint16_t done;                                             // projects finished
  uint32_t jokeDay, dropDay, fearDay, skyDay, funDay;
  uint8_t  dN, dHead, spare[2];
  DiaryPage d[DIARY_MAX];
};
Life LF;
static bool lifeDirty = false; static uint32_t lifeSavedAt = 0, lifeNextAt = 0, lifeWaterAt = 0;
static bool projNews = false;

static const char* SKY_NAMES[4] = { "Sunshine", "Rain", "Clouds", "Storms" };
static const uint32_t COL_HEX[7] = { 0xFF9A3D, 0x00E5FF, 0xFF7EC8, 0x7CFF6B, 0xB48CFF, 0xFF5A4A, 0xFFB000 };
static const char* COL_NAMES[7] = { "Orange", "Cyan", "Pink", "Green", "Purple", "Red", "Amber" };
static const char* PLANT_NAMES[6] = { "Kevin", "Brenda", "Steve", "Janet", "Gary", "Doris" };
const char* lifePlant() { return PLANT_NAMES[(LF.done / 3) % 6]; }
void lifeSave() { prefs.putBytes("life", &LF, sizeof(LF)); lifeDirty = false; lifeSavedAt = millis(); }
uint8_t lifeEgg() { return ST.character ? (ST.character - 1) & 3 : LF.egg & 3; }
int  lifeLikes(uint8_t f) { return f == LF.fav ? 1 : f == LF.hate ? -1 : 0; }
bool lifeKnows(uint8_t bit) { return LF.known & bit; }
static bool lifeLearn(uint8_t bit) { if (LF.known & bit) return false; LF.known |= bit; lifeDirty = true; return true; }
uint8_t lifeRoom() { return LF.on ? 1 + LF.proj * 4 + LF.stage : 0; }
static uint32_t lifeToday() { return timeOK ? todayNum() : 0; }

void lifeLoad() {
  Life* t = (Life*)malloc(sizeof(Life)); bool ok = false;    // (too big for the stack of a small board)
  if (t && prefs.getBytesLength("life") == sizeof(Life) && prefs.getBytes("life", t, sizeof(Life)) == sizeof(Life) && t->ver == LIFE_VER) { LF = *t; ok = true; }
  free(t);
  if (!ok) {
    memset(&LF, 0, sizeof(LF)); LF.ver = LIFE_VER; LF.egg = random(4);
    LF.fav = random(FOODS); do LF.hate = random(FOODS); while (LF.hate == LF.fav);
    do LF.game = 1 + random(NGAMES); while (LF.game == G_MAZE || LF.game == G_20Q);
    LF.sky = random(4); do LF.col = random(7); while (COL_HEX[LF.col] == (ST.eyeColor & 0xFFFFFF)); LF.fear = random(FEARS);
    lifeSave();
  }
  if (LF.dN > DIARY_MAX) LF.dN = DIARY_MAX;
  if (LF.dHead >= DIARY_MAX) LF.dHead = 0;
  Con.printf("[boot] his own life: project %u.%u, %u diary pages\n", LF.proj, LF.stage, LF.dN);
}
void lifeNewEgg() { LF.egg = random(4); lifeDirty = true; }

// ------------------------------------------------------------- his diary -----
static DiaryPage& diaryAt(int i) { return LF.d[(LF.dHead + DIARY_MAX - 1 - i) % DIARY_MAX]; }       // 0 = the newest
static void diaryPut(uint32_t day, uint8_t kind, uint8_t a, uint16_t b) {
  if (!day) return;
  if (!LF.dN || diaryAt(0).day != day) {
    if (LF.dN && diaryAt(0).day > day) return;
    memset(&LF.d[LF.dHead], 0, sizeof(DiaryPage)); LF.d[LF.dHead].day = day; LF.dHead = (LF.dHead + 1) % DIARY_MAX; if (LF.dN < DIARY_MAX) LF.dN++;
  }
  DiaryPage& p = diaryAt(0); lifeDirty = true;
  for (int i = 0; i < p.n; i++) if (p.k[i] == kind || (kind == DL_BEST && p.k[i] == DL_PLAYED) || (kind == DL_PLAYED && p.k[i] == DL_BEST)) { if (kind == DL_PLAYED && p.k[i] == DL_BEST) return; p.k[i] = kind; p.a[i] = a; p.b[i] = b; return; }
  if (p.n < 3) { p.k[p.n] = kind; p.a[p.n] = a; p.b[p.n] = b; p.n++; return; }
  int low = 0; for (int i = 1; i < 3; i++) if (p.k[i] < p.k[low]) low = i;             // (the bigger news comes later in the list)
  if (p.k[low] < kind) { for (int i = low; i < 2; i++) { p.k[i] = p.k[i + 1]; p.a[i] = p.a[i + 1]; p.b[i] = p.b[i + 1]; } p.k[2] = kind; p.a[2] = a; p.b[2] = b; }
}
void lifeNote(uint8_t kind, uint8_t a, uint16_t b) { diaryPut(lifeToday(), kind, a, b); }
// One thing that happened, in his words. Lines are split with \n, about 20 letters each.
static void diaryLine(uint8_t kind, uint8_t a, uint16_t b, uint32_t day, char* o, size_t n) {
  const int v = (day + kind) % 3; const char* s = "";
  switch (kind) {
    case DL_QUIET:   s = v == 0 ? "A quiet day.\nI counted dust. 412." : v == 1 ? "Nothing happened.\nIt was great." : "I looked out of my\nface all day."; break;
    case DL_MESS:    s = v ? "There was an incident.\nI blame the cat." : "There's a mess.\nI saw nothing."; break;
    case DL_BATH:    s = v ? "I had a bath.\nThe duck was there." : "Bath day.\nI smell of clouds."; break;
    case DL_PETS:    s = v ? "SO many pets today.\nMy cheeks hurt." : "I got all the pets.\nAll of them."; break;
    case DL_RAIN:    s = "It rained. I watched\nevery drop."; break;
    case DL_PLAYED:  snprintf(o, n, v == 0 ? "We played\n%s." : v == 1 ? "%s\nwith my human." : "%s.\nI was brilliant.", gameShort(a - 1)); return;
    case DL_SNACK:   snprintf(o, n, v ? "I had %s.\nBest day ever." : "There was %s!\nFor ME.", FOOD_SAYS[a % FOODS]); return;
    case DL_YUCK:    snprintf(o, n, v ? "I was given %s.\nI was very brave." : "%s again.\nWhy.", v ? FOOD_SAYS[a % FOODS] : FOOD_NAMES[a % FOODS]); return;
    case DL_CHEER:   s = "You asked if I was OK.\nI am now."; break;
    case DL_WON3:    s = "I won three times.\nTHREE. Me!"; break;
    case DL_LOST3:   s = "Lost three times.\nThree. I'm fine."; break;
    case DL_SICK:    s = "I went all wobbly.\nMedicine is horrid."; break;
    case DL_THUNDER: s = "The sky was very loud.\nI was brave. Mostly."; break;
    case DL_NAME:    snprintf(o, n, "I'm called %s now.\nSuits me.", buddyName); return;
    case DL_MISSED:  s = "You're back! I have\nso much to tell you."; break;
    case DL_PROJ: {
      static const char* const T[3][4] = { { "I planted a sunflower.\nHe's called %s.", "%s has a leaf now!\nHe's a good listener.", "%s was thirsty.\nI sorted it.", "%s FLOWERED!\nI cried a bit." },
        { "I found a ukulele.\nIt found me.", "A string went ping.\nNo comment.", "I know two chords.\nTWO.", "I wrote a song.\nIt's about you." }, { "Started a card tower.\nEasy.", "Two storeys!\nNobody breathe.", "It fell. Somebody\nbreathed.", "The tower is DONE.\nDon't touch it." } };
      snprintf(o, n, T[(a / 4) % 3][a % 4], PLANT_NAMES[b % 6]); return; }
    case DL_BEST:    snprintf(o, n, "We played\n%s.\n%u! A record.", gameShort(a - 1), b); return;
    case DL_TRICK:   snprintf(o, n, "I learned %s!\nI'm basically famous.", TRICK_NAMES[a % TRICKS]); return;
    case DL_FEAR:    { static const char* const T[FEARS] = { "I met a moth.\nWe do not get on.", "There was a balloon.\nIt KNEW.", "I saw one odd sock.\nWhere's the other?", "A very big spoon.\nToo big." }; s = T[a % FEARS]; break; }
    case DL_DAYS:    snprintf(o, n, "Day %u together.\nI counted twice.", b); return;
    case DL_FALL:    s = "I flew today!\nThen I stopped flying."; break;
    case DL_BOND:    snprintf(o, n, "%s now!\nIt's official.", BOND_NAMES[min<int>(a, 5)]); return;
    case DL_HOME:    s = "I came home.\nMy own bed!"; break;
    case DL_GREW:    snprintf(o, n, "I grew up a bit.\nI'm a %s now.", STAGE_NAMES[min<int>(a, 4)]); return;
    case DL_HATCH:   s = "I was BORN today!\nBig day."; break;
  }
  strlcpy(o, s, n);
}
void lifeEvent(uint8_t type, uint8_t a, uint16_t b) {        // from his memory (memory.h)
  switch (type) {
    case EV_HATCH: lifeNote(DL_HATCH, 0, 0); break;   case EV_GREW: lifeNote(DL_GREW, a, 0); break;   case EV_FORM: lifeNote(DL_GREW, ST_ADULT, 0); break;
    case EV_TRICK: lifeNote(DL_TRICK, a, 0); LF.funDay = lifeToday(); break;   case EV_BEST: lifeNote(DL_BEST, a, b); LF.funDay = lifeToday(); break;   case EV_NAME: lifeNote(DL_NAME, 0, 0); break;
    case EV_DAYS: case EV_STREAK: lifeNote(DL_DAYS, 0, MEM.daysTogether); break;   case EV_HOME: lifeNote(DL_HOME, 0, 0); break;   case EV_BOND: lifeNote(DL_BOND, a, 0); break;
    case EV_CHEER: lifeNote(DL_CHEER, 0, 0); break;   case EV_MISSED: lifeNote(DL_MISSED, 0, b); break;   case EV_NEWEGG: lifeNewEgg(); break;
    default: break;
  }
}

// --------------------------------------------------------------- scenes ------
enum Prop : uint8_t { PR_NONE, PR_FOOD, PR_PROJECT, PR_FEAR, PR_HAND, PR_CAKE, PR_CLOCK, PR_BOOT, PR_SKY, PR_GAME };
static const Scene SC_YES   = { { { XP_STARTLE, 900 }, { XP_BOLDGRIN, 1500 }, { XP_TOUCHED, 900 }, { 0, 0 } }, 1 };
static const Scene SC_NO    = { { { XP_CALM, 700 }, { XP_SIDEEYE, 1600 }, { XP_GLANCE, 1200 }, { 0, 0 } }, 1 };
static const Scene SC_SKY   = { { { XP_DREAMHAPPY, 3000 }, { XP_MELT, 2800 }, { 0, 0 }, { 0, 0 } }, 0 };
static const Scene SC_FEAR  = { { { XP_CALM, 900 }, { XP_STARTLE, 1100 }, { XP_NERVOUS, 3400 }, { XP_PHEW, 1700 } }, 2 };
static const Scene SC_COLNO = { { { XP_SIDEEYE, 2300 }, { XP_CHEEK, 2300 }, { 0, 0 }, { 0, 0 } }, 0 };
static const Scene SC_COLYES= { { { XP_STARTLE, 700 }, { XP_TOUCHED, 1600 }, { XP_PROUD, 2300 }, { 0, 0 } }, 1 };
static const Scene SC_ROCK  = { { { XP_CHEEK, 1300 }, { XP_SIDEEYE, 2000 }, { XP_WINK, 1500 }, { 0, 0 } }, 1 };
static const Scene SC_THURS = { { { XP_CALM, 700 }, { XP_HOLD, 1900 }, { XP_LAUGH, 2200 }, { 0, 0 } }, 1 };
static const Scene SC_CAKES = { { { XP_DREAM, 1900 }, { XP_DREAMHAPPY, 3200 }, { 0, 0 }, { 0, 0 } }, 1 };
static const Scene SC_DROP  = { { { XP_NERVOUS, 2200 }, { XP_SHYPEEK, 2600 }, { 0, 0 }, { 0, 0 } }, 0 };
static const Scene SC_LATE  = { { { XP_SIDEEYE, 2100 }, { XP_CHEEK, 2600 }, { 0, 0 }, { 0, 0 } }, 0 };
static const Scene SC_BOOT  = { { { XP_PROUD, 2500 }, { XP_WINK, 2300 }, { 0, 0 }, { 0, 0 } }, 0 };
static const Scene SC_THANKS= { { { XP_SHYSMILE, 1300 }, { XP_PROUD, 1900 }, { 0, 0 }, { 0, 0 } }, 0 };
static const Scene SC_PROJ[3][4] = {
  { { { { XP_THINK, 2600 }, { XP_PROUD, 3600 }, { 0, 0 }, { 0, 0 } }, 1 }, { { { XP_MOOD + M_CURIOUS, 2600 }, { XP_STARTLE, 1100 }, { XP_GLAD, 2500 }, { 0, 0 } }, 1 },
    { { { XP_DOWN, 2600 }, { XP_SHYSMILE, 3800 }, { 0, 0 }, { 0, 0 } }, 1 }, { { { XP_BOLDGRIN, 2600 }, { XP_JOY, 4200 }, { 0, 0 }, { 0, 0 } }, 0 } },
  { { { { XP_THINK, 2300 }, { XP_NERVOUS, 2700 }, { XP_GLANCE, 1300 }, { 0, 0 } }, 1 }, { { { XP_INNOCENT, 3200 }, { XP_INNOPEEK, 1500 }, { XP_INNOCENT, 1600 }, { 0, 0 } }, 0 },
    { { { XP_THINK, 2200 }, { XP_PROUD, 4000 }, { 0, 0 }, { 0, 0 } }, 1 }, { { { XP_SHYPEEK, 2400 }, { XP_JOY, 4500 }, { 0, 0 }, { 0, 0 } }, 0 } },
  { { { { XP_BOLD, 3200 }, { XP_CHEEK, 2600 }, { 0, 0 }, { 0, 0 } }, 0 }, { { { XP_NERVOUS, 5600 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, 0 },
    { { { XP_STARTLE, 1300 }, { XP_SULK, 3200 }, { XP_SULKPEEK, 1600 }, { 0, 0 } }, 0 }, { { { XP_HOLD, 2200 }, { XP_PROUD, 4000 }, { 0, 0 }, { 0, 0 } }, 0 } } };
static const char* const SAYS_PROJ[3][4][3] = {
  { { "I planted %s.", "This is %s.", "Shh. %s is asleep." }, { "He moved. I saw it.", "%s has a LEAF.", "I read to him." }, { "Drink up, %s.", "He's taller than me.", "Good boy, %s." }, { "%s DID IT!", "Look at his FACE.", "I'm not crying." } },
  { { "*plonk*", "It's meant to do that.", "*plink... plonk*" }, { "It was like that.", "Who needs four?", "A string went ping." }, { "I know two chords!", "Listen. LISTEN.", "This one's sad." }, { "I wrote you a song.", "It's called You.", "Encore?" } },
  { { "How hard can it be?", "Step one: two cards.", "I was born for this." }, { "Nobody breathe.", "Don't. Move.", "Steady... steady..." }, { "...who breathed?", "It was the wind.", "I meant to do that." }, { "Don't. Touch. It.", "Ta-DAAA!", "I'm an architect." } } };

static void sceneWith(const Scene& s, const char* w, uint8_t prop, uint8_t arg = 0) { scenePlay(s, w); if (sceneOn()) { sceneProp = prop; sceneArg = arg; } }
bool lifeBig() { return sceneOn() && sceneProp == PR_PROJECT; }
static bool lifeFree() {                                     // he could start something now
  return page == PG_FACE && !pageAnimStart && !rem && !act && !msgUntil && !cardUntil && !soulBusy() && !petHidesFace() && !petIll() && !petThinking() && !askShowing() && !touching && mood != M_ASLEEP && mood != M_DIZZY && mood != M_GRUMPY && !(pomo == PO_FOCUS && !pomoPaused);
}
bool lifeShow(int line = -1) {                               // what he's making
  if (!LF.on) return false;
  static uint8_t lastLine = 9; if (line < 0) { line = random(3); if (line == lastLine) line = (line + 1) % 3; } lastLine = line;      // (never the same thing twice running)
  char b[48]; const uint8_t k = LF.proj % 3, s = LF.stage & 3; const bool down = k == 2 && LF.fell && s != 2;
  snprintf(b, sizeof(b), SAYS_PROJ[k][down ? 2 : s][line % 3], lifePlant());
  sceneWith(SC_PROJ[k][down ? 2 : s], b, PR_PROJECT, k * 4 + (down ? 2 : s));
  return sceneOn();
}
static void projStart() {
  LF.proj = LF.done ? (LF.proj + 1) % 3 : 0; LF.stage = 0; LF.on = 1; LF.days = 0; LF.fell = 0; projNews = true; lifeDirty = true;
  lifeNote(DL_PROJ, LF.proj * 4, (LF.done / 3) % 6); Con.printf("Life: started project %u\n", LF.proj);
}
static void projDay() {                                      // a day together: he gets a little further
  if (LF.fell) { LF.fell = 0; lifeDirty = true; }           // (he's put it back up)
  LF.days++; lifeDirty = true;
  if (!LF.on) { if (LF.days >= LF.nextIn) projStart(); return; }
  if (LF.on == 2) { if (LF.days >= 3) { LF.on = 0; LF.days = 0; LF.nextIn = 2 + random(3); } return; }
  uint8_t s = LF.days >= 6 ? 3 : LF.days >= 4 ? 2 : LF.days >= 2 ? 1 : 0;
  if (s > LF.stage) {
    LF.stage = s; projNews = true; lifeNote(DL_PROJ, LF.proj * 4 + s, (LF.done / 3) % 6);
    if (s == 3) { LF.on = 2; LF.days = 0; feelSet(FL_PROUD, LF.proj == 0 ? "My sunflower flowered!" : LF.proj == 1 ? "I wrote a whole song." : "I built a tower!", 240); }
  }
}
static void projOver() { if (LF.on == 0 && LF.days == 0 && LF.nextIn && LF.stage == 3) { LF.done++; LF.stage = 0; } }      // tidied away
void lifeNewDay(uint32_t today, uint32_t before, bool late) {
  if (before && before < today && (!LF.dN || diaryAt(0).day < before)) diaryPut(before, DL_QUIET, 0, 0);
  if (late) { LF.late = min(250, LF.late + 1); }
  projDay(); projOver(); lifeSave();
}
bool lifeKnock() {                                           // (S3) a knock on the desk
  if (!lifeBig() || sceneArg / 4 != 2 || sceneArg % 4 == 2 || sceneArg % 4 == 0) return false;
  LF.fell = 1; lifeDirty = true; sceneWith(SC_PROJ[2][2], "...who knocked?", PR_PROJECT, 10); return true;
}
void lifeDropped() { LF.dropped = 1; LF.dropDay = lifeToday(); lifeNote(DL_FALL, 0, 0); lifeDirty = true; }

// ------------------------------------------------------------- opinions ------
bool lifeTastes(uint8_t f) {
  char b[48]; LF.eaten = f;
  if (f == LF.fav) {
    bool first = lifeLearn(KN_FOOD); lifeNote(DL_SNACK, f, 0); if (!first && random(2)) return false;
    char up[14]; strlcpy(up, FOOD_NAMES[f], sizeof(up)); for (char* p = up; *p; p++) *p = toupper(*p);
    snprintf(b, sizeof(b), first || random(2) ? "%s! For me?" : "%s! You're the best!", up); sceneWith(SC_YES, b, PR_FOOD, f); return true;
  }
  if (f == LF.hate) {
    bool first = lifeLearn(KN_HATE); lifeNote(DL_YUCK, f, 0); if (!first && random(2)) return false;
    static const char* const T[FOODS] = { "It's very... wet.", "It's very... brown.", "It's very... green.", "It's very... round.", "It's very... pink.", "It's very... crumbly." };
    sceneWith(SC_NO, T[f % FOODS], PR_FOOD, f); return true;
  }
  return false;
}
void lifeGame(uint8_t g, int won, bool versus) {
  static uint8_t yours = 0, mine = 0;
  lifeNote(DL_PLAYED, g, 0);
  if (versus) { if (won > 0) { yours++; mine = 0; } else if (won < 0) { mine++; yours = 0; } if (yours == 3) { lifeNote(DL_LOST3, 0, 0); yours = 0; } if (mine == 3) { lifeNote(DL_WON3, 0, 0); mine = 0; } }
  if (g == LF.game && lifeLearn(KN_GAME)) lifeNextAt = millis() + 8000;
}
static int8_t skyNow() { return !wx.valid ? -1 : wx.code >= 95 ? 3 : isRainCode(wx.code) ? 1 : wx.code >= 2 && wx.code <= 48 ? 2 : wx.code <= 1 && !isNight() ? 0 : -1; }
static bool lifeColour() {                                   // you gave him a new colour
  static uint32_t was = 0xFFFFFFFF, at = 0; const uint32_t c = ST.eyeColor & 0xFFFFFF;
  if (was == 0xFFFFFFFF) { was = c; return false; }
  if (c == was) { at = 0; return false; }
  if (!at) { at = millis() | 1; return false; }
  if (millis() - at < 2500 || !lifeFree()) return false;
  was = c; at = 0; char b[48];
  if (c == COL_HEX[LF.col]) { lifeLearn(KN_COL); snprintf(b, sizeof(b), "%s! My colour!", COL_NAMES[LF.col]); sceneWith(SC_COLYES, b, PR_NONE); return true; }
  const char* n = nullptr; for (int i = 0; i < 7; i++) if (COL_HEX[i] == c) n = COL_NAMES[i]; if (c == 0xFFFFFF) n = "White";
  if (n) snprintf(b, sizeof(b), "%s. Not %c%s. OK.", n, tolower(COL_NAMES[LF.col][0]), COL_NAMES[LF.col] + 1); else snprintf(b, sizeof(b), "Not %c%s, but OK.", tolower(COL_NAMES[LF.col][0]), COL_NAMES[LF.col] + 1);
  lifeLearn(KN_COL); sceneWith(SC_COLNO, b, PR_NONE); return true;
}

// ---------------------------------------------------------------- jokes ------
static const char* numWords(int v, char* o, size_t n) {
  static const char* const A[] = { "Zero", "One", "Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine", "Ten", "Eleven", "Twelve", "Thirteen", "Fourteen", "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen" };
  static const char* const T[] = { "", "", "Twenty", "Thirty", "Forty", "Fifty", "Sixty", "Seventy", "Eighty", "Ninety" };
  if (v < 20) strlcpy(o, A[max(0, v)], n); else if (v < 100) { if (v % 10) snprintf(o, n, "%s. %s", T[v / 10], A[v % 10]); else strlcpy(o, T[v / 10], n); } else strlcpy(o, "Unbelievable", n);
  return o;
}
static bool jokeTell(uint8_t j) {
  char b[48], w[24]; const uint32_t d = lifeToday();
  switch (j) {
    case 1: { uint32_t s[3] = { 0, 0, 0 }, all = 0; for (int i = 0; i < 4; i++) for (int k = 0; k < 3; k++) { s[k] += MEM.rps[i][k]; all += MEM.rps[i][k]; } int m = s[1] > s[0] ? 1 : 0; if (s[2] > s[m]) m = 2; if (all < 12 || s[m] * 100 < all * 45) return false;
      static const char* const R[3] = { "rock", "paper", "scissors" }; snprintf(b, sizeof(b), "You'll pick %s.", R[m]); sceneWith(SC_ROCK, b, PR_HAND, m); break; }
    case 2: if (!LF.funDay || d < LF.funDay + 2 || d > LF.funDay + 7) return false; { static const char* const W[7] = { "Thursday", "Friday", "Saturday", "Sunday", "Monday", "Tuesday", "Wednesday" }; snprintf(b, sizeof(b), "Remember last %s?", W[LF.funDay % 7]); sceneWith(SC_THURS, b, PR_NONE); } break;
    case 3: if (NB.stack < 12) return false; snprintf(b, sizeof(b), "%u layers. %s.", NB.stack, numWords(NB.stack, w, sizeof(w))); sceneWith(SC_CAKES, b, PR_CAKE); break;
    case 4: if (!LF.dropped || d <= LF.dropDay) return false; LF.dropped = 0; sceneWith(SC_DROP, "Two hands. Please.", PR_NONE); break;
    case 5: if (NB.footy < 3) return false; sceneWith(SC_BOOT, "I named it after you.", PR_BOOT); break;
    default: return false;
  }
  if (!sceneOn()) return false;
  LF.jokeLast = j; LF.jokeDay = d + 2 + random(3); lifeDirty = true; return true;
}
static bool lifeJoke() { uint8_t j = random(5); for (int i = 0; i < 5; i++) { uint8_t k = 1 + (j + i) % 5; if (k != LF.jokeLast && jokeTell(k)) return true; } return false; }
bool lifeLateJoke() {                                        // you're late, and not for the first time
  uint32_t d = lifeToday(); if (LF.late < 3 || d < LF.jokeDay || LF.jokeLast == 6) return false;
  LF.jokeLast = 6; LF.jokeDay = d + 2 + random(3); lifeDirty = true; memQueue("Fashionably late. Again."); return true;
}

// ------------------------------------------------------------ day to day -----
static void lifeFear() { static const char* const T[FEARS] = { "It's looking at me.", "It's going to pop.", "Where's the other one?", "Why so big?" }; lifeLearn(KN_FEAR); lifeNote(DL_FEAR, LF.fear, 0); LF.fearDay = lifeToday(); sceneWith(SC_FEAR, T[LF.fear % FEARS], PR_FEAR, LF.fear); }
bool lifeIdle() {                                            // now and then, something of his own
  if (!lifeFree() || feelLow() || energy < 20) return false;
  const uint32_t now = millis(), d = lifeToday();
  if (!lifeNextAt) lifeNextAt = now + 90000;
  if ((int32_t)(now - lifeNextAt) < 0) return false;
  bool did = false;
  if (LF.known & KN_GAME && !(LF.spare[0] & 1)) { LF.spare[0] |= 1; lifeDirty = true; sceneWith(SC_COLYES, "That's MY game, that.", PR_GAME, LF.game); did = sceneOn(); }
  if (!did && projNews && LF.on) { did = lifeShow(0); if (did) projNews = false; }
  if (!did && d && skyNow() == LF.sky && LF.skyDay != d) {
    static const char* const T[4] = { "The sun's out for me.", "Finally. Good weather.", "That one's a sheep.", "BIG weather. I love it." };
    LF.skyDay = d; lifeLearn(KN_SKY); if (LF.sky == 1) lifeNote(DL_RAIN, 0, 0); sceneWith(SC_SKY, T[LF.sky & 3], PR_SKY, LF.sky); did = sceneOn();
  }
  if (!did && d && d >= LF.jokeDay && MEM.daysTogether > 2 && random(2)) did = lifeJoke();
  if (!did && d && d >= LF.fearDay + 6 && random(6) == 0) { lifeFear(); did = sceneOn(); }
  if (!did) did = lifeShow();
  lifeNextAt = now + (did ? (uint32_t)random(60, 140) * 60000UL : 600000UL);
  return did;
}
bool lifeTap(int16_t x, int16_t y) {
  if (careBusy() || petPend) return true;                    // (let him finish)
  if (!lifeBig()) return false;
  if (sceneArg / 4 == 0 && y > 110) {                        // help him water it
    uint8_t a = sceneArg; memBond(0.5f); affection = clampf(affection + 1, 0, 100); prefsDirty = true;
    char b[40]; snprintf(b, sizeof(b), a % 4 ? "%s says thank you." : "Not too much, %s.", lifePlant()); sceneWith(SC_THANKS, b, PR_PROJECT, a); lifeWaterAt = millis();
    for (int i = 0; i < 2; i++) spawn(P_HEART, frand(90, 150), frand(120, 150), frand(-10, 10), frand(-45, -30), 1.4f, 6);
    return true;
  }
  if (sceneArg / 4 == 2 && y > 110 && sceneArg % 4 != 2 && sceneArg % 4) { LF.fell = 1; lifeDirty = true; sceneWith(SC_PROJ[2][2], "You TOUCHED it.", PR_PROJECT, 10); return true; }
  return y > 110;
}
void lifeBrain(uint32_t now) {
  if (!LF.on && !LF.days && !LF.nextIn && !LF.done && timeOK && MEM.daysTogether) projStart();       // the very first one
  lifeColour();
  static uint32_t pets = 0, petDay = 0; const uint32_t d = lifeToday(); if (d && d != petDay) { petDay = d; pets = petsTotal; } if (d && petsTotal >= pets + 10) { lifeNote(DL_PETS, 0, 0); pets = petsTotal + 100000; }
  if (lifeDirty && now - lifeSavedAt > 60000) lifeSave();
}

// ------------------------------------------------------------- on screen -----
void lifeBehind(float t) {
  if (!sceneOn() || sceneProp != PR_SKY || (sceneArg != 1 && sceneArg != 3)) return;
  for (int i = 0; i < 16; i++) { float u = fmodf(t * (0.8f + (i % 4) * 0.1f) + i * 0.37f, 1), x = 30 + i * 29 - u * 60, y = -30 + u * 520; aLine(x, y, x - 5, y + 24, 5, 0x4A86C4); }
}
void lifeProps(float t) {
  if (!sceneOn() || !sceneProp) return;
  const float e = (millis() - scStepAt) / 1000.0f, bob = sinf(t * 2.2f) * 4; aOx = 0;
  switch (sceneProp) {
    case PR_FOOD: if (scStep < 2) pFood(sceneArg, 233, 62 + bob, 1.35f, tintHex()); break;
    case PR_PROJECT: {
      const uint8_t k = sceneArg / 4, s = sceneArg % 4; tf(); pProject(k, k == 2 && s == 2 ? 2 : s, t, lifePlant());
      if (k == 0 && s != 2 && millis() - lifeWaterAt < 2600) { tf(0, -16); pCan(t); }
      break; }
    case PR_FEAR: {                                          // it comes in, hangs about, and goes
      float x = 338, y = 78, k = scStep == 0 ? e / 0.9f : scStep == 3 ? 1 - e / 1.0f : 1; k = clampf(k, 0, 1); k = k * k * (3 - 2 * k);
      x += (1 - k) * 190 + sinf(t * 1.9f) * 16; y += (1 - k) * -110 + sinf(t * 2.7f) * 12; if (k > 0.02f) pFear(sceneArg, x, y, 0.95f, t); break; }
    case PR_HAND: gHand(sceneArg, 233, 54 + bob, 0.66f); break;
    case PR_CAKE: pCake(233, 64 + bob, 1.2f); break;
    case PR_CLOCK: pClock(233, 58, 1); break;
    case PR_BOOT: pBoot(222, 60 + bob, 1); break;
    case PR_GAME: gIcon(sceneArg, 233, 58 + bob, 0.8f, t); break;
    case PR_SKY: if (!sceneArg) { aDot(233, 58, 24, 0xFFD34D); for (int i = 0; i < 8; i++) { float a = i * PI / 4 + t * 0.4f; aLine(233 + cosf(a) * 34, 58 + sinf(a) * 34, 233 + cosf(a) * 44, 58 + sinf(a) * 44, 6, 0xFFD34D); } } else pCloud(233 + sinf(t * 0.5f) * 20, 58, 1.5f, 0xDFE9EF); break;
    default: break;
  }
}

static uint8_t dyIdx = 0;                                    // which diary page (0 = the cover)
static void pBook(float x, float y, uint32_t c, uint32_t spine) { aRect(x - 52, y - 72, 104, 144, c, 10); aRect(x - 52, y - 72, 20, 144, spine, 8); aRect(x - 22, y - 50, 62, 34, 0xF6ECD2, 5); }
static void drawShelf(float t) {
  aFill(0x3B2A1A); for (int i = 0; i < 5; i++) aRect(0, 40 + i * 90, 466, 4, 0x33230F); aText(233, 58, "His shelf", 0xFFE9C9, 4); aRect(20, 286, 426, 16, 0x8A5A34, 4); aRect(20, 286, 426, 5, 0xA9744A);
  pBook(98, 214, 0x00869C, 0x006375); pHeart(107, 236, 22, 0xFF6F96); aText(107, 181, "US", 0x16404A, 2); pBook(233, 214, 0xA8323E, 0x7D222C); aRect(278, 200, 16, 24, 0xFFD34D, 4); aBud(240, 268, 0.42f, BM_SMILE, 4); aText(242, 181, "DIARY", 0x5A1F26, 1); pBook(368, 214, 0xE0A020, 0xB07A10); pFood(FD_DONUT, 377, 240, 0.95f, 0xE0A020); aText(377, 181, "LIKES", 0x5A3A06, 1);
  aText(98, 324, "Memories", 0xFFFFFF, 2); aText(233, 324, "Diary", 0xFFFFFF, 2); aText(368, 324, "Likes", 0xFFFFFF, 2); aText(233, 404, "Hold to go back", 0xD8C3A5, 2);
}
static void diaryDate(uint32_t day, char* o, size_t n) {
  static const char* const W[7] = { "Thursday", "Friday", "Saturday", "Sunday", "Monday", "Tuesday", "Wednesday" }; const uint32_t d = lifeToday();
  if (d && day == d) strlcpy(o, "Today", n); else if (d && day + 1 == d) strlcpy(o, "Yesterday", n); else if (d && day + 7 > d) strlcpy(o, W[day % 7], n);
  else { time_t e = (time_t)day * 86400; struct tm q; gmtime_r(&e, &q); snprintf(o, n, "%s %d %s", (const char*[7]){ "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat" }[q.tm_wday], q.tm_mday, monthName(q.tm_mon)); }
}
static void diaryPicture(const DiaryPage& p, float t) {      // the biggest thing that happened, and him
  int m = 0; for (int i = 1; i < p.n; i++) if (p.k[i] > p.k[m]) m = i;
  const uint8_t k = p.k[m], a = p.a[m]; const bool sad = k == DL_SICK || k == DL_LOST3 || k == DL_YUCK || k == DL_FALL;
  float X = 312, Y = 352; bool pic = true;
  switch (k) {
    case DL_BEST: case DL_PLAYED: if (a == G_STACK) pCake(X, Y, 1.5f); else gIcon(a, X, Y, 0.72f, t); break;
    case DL_PROJ: tf(X - 233 * 0.4f, 396 - 478 * 0.4f, 0.4f); if (a / 4 == 1) { tf(X - 233 * 0.3f, 352 - 370 * 0.3f, 0.3f); pUke(a % 4 == 1); } else if (a / 4 == 2) { tf(X - 233 * 0.34f, 394 - 478 * 0.34f, 0.34f); pCards(a % 4, 0, a % 4 == 2); } else { if (a % 4) pPlantTop(a % 4, t); pPot(false, ""); } break;
    case DL_SNACK: case DL_YUCK: pFood(a % FOODS, X, Y, 1.2f, 0xF6ECD2); break;
    case DL_BATH: pDuck(X, Y + 6, 1.1f); break;   case DL_MESS: pPoo(X, Y + 28, 0.9f); break;   case DL_RAIN: case DL_THUNDER: pCloud(X, Y - 8, 1.4f, 0x8FA9B8); for (int i = 0; i < 3; i++) aLine(X - 16 + i * 16, Y + 12, X - 22 + i * 16, Y + 30, 4, 0x4A8FD8); break;
    case DL_FEAR: pFear(a, X, Y, 0.9f, 0.1f); break;   case DL_TRICK: aStar(X, Y, 28, 0, 0xFFC63D); break;   case DL_PETS: case DL_BOND: case DL_DAYS: case DL_CHEER: case DL_MISSED: pHeart(X, Y - 4, 30, 0xFF3D68); break;
    case DL_HATCH: pEgg(X, Y, 0.38f, lifeEgg(), 2, 0); break;   case DL_SICK: pIcon(IC_MED, X, Y, 1.1f, 0xF6ECD2); break;
    default: pic = false; break;
  }
  aBud(pic ? 176 : 244, 388, 0.72f, sad ? BM_SAD : k == DL_QUIET ? BM_SMILE : BM_HAPPY);
}
static void drawDiary(float t) {
  const int total = LF.dN + 1; if (dyIdx >= total) dyIdx = 0;
  if (!dyIdx) {
    aFill(0x1C1216); aRect(84, 50, 300, 366, 0xA8323E, 18); aRect(84, 50, 36, 366, 0x7D222C, 14); aRect(150, 96, 200, 92, 0xF6ECD2, 10); aText(250, 126, "MY DIARY", 0x5A1F26, 2); aText(250, 160, "private!!", 0x5A1F26, 2);
    aBud(250, 336, 1.2f, BM_SMILE, sinf(t * 0.8f) > 0 ? 5 : -5); aText(250, 372, LF.dN ? "(ok, you can look)" : "(nothing in it yet)", 0xFFD9D9, spr.textWidth("(nothing in it yet)", 2) > 128 ? 1 : 2); aRect(366, 214, 32, 42, 0xFFD34D, 7); aDot(382, 232, 5, 0x7A5A10); return;
  }
  const DiaryPage& p = diaryAt(dyIdx - 1); char b[80];
  aFill(0x3B2A1A); aRect(62, 40, 342, 386, 0xF6ECD2, 14); aRect(96, 40, 3, 386, 0xE39A8F); for (int i = 0; i < 5; i++) aRect(106, 125 + i * 40, 288, 2, 0xD9CBA6);
  diaryDate(p.day, b, sizeof(b)); aLeft(110, 72, b, 0xA8483A, 2);
  int y = 0;
  for (int i = 0; i < p.n && y < 5; i++) {
    diaryLine(p.k[i], p.a[i], p.b[i], p.day, b, sizeof(b)); char* s = b; if (p.n == 3 && i == 0 && y == 0) { char* nl = strchr(b, '\n'); if (nl && strchr(b, '.') && strchr(b, '.') < nl) *nl = 0; }      // three things: the first one keeps it short
    while (s && y < 5) { char* nl = strchr(s, '\n'); if (nl) *nl = 0; aLeft(110, 112 + y * 40, s, 0x2F2A22, spr.textWidth(s, 2) > 147 ? 1 : 2); y++; s = nl ? nl + 1 : nullptr; }
  }
  if (y < 5) diaryPicture(p, t);
  snprintf(b, sizeof(b), "%d of %d", dyIdx, LF.dN); aText(233, 440, b, 0xD8C3A5, 1);
}
static void drawLikes() {
  aFill(0x101A20); aText(233, 48, "What I like", 0xFFD34D, 4);
  static const char* const L[5] = { "Food", "Game", "Weather", "Colour", "Afraid of" }; static const uint8_t K[5] = { KN_FOOD, KN_GAME, KN_SKY, KN_COL, KN_FEAR };
  const char* V[5] = { FOOD_NAMES[LF.fav % FOODS], GAME_NAMES[LF.game], SKY_NAMES[LF.sky & 3], COL_NAMES[LF.col % 7], FEAR_NAMES[LF.fear % FEARS] };
  for (int i = 0; i < 5; i++) {
    const float y = 116 + i * 66; const bool k = LF.known & K[i];
    if (!k) { aDot(98, y, 23, 0x2A3A45); aText(98, y + 1, "?", 0xFFD34D, 4); }
    else switch (i) { case 0: pFood(LF.fav, 98, y, 0.85f, 0x101A20); break; case 1: gIcon(LF.game, 98, y, 0.5f, 0); break; case 2: if (LF.sky == 0) aDot(98, y, 20, 0xFFD34D); else { pCloud(98, y - 4, 1, 0xDFE9EF); if (LF.sky == 1) for (int j = 0; j < 3; j++) aLine(86 + j * 13, y + 12, 82 + j * 13, y + 22, 4, 0x6FB8FF); if (LF.sky == 3) { aTri(102, y + 4, 90, y + 20, 101, y + 20, 0xFFD34D); aTri(94, y + 34, 106, y + 16, 95, y + 16, 0xFFD34D); } } break; case 3: aDot(98, y, 22, COL_HEX[LF.col % 7]); break; default: pFear(LF.fear, 98, y, 0.62f, 0.1f); break; }
    aLeft(142, y - 15, L[i], 0x9FB0BA, 1); aLeft(142, y + 11, k ? V[i] : "Not found out yet", k ? 0xFFFFFF : 0xFFD34D, 2);
  }
}
void drawBooks(float t) { epBegin(); if (careMode == CM_BOOKS) drawShelf(t); else if (careMode == CM_DIARY) drawDiary(t); else drawLikes(); }
void booksTap(int16_t x, int16_t y) {
  if (careMode == CM_BOOKS) { if (y > 185 || y < 50) careMode = CM_MENU; else if (x < 84) { careMode = CM_MEMORIES; memIdx = 0; } else if (x < 155) { careMode = CM_DIARY; dyIdx = 0; } else careMode = CM_LIKES; return; }
  if (careMode == CM_LIKES) { careMode = CM_BOOKS; return; }
  const int total = LF.dN + 1; dyIdx = x < 90 ? (dyIdx + total - 1) % total : (dyIdx + 1) % total;
}

// ---------------------------------------------------- backup, phone, serial ---
void lifeBackup(JsonDocument& d) {                           // everything but the empty diary pages
  String h; h.reserve(sizeof(Life) * 2 + 4); size_t head = offsetof(Life, d); hexOut(&LF, head, h);
  for (int i = LF.dN - 1; i >= 0; i--) hexOut(&diaryAt(i), sizeof(DiaryPage), h);
  d["life"] = h;
}
void lifeRestore(const char* s) {
  const size_t head = offsetof(Life, d), len = strlen(s); if (len < head * 2) return;
  Life* t = (Life*)calloc(1, sizeof(Life)); if (!t) return;
  if (hexIn(s, t, head) == head && t->ver == LIFE_VER) {
    size_t n = (len / 2 - head) / sizeof(DiaryPage); if (n > DIARY_MAX) n = DIARY_MAX;
    hexIn(s + head * 2, t->d, n * sizeof(DiaryPage)); t->dN = n; t->dHead = n % DIARY_MAX;
    for (size_t i = 0; i < n; i++) if (t->d[i].n > 3) t->d[i].n = 3;
    t->fav %= FOODS; t->hate %= FOODS; t->sky &= 3; t->col %= 7; t->fear %= FEARS; t->proj %= 3; t->stage &= 3; t->egg &= 3; if (!t->game || t->game > NGAMES) t->game = 1; if (t->on > 2) t->on = 0;
    LF = *t; lifeSave();
  }
  free(t);
}
const char* lifeProjText(char* b, size_t n) {
  static const char* const S[3][4] = { { "just planted", "has a leaf", "growing fast", "in flower" }, { "just found it", "one string short", "knows two chords", "wrote a song" }, { "just started", "two storeys", "it fell over", "finished" } };
  if (!LF.on) strlcpy(b, "Between projects", n); else if (LF.proj == 0) snprintf(b, n, "A sunflower called %s: %s", lifePlant(), S[0][LF.stage & 3]); else snprintf(b, n, "%s: %s", LF.proj == 1 ? "The ukulele" : "A card tower", S[LF.proj % 3][LF.stage & 3]);
  return b;
}
void lifeJson(JsonDocument& d) {                             // for the phone page
  JsonObject o = d["life"].to<JsonObject>(); char b[80]; o["making"] = lifeProjText(b, sizeof(b));
  const char* V[6] = { FOOD_NAMES[LF.fav % FOODS], FOOD_NAMES[LF.hate % FOODS], GAME_NAMES[LF.game], SKY_NAMES[LF.sky & 3], COL_NAMES[LF.col % 7], FEAR_NAMES[LF.fear % FEARS] };
  for (int i = 0; i < 6; i++) o["likes"][i] = LF.known >> i & 1 ? V[i] : "";
  for (int i = 0; i < min<int>(LF.dN, 5); i++) { DiaryPage& p = diaryAt(i); diaryDate(p.day, b, sizeof(b)); o["diary"][i][0] = b; String s; for (int k = 0; k < p.n; k++) { diaryLine(p.k[k], p.a[k], p.b[k], p.day, b, sizeof(b)); for (char* q = b; *q; q++) if (*q == '\n') *q = ' '; if (k) s += ' '; s += b; } o["diary"][i][1] = s; }
}
bool lifeSerial(const String& c) {
  if (!c.startsWith("life")) return false;
  char b[80];
  if (c == "life next") { projDay(); projOver(); } else if (c == "life show") { lifeShow(); } else if (c == "life joke") { if (!lifeJoke()) Con.println("No joke yet: they need things to have happened."); } else if (c == "life fear") lifeFear();
  Con.printf("Life: %s (day %u). Likes %s, %s, %s, %s. Not keen on %s. Afraid of %s. %u diary pages, %u projects done\n", lifeProjText(b, sizeof(b)), LF.days, FOOD_NAMES[LF.fav], GAME_NAMES[LF.game], SKY_NAMES[LF.sky], COL_NAMES[LF.col], FOOD_NAMES[LF.hate], FEAR_NAMES[LF.fear], LF.dN, LF.done);
  return true;
}
