// ============================================================================
//  scores.h (2.8) - live scores for the sports you pick, straight from the internet.
//  Everything is chosen on Buddy's own screen: no PC, no relay, no settings file.
//    Scores page:  the games roll by one at a time, with a ticker running underneath
//    My sports:    tick the sports you want
//    Hold a game:  pick the team you're cheering for; he reacts when they score
// ============================================================================
#pragma once
#include "scoreparse.h"

#define SCORE_ROLL_SEC   7              // seconds per game
#if BUDDY_S3
  #define SCORE_MAX      40
  #define SCORE_PER      10
#else
  #define SCORE_MAX      12
  #define SCORE_PER      5
#endif
#define FOLLOW_MAX       8
#define PARTY_MS         3600           // how long he celebrates

// The order here is what's saved, so new sports always go on the end.
// step: smallest change worth a reaction (0 = only the start and the result: too many scores)
struct League { const char* label; const char* name; const char* query; bool awayFirst; uint8_t step; };
static const League LEAGUES[] = {
  { "AFL",     "AFL",              "sport=australian-football&league=afl",   false, 6 },
  { "NRL",     "NRL",              "sport=rugby-league&league=3",            false, 1 },
  { "BBL",     "Cricket: Big Bash","sport=cricket&league=8044",              false, 0 },
  { "Cricket", "Cricket: world",   "sport=cricket",                          false, 0 },
  { "A-Lge",   "A-League",         "sport=soccer&league=aus.1",              false, 1 },
  { "NBL",     "NBL basketball",   "sport=basketball&league=nbl",            false, 0 },
  { "Rugby",   "Super Rugby",      "sport=rugby&league=242041",              false, 1 },
  { "NFL",     "NFL",              "sport=football&league=nfl",              true,  1 },
  { "CFB",     "College football", "sport=football&league=college-football", true,  1 },
  { "NBA",     "NBA",              "sport=basketball&league=nba",            true,  0 },
  { "MLB",     "MLB baseball",     "sport=baseball&league=mlb",              true,  1 },
  { "NHL",     "NHL ice hockey",   "sport=hockey&league=nhl",                true,  1 },
  { "EPL",     "Premier League",   "sport=soccer&league=eng.1",              false, 1 },
  { "UCL",     "Champions League", "sport=soccer&league=uefa.champions",     false, 1 },
  { "MLS",     "MLS soccer",       "sport=soccer&league=usa.1",              false, 1 },
};
#define LEAGUE_COUNT ((int)(sizeof(LEAGUES) / sizeof(LEAGUES[0])))
#define PICK_ROWS    4
#define PICK_ITEMS   (LEAGUE_COUNT + 1)                                         // the sports, then the ticker switch
#define PICK_PAGES   ((PICK_ITEMS + PICK_ROWS - 1) / PICK_ROWS)

// ---- what's chosen (saved on the buddy)
uint32_t scPicked = 0;                                   // one bit per sport
bool     scTicker = true;                                // live scores along the bottom of his face
struct Follow { uint8_t league; char abbr[6]; };
Follow   scFollow[FOLLOW_MAX];
uint8_t  scFollowN = 0;

// ---- the games
ScoreGame SC[SCORE_MAX];                                 // what the screen shows (main loop)
uint8_t   scN = 0;
ScoreGame scPool[SCORE_MAX], scTmp[SCORE_PER];           // netTask's copy, and one sport while it loads
uint8_t   scPoolN = 0, scTmpN = 0;
volatile bool scNew = false, scForce = false;
char      scStatus[40] = "Getting the scores...";
struct LeagueRun { uint32_t nextAt; bool loaded, failed; };
LeagueRun scRun[LEAGUE_COUNT];

// ---- the page
uint8_t  scIdx = 0;
uint32_t scShownAt = 0;
bool     scMenu = false;                                 // "who are you cheering for?"
uint8_t  pickPage = 0;
Page     pickFrom = PG_SCORES;

void scLoad() {
  scPicked = prefs.getUInt("scPick", 0);
  scTicker = prefs.getUChar("scTick", 1) != 0;
  size_t n = prefs.getBytesLength("scFol");
  if (n && n <= sizeof(scFollow) && n % sizeof(Follow) == 0) { prefs.getBytes("scFol", scFollow, n); scFollowN = n / sizeof(Follow); }
}

int scFollowAt(uint8_t lg, const char* ab) {
  for (int i = 0; i < scFollowN; i++) if (scFollow[i].league == lg && !strcmp(scFollow[i].abbr, ab)) return i;
  return -1;
}
void scUnfollow(uint8_t lg, const char* ab) {
  int i = scFollowAt(lg, ab);
  if (i < 0) return;
  for (; i < scFollowN - 1; i++) scFollow[i] = scFollow[i + 1];
  scFollowN--;
}
void scFollowSave() { if (scFollowN) prefs.putBytes("scFol", scFollow, scFollowN * sizeof(Follow)); else prefs.remove("scFol"); }
int  scSide(const ScoreGame& g) { return scFollowAt(g.league, g.abbr[0]) >= 0 ? 0 : scFollowAt(g.league, g.abbr[1]) >= 0 ? 1 : -1; }
bool scAnyLive() { for (int i = 0; i < scN; i++) if (SC[i].state == GS_LIVE) return true; return false; }

// Lower = shown sooner: live games, then your teams, then whatever is closest to now.
uint32_t scRank(const ScoreGame& g, uint32_t nowUtc) {
  uint32_t r = g.start > nowUtc ? (g.start - nowUtc) : (nowUtc - g.start);
  if (g.state == GS_LIVE) r = 0;
  else r = 1000 + r / 4;
  if (scSide(g) >= 0) r /= 8;
  return r;
}

// ---------------------------------------------------------------- network ---
static uint32_t scNowUtc = 0;

static void scOnGame(const ScoreGame& in, void* ctx) {
  ScoreGame g = in;
  g.league = (uint8_t)(uintptr_t)ctx;
  if (scNowUtc) {                                        // leave out last season and the far future
    if (g.state == GS_POST && g.start + 5 * 86400UL < scNowUtc) return;
    if (g.state == GS_PRE && g.start > scNowUtc + 10 * 86400UL) return;
  }
  uint32_t r = scRank(g, scNowUtc);
  int at = scTmpN;
  while (at > 0 && scRank(scTmp[at - 1], scNowUtc) > r) at--;
  if (at >= SCORE_PER) return;
  if (scTmpN < SCORE_PER) scTmpN++;
  for (int i = scTmpN - 1; i > at; i--) scTmp[i] = scTmp[i - 1];
  scTmp[at] = g;
}

static int scGet(const char* url, bool tls, uint8_t lg) {  // 200 = fine
  static ScoreParser parser;
  WiFiClientSecure sec;
  WiFiClient plain;
  if (tls) { sec.setInsecure(); sec.setTimeout(12); }
  int code = -1;
  {
    HTTPClient http;
    http.setTimeout(12000);
    http.useHTTP10(true);                                  // no chunks: read it straight through
    http.setUserAgent("Mozilla/5.0 (DeskBuddy/" DESK_BUDDY_VERSION ")");
    if (tls ? http.begin(sec, url) : http.begin(plain, url)) {
      code = http.GET();
      if (code == 200) {
        parser.reset(scOnGame, (void*)(uintptr_t)lg);
        WiFiClient* st = http.getStreamPtr();
        uint8_t buf[512];
        uint32_t t0 = millis(), last = t0;
        while (!parser.finished() && millis() - t0 < 45000 && !updating) {
          int a = st->available();
          if (a > 0) {
            int n = st->read(buf, a > (int)sizeof(buf) ? sizeof(buf) : a);
            for (int i = 0; i < n; i++) parser.feed((char)buf[i]);
            last = millis();
            taskYIELD();
          } else if (!st->connected() || millis() - last > 6000) break;
          else vTaskDelay(pdMS_TO_TICKS(5));
        }
        if (!parser.finished()) code = -11;                // it stopped partway: keep the old scores
      }
      http.end();
    }
  }
  return code;
}

static bool scFetch(uint8_t lg) {
  char url[150];
  static int8_t plainOK = BUDDY_S3 ? 0 : 1;                // the C3 tries without encryption first: far less memory
  time_t nowT = time(nullptr);
  scNowUtc = nowT > 1700000000 ? (uint32_t)nowT : 0;
  int code = 0;
  if (plainOK) {
    snprintf(url, sizeof(url), "http://site.web.api.espn.com/apis/v2/scoreboard/header?%s", LEAGUES[lg].query);
    scTmpN = 0;
    code = scGet(url, false, lg);
    if (code >= 300 && code < 500) plainOK = 0;            // it insists on a secure connection
  }
  if (code != 200) {
    snprintf(url, sizeof(url), "https://site.web.api.espn.com/apis/v2/scoreboard/header?%s", LEAGUES[lg].query);
    for (int i = 0; i < 2 && code != 200; i++) {
      if (!netRoom("Scores", i > 0)) { code = 0; break; }
      scTmpN = 0;
      code = scGet(url, true, lg);
    }
    if (code == 200) plainOK = 0;                          // secure works and plain didn't: go straight to it next time
  }
  if (code != 200) {
    if (code) netExplain(code);
    Con.printf("Scores: %s failed (%s)\n", LEAGUES[lg].name, netWhy);
    return false;
  }
  // swap this sport's games in, then keep the most interesting ones
  int n = 0;
  for (int i = 0; i < scPoolN; i++) if (scPool[i].league != lg) { if (n != i) scPool[n] = scPool[i]; n++; }
  scPoolN = n;
  for (int k = 0; k < scTmpN; k++) {
    bool dup = false;                                       // (a Big Bash game is also in World cricket)
    for (int i = 0; i < scPoolN; i++) if (scPool[i].id == scTmp[k].id && scPool[i].start == scTmp[k].start) dup = true;
    if (dup) continue;
    if (scPoolN < SCORE_MAX) { scPool[scPoolN++] = scTmp[k]; continue; }
    int worst = 0;
    for (int i = 1; i < scPoolN; i++) if (scRank(scPool[i], scNowUtc) > scRank(scPool[worst], scNowUtc)) worst = i;
    if (scRank(scTmp[k], scNowUtc) < scRank(scPool[worst], scNowUtc)) scPool[worst] = scTmp[k];
  }
  for (int i = 1; i < scPoolN; i++)                         // in order
    for (int j = i; j > 0 && scRank(scPool[j], scNowUtc) < scRank(scPool[j - 1], scNowUtc); j--) { ScoreGame t = scPool[j]; scPool[j] = scPool[j - 1]; scPool[j - 1] = t; }
  Con.printf("Scores: %s, %d games\n", LEAGUES[lg].name, scTmpN);
  return true;
}

// When to look at this sport again.
static uint32_t scWait(uint8_t lg) {
  uint32_t w = 20 * 60000UL;
  for (int i = 0; i < scPoolN; i++) {
    const ScoreGame& g = scPool[i];
    if (g.league != lg) continue;
    if (g.state == GS_LIVE) return page == PG_SCORES ? 30000UL : 60000UL;
    if (g.state == GS_PRE && scNowUtc) {
      uint32_t toGo = g.start > scNowUtc ? (g.start - scNowUtc) * 1000UL : 60000UL;     // about to start
      if (g.start <= scNowUtc + 1200 && toGo + 20000UL < w) w = toGo + 20000UL;
    }
  }
  return w;
}

void scNet() {                                              // netTask: at most one sport each pass
  if (updating || scNew) return;                            // (the screen hasn't taken the last lot yet)
  if (scForce) { scForce = false; for (int i = 0; i < LEAGUE_COUNT; i++) scRun[i].nextAt = 0; }
  bool changed = false;
  int n = 0;                                                // sports that were un-ticked go straight away
  for (int i = 0; i < scPoolN; i++) if (scPicked >> scPool[i].league & 1) { if (n != i) scPool[n] = scPool[i]; n++; }
  if (n != scPoolN) { scPoolN = n; changed = true; }
  for (int i = 0; i < LEAGUE_COUNT; i++) {
    LeagueRun& r = scRun[i];
    if (!(scPicked >> i & 1)) { r.loaded = false; r.nextAt = 0; continue; }
    if (r.nextAt && (int32_t)(millis() - r.nextAt) < 0) continue;
    bool ok = scFetch(i);
    r.failed = !ok;
    if (ok) r.loaded = true;
    r.nextAt = millis() + (ok ? scWait(i) : 90000UL);
    if (!r.nextAt) r.nextAt = 1;
    changed = true;
    break;
  }
  netRoomDone();
  if (!changed) return;
  bool waiting = false, failed = false;
  for (int i = 0; i < LEAGUE_COUNT; i++) if (scPicked >> i & 1) { if (!scRun[i].nextAt) waiting = true; if (scRun[i].failed) failed = true; }
  strlcpy(scStatus, waiting ? "Getting the scores..." : failed ? "Can't get the scores" : "No games this week", sizeof(scStatus));
  __sync_synchronize();
  scNew = true;
}

// --------------------------------------------------------------- reactions ---
static bool scPlainNumber(const char* s) { if (!*s) return false; for (; *s; s++) if (!isdigit((unsigned char)*s)) return false; return true; }

static bool scParty(const ScoreGame& was, const ScoreGame& g, int me);
static void scFeel(bool won, const char* why) { feelSet(won ? FL_PROUD : FL_DOWN, why, won ? 240 : 90); }      // a result stays with him (soul.h)
static void scReact(const ScoreGame& was, const ScoreGame& g) {
  int me = scSide(g);
  if (me < 0 || pomo == PO_FOCUS || mood == M_ASLEEP) return;
  bool party = false;
  if ((page == PG_FACE || page == PG_CLOCK || page == PG_SCORES) && !timerAlarm() && !msgVisible() && !rem && !petHidesFace()) {
    party = scParty(was, g, me);
    if (party && page == PG_SCORES) { for (int i = 0; i < scPoolN; i++) if (scPool[i].id == g.id) scIdx = i; scShownAt = millis() + PARTY_MS; return; }     // then show the new score
  }
  const char *us = g.abbr[me], *them = g.abbr[1 - me];
  char b[48] = "";
  Mood m = M_HAPPY;
  if (was.state != GS_LIVE && g.state == GS_LIVE) snprintf(b, sizeof(b), "%s v %s: it's on!", us, them), m = M_EXCITED;
  else if (was.state != GS_POST && g.state == GS_POST) {
    if (g.winner == me)          snprintf(b, sizeof(b), "%s won! %s-%s", us, g.score[me], g.score[1 - me]), m = M_LOVE, scFeel(true, b);
    else if (g.winner == 1 - me) snprintf(b, sizeof(b), "%s lost %s-%s", us, g.score[me], g.score[1 - me]), m = M_SAD, scFeel(false, b);
    else                         snprintf(b, sizeof(b), "%s v %s: full time", us, them);
  } else if (g.state == GS_LIVE && LEAGUES[g.league].step && scPlainNumber(g.score[0]) && scPlainNumber(g.score[1])) {
    int up = atoi(g.score[me]) - atoi(was.score[me]), dn = atoi(g.score[1 - me]) - atoi(was.score[1 - me]);
    if (up >= LEAGUES[g.league].step)      snprintf(b, sizeof(b), "%s score! %s-%s", us, g.score[me], g.score[1 - me]), m = M_EXCITED;
    else if (dn >= LEAGUES[g.league].step) snprintf(b, sizeof(b), "Oh no... %s-%s", g.score[me], g.score[1 - me]), m = M_SAD;
  }
  if (!b[0]) return;
  Con.printf("Scores: %s\n", b);
  if (page != PG_FACE && page != PG_CLOCK) return;             // busy with something else: the page shows it anyway
  actFinish();
  setMood(m, 4000);
  say(b, party ? 5000 + PARTY_MS : 5000); sayForced = true;
  if (m == M_LOVE || m == M_EXCITED) for (int i = 0; i < 5; i++) spawn(P_SPARK, frand(50, 190), frand(20, 70), 0, -6, 0.8f, frand(4, 8));
}

char     scTick[SCORE_MAX * 34 + 4] = "";                        // the ticker, one line
int      scTickW = 0;
struct TickBit { uint16_t at; int16_t x; bool live; };
TickBit  scBits[SCORE_MAX];

void scBuildTicker() {                                            // "KC 21 - 17 PHI  3:12 - 3rd"
  size_t o = 0; int x = 0;
  scTick[0] = 0;
  for (int i = 0; i < scN; i++) {
    const ScoreGame& g = SC[i];
    int a = LEAGUES[g.league].awayFirst ? 1 : 0;
    scBits[i] = { (uint16_t)o, (int16_t)x, g.state == GS_LIVE };
    int n;
    if (g.state == GS_PRE) n = snprintf(scTick + o, 33, "%s v %s", g.abbr[a], g.abbr[1 - a]);
    else n = snprintf(scTick + o, 33, "%s %s - %s %s", g.abbr[a], g.score[a], g.score[1 - a], g.abbr[1 - a]);
    if (n > 32) n = 32;
    x += spr.textWidth(scTick + o, 2) + 26;
    o += n + 1;
  }
  scTickW = x;
}

void scBrain(uint32_t now) {
  if (scNew) {                                                    // fresh scores from netTask
    static bool first = true;
    uint32_t keep = scN && scIdx < scN ? SC[scIdx].id : 0;
    if (!first)
      for (int i = 0; i < scPoolN; i++)
        for (int k = 0; k < scN; k++)
          if (SC[k].id == scPool[i].id && SC[k].league == scPool[i].league) { scReact(SC[k], scPool[i]); break; }
    if (scPoolN) first = false;
    memcpy(SC, scPool, sizeof(ScoreGame) * scPoolN);
    scN = scPoolN;
    if (scIdx >= scN) scIdx = 0;
    for (int i = 0; i < scN && keep; i++) if (SC[i].id == keep) { scIdx = i; break; }      // stay on the same game
    if (!scN) scMenu = false;
    scBuildTicker();
    __sync_synchronize();
    scNew = false;
  }
  if (page != PG_SCORES) { scMenu = false; return; }
  if (!scMenu && scN && now - scShownAt > SCORE_ROLL_SEC * 1000UL) { scIdx = (scIdx + 1) % scN; scShownAt = now; }
}

// ---------------------------------------------------------------- drawing ---
void drawTicker(float ox, float y, float t, bool liveOnly) {
  if (!scN || !scTickW) return;
  float lo = -20, hi = 260;
  int width = scTickW;
  if (liveOnly) for (int i = 0; i < scN; i++) if (!scBits[i].live) { width = scBits[i].x; break; }   // (live games come first)
  int period = width < 260 ? 260 : width;                          // short list: leave a gap before it comes round again
  float off = fmodf(t * 34.0f, (float)period);
  spr.setTextDatum(ML_DATUM);
  for (int lap = 0; lap < 2; lap++)
    for (int i = 0; i < scN; i++) {
      if (liveOnly && !scBits[i].live) continue;
      float x = scBits[i].x - off + lap * period;
      int w = (i + 1 < scN ? scBits[i + 1].x : scTickW) - scBits[i].x;
      if (x + w < lo || x > hi) continue;
      spr.fillCircle(ox + x + 5, y, 2, scBits[i].live ? COL_TOMATO : COL_DIM);
      spr.setTextColor(scBits[i].live ? COL_TEXT : COL_DIM);
      spr.drawString(scTick + scBits[i].at, ox + x + 13, y, 2);
    }
  spr.setTextDatum(MC_DATUM);
}

// Live scores along the bottom of his face, when nothing else is there.
void drawFaceTicker(float ox, float t) {
  if (!scTicker || ox != 0 || !scAnyLive() || petHidesFace() || careBusy() || lifeBig() || petBed()) return;
  if (pomo != PO_IDLE || rem || act || askShowing() || mood == M_ASLEEP || millis() < sayUntil || msgUntil) return;
  drawTicker(ox, 214, t, true);
}

static void scWhen(const ScoreGame& g, char* b, size_t n) {         // "Sat 6:15 pm", in his own time zone
  time_t s = g.start; struct tm tmv, nowv;
  if (!g.start) { strlcpy(b, g.note, n); return; }
  localtime_r(&s, &tmv);
  time_t nw = time(nullptr); localtime_r(&nw, &nowv);
  static const char* D[] = { "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat" };
  char hm[12];
  if (ST.clock24) snprintf(hm, sizeof(hm), "%d:%02d", tmv.tm_hour, tmv.tm_min);
  else snprintf(hm, sizeof(hm), "%d:%02d %s", tmv.tm_hour % 12 ? tmv.tm_hour % 12 : 12, tmv.tm_min, tmv.tm_hour < 12 ? "am" : "pm");
  bool today = nw > 1700000000 && tmv.tm_yday == nowv.tm_yday && tmv.tm_year == nowv.tm_year;
  if (today) snprintf(b, n, "Today %s", hm);
  else if (g.start > (uint32_t)nw + 6 * 86400UL) snprintf(b, n, "%s %d/%d %s", D[tmv.tm_wday], tmv.tm_mday, tmv.tm_mon + 1, hm);
  else snprintf(b, n, "%s %s", D[tmv.tm_wday], hm);
}

static void scFit(const char* s, float x, float y, int maxW) {       // the biggest size that fits
  uint8_t f = spr.textWidth(s, 4) <= maxW ? 4 : spr.textWidth(s, 2) <= maxW ? 2 : 1;
  spr.drawString(s, x, y, f);
}

static const char* scName(const char* full, size_t lim) {           // too long: "Kansas City Chiefs" -> "Chiefs"
  if (strlen(full) <= lim) return full;
  const char* sp = strrchr(full, ' ');
  return sp ? sp + 1 : full;
}

#include "boards.h"

void drawFollowMenu(float X) {
  const ScoreGame& g = SC[scIdx % scN];
  int a = LEAGUES[g.league].awayFirst ? 1 : 0;
  spr.setTextColor(COL_GOLD); spr.drawString("Who are you", X, 40, 2); spr.drawString("cheering for?", X, 58, 2);
  for (int k = 0; k < 2; k++) {
    int s = k ? 1 - a : a;
    bool on = scFollowAt(g.league, g.abbr[s]) >= 0;
    float bx = X + (k ? 6 : -96);
    spr.fillSmoothRoundRect(bx, 84, 90, 62, 14, on ? COL_LEAF : COL_BUBBLE, COL_BG);
    spr.setTextColor(on ? COL_BG : COL_TEXT);
    spr.drawString(g.abbr[s], bx + 45, 110, 4);
    spr.setTextColor(on ? COL_BG : COL_DIM);
    spr.drawString(scName(g.name[s], 14), bx + 45, 132, 1);
  }
  spr.setTextColor(COL_DIM);
  spr.drawString("tap a team to turn it on or off", X, 164, 1);
  spr.fillSmoothRoundRect(X - 36, 182, 72, 26, 13, COL_BUBBLE, COL_BG);
  spr.setTextColor(COL_TEXT); spr.drawString("Done", X, 195, 2);
}

void drawScoresPage(float ox, float t) {
  float X = 120 + ox;
  spr.setTextDatum(MC_DATUM);
  if (!scPicked) {
    spr.setTextColor(COL_GOLD); spr.drawString("Live scores", X, 76, 4);
    spr.setTextColor(COL_TEXT); spr.drawString("Tap to pick your sports", X, 118, 2);
    drawPageDots(ox, PG_SCORES);
    return;
  }
  if (!scN) {
    spr.setTextColor(COL_TEXT); spr.drawString(WiFi.status() == WL_CONNECTED ? scStatus : "Waiting for Wi-Fi...", X, 104, 2);
    if (WiFi.status() == WL_CONNECTED && !strncmp(scStatus, "Can't", 5)) { spr.setTextColor(COL_DIM); spr.drawString(netWhy, X, 124, 1); }
    spr.setTextColor(COL_GOLD); spr.drawString("My sports", X, 204, 2);
    drawPageDots(ox, PG_SCORES);
    return;
  }
  if (scMenu) { drawFollowMenu(X); return; }
  {
    const ScoreGame& now = SC[scIdx % scN];
    uint8_t look = ST.scoreLook == SB_MATCH ? boardFor(now.league) : ST.scoreLook;
    if (look != SB_SIMPLE) {
      static BoardG bg; boardMake(now, bg);
      aOx = ox; drawBoard(look, bg, t); aOx = 0;
      char b[20]; snprintf(b, sizeof(b), "%d/%d  My sports", (scIdx % scN) + 1, scN);
      float w = spr.textWidth(b, 1) + 18;
      spr.fillSmoothRoundRect(X - w / 2, 207, w, 15, 7, COL_BUBBLE);
      spr.setTextDatum(MC_DATUM); spr.setTextColor(COL_GOLD); spr.drawString(b, X, 214, 1);
      drawPageDots(ox, PG_SCORES);
      return;
    }
  }

  const ScoreGame& g = SC[scIdx % scN];
  const League& L = LEAGUES[g.league];
  int a = L.awayFirst ? 1 : 0;
  bool live = g.state == GS_LIVE;

  // top: the competition, and LIVE
  const char* top = g.league == 3 && g.comp[0] ? g.comp : L.label;
  spr.setTextColor(COL_GOLD); spr.drawString(top, X, 26, 2);
  if (live) {
    float p = 0.5f + 0.5f * sinf(t * 4);
    spr.fillCircle(X - 22, 46, 3, tft.alphaBlend(90 + 165 * p, COL_TOMATO, COL_BG));
    spr.setTextColor(COL_TOMATO); spr.drawString("LIVE", X + 5, 46, 2);
  }
  // the two teams (cricket scores like 187/5 are too wide for the big numbers)
  bool big = scPlainNumber(g.score[0]) && scPlainNumber(g.score[1]) && strlen(g.score[0]) <= 3 && strlen(g.score[1]) <= 3;
  for (int k = 0; k < 2; k++) {
    int s = k ? 1 - a : a;
    float cx = X + (k ? 54 : -54);
    bool mine = scFollowAt(g.league, g.abbr[s]) >= 0;
    bool lost = g.state == GS_POST && g.winner == 1 - s;
    spr.setTextColor(mine ? COL_LEAF : lost ? COL_DIM : COL_EYE);
    spr.drawString(g.abbr[s], cx, 72, 4);
    if (mine) spr.fillTriangle(cx - 5, 52, cx + 5, 52, cx, 58, COL_LEAF);
    if (g.score[s][0]) {
      spr.setTextColor(lost ? COL_DIM : COL_TEXT);
      if (big) spr.drawString(g.score[s], cx, 112, 6);
      else scFit(g.score[s], cx, 110, 100);
    }
    spr.setTextColor(COL_DIM); spr.drawString(scName(g.name[s], 17), cx, 142, 1);
  }
  spr.setTextColor(COL_DIM); spr.drawString(g.state == GS_PRE ? "v" : "-", X, 110, 4);
  // the clock, the result, or when it starts
  char b[40];
  if (g.state == GS_PRE) scWhen(g, b, sizeof(b)); else strlcpy(b, g.note, sizeof(b));
  spr.setTextColor(live ? COL_TEXT : g.state == GS_PRE ? COL_GOLD : COL_DIM);
  spr.drawString(b, X, 162, spr.textWidth(b, 2) <= 196 ? 2 : 1);
  // everything else, rolling past
  spr.drawFastHLine(X - 98, 174, 196, COL_BUBBLE);
  drawTicker(ox, 186, t, false);
  snprintf(b, sizeof(b), "%d/%d", (scIdx % scN) + 1, scN);
  spr.setTextColor(COL_DIM);  spr.drawString(b, X - 44, 209, 1);
  spr.setTextColor(COL_GOLD); spr.drawString("My sports", X + 14, 208, 2);
  drawPageDots(ox, PG_SCORES);
}

// ------------------------------------------------------------ "My sports" ---
void drawSportsUI(float X, float t) {
  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(COL_GOLD); spr.drawString("My sports", X, 24, 2);
  for (int r = 0; r < PICK_ROWS; r++) {
    int i = pickPage * PICK_ROWS + r;
    if (i >= PICK_ITEMS) break;
    bool tick = i == LEAGUE_COUNT;
    bool on = tick ? scTicker : (scPicked >> i & 1);
    float y = 41 + r * 33;
    spr.fillSmoothRoundRect(X - 92, y, 184, 29, 10, on ? tft.alphaBlend(60, COL_LEAF, COL_BG) : COL_BUBBLE, COL_BG);
    spr.fillSmoothCircle(X - 76, y + 14, 8, on ? COL_LEAF : tft.alphaBlend(90, COL_DIM, COL_BG));
    if (on) { spr.drawWideLine(X - 80, y + 14, X - 77, y + 18, 2, COL_BG, COL_LEAF); spr.drawWideLine(X - 77, y + 18, X - 72, y + 10, 2, COL_BG, COL_LEAF); }
    spr.setTextDatum(ML_DATUM);
    spr.setTextColor(on ? COL_TEXT : COL_DIM);
    spr.drawString(tick ? "Live ticker on face" : LEAGUES[i].name, X - 61, y + 15, 2);
    spr.setTextDatum(MC_DATUM);
  }
  spr.fillTriangle(X - 58, 180, X - 58, 196, X - 68, 188, COL_EYE);
  spr.fillTriangle(X + 58, 180, X + 58, 196, X + 68, 188, COL_EYE);
  char b[12]; snprintf(b, sizeof(b), "%d / %d", pickPage + 1, PICK_PAGES);
  spr.setTextColor(COL_DIM); spr.drawString(b, X, 188, 2);
  spr.fillSmoothRoundRect(X - 34, 204, 68, 24, 12, COL_EYE, COL_BG);
  spr.setTextColor(COL_BG); spr.drawString("Done", X, 216, 2);
}

void sportsUiOpen(Page from) {
  pickFrom = from; pickPage = 0;
  careMode = CM_SPORTS;
  if (page != PG_CARE) goPage(PG_CARE, -1);
}
void sportsUiClose() {
  prefs.putUInt("scPick", scPicked); prefs.putUChar("scTick", scTicker ? 1 : 0);
  if (scPicked) strlcpy(scStatus, "Getting the scores...", sizeof(scStatus));
  if (pickFrom == PG_SCORES) { careMode = CM_MENU; scShownAt = millis(); goPage(PG_SCORES, 1); }
  else careMode = CM_SETTINGS;
}
void sportsUiPage(int step) { pickPage = (pickPage + PICK_PAGES + step) % PICK_PAGES; }

void sportsTap(int16_t x, int16_t y) {
  if (y >= 200) { sportsUiClose(); return; }
  if (y >= 174) { sportsUiPage(x < 120 ? -1 : 1); return; }
  int r = (y - 39) / 33;
  if (y < 39 || r >= PICK_ROWS) return;
  int i = pickPage * PICK_ROWS + r;
  if (i < LEAGUE_COUNT) scPicked ^= 1UL << i;                         // (netTask notices and starts fetching)
  else if (i == LEAGUE_COUNT) scTicker = !scTicker;
  else return;
  prefs.putUInt("scPick", scPicked); prefs.putUChar("scTick", scTicker ? 1 : 0);
}

void scTap(int16_t x, int16_t y) {
  if (partyOn()) { partyEnd(); return; }
  if (!scPicked) { sportsUiOpen(PG_SCORES); return; }
  if (scMenu && scN) {
    ScoreGame& g = SC[scIdx % scN];
    if (y > 172) { scMenu = false; scShownAt = millis(); return; }
    if (y < 78 || y > 152) return;
    int a = LEAGUES[g.league].awayFirst ? 1 : 0, s = x < 120 ? a : 1 - a;
    bool was = scFollowAt(g.league, g.abbr[s]) >= 0;
    scUnfollow(g.league, g.abbr[0]); scUnfollow(g.league, g.abbr[1]);     // one side only
    if (!was) {
      if (scFollowN >= FOLLOW_MAX) { for (int i = 1; i < scFollowN; i++) scFollow[i - 1] = scFollow[i]; scFollowN--; }   // full: the oldest goes
      memset(&scFollow[scFollowN], 0, sizeof(Follow));
      scFollow[scFollowN].league = g.league; strlcpy(scFollow[scFollowN].abbr, g.abbr[s], sizeof(scFollow[0].abbr));
      scFollowN++;
    }
    scFollowSave();
    return;
  }
  if (y >= 196 || !scN) { sportsUiOpen(PG_SCORES); return; }
  scIdx = x < 80 ? (scIdx + scN - 1) % scN : (scIdx + 1) % scN;
  scShownAt = millis();
}
void scLongPress() { if (scN && !scMenu) scMenu = true; }
