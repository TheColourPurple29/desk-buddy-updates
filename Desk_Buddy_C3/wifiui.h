// ============================================================================
//  wifiui.h - set up and change Wi-Fi on the buddy's own screen.
//    Care page > Settings > Wi-Fi (or tap the "Set up my Wi-Fi" card).
//    * See what he's connected to (network, signal, address)
//    * Look for networks, pick one, type the password on a big two-tap keyboard
//    * Reconnect, forget the network, or start the phone setup network instead
//  Included from Desk_Buddy_C3.ino.
// ============================================================================
#pragma once

enum WfState : uint8_t { WF_MAIN, WF_SCAN, WF_LIST, WF_KEYS, WF_CONNECT, WF_DONE, WF_FAIL };
uint8_t  wfState = WF_MAIN, wfIdx = 0, wfMainIdx = 0;
bool     wfActive = false;

struct WfNet { char ssid[33]; int8_t rssi; bool lock; };
#define WF_MAX 16
WfNet    wfNets[WF_MAX];
uint8_t  wfCount = 0;

char     wfSsid[33] = "", wfPass[65] = "";
bool     wfTypingSsid = false;                 // the keyboard is for a hidden network's name, not the password
uint32_t wfAt = 0;
char     wfMsg[48] = "";
char     wfPrevSsid[33] = "", wfPrevPass[65] = "";

// keyboard
uint8_t  kbMode = 0;                           // 0 abc, 1 ABC, 2 123, 3 symbols
int8_t   kbGroup = -1;                         // the key that's been opened up (-1 = none)
bool     kbHide = false;
static const char* const KB_GROUPS[4][9] = {
  { "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz", " -_." },
  { "ABC", "DEF", "GHI", "JKL", "MNO", "PQRS", "TUV", "WXYZ", " -_." },
  { "123", "456", "789", "0.,", "@#$", "!?&", "%*+", "()/", "=:;" },
  { "'\"`", "<>^", "[]{}", "\\|~", "!?.", "@#$", "%&*", "+-=", "_/:" },
};
static const char* KB_MODE_NAMES[4] = { "abc", "ABC", "123", "#+=" };

bool wifiUiBusy() { return wfActive && (wfState == WF_KEYS || wfState == WF_CONNECT || wfState == WF_SCAN); }

// ------------------------------------------------------------- actions ------
void wfStartScan() {
  wfState = WF_SCAN; wfAt = millis(); wfCount = 0; wfIdx = 0;
  if (WiFi.getMode() == WIFI_OFF) WiFi.mode(WIFI_STA);
  WiFi.scanDelete();
  WiFi.scanNetworks(true, false);                       // in the background, so he keeps moving
  Con.println("Wi-Fi: looking for networks...");
}

void wifiUiOpen(bool scanNow) {
  wfActive = true; careMode = CM_WIFI;
  if (page != PG_CARE) goPage(PG_CARE, -1);
  if (scanNow) wfStartScan(); else { wfState = WF_MAIN; wfMainIdx = 0; }
}

void wfClose() { wfActive = false; careMode = CM_SETTINGS; wfState = WF_MAIN; }

void wfCollectScan() {
  int n = WiFi.scanComplete();
  if (n == WIFI_SCAN_RUNNING) return;
  wfCount = 0;
  for (int i = 0; i < n && wfCount < WF_MAX; i++) {
    String s = WiFi.SSID(i);
    if (!s.length()) continue;
    bool dup = false;
    for (int k = 0; k < wfCount; k++) if (s == wfNets[k].ssid) { dup = true; if (WiFi.RSSI(i) > wfNets[k].rssi) wfNets[k].rssi = WiFi.RSSI(i); }
    if (dup) continue;
    strlcpy(wfNets[wfCount].ssid, s.c_str(), sizeof(wfNets[0].ssid));
    wfNets[wfCount].rssi = (int8_t)constrain(WiFi.RSSI(i), -127, 0);
    wfNets[wfCount].lock = WiFi.encryptionType(i) != WIFI_AUTH_OPEN;
    wfCount++;
  }
  for (int a = 0; a < wfCount; a++) for (int b = a + 1; b < wfCount; b++)          // strongest first
    if (wfNets[b].rssi > wfNets[a].rssi) { WfNet t = wfNets[a]; wfNets[a] = wfNets[b]; wfNets[b] = t; }
  WiFi.scanDelete();
  if (n < 0) wfCount = 0;
  wfIdx = 0;
  for (int k = 0; k < wfCount; k++) if (!strcmp(wfNets[k].ssid, wifiSsid)) { wfIdx = k; break; }   // start on the current one
  wfState = WF_LIST;
  Con.printf("Wi-Fi: found %u networks\n", wfCount);
}

void wfOpenKeyboard(bool forSsid) {
  wfTypingSsid = forSsid;
  if (forSsid) wfSsid[0] = 0; else wfPass[0] = 0;
  kbMode = 0; kbGroup = -1;
  wfState = WF_KEYS;
}

void wfConnect() {
  strlcpy(wfPrevSsid, wifiSsid, sizeof(wfPrevSsid)); strlcpy(wfPrevPass, wifiPass, sizeof(wfPrevPass));
  if (portalOn) portalStop();
  wifiTesting = true;
  WiFi.disconnect(false, false);
  delay(50);
  WiFi.mode(WIFI_STA);
  WiFi.begin(wfSsid, wfPass);
  wfState = WF_CONNECT; wfAt = millis();
  Con.printf("Wi-Fi: trying %s...\n", wfSsid);
}

void wfPick(uint8_t i) {
  if (i >= wfCount) { wfOpenKeyboard(true); return; }        // "Other": type the network's name first
  strlcpy(wfSsid, wfNets[i].ssid, sizeof(wfSsid));
  if (!wfNets[i].lock) { wfPass[0] = 0; wfConnect(); }       // an open network: no password
  else if (!strcmp(wfSsid, wifiSsid) && wifiPass[0]) { strlcpy(wfPass, wifiPass, sizeof(wfPass)); wfConnect(); }   // already saved
  else wfOpenKeyboard(false);
}

void wfBackToOld() {                                         // that didn't work: go back to the network he had
  if (wfPrevSsid[0]) { WiFi.disconnect(false, false); WiFi.begin(wfPrevSsid, wfPrevPass); wifiStartMs = millis(); }
}

void wifiUiBrain(uint32_t now) {
  if (!wfActive) return;
  if (wfState == WF_SCAN && now - wfAt > 300) wfCollectScan();
  if (wfState == WF_CONNECT) {
    wl_status_t st = WiFi.status();
    if (st == WL_CONNECTED) {
      prefs.putString("ssid", wfSsid); prefs.putString("pass", wfPass);
      strlcpy(wifiSsid, wfSsid, sizeof(wifiSsid)); strlcpy(wifiPass, wfPass, sizeof(wifiPass));
      wifiWanted = true; wifiEverOk = true; wifiTesting = false; wifiStartMs = now; wifiRetryAt = 0;
      portalHideUntil = 0;
      wfState = WF_DONE; wfAt = now;
      setMood(M_EXCITED, 2500);
      for (int i = 0; i < 8; i++) spawn(P_SPARK, frand(40, 200), frand(40, 140), 0, -10, 0.8f, frand(4, 8));
      Con.printf("Wi-Fi: connected to %s (%s) - saved\n", wfSsid, WiFi.localIP().toString().c_str());
    } else if (now - wfAt > 20000 || st == WL_CONNECT_FAILED || (st == WL_NO_SSID_AVAIL && now - wfAt > 8000)) {
      strlcpy(wfMsg, st == WL_NO_SSID_AVAIL ? "Can't find that network" :
                     (st == WL_CONNECT_FAILED ? "Wrong password?" : "It didn't answer"), sizeof(wfMsg));
      wifiTesting = false;
      wfBackToOld();
      wfState = WF_FAIL; wfAt = now;
      setMood(M_SAD, 2000);
      Con.printf("Wi-Fi: couldn't join %s (%s)\n", wfSsid, wfMsg);
    }
  }
}

// --------------------------------------------------------------- input ------
// The main Wi-Fi menu.
enum WfMainItem : uint8_t { WM_CHOOSE, WM_RECONNECT, WM_FORGET, WM_PHONE, WM_BACK, WM_COUNT };
static const char* WM_LABELS[WM_COUNT] = { "Choose a network", "Reconnect", "Forget this network", "Set up from my phone", "Back" };

// keyboard key geometry (x, y = top-left)
void kbKeyRect(int k, float X, int& x, int& y, int& w, int& h) {
  w = 50; h = 38;
  x = (int)(X - 80 + (k % 3) * 55); y = 62 + (k / 3) * 42;
}
void kbCtrlRect(int k, float X, int& x, int& y, int& w, int& h) {      // 0 mode, 1 delete, 2 done
  w = 38; h = 26;
  x = (int)(X - 61 + k * 42); y = 190;
}

void kbAdd(char c) {
  char* buf = wfTypingSsid ? wfSsid : wfPass;
  size_t cap = wfTypingSsid ? sizeof(wfSsid) : sizeof(wfPass);
  size_t l = strlen(buf);
  if (l + 1 < cap) { buf[l] = c; buf[l + 1] = 0; }
  if (kbMode == 1) kbMode = 0;                                         // capitals: one letter, like a phone
}

void kbDone() {
  if (wfTypingSsid) {
    if (!wfSsid[0]) return;
    wfOpenKeyboard(false);                                             // now the password (leave it empty for an open network)
  } else wfConnect();
}

void kbTap(int16_t x, int16_t y) {
  float X = 120;
  int kx, ky, kw, kh;
  if (kbGroup >= 0) {                                                  // a key is open: pick one of its characters
    const char* g = KB_GROUPS[kbMode][kbGroup];
    int n = strlen(g);
    for (int i = 0; i < n; i++) {
      float cx = X + (i - (n - 1) / 2.0f) * 50, cy = 124;
      if (fabsf(x - cx) < 25 && fabsf(y - cy) < 34) { kbAdd(g[i]); kbGroup = -1; return; }
    }
    kbGroup = -1;                                                      // tapped elsewhere: close it
    return;
  }
  for (int k = 0; k < 3; k++) {
    kbCtrlRect(k, X, kx, ky, kw, kh);
    if (x >= kx - 2 && x < kx + kw + 2 && y >= ky - 4 && y < ky + kh + 8) {
      if (k == 0) kbMode = (kbMode + 1) % 4;
      else if (k == 1) { char* buf = wfTypingSsid ? wfSsid : wfPass; size_t l = strlen(buf); if (l) buf[l - 1] = 0; }
      else kbDone();
      return;
    }
  }
  if (y < 58) { kbHide = !kbHide; return; }                            // tap the text to show/hide the password
  for (int k = 0; k < 9; k++) {
    kbKeyRect(k, X, kx, ky, kw, kh);
    if (x >= kx - 2 && x < kx + kw + 2 && y >= ky - 2 && y < ky + kh + 2) { kbGroup = k; return; }
  }
}

void wifiTap(int16_t x, int16_t y) {
  int z = x < 80 ? 0 : (x > 160 ? 2 : 1);
  switch (wfState) {
    case WF_MAIN:
      if (z == 0) wfMainIdx = (wfMainIdx + WM_COUNT - 1) % WM_COUNT;
      else if (z == 2) wfMainIdx = (wfMainIdx + 1) % WM_COUNT;
      else switch (wfMainIdx) {
        case WM_CHOOSE:    wfStartScan(); break;
        case WM_RECONNECT:
          if (wifiSsid[0]) { strlcpy(wfSsid, wifiSsid, sizeof(wfSsid)); strlcpy(wfPass, wifiPass, sizeof(wfPass)); wfConnect(); }
          break;
        case WM_FORGET:
          prefs.remove("ssid"); prefs.remove("pass");
          wifiSsid[0] = 0; wifiPass[0] = 0; wifiWanted = false; wifiEverOk = false;
          WiFi.disconnect(true, true);
          strlcpy(wfMsg, "Forgotten. Choose a network?", sizeof(wfMsg));
          wfMainIdx = WM_CHOOSE;
          Con.println("Wi-Fi: network forgotten");
          break;
        case WM_PHONE:     portalStart(false); wfClose(); goPage(PG_FACE, 1); break;
        default:           wfClose(); break;
      }
      break;
    case WF_LIST:
      if (z == 0) wfIdx = (wfIdx + wfCount) % (wfCount + 1);
      else if (z == 2) wfIdx = (wfIdx + 1) % (wfCount + 1);
      else wfPick(wfIdx);
      break;
    case WF_KEYS:    kbTap(x, y); break;
    case WF_DONE:    wfClose(); goPage(PG_FACE, 1); break;
    case WF_FAIL:
      if (z == 1) { if (wfPass[0] || wfTypingSsid) wfOpenKeyboard(false); else wfStartScan(); }   // try the password again
      else wfState = WF_LIST;
      break;
    default: break;
  }
}

void wifiLong() {                                                      // hold = back a step
  switch (wfState) {
    case WF_KEYS:  wfState = wfCount ? WF_LIST : WF_MAIN; break;
    case WF_LIST: case WF_FAIL: case WF_SCAN: wfState = WF_MAIN; break;
    case WF_CONNECT: break;                                            // let it finish
    default: wfClose(); break;
  }
}

// ------------------------------------------------------------- drawing ------
void drawBars(float x, float y, int8_t rssi, uint16_t c) {
  int lv = rssi > -55 ? 4 : rssi > -65 ? 3 : rssi > -75 ? 2 : rssi > -85 ? 1 : 0;
  for (int i = 0; i < 4; i++) {
    int h = 4 + i * 4;
    spr.fillRect(x + i * 6, y - h, 4, h, i < lv ? c : RGB565(0x2A3640));
  }
}

void drawLock(float x, float y, uint16_t c) {
  spr.drawRoundRect(x - 3, y - 9, 6, 7, 3, c);
  spr.fillRoundRect(x - 5, y - 4, 10, 8, 2, c);
}

void drawWifiUI(float X, float t) {
  char b[64];
  spr.setTextDatum(MC_DATUM);
  switch (wfState) {
    case WF_MAIN: {
      spr.setTextColor(COL_GOLD); spr.drawString("Wi-Fi", X, 30, 2);
      bool up = WiFi.status() == WL_CONNECTED;
      if (up) {
        spr.setTextColor(COL_LEAF); spr.drawString("Connected to", X, 54, 1);
        spr.setTextColor(COL_TEXT); spr.drawString(WiFi.SSID().c_str(), X, 72, spr.textWidth(WiFi.SSID().c_str(), 4) < 180 ? 4 : 2);
        drawBars(X - 12, 100, WiFi.RSSI(), COL_EYE);
        spr.setTextColor(COL_DIM); spr.drawString(WiFi.localIP().toString().c_str(), X, 112, 1);
      } else {
        spr.setTextColor(COL_TOMATO); spr.drawString(wifiSsid[0] ? "Not connected" : "No network yet", X, 62, 2);
        if (wifiSsid[0]) { spr.setTextColor(COL_DIM); snprintf(b, sizeof(b), "(saved: %s)", wifiSsid); spr.drawString(b, X, 84, 1); }
        if (portalOn) { spr.setTextColor(COL_GOLD); spr.drawString("Phone setup is on", X, 104, 1); }
      }
      if (wfMsg[0]) { spr.setTextColor(COL_GOLD); spr.drawString(wfMsg, X, 128, 1); }
      spr.fillTriangle(X - 98, 140, X - 98, 164, X - 110, 152, COL_DIM);
      spr.fillTriangle(X + 98, 140, X + 98, 164, X + 110, 152, COL_DIM);
      spr.setTextColor(COL_TEXT); spr.drawString(WM_LABELS[wfMainIdx], X, 152, 2);
      spr.setTextColor(COL_DIM); spr.drawString("tap the middle to choose", X, 178, 1);
      spr.drawString("hold to go back", X, 194, 1);
      break;
    }
    case WF_SCAN:
      spr.setTextColor(COL_TEXT); spr.drawString("Looking for networks", X, 104, 2);
      for (int i = 0; i < 3; i++) {
        float a = t * 4 + i * 2.1f;
        spr.fillSmoothCircle(X + cosf(a) * 16, 140 + sinf(a) * 16, 3 + i, COL_EYE, COL_BG);
      }
      break;
    case WF_LIST: {
      snprintf(b, sizeof(b), "%d / %d", wfIdx + 1, wfCount + 1);
      spr.setTextColor(COL_DIM); spr.drawString(b, X, 34, 1);
      spr.fillTriangle(X - 98, 100, X - 98, 124, X - 110, 112, COL_DIM);
      spr.fillTriangle(X + 98, 100, X + 98, 124, X + 110, 112, COL_DIM);
      if (wfIdx < wfCount) {
        const WfNet& n = wfNets[wfIdx];
        bool cur = !strcmp(n.ssid, wifiSsid) && WiFi.status() == WL_CONNECTED;
        drawBars(X - 12, 72, n.rssi, cur ? COL_LEAF : COL_EYE);
        if (n.lock) drawLock(X + 22, 68, COL_DIM);
        spr.setTextColor(COL_TEXT);
        spr.drawString(n.ssid, X, 106, spr.textWidth(n.ssid, 4) < 170 ? 4 : 2);
        spr.setTextColor(cur ? COL_LEAF : COL_DIM);
        spr.drawString(cur ? "connected now" : (n.lock ? "needs a password" : "open network"), X, 134, 1);
      } else {
        spr.setTextColor(COL_TEXT); spr.drawString("Other network", X, 106, 2);
        spr.setTextColor(COL_DIM); spr.drawString("type its name (hidden networks)", X, 130, 1);
      }
      spr.setTextColor(COL_DIM);
      spr.drawString(wfCount ? "left/right to look, middle to pick" : "nothing found - try Other", X, 168, 1);
      spr.drawString("hold to go back", X, 184, 1);
      break;
    }
    case WF_KEYS: {
      const char* buf = wfTypingSsid ? wfSsid : wfPass;
      // the text so far (last ~16 characters), with a blinking cursor
      size_t l = strlen(buf);
      const char* tail = l > 16 ? buf + l - 16 : buf;
      char shown[20]; strlcpy(shown, tail, sizeof(shown));
      if (kbHide && !wfTypingSsid) for (size_t i = 0; shown[i]; i++) shown[i] = (i + 1 == strlen(shown)) ? shown[i] : '*';
      spr.fillSmoothRoundRect(X - 70, 26, 140, 28, 8, RGB565(0x1E2A33), COL_BG);
      spr.setTextColor(COL_TEXT);
      snprintf(b, sizeof(b), "%s%s", shown, ((int)(t * 2)) % 2 ? "_" : " ");
      spr.drawString(b, X, 40, 2);
      spr.setTextColor(COL_DIM);
      if (!l) spr.drawString(wfTypingSsid ? "network name" : "password", X, 40, 2);
      if (kbGroup >= 0) {                                              // the open key: its characters, big
        const char* g = KB_GROUPS[kbMode][kbGroup];
        int n = strlen(g);
        for (int i = 0; i < n; i++) {
          float cx = X + (i - (n - 1) / 2.0f) * 50;
          spr.fillSmoothRoundRect(cx - 22, 92, 44, 64, 10, RGB565(0x00838F), COL_BG);
          char s[4] = { g[i], 0 };
          spr.setTextColor(COL_TEXT);
          spr.drawString(g[i] == ' ' ? "spc" : s, cx, 124, g[i] == ' ' ? 2 : 4);
        }
        spr.setTextColor(COL_DIM); spr.drawString("tap a letter (or anywhere to close)", X, 176, 1);
        break;
      }
      int kx, ky, kw, kh;
      for (int k = 0; k < 9; k++) {
        kbKeyRect(k, X, kx, ky, kw, kh);
        spr.fillSmoothRoundRect(kx, ky, kw, kh, 8, RGB565(0x24323C), COL_BG);
        const char* g = KB_GROUPS[kbMode][k];
        spr.setTextColor(COL_TEXT);
        spr.drawString(g[0] == ' ' ? "_ - ." : g, kx + kw / 2, ky + kh / 2 + 1, 2);
      }
      for (int k = 0; k < 3; k++) {
        kbCtrlRect(k, X, kx, ky, kw, kh);
        uint16_t c = k == 2 ? COL_LEAF : RGB565(0x3A4A56);
        spr.fillSmoothRoundRect(kx, ky, kw, kh, 8, c, COL_BG);
        spr.setTextColor(k == 2 ? COL_BG : COL_TEXT);
        spr.drawString(k == 0 ? KB_MODE_NAMES[(kbMode + 1) % 4] : (k == 1 ? "del" : (wfTypingSsid ? "next" : "join")), kx + kw / 2, ky + kh / 2 + 1, 2);
      }
      break;
    }
    case WF_CONNECT:
      spr.setTextColor(COL_TEXT); spr.drawString("Joining", X, 92, 2);
      spr.setTextColor(COL_EYE); spr.drawString(wfSsid, X, 116, spr.textWidth(wfSsid, 4) < 180 ? 4 : 2);
      for (int i = 0; i < 3; i++) {
        float a = t * 4 + i * 2.1f;
        spr.fillSmoothCircle(X + cosf(a) * 14, 156 + sinf(a) * 14, 3 + i, COL_EYE, COL_BG);
      }
      break;
    case WF_DONE:
      spr.fillSmoothCircle(X, 84, 22, COL_LEAF, COL_BG);
      spr.drawWideLine(X - 10, 84, X - 3, 92, 4, COL_BG, COL_LEAF);
      spr.drawWideLine(X - 3, 92, X + 11, 76, 4, COL_BG, COL_LEAF);
      spr.setTextColor(COL_TEXT); spr.drawString("Connected!", X, 128, 4);
      spr.setTextColor(COL_DIM); spr.drawString(WiFi.localIP().toString().c_str(), X, 154, 1);
      spr.drawString("tap to finish", X, 176, 1);
      break;
    case WF_FAIL:
      spr.setTextColor(COL_TOMATO); spr.drawString(wfMsg, X, 88, 2);
      spr.setTextColor(COL_DIM); spr.drawString(wfSsid, X, 110, 2);
      spr.drawString(wfPrevSsid[0] ? "(still using your old network)" : "", X, 130, 1);
      spr.setTextColor(COL_TEXT);
      spr.drawString("middle: try the password again", X, 160, 1);
      spr.drawString("sides: back to the list", X, 176, 1);
      break;
  }
}
