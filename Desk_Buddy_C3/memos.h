// ============================================================================
//  memos.h (3.6) - voice memos (S3 board only). His eyes become the reels.
//    Memos page:  tap the red button to record (up to 5 minutes), tap to stop.
//    The lines button lists them: tap to play, hold to throw one away.
//    The phone button shows a code: listen, rename, save or delete from a phone.
//  Recordings stay on Buddy, in his own storage (about 20 minutes' worth). They
//  are never sent anywhere. A phone can only reach them for 15 minutes after
//  you've opened the code on his screen.
// ============================================================================
#pragma once
#if BUDDY_S3
#include <FFat.h>
#include "memo_page.h"

struct MemoHdr { char magic[4]; uint32_t samples, when; char name[24]; uint8_t spare[28]; };      // 64 bytes, then the sound
struct Memo { uint16_t id; uint32_t samples, when; char name[24]; };
#define MEMO_MAX  60
#define MEMO_SECS 300                                         // longest one
static Memo     mmL[MEMO_MAX]; static uint8_t mmN = 0;        // newest first
static uint32_t mmFree = 0;                                   // seconds of room left
static bool     mmMounted = false, mmBad = false;
static uint16_t mmTop = 0;                                    // highest number used so far

enum MemoView : uint8_t { MS_READY, MS_REC, MS_SAVED, MS_LIST, MS_PLAY, MS_SURE, MS_FULL, MS_WAIT, MS_NONE };
static uint8_t  msView = MS_READY, msIdx = 0, msPage = 0, msFrom = MS_READY;
static uint32_t msAt = 0, msPausedAt = 0; static bool msPaused = false, msOpened = false;
static uint8_t* mmBuf = nullptr; static uint32_t mmBufN = 0; // what's being recorded or played
static float    msHist[48]; static uint8_t msHi = 0; static uint32_t msHistAt = 0;
static float    msReel = 0;
uint32_t        memoPhoneUntil = 0;

// ------------------------------------------- slow jobs, on the other core ---
enum Job : uint8_t { JB_NONE, JB_MOUNT, JB_SAVE, JB_LOAD, JB_DEL, JB_NAME, JB_PING };
static volatile uint8_t jbKind = JB_NONE; static volatile bool jbBusy = false, jbDone = false, jbOK = false;
static uint16_t jbId = 0; static uint32_t jbSamples = 0, jbWhen = 0; static char jbName[24]; static uint8_t* jbBuf = nullptr; static uint32_t jbMs = 0;

static void memoPath(char* b, size_t n, uint16_t id) { snprintf(b, n, "/m/%05u.adp", id); }
static void memoRoom() { uint32_t f = FFat.freeBytes(); mmFree = f > 60000 ? (f - 60000) / (SND_RATE / 2) : 0; }
static void memoScan() {                                      // (runs in the job)
  static Memo got[MEMO_MAX]; int n = 0;
  fs::File d = FFat.open("/m");
  if (d) for (fs::File f = d.openNextFile(); f; f = d.openNextFile()) {
    const char* p = f.name(); const char* s = strrchr(p, '/'); if (s) p = s + 1;
    int id = atoi(p); MemoHdr h;
    if (id > 0 && f.read((uint8_t*)&h, sizeof(h)) == sizeof(h) && !memcmp(h.magic, "BMEM", 4)) {
      if (id > mmTop) mmTop = id;
      h.name[23] = 0; int k = n < MEMO_MAX ? n++ : MEMO_MAX;
      while (k > 0 && got[k - 1].id < id) { if (k < MEMO_MAX) got[k] = got[k - 1]; k--; }
      if (k < MEMO_MAX) { got[k].id = id; got[k].samples = h.samples; got[k].when = h.when; memcpy(got[k].name, h.name, 24); }
    }
    f.close();
  }
  memcpy(mmL, got, sizeof(mmL)); mmN = n;
  memoRoom();
}
static bool memoPing() {                                      // how quickly does the internet answer?
  WiFiClient c; uint32_t t = millis();
  bool ok = c.connect("api.open-meteo.com", 80, 5000); jbMs = millis() - t; c.stop(); return ok;
}
static void jobWork() {
  char p[24]; bool ok = false;
  switch (jbKind) {
    case JB_MOUNT:
      ok = FFat.begin(true);                                  // the very first time, this also gets the storage ready
      if (ok) { if (!FFat.exists("/m")) FFat.mkdir("/m"); memoScan(); mmMounted = true; } else mmBad = true;
      break;
    case JB_SAVE: {
      MemoHdr h; memset(&h, 0, sizeof(h)); memcpy(h.magic, "BMEM", 4); h.samples = jbSamples; h.when = jbWhen;
      jbId = ++mmTop; memoPath(p, sizeof(p), jbId);
      fs::File f = FFat.open(p, "w");
      if (f) {
        ok = f.write((const uint8_t*)&h, sizeof(h)) == sizeof(h);
        const uint32_t n = (jbSamples + 1) / 2;
        for (uint32_t i = 0; ok && i < n; i += 4096) { uint32_t k = min<uint32_t>(4096, n - i); ok = f.write(jbBuf + i, k) == k; vTaskDelay(1); }
        f.close(); if (!ok) FFat.remove(p);
      }
      memoScan(); break; }
    case JB_LOAD: {
      memoPath(p, sizeof(p), jbId); fs::File f = FFat.open(p, "r"); const uint32_t n = (jbSamples + 1) / 2;
      if (f) { f.seek(sizeof(MemoHdr)); uint32_t i = 0; while (i < n) { int k = f.read(jbBuf + i, min<uint32_t>(8192, n - i)); if (k <= 0) break; i += k; } ok = i == n; f.close(); }
      break; }
    case JB_DEL: memoPath(p, sizeof(p), jbId); ok = FFat.remove(p); memoScan(); break;
    case JB_NAME: {
      memoPath(p, sizeof(p), jbId); fs::File f = FFat.open(p, "r+");
      if (f) { f.seek(offsetof(MemoHdr, name)); ok = f.write((const uint8_t*)jbName, 24) == 24; f.close(); }
      memoScan(); break; }
    case JB_PING: ok = memoPing(); break;
    default: break;
  }
  jbOK = ok; jbDone = true; jbBusy = false;
}
static void jobTask(void*) { jobWork(); vTaskDelete(nullptr); }
static bool jobGo(uint8_t k) {
  if (jbBusy) return false;
  jbKind = k; jbBusy = true; jbDone = false;
  if (xTaskCreatePinnedToCore(jobTask, "memo", 6144, nullptr, 1, nullptr, 0) != pdPASS) jobWork();
  return true;
}

// ------------------------------------------------------------------ words ---
static const char* memoWhen(const Memo& m, char* b, size_t n, bool day = false) {
  if (!m.when) { snprintf(b, n, "Memo %u", m.id); return b; }
  time_t w = m.when, now = time(nullptr); struct tm a, c; localtime_r(&w, &a); localtime_r(&now, &c);
  static const char* D[] = { "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat" }; static const char* M[] = { "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec" };
  char t[12];
  if (ST.clock24) snprintf(t, sizeof(t), "%d:%02d", a.tm_hour % 24, a.tm_min % 60); else snprintf(t, sizeof(t), "%d:%02d %s", a.tm_hour % 12 ? a.tm_hour % 12 : 12, a.tm_min % 60, a.tm_hour < 12 ? "am" : "pm");
  auto day0 = [](const struct tm& x) { int y = x.tm_year + 1900 - (x.tm_mon < 2), m = (x.tm_mon + 10) % 12; return 365L * y + y / 4 - y / 100 + y / 400 + (153 * m + 2) / 5 + x.tm_mday; };      // counts days, whatever daylight saving does
  const int ago = (int)(day0(c) - day0(a));
  if (ago == 0) snprintf(b, n, "Today, %s", t); else if (ago == 1) snprintf(b, n, day ? "Yesterday" : "Yesterday, %s", t);
  else snprintf(b, n, "%s %d %s", D[a.tm_wday % 7], a.tm_mday % 32, M[a.tm_mon % 12]);
  return b;
}
static const char* memoTitle(const Memo& m, char* b, size_t n) { if (m.name[0]) { strlcpy(b, m.name, n); return b; } return memoWhen(m, b, n, true); }
static const char* secText(uint32_t s, char* b, size_t n) { snprintf(b, n, "%lu:%02lu", (unsigned long)(s / 60), (unsigned long)(s % 60)); return b; }

// ---------------------------------------------------------------- actions ---
static void memoFreeBuf() { sndStop(); if (mmBuf) { free(mmBuf); mmBuf = nullptr; } sndBuf = nullptr; mmBufN = 0; }
static void msGo(uint8_t v) { msView = v; msAt = millis(); }
bool memoRecording() { return msView == MS_REC; }
static void memoRecord() {
  if (!sndReady() || !micOK) { msGo(MS_NONE); return; }
  if (!mmMounted || jbBusy) return;
  memoRoom();
  if (mmFree < 30 || mmN >= MEMO_MAX) { msGo(MS_FULL); return; }
  memoFreeBuf();
  uint32_t secs = min<uint32_t>(MEMO_SECS, mmFree - 10);
  while (secs >= 20 && !(mmBuf = (uint8_t*)heap_caps_malloc(secs * SND_RATE / 2 + 16, MALLOC_CAP_SPIRAM))) secs /= 2;
  if (!mmBuf) { msGo(MS_NONE); return; }
  mmBufN = secs * SND_RATE; memset(msHist, 0, sizeof(msHist));
  if (!sndRec(mmBuf, mmBufN)) { msGo(MS_NONE); return; }
  Con.println("Memo: recording");
  msGo(MS_REC);
}
static void memoRecordStop() {
  const uint32_t n = sndPos; sndStop();
  if (n < SND_RATE) { memoFreeBuf(); msGo(MS_READY); return; }      // under a second: a slip of the finger
  jbBuf = mmBuf; jbSamples = n; jbWhen = timeOK ? (uint32_t)time(nullptr) : 0; mmBufN = n;
  jobGo(JB_SAVE);
  Con.printf("Memo: %lu seconds, loudest %.2f\n", (unsigned long)(n / SND_RATE), (float)sndPeak);
  msGo(MS_SAVED);
}
static void memoPlay(uint8_t i) {
  if (i >= mmN || jbBusy) return;
  memoFreeBuf(); msIdx = i; msPaused = false; msPausedAt = 0;
  mmBufN = mmL[i].samples; mmBuf = (uint8_t*)heap_caps_malloc((mmBufN + 1) / 2 + 16, MALLOC_CAP_SPIRAM);
  if (!mmBuf) { msGo(MS_LIST); return; }
  jbId = mmL[i].id; jbBuf = mmBuf; jbSamples = mmBufN; msGo(MS_PLAY); jobGo(JB_LOAD);
}
static void memoPause() {
  if (jbBusy) return;
  if (!msPaused && sndMode == SN_PLAY) { msPausedAt = sndPos; sndStop(); msPaused = true; }
  else if (msPaused && msPausedAt < mmBufN) { msPaused = false; sndResume(msPausedAt); }
  else { msPaused = false; msPausedAt = 0; sndPlay(mmBuf, mmBufN); }      // from the start again
}
void memoOpen() { msOpened = true; msGo(MS_READY); sndReady(); if (!mmMounted && !mmBad) { msGo(MS_WAIT); jobGo(JB_MOUNT); } else if (mmBad || !micOK) msGo(MS_NONE); }
static void memoPhone() {
  memoPhoneUntil = millis() + 15 * 60000UL; if (!memoPhoneUntil) memoPhoneUntil = 1;
  memoFreeBuf(); msGo(MS_READY); page = PG_CARE; pageAnimStart = 0; labUiOpen("memos", "Memos");
}

// ------------------------------------------------------------ taps (466 grid)
static bool nearTo(float x, float y, float cx, float cy, float r) { return hypotf(x - cx, y - cy) < r; }
bool memoTap(int16_t tx, int16_t ty) {
  if (page != PG_MEMO) return false;
  const float x = tx / AK, y = ty / AK; const uint32_t e = millis() - msAt;
  switch (msView) {
    case MS_READY:
      if (nearTo(x, y, 118, 352, 58)) { if (mmN) { msPage = 0; msGo(MS_LIST); } return true; }
      if (nearTo(x, y, 348, 352, 58)) { memoPhone(); return true; }
      if (y > 300) memoRecord(); else { page = PG_MEMO; goPage(PG_FACE, 1); }
      return true;
    case MS_REC: if (y > 290 && e > 600) memoRecordStop(); return true;
    case MS_SAVED: if (e > 500) msGo(MS_READY); return true;
    case MS_LIST: {
      if (y > 388) { memoRecord(); return true; }
      int r = (int)floorf((y - 93) / 74); if (r >= 0 && r < 4 && msPage * 4 + r < mmN) memoPlay(msPage * 4 + r);
      return true; }
    case MS_PLAY:
      if (y > 310) { if (x < 188) memoPlay(msIdx ? msIdx - 1 : mmN - 1); else if (x > 280) memoPlay((msIdx + 1) % max<int>(mmN, 1)); else memoPause(); }
      else { memoFreeBuf(); msPage = msIdx / 4; msGo(MS_LIST); }
      return true;
    case MS_SURE:
      if (y < 300) return true;
      if (x > 250) { if (jbBusy) return true; memoFreeBuf(); jbId = mmL[msIdx].id; jobGo(JB_DEL); msGo(MS_LIST); if (msPage && msPage * 4 >= mmN - 1) msPage--; } else msGo(MS_LIST);
      return true;
    case MS_FULL: if (y > 350) { msPage = 0; msGo(MS_LIST); } else msGo(MS_READY); return true;
    case MS_NONE: msOpened = false; goPage(PG_FACE, 1); return true;
    default: return true;
  }
}
bool memoLong() {
  if (page != PG_MEMO) return false;
  if (msView == MS_LIST) { int r = (int)floorf((tY / AK - 93) / 74), i = msPage * 4 + r; if (r >= 0 && r < 4 && i < mmN) { msIdx = i; msGo(MS_SURE); } }
  else if (msView == MS_PLAY) { memoFreeBuf(); msGo(MS_SURE); }
  else if (msView == MS_SURE || msView == MS_FULL) msGo(MS_READY);
  return true;
}
bool memoSwipe(int dir) {                                     // dir 1 = on to the next
  if (page != PG_MEMO) return false;
  if (msView == MS_REC || msView == MS_WAIT) return true;     // (a brush of the sleeve mustn't stop a recording)
  if (msView == MS_LIST) { if (dir > 0 && (msPage + 1) * 4 < mmN) msPage++; else if (dir < 0) { if (msPage) msPage--; else msGo(MS_READY); } return true; }
  if (msView == MS_PLAY || msView == MS_SURE || msView == MS_FULL) { memoFreeBuf(); msGo(MS_LIST); return true; }
  return false;
}

void memoBrain(uint32_t now) {
  now = millis();                                             // (a tap a moment ago may be newer than the main loop's clock)
  static bool was = false; const bool here = page == PG_MEMO;
  if (here && !was) memoOpen();
  if (!here && was) { if (msView == MS_REC) memoRecordStop(); else if (msView != MS_SAVED) memoFreeBuf(); msOpened = false; }
  was = here;
  if (jbDone && jbKind != JB_PING) {
    const uint8_t k = jbKind; jbDone = false;
    if (k == JB_MOUNT) { Con.printf("Memos: %s, %u saved, room for %lu s\n", jbOK ? "ready" : "storage didn't start", mmN, (unsigned long)mmFree); if (msView == MS_WAIT) msGo(jbOK && micOK ? MS_READY : MS_NONE); }
    if (k == JB_SAVE) { memoFreeBuf(); if (!jbOK) { Con.println("Memo: couldn't save it"); if (here) msGo(MS_FULL); } }
    if (k == JB_LOAD && msView == MS_PLAY) { if (!jbOK || !sndPlay(mmBuf, mmBufN)) { memoFreeBuf(); msGo(MS_LIST); } }
    else if (k == JB_LOAD) memoFreeBuf();
  }
  if (!here) return;
  if (msView == MS_REC || msView == MS_PLAY || msView == MS_WAIT) pageLastTouch = lastInteraction = now;
  if (msView == MS_REC && sndEnded) memoRecordStop();
  if (msView == MS_PLAY && sndEnded) { sndEnded = false; msPaused = true; msPausedAt = mmBufN; }
  if (msView == MS_SAVED && now - msAt > 2200 && !jbBusy) msGo(MS_READY);
  if (now - msHistAt >= 55) { msHistAt = now; msHi = (msHi + 1) % 48; msHist[msHi] = msView == MS_REC ? clampf(sqrtf(sndLevel) * 1.15f, 0, 1) : 0; }
}

// ---------------------------------------------------------------- drawing ---
// His face, small: drawn first, on an empty page, then the rest goes on top.
static void miniFace(Mood m, float z, float y, float ox, float t, float lx = 0, float ly = 0, float lids = -1) {
  Pose was = poseTake(); const float z0 = fcZ, y0 = fcY, fz = formZ, ed = eyeDrop, px = pageX; const uint32_t tint = petTint;
  poseCalm(); face = PRESETS[m]; mood = m; if (lids >= 0) face.lidT = lids;
  for (int i = 0; i < 2; i++) { eyeX[i].p = lx; eyeY[i].p = ly; eyeBlink[i] = was.b[i]; }
  lookX = lx; lookY = ly; headX.p = lx * 0.6f; formZ = 1; eyeDrop = 0; petTint = 0; pageX = ox;
  drawFace(t);
  poseSet(was); fcZ = z; fcY = y; camMove(ox, COL_BG);
  fcZ = z0; fcY = y0; formZ = fz; eyeDrop = ed; petTint = tint; pageX = px; aOx = ox; spr.setTextDatum(MC_DATUM); epBegin();
}
static void voiceBars(uint32_t c, const float* h, int newest) {      // 48 bars round the rim
  for (int i = 0; i < 48; i++) {
    const float a = i * TWO_PI / 48 - HALF_PI, v = h ? h[(newest - i + 96) % 48] : 0, r = 223, l = 3 + 34 * v;
    aLine(233 + cosf(a) * r, 233 + sinf(a) * r, 233 + cosf(a) * (r - l), 233 + sinf(a) * (r - l), 8, c);
  }
}
static void progRing(float k, uint32_t c) {
  const float r0 = 215 * AK, r1 = 228 * AK; k = clampf(k, 0, 1);
  if (k < 0.995f) aSlice(r0, r1, -HALF_PI + TWO_PI * k, 1.5f * PI, 0, max(2, (int)(60 * (1 - k))), 0x22323B);
  if (k > 0.002f) aSlice(r0, r1, -HALF_PI, -HALF_PI + TWO_PI * k, 0, max(2, (int)(60 * k)), c);
}
static void pWide(float x, float y, float w, const char* s, uint32_t bg, uint32_t fg, float h = 60) { aRect(x - w / 2, y - h / 2, w, h, bg, h / 2); aText(x, y + 1, s, fg, 2); }
static void roundBtn(float x, float y, float r, uint32_t c) { aDot(x, y, r, c); }
static void recBtn(float x, float y, float s, bool on) { aDot(x, y, 44 * s, 0xFFFFFF); aDot(x, y, 38 * s, 0xE02D2D); if (on) aRect(x - 14 * s, y - 14 * s, 28 * s, 28 * s, 0xFFFFFF, 5 * s); }
static void reelDraw(float x, float y, float full, float turn) {
  const uint32_t c = eyeHex(); const float r = 68;
  aShape(x - r, x + r, [=](float q) { float u = (q - x) / r; return y - r * sqrtf(max(0.0f, 1 - u * u)); }, [=](float q) { float u = (q - x) / r; return y + r * sqrtf(max(0.0f, 1 - u * u)); }, aMix(c, 0xFFFFFF, 0.5f), aMix(c, 0x003A5A, 0.4f), y - r, y + r);
  aDot(x, y, 24 + 34 * full, 0x0A3140); aDot(x, y, 20, 0xD9FBFF);
  for (int i = 0; i < 3; i++) { float a = turn + i * TWO_PI / 3; aLine(x + cosf(a) * 9, y + sinf(a) * 9, x + cosf(a) * 15, y + sinf(a) * 15, 9, 0x0A3140); }
}
static void tapeFace(bool turning, float left, float mouth) {      // left: how much tape is still on the first reel
  static uint32_t last = 0; const uint32_t now = millis(); const float dt = min(0.1f, (now - last) / 1000.0f); last = now;
  if (turning) msReel = fmodf(msReel + dt * 2.6f, TWO_PI);
  const uint32_t c = eyeHex(), dim = aMix(c, 0x000000, 0.5f);
  for (int i = 0; i < 10; i++) { auto Q = [](float u, float a, float b, float d) { return (1 - u) * (1 - u) * a + 2 * u * (1 - u) * b + u * u * d; }; float u = i / 10.0f, v = (i + 1) / 10.0f; aLine(Q(u, 146, 233, 320), Q(u, 246, 300, 246), Q(v, 146, 233, 320), Q(v, 246, 300, 246), 6, dim); }
  reelDraw(146, 178, left, msReel); reelDraw(320, 178, 1 - left, msReel);
  aEll(66, 262, 28, 14, ST.blushColor & 0xFFFFFF, 0.6f); aEll(400, 262, 28, 14, ST.blushColor & 0xFFFFFF, 0.6f);
  if (mouth >= 0) aEll(233, 270, 13 + mouth * 8, 6 + mouth * 17, c);
  else epCurve(ax_(207), ax_(259), 5 * AK, aC(c), [=](float p) { float u = (p - ax_(233)) / (26 * AK); return ay_(277) - u * u * 12 * AK; });
}
static void playIcon(float x, float y, bool pause, uint32_t c) { if (pause) { aRect(x - 14, y - 17, 10, 34, c, 3); aRect(x + 4, y - 17, 10, 34, c, 3); } else aTri(x - 10, y - 18, x - 10, y + 18, x + 19, y, c); }
static void chev(float x, float y, int d, uint32_t c) { aLine(x - 6 * d, y - 12, x + 7 * d, y, 5.5f, c); aLine(x + 7 * d, y, x - 6 * d, y + 12, 5.5f, c); }

void drawMemoPage(float ox, float t) {
  aOx = ox; epBegin(); spr.setTextDatum(MC_DATUM); char b[40], u[12], w[12];
  switch (msView) {
    case MS_WAIT: miniFace(M_CURIOUS, 0.62f, 178, ox, t); aText(233, 312, "Finding the tapes...", 0xFFFFFF); break;
    case MS_NONE: miniFace(M_SAD, 0.6f, 160, ox, t); aText(233, 286, mmBad ? "My storage isn't working." : "I can't find my ears.", 0xFFFFFF); aText(233, 322, "Try Settings, System,", 0x9FB0BA); aText(233, 353, "Hardware check.", 0x9FB0BA); break;
    case MS_READY:
      tapeFace(false, 1, -1);
      if (mmN) snprintf(b, sizeof(b), mmN == 1 ? "1 memo" : "%u memos", mmN); else strlcpy(b, "Voice memos", sizeof(b));
      aText(233, 58, b, 0x9FB0BA); aText(233, 322, "Tap to record", 0xFFFFFF); recBtn(233, 390, 0.95f, false);
      if (mmN) { roundBtn(118, 352, 32, 0x1B2A33); for (int i = -1; i <= 1; i++) aLine(106, 352 + i * 10, 130, 352 + i * 10, 4.5f, 0xFFFFFF); }
      roundBtn(348, 352, 32, 0x1B2A33); menuIcon(IC_PHONE, ax_(348), ay_(352), 0.85f, 0xFFFF, RGB565(0x1B2A33), 2);
      break;
    case MS_REC: {
      voiceBars(0xFF3B3B, msHist, msHi);
      const float k = (float)sndPos / max<uint32_t>(sndLen, 1); const uint32_t s = sndPos / SND_RATE, lim = sndLen / SND_RATE;
      tapeFace(true, 1 - k, clampf(sqrtf(sndLevel) * 1.2f, 0, 1));
      if (fmodf(t, 1.2f) < 0.8f) aDot(180, 72, 9, 0xFF3B3B);
      aText(238, 72, secText(s, u, sizeof(u)), 0xFFFFFF);
      if (lim - s <= 15) snprintf(b, sizeof(b), "%lu seconds left", (unsigned long)(lim - s)); else strlcpy(b, s >= 4 && sndPeak < 0.02f ? "Closer? I can't hear you." : "I'm listening.", sizeof(b));
      aText(233, 322, b, lim - s <= 15 ? 0xFFD34D : 0xFFFFFF); recBtn(233, 384, 0.95f, true); break; }
    case MS_SAVED:
      miniFace(M_HAPPY, 0.62f, 172, ox, t); snprintf(b, sizeof(b), "Got it. %lu seconds.", (unsigned long)(jbSamples / SND_RATE)); aText(233, 300, b, 0xFFFFFF);
      aText(233, 340, jbBusy ? "Putting it away..." : "I remember everything.", 0x9FB0BA); break;
    case MS_LIST: {
      aText(233, 58, "Memos", 0xFFFFFF);
      if (!mmN) { aText(233, 220, "None yet.", 0x9FB0BA); }
      for (int r = 0; r < 4; r++) {
        int i = msPage * 4 + r; if (i >= mmN) break; const float y = 130 + r * 74;
        aRect(60, y - 32, 346, 64, 0x16232B, 18); aTri(84, y - 12, 84, y + 12, 105, y, 0xFFFFFF);
        memoTitle(mmL[i], b, sizeof(b)); for (int n = strlen(b); n > 4 && spr.textWidth(b, 2) / AK > 200; n--) strcpy(b + n - 3, "..");
        spr.setTextDatum(ML_DATUM); spr.setTextColor(aC(0xFFFFFF)); spr.drawString(b, ax_(122), ay_(y + 1), 2); spr.setTextDatum(MC_DATUM);
        aText(362, y + 1, secText((mmL[i].samples + SND_RATE / 2) / SND_RATE, u, sizeof(u)), 0x9FB0BA);
      }
      recBtn(233, 426, 0.56f, false);
      for (int i = 0, n = (mmN + 3) / 4; n > 1 && i < n; i++) aDot(233 + (i - (n - 1) / 2.0f) * 14, 88, i == msPage ? 4.5f : 3, i == msPage ? 0xFFFFFF : 0x55646E);
      break; }
    case MS_PLAY: {
      const uint32_t at = msPaused ? msPausedAt : sndMode == SN_PLAY ? (uint32_t)sndPos : 0; const float k = (float)at / max<uint32_t>(mmBufN, 1);
      progRing(k, 0xFFD34D); tapeFace(sndMode == SN_PLAY, 1 - k, sndMode == SN_PLAY ? clampf(sqrtf(sndLevel), 0, 1) : -1);
      if (msIdx < mmN) aText(233, 72, mmL[msIdx].name[0] ? mmL[msIdx].name : memoWhen(mmL[msIdx], b, sizeof(b)), 0xFFFFFF);
      snprintf(b, sizeof(b), "%s of %s", secText(at / SND_RATE, u, sizeof(u)), secText((mmBufN + SND_RATE / 2) / SND_RATE, w, sizeof(w))); aText(233, 313, jbBusy ? "Rewinding..." : b, 0x9FB0BA);
      roundBtn(233, 370, 42, 0xFFD34D); playIcon(233, 370, sndMode == SN_PLAY, 0x12282A);
      roundBtn(142, 356, 32, 0x1B2A33); chev(142, 356, -1, 0xFFFFFF); roundBtn(324, 356, 32, 0x1B2A33); chev(324, 356, 1, 0xFFFFFF); break; }
    case MS_SURE:
      miniFace(M_SURPRISED, 0.5f, 146, ox, t, 0, 4); aText(233, 256, "Throw this one away?", 0xFFFFFF); if (msIdx < mmN) aText(233, 292, memoTitle(mmL[msIdx], b, sizeof(b)), 0x9FB0BA);
      pWide(156, 356, 140, "Keep it", 0xFFD34D, 0x12282A); aDot(302, 356, 34, 0xA52A24);
      aLine(289, 347, 315, 347, 4.5f, 0xFFFFFF); aLine(297, 341, 307, 341, 4.5f, 0xFFFFFF); aLine(293, 347, 295, 371, 4.5f, 0xFFFFFF); aLine(295, 371, 309, 371, 4.5f, 0xFFFFFF); aLine(309, 371, 311, 347, 4.5f, 0xFFFFFF); break;
    default:
      miniFace(M_SURPRISED, 0.56f, 152, ox, t); aText(233, 272, "My head is full.", 0xFFFFFF); aText(233, 306, "Send some to your phone,", 0x9FB0BA); aText(233, 337, "or throw a few away.", 0x9FB0BA); pWide(233, 394, 170, "Show me", 0xFFD34D, 0x12282A, 54); break;
  }
}

// ------------------------------------------------------------- the phone ----
static volatile bool dlBusy = false; static WiFiClient dlC; static uint16_t dlId = 0; static uint32_t dlN = 0;
static void dlWork() {                                        // unpacks a memo into an ordinary WAV file as it's sent
  char p[24]; memoPath(p, sizeof(p), dlId); fs::File f = FFat.open(p, "r");
  if (f) {
    const uint32_t bytes = dlN * 2, total = bytes + 36, rate = SND_RATE, brate = SND_RATE * 2, sixteen = 16; const uint16_t one = 1, two = 2, bits = 16;
    uint8_t h[44]; memcpy(h, "RIFF", 4); memcpy(h + 4, &total, 4); memcpy(h + 8, "WAVEfmt ", 8); memcpy(h + 16, &sixteen, 4); memcpy(h + 20, &one, 2); memcpy(h + 22, &one, 2); memcpy(h + 24, &rate, 4); memcpy(h + 28, &brate, 4); memcpy(h + 32, &two, 2); memcpy(h + 34, &bits, 2); memcpy(h + 36, "data", 4); memcpy(h + 40, &bytes, 4);
    dlC.printf("HTTP/1.1 200 OK\r\nContent-Type: audio/wav\r\nContent-Length: %lu\r\nCache-Control: no-store\r\nConnection: close\r\n\r\n", (unsigned long)(bytes + 44));
    dlC.write(h, 44); f.seek(sizeof(MemoHdr));
    static uint8_t in[512]; static int16_t out[1024]; Adp a = { 0, 0 };
    for (uint32_t i = 0; i < dlN && dlC.connected(); ) {
      int k = f.read(in, sizeof(in)); if (k <= 0) break; int n = 0;
      for (int j = 0; j < k * 2 && i < dlN; j++, i++) { adpNext(a, j & 1 ? in[j >> 1] >> 4 : in[j >> 1] & 15); out[n++] = (int16_t)a.v; }
      if (dlC.write((const uint8_t*)out, n * 2) != (size_t)n * 2) break;
      vTaskDelay(1);
    }
    f.close();
  }
  dlC.stop(); dlBusy = false;
}
static void dlTask(void*) { dlWork(); vTaskDelete(nullptr); }
static bool memoOpenToPhone() {
  if (memoPhoneUntil && (int32_t)(memoPhoneUntil - millis()) > 0) { if (memoPhoneUntil - millis() < 10 * 60000UL) memoPhoneUntil = millis() + 10 * 60000UL; return true; }
  memoPhoneUntil = 0; lab->send(423, "text/plain", "On Buddy, go to the Memos page and tap the phone button. That unlocks them for 15 minutes."); return false;
}
static int memoArg() { String s = lab->arg("id"); int id = s.toInt(); for (int i = 0; i < mmN; i++) if (mmL[i].id == id) return i; return -1; }
static void webMemoPage() { labSendPage(MEMO_PAGE, sizeof(MEMO_PAGE)); }
static void webMemos() {
  if (!labOurs(false) || !memoOpenToPhone()) return;
  JsonDocument d; d["left"] = mmFree; JsonArray l = d["memos"].to<JsonArray>();
  for (int i = 0; i < mmN; i++) { char b[40]; JsonObject o = l.add<JsonObject>(); o["id"] = mmL[i].id; o["name"] = mmL[i].name; o["when"] = memoWhen(mmL[i], b, sizeof(b)); o["s"] = (mmL[i].samples + SND_RATE / 2) / SND_RATE; }
  String out; serializeJson(d, out); lab->sendHeader("Cache-Control", "no-store"); lab->send(200, "application/json", out);
}
static void webMemoGet() {
  if (!labOurs(false) || !memoOpenToPhone()) return;
  int i = memoArg(); if (i < 0) { lab->send(404, "text/plain", "That memo has gone."); return; }
  if (dlBusy) { lab->send(503, "text/plain", "One at a time, please."); return; }
  dlBusy = true; dlId = mmL[i].id; dlN = mmL[i].samples; dlC = lab->client();
  if (xTaskCreatePinnedToCore(dlTask, "send", 5120, nullptr, 1, nullptr, 0) != pdPASS) dlWork();
}
static void webMemoPost() {
  if (!labOurs(true) || !memoOpenToPhone()) return;
  int i = memoArg(); if (i < 0) { lab->send(404, "text/plain", "That memo has gone."); return; }
  if (jbBusy || msView == MS_REC || msView == MS_PLAY || (dlBusy && dlId == mmL[i].id)) { lab->send(503, "text/plain", "Buddy's busy with his tapes. Try again in a moment."); return; }
  String what = lab->arg("do");
  jbId = mmL[i].id;
  if (what == "delete") { jobGo(JB_DEL); lab->send(200, "text/plain", "ok"); return; }
  if (what == "name") {
    String n = lab->arg("name"); n.trim(); bool ok = n.length() <= 20; for (size_t k = 0; ok && k < n.length(); k++) if (n.c_str()[k] < 32 || n.c_str()[k] > 126) ok = false;
    if (!ok) { lab->send(400, "text/plain", "Up to 20 plain letters and numbers, please."); return; }
    memset(jbName, 0, sizeof(jbName)); strlcpy(jbName, n.c_str(), sizeof(jbName)); jobGo(JB_NAME); lab->send(200, "text/plain", "ok"); return;
  }
  lab->send(400, "text/plain", "Buddy didn't understand that.");
}
void memoRoutes() {
  lab->on("/memos", HTTP_GET, webMemoPage); lab->on("/api/memos", HTTP_GET, webMemos); lab->on("/api/memo", HTTP_GET, webMemoGet); lab->on("/api/memo", HTTP_POST, webMemoPost);
}
#endif
