// ============================================================================
//  hwcheck.h (3.6) - "How am I working?" (S3 board only)
//    Settings > System > Hardware check. Eight parts round the rim: tap one, or
//    "Check all" to go through them in a row. A tick means it passed.
//    Motion also teaches him what flat feels like, touch puts itself right if
//    taps land in the wrong place, and the microphone sets its own sensitivity.
//    Hold anywhere to stop.
// ============================================================================
#pragma once
#if BUDDY_S3

enum HwPart : uint8_t { HP_SCREEN, HP_TOUCH, HP_MOTION, HP_SPK, HP_MIC, HP_BAT, HP_WIFI, HP_SPEED, HP_N };
enum HwView : uint8_t { HV_HUB, HV_SCREEN, HV_FULL, HV_TOUCH, HV_FLAT, HV_TIP, HV_SPK, HV_MIC, HV_BACK, HV_BAT, HV_WIFI, HV_SPEED };
static const char* HP_BAD[HP_N] = { "Something on my screen.", "I can't feel taps.", "I can't feel movement.", "I need my speaker.", "I can't hear you.", "My battery's odd.", "No internet.", "I'm a bit slow." };
static uint8_t  hwSt[HP_N];                                   // 0 not checked, 1 fine, 2 not fine, 3 nothing to check
static uint8_t  hwView = HV_HUB, hwLast = 0, hwHits = 0, hwMiss = 0, hwDirs = 0, hwColour = 0, hwTries = 0;
static uint32_t hwAt = 0, hwStillAt = 0; static bool hwAll = false, hwDone = false, hwPinged = false;
static float    hwSum[3]; static uint16_t hwN = 0; static float hwLoud = 0, hwX = 0, hwY = 0;
static uint8_t* hwBuf = nullptr;
#define HW_REC_SECS 4

static void hwGo(uint8_t v) { hwView = v; hwAt = millis(); hwStillAt = 0; }
static void hwQuiet() { sndStop(); if (hwBuf && sndBuf == hwBuf) sndBuf = nullptr; if (hwBuf) { free(hwBuf); hwBuf = nullptr; } }
extern char spParts[72];                                    // where the time goes
extern float spFps;                                          // pictures a second (main sketch)
bool hwOpenNow() { return page == PG_CARE && careMode == CM_HW; }
bool hwHolds() { return page == PG_CARE && careMode == CM_HW && (hwView == HV_FLAT || hwView == HV_TIP); }      // tipping him is the test: no turning the picture

static bool hwListen() {
  if (!hwBuf) hwBuf = (uint8_t*)heap_caps_malloc(HW_REC_SECS * SND_RATE / 2 + 16, MALLOC_CAP_SPIRAM);
  memset(msHist, 0, sizeof(msHist)); hwLoud = 0;
  return hwBuf && sndRec(hwBuf, HW_REC_SECS * SND_RATE);
}
static void hwStart(uint8_t part) {
  hwQuiet(); hwLast = part; hwTries = 0;
  switch (part) {
    case HP_SCREEN: hwGo(HV_SCREEN); break;
    case HP_TOUCH: hwHits = hwMiss = 0; hwGo(HV_TOUCH); break;
    case HP_MOTION: hwDirs = 0; hwGo(HV_FLAT); break;
    case HP_SPK: hwGo(HV_SPK); if (!sndVol) sndSetVol(2); sndTune(); break;
    case HP_MIC: hwGo(HV_MIC); hwListen(); break;
    case HP_BAT: hwGo(HV_BAT); break;
    case HP_WIFI: hwPinged = false; hwGo(HV_WIFI); break;
    default: hwGo(HV_SPEED); break;
  }
}
static void hwResult(uint8_t st) {
  hwSt[hwLast] = st; hwQuiet();
  static const char* N[HP_N] = { "screen", "touch", "motion", "speaker", "microphone", "battery", "Wi-Fi", "speed" }; static const char* R[4] = { "?", "ok", "PROBLEM", "nothing to check" };
  Con.printf("Hardware check: %s %s\n", N[hwLast], R[st & 3]);
  if (hwAll && hwLast + 1 < HP_N) { hwStart(hwLast + 1); return; }
  hwDone = hwAll; hwAll = false; hwGo(HV_HUB);
}
void hwOpen() { careMode = CM_HW; hwAll = hwDone = false; hwGo(HV_HUB); sndReady(); }
static void hwClose() { hwQuiet(); hwAll = false; careMode = CM_SETTINGS; }
void hwLong() { if (hwView == HV_HUB) hwClose(); else { hwQuiet(); hwAll = false; hwGo(HV_HUB); } }

static const int16_t HW_DOT[5][2] = { { 233, 70 }, { 392, 190 }, { 332, 372 }, { 134, 372 }, { 74, 190 } };
static void hwHubAt(int i, float& x, float& y) { float a = i * PI / 4 - HALF_PI; x = 233 + 180 * cosf(a); y = 233 + 180 * sinf(a); }
static int hwBad() { for (int i = 0; i < HP_N; i++) if (hwSt[i] == 2) return i; return -1; }

void hwTap(int16_t tx, int16_t ty) {
  const float x = tx / AK, y = ty / AK; const uint32_t e = millis() - hwAt;
  const bool yes = y > 330 && x < 233, no = y > 330 && x >= 233;
  if (e < 250) return;
  switch (hwView) {
    case HV_HUB: {
      for (int i = 0; i < HP_N; i++) { float a, b; hwHubAt(i, a, b); if (nearTo(x, y, a, b, 50)) { hwAll = hwDone = false; hwStart(i); return; } }
      if (nearTo(x, y, 233, 334, 95) && y > 300) {
        int b = hwBad();
        if (hwDone && b < 0) { hwClose(); return; }
        if (hwDone) { hwDone = false; hwStart(b); return; }
        hwAll = true; memset(hwSt, 0, sizeof(hwSt)); hwStart(0);
      }
      return; }
    case HV_SCREEN: if (y < 300) { hwColour = 0; hwGo(HV_FULL); } else if (y > 360) hwResult(yes ? 1 : 2); return;
    case HV_FULL: if (++hwColour > 4) hwGo(HV_SCREEN); else hwAt = 0; return;
    case HV_TOUCH: {
      int hit = -1; for (int i = 0; i < 5; i++) if (nearTo(x, y, HW_DOT[i][0], HW_DOT[i][1], 62)) hit = i;
      if (hit >= 0) { hwHits |= 1 << hit; hwMiss = 0; if (hwHits == 31) hwResult(1); return; }
      if (++hwMiss < 3) return;
      Con.println("Hardware check: taps are landing in the wrong place, learning them again");
      touchCheckRun(); hwHits = hwMiss = 0; hwAt = millis(); if (++hwTries > 2) hwResult(2);
      return; }
    case HV_FLAT: case HV_TIP: if (!imuOK) hwResult(2); return;
    case HV_SPK:
      if (y > 262 && y < 330) { if (x < 140 && sndVol > 1) sndSetVol(sndVol - 1); else if (x > 326 && sndVol < 5) sndSetVol(sndVol + 1); else return; if (sndMode == SN_IDLE) sndTune(); return; }
      if (yes) hwResult(1); else if (no) { if (spkOK && sndVol < 5) { sndSetVol(sndVol + 1); sndTune(); hwAt = millis(); } else hwResult(2); }
      else if (sndMode == SN_IDLE) sndTune();
      return;
    case HV_MIC: if (!micOK) hwResult(2); return;
    case HV_BACK: if (yes) hwResult(1); else if (no) { hwGo(HV_MIC); hwListen(); } return;
    case HV_BAT: hwResult(batPct >= 0 ? 1 : 3); return;
    case HV_WIFI: if (e > 900 && !jbBusy) hwResult(WiFi.status() == WL_CONNECTED && jbKind == JB_PING && jbOK ? 1 : wifiSsid[0] ? 2 : 3); return;
    default: if (e > 5500) hwResult(spFps >= 18 ? 1 : 2); return;
  }
}

void hwBrain(uint32_t now) {
  now = millis();                                             // (a tap a moment ago may be newer than the main loop's clock)
  static bool was = false; const bool here = page == PG_CARE && careMode == CM_HW;
  if (was && !here) hwQuiet();
  was = here; if (!here) return;
  if (hwView != HV_HUB) pageLastTouch = max(pageLastTouch, now - 60000 < now ? now - 60000 : 0);      // (time to do things with him in your hands)
  lastInteraction = now;
  switch (hwView) {
    case HV_FLAT: {                                           // three quiet seconds on his back
      if (!imuOK) break;
      const bool flat = fabsf(az) > 0.75f, still = mvEnv < 0.06f;
      if (!flat || !still || touching) { hwStillAt = 0; break; }
      if (!hwStillAt) { hwStillAt = now; hwN = 0; hwSum[0] = hwSum[1] = hwSum[2] = 0; }
      if (now - hwStillAt > 400 && hwN < 60000) { hwSum[0] += ax; hwSum[1] += ay; hwSum[2] += az; hwN++; }
      if (now - hwStillAt > 3400 && hwN > 20) {
        const float ox = hwSum[0] / hwN + imuOff[0], oy = hwSum[1] / hwN + imuOff[1], oz = hwSum[2] / hwN + imuOff[2], up = oz > 0 ? 1 : -1;
        if (fabsf(ox) < 0.16f && fabsf(oy) < 0.16f && fabsf(oz - up) < 0.2f) {      // a small error in the sensor, not a sloping desk
          imuOff[0] = ox; imuOff[1] = oy; imuOff[2] = oz - up; prefs.putBytes("imuoff", imuOff, sizeof(imuOff));
          Con.printf("Motion: level set, corrections %.3f %.3f %.3f g\n", imuOff[0], imuOff[1], imuOff[2]);
        }
        hwGo(HV_TIP);
      }
      break; }
    case HV_TIP: {
      if (!imuOK) break;
      float side, pit; mazeFeel(side, pit); const float fwd = sinf(clampf(pit, -1.5f, 1.5f));
      hwX = approach(hwX, clampf(side * 1.7f, -1, 1), 9, 0.025f); hwY = approach(hwY, clampf(fwd * 1.7f, -1, 1), 9, 0.025f);
      if (side > 0.42f) hwDirs |= 2;
      if (side < -0.42f) hwDirs |= 8;
      if (fwd > 0.42f) hwDirs |= 4;
      if (fwd < -0.42f) hwDirs |= 1;
      if (hwDirs == 15) hwResult(1);
      else if (now - hwAt > 45000) hwResult(2);
      break; }
    case HV_MIC:
      if (now - msHistAt >= 55) { msHistAt = now; msHi = (msHi + 1) % 48; msHist[msHi] = clampf(sqrtf(sndLevel) * 1.15f, 0, 1); }
      hwLoud = max(hwLoud, (float)sndPeak);
      if (micOK && sndEnded) {
        sndEnded = false; Con.printf("Hardware check: loudest %.3f with the microphone at %u\n", hwLoud, micGain);
        const uint8_t g = micGain;                            // aim for a voice that fills about half of the range
        if (hwLoud > 0.9f && micGain > 2) micGain -= 2; else if (hwLoud < 0.12f && micGain < 13) micGain += 2; else if (hwLoud < 0.25f && micGain < 14) micGain += 1;
        if (g != micGain) { prefs.putUChar("micg", micGain); Wire.setClock(100000); micSetGain(); Wire.setClock(400000); }
        if (hwLoud < 0.03f) { if (++hwTries >= 3) hwResult(2); else { hwAt = now; hwListen(); } }
        else if (hwLoud < 0.12f && ++hwTries < 3) hwListen();
        else if (!spkOK) hwResult(1);
        else { hwGo(HV_BACK); sndPlay(hwBuf, HW_REC_SECS * SND_RATE); }
      }
      break;
    case HV_WIFI: if (!hwPinged && WiFi.status() == WL_CONNECTED && !jbBusy) { hwPinged = true; jbOK = false; jobGo(JB_PING); } break;
    default: break;
  }
}

int volNow() { sndReady(); return sndVol; }
void volNext() { sndReady(); sndSetVol((sndVol + 1) % 6); if (sndVol) sndTune(); else sndStop(); }      // each tap: one louder, with a tune to judge it by

// ---------------------------------------------------------------- drawing ---
static void hwIcon(uint8_t i, float x, float y, uint32_t c) {
  auto L = [=](float a, float b, float d, float e, float w) { aLine(x + a, y + b, x + d, y + e, w, c); };
  auto A = [=](float cx, float cy, float r, float a0, float a1, float w) { const int n = max(3, (int)((a1 - a0) / 24)); for (int k = 0; k < n; k++) { float p = (a0 + (a1 - a0) * k / n) * DEG_TO_RAD, q = (a0 + (a1 - a0) * (k + 1) / n) * DEG_TO_RAD; aLine(x + cx + r * cosf(p), y + cy + r * sinf(p), x + cx + r * cosf(q), y + cy + r * sinf(q), w, c); } };
  switch (i) {
    case HP_SCREEN: L(-19, -15, 19, -15, 5); L(19, -15, 19, 11, 5); L(19, 11, -19, 11, 5); L(-19, 11, -19, -15, 5); L(-9, 20, 9, 20, 5); break;
    case HP_TOUCH: L(1, 6, 1, -10, 11); L(1, 4, 12, 7, 10); L(12, 7, 12, 14, 11); L(-9, 4, -1, 17, 9); L(0, 18, 11, 18, 11); A(1, -8, 16, 190, 350, 4); break;
    case HP_MOTION: A(0, 0, 19, 175, 325, 5); L(15, -21, 16, -11, 5); L(16, -11, 6, -12, 5); A(0, 0, 19, -5, 145, 5); L(-15, 21, -16, 11, 5); L(-16, 11, -6, 12, 5); break;
    case HP_SPK: aRect(x - 20, y - 8, 12, 16, c); aTri(x - 12, y, x + 3, y - 19, x + 3, y + 19, c); A(3, 0, 12, -40, 40, 4.5f); A(3, 0, 21, -45, 45, 4.5f); break;
    case HP_MIC: L(0, -14, 0, -3, 16); A(0, -3, 16, 0, 180, 5); L(0, 13, 0, 21, 5); break;
    case HP_BAT: L(-20, -12, 15, -12, 5); L(15, -12, 15, 12, 5); L(15, 12, -20, 12, 5); L(-20, 12, -20, -12, 5); L(22, -4, 22, 4, 6); aRect(x - 14, y - 6, 15, 12, c); break;
    case HP_WIFI: A(0, 18, 29, 230, 310, 5); A(0, 18, 17, 228, 312, 5); aDot(x, y + 16, 4.5f, c); break;
    default: A(0, 4, 21, 158, 382, 5); L(0, 4, 9, -8, 5); break;
  }
}
static void hwBadge(float x, float y, uint8_t st) {
  if (st == 1) { aDot(x, y, 15, 0x4BD183); aLine(x - 7, y, x - 2, y + 6, 4.5f, 0x0A2414); aLine(x - 2, y + 6, x + 7, y - 5, 4.5f, 0x0A2414); }
  if (st == 2) { aDot(x, y, 15, 0xFF5A4A); aLine(x, y - 7, x, y + 1, 4.5f, 0xFFFFFF); aDot(x, y + 8, 2.6f, 0xFFFFFF); }
  if (st == 3) { aDot(x, y, 15, 0x55646E); aLine(x - 6, y, x + 6, y, 4.5f, 0xFFFFFF); }
}
static void hwYesNo(const char* a, const char* b, float y) { pWide(158, y, 134, a, 0x4BD183, 0x0A2414); pWide(308, y, 134, b, 0x24505C, 0xFFFFFF); }

void drawHw(float ox, float t) {
  aOx = ox; epBegin(); spr.setTextDatum(MC_DATUM); char b[48]; const uint32_t now = millis(), e = now - hwAt; const uint32_t DIM = 0x9FB0BA, W = 0xFFFFFF, Y = 0xFFD34D;
  switch (hwView) {
    case HV_HUB: {
      const int bad = hwBad(); const bool done = hwDone;
      miniFace(done ? (bad < 0 ? M_HAPPY : M_SAD) : M_CURIOUS, 0.42f, 196, ox, t);
      for (int i = 0; i < HP_N; i++) { float x, y; hwHubAt(i, x, y); aDot(x, y, 41, 0x1B2A33); hwIcon(i, x, y, W); hwBadge(x + 29, y - 27, hwSt[i]); }
      aText(233, 290, done ? (bad < 0 ? "All good. Obviously." : HP_BAD[bad]) : "How am I working?", W, 2);
      pWide(233, 336, 164, done ? (bad < 0 ? "Done" : "Try it again") : "Check all", Y, 0x12282A, 50); break; }
    case HV_SCREEN: {
      static const uint32_t C[6] = { 0xFF0000, 0x00FF00, 0x0000FF, 0xFFFFFF, 0xFFFF00, 0x00FFFF };
      for (int i = 0; i < 6; i++) aRect(i * 78 - 1, 0, 79, 240, C[i]);
      for (int i = 0; i < 12; i++) aRect(i * 39 - 1, 240, 40, 60, aMix(0, 0xFFFFFF, i / 11.0f));
      aText(233, 332, "Any gaps or odd spots?", W); hwYesNo("No", "Yes", 388); break; }
    case HV_FULL: { static const uint32_t C[5] = { 0xFF0000, 0x00FF00, 0x0000FF, 0xFFFFFF, 0x000000 }; aFill(C[hwColour % 5]); if (hwColour == 0 && e < 1800) aText(233, 233, "Tap for the next colour", W); break; }
    case HV_TOUCH:
      miniFace(M_BORED, 0.44f, 204, ox, t);
      for (int i = 0; i < 5; i++) { const float x = HW_DOT[i][0], y = HW_DOT[i][1]; if (hwHits >> i & 1) { aDot(x, y, 34, 0x163A2A); hwBadge(x, y, 1); } else { aRing(x, y, 31, 6, Y); aDot(x, y, 10, Y); } }
      aText(233, 296, hwMiss ? "Not quite there..." : "Tap the dots.", W); break;
    case HV_FLAT: {
      const bool go = hwStillAt != 0; const float k = go ? clampf((now - hwStillAt) / 3400.0f, 0, 1) : 0;
      miniFace(go ? M_SURPRISED : M_NEUTRAL, 0.54f, 142, ox, t); progRing(k, Y);
      if (!imuOK) { aText(233, 262, "I can't feel anything.", W); aText(233, 302, "Tap to go on.", DIM); break; }
      aText(233, 256, "Put me down flat.", W); aText(233, 294, go ? "Now nobody move." : "On my back, please.", DIM);
      if (go) { snprintf(b, sizeof(b), "%d", max(1, 3 - (int)((now - hwStillAt) / 1130))); aText(233, 366, b, Y, 4); } break; }
    case HV_TIP: {
      miniFace(M_DIZZY, 0.24f, 214 + hwY * 56, ox + hwX * 56 * AK, t); aOx = ox;
      for (int i = 0; i < 4; i++) { const float a = i * HALF_PI; const uint32_t c = hwDirs >> i & 1 ? 0x4BD183 : 0x4A5C66; auto P = [=](float x, float y, float& X, float& Q) { X = 233 + x * cosf(a) - y * sinf(a); Q = 233 + x * sinf(a) + y * cosf(a); }; float x0, y0, x1, y1, x2, y2; P(-28, -167, x0, y0); P(0, -199, x1, y1); P(28, -167, x2, y2); aTri(x0, y0, x1, y1, x2, y2, c); }
      aRing(233, 214, 104, 4, 0x33444D); aText(233, 346, "Tip me each way.", W); aText(233, 376, "Slowly!", DIM); break; }
    case HV_SPK:
      miniFace(sndMode == SN_TUNE ? M_EXCITED : M_HAPPY, 0.54f, 138 - (sndMode == SN_TUNE ? 5 * sinf(t * 6) : 0), ox, t);
      if (sndMode == SN_TUNE) for (int i = 0; i < 3; i++) { static const int16_t N[3][2] = { { 368, 92 }, { 92, 104 }, { 398, 176 } }; const float x = N[i][0], y = N[i][1] - 14 * sinf(t * 2.4f + i); const uint32_t c = i == 0 ? Y : i == 1 ? 0xFF8FB8 : 0x7FE7C4; aEll(x - 6, y + 22, 9, 7, c); aLine(x + 2, y + 21, x + 2, y - 2, 5, c); aLine(x + 2, y - 2, x + 15, y + 4, 5, c); }
      aText(233, 246, spkOK ? "Can you hear me?" : "No speaker chip found.", W);
      aDot(98, 296, 30, 0x1B2A33); aLine(86, 296, 110, 296, 5, W); aDot(368, 296, 30, 0x1B2A33); aLine(356, 296, 380, 296, 5, W); aLine(368, 284, 368, 308, 5, W);
      for (int i = 0; i < 5; i++) aRect(152 + i * 34, 282, 24, 28, i < sndVol ? Y : 0x33444D, 6);
      hwYesNo("Yes", "No", 370); break;
    case HV_MIC:
      miniFace(M_CURIOUS, 0.6f, 178, ox, t); voiceBars(Y, msHist, msHi);
      aText(233, 300, !micOK ? "I can't find my ears." : hwTries ? "A bit louder?" : "Say something.", W); aText(233, 338, micOK ? "Bars move? I can hear you." : "Tap to go on.", DIM); break;
    case HV_BACK: { miniFace(M_HAPPY, 0.58f, 158, ox, t); progRing(sndMode == SN_PLAY ? (float)sndPos / sndLen : 1, 0x00C8E0); aText(233, 286, "You sound like this.", W); hwYesNo("Good", "Again", 352); break; }
    case HV_BAT: {
      miniFace(batPct >= 0 ? M_HAPPY : M_SURPRISED, 0.48f, 134, ox, t); const uint32_t c = W;
      aLine(137, 220, 313, 220, 8, c); aLine(313, 220, 313, 298, 8, c); aLine(313, 298, 137, 298, 8, c); aLine(137, 298, 137, 220, 8, c); aRect(324, 242, 14, 34, c, 5);
      if (batPct >= 0) { aRect(147, 230, max(8.0f, 156 * batPct / 100.0f), 58, batPct > 20 ? 0x4BD183 : 0xFF5A4A, 5); snprintf(b, sizeof(b), "%d%% full", batPct); aText(233, 344, b, W); aText(233, 382, batUsb ? "And charging." : "Running on it now.", DIM); }
      else { aLine(198, 238, 252, 280, 9, 0x6A7C86); aLine(252, 238, 198, 280, 9, 0x6A7C86); aText(233, 344, "No battery yet.", W); aText(233, 378, "Running on USB.", DIM); aText(233, 408, "Living dangerously.", DIM); }
      break; }
    case HV_WIFI: {
      const bool on = WiFi.status() == WL_CONNECTED; const int r = on ? WiFi.RSSI() : -100, n = !on ? 0 : r > -55 ? 4 : r > -67 ? 3 : r > -76 ? 2 : 1;
      miniFace(n > 2 ? M_HAPPY : n ? M_NEUTRAL : M_SAD, 0.5f, 136, ox, t);
      for (int i = 0; i < 4; i++) aRect(163 + i * 38, 292 - i * 20, 26, 26 + i * 20, i < n ? (n > 1 ? 0x4BD183 : 0xFFB52E) : 0x33444D, 5);
      static const char* S[5] = { "Not connected", "Weak signal", "Fair signal", "Strong signal", "Very strong signal" }; aText(233, 346, S[n], W);
      if (on) { if (!hwPinged || jbBusy) strlcpy(b, "Calling the internet...", sizeof(b)); else if (jbOK) snprintf(b, sizeof(b), "Internet answered in %lu ms", (unsigned long)jbMs); else strlcpy(b, "But no internet", sizeof(b)); aText(233, 380, b, DIM); }
      aText(233, 422, "Tap to go on", 0x6A7C86); break; }
    default: {
      const bool ready = e > 5500; const float v = ready ? spFps : 0, k = clampf(v / 40, 0, 1), a0 = PI * 0.8f, span = PI * 1.4f; static float needle = 0; needle = approach(needle, ready ? k : 0.5f + 0.3f * sinf(t * 2), 5, 0.025f);
      aSlY = 246 * AK - 120; aSlice(139 * AK, 161 * AK, a0, a0 + span * 0.42f, 0, 14, 0xFF5A4A); aSlice(139 * AK, 161 * AK, a0 + span * 0.43f, a0 + span * 0.62f, 0, 8, Y); aSlice(139 * AK, 161 * AK, a0 + span * 0.63f, a0 + span, 0, 14, 0x4BD183); aSlY = 0;
      aLine(233, 246, 233 + 108 * cosf(a0 + span * needle), 246 + 108 * sinf(a0 + span * needle), 10, W); aDot(233, 246, 16, W);
      if (ready) { snprintf(b, sizeof(b), "%.0f", v); aText(233, 312, b, W, 4); aText(233, 356, "pictures a second", DIM); aText(233, 394, v >= 25 ? "Smooth." : v >= 18 ? "Not bad." : "Sluggish.", Y); aText(233, 424, spParts, 0x6A7C86, 1); }
      else aText(233, 330, "Counting...", W);
      break; }
  }
}
#endif
