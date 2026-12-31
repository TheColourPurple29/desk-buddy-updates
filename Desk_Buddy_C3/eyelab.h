// ============================================================================
//  eyelab.h (3.0) - the web pages Buddy serves himself. No PC, no relay.
//  Every settings group on Buddy has a phone button. It shows a code; scan it
//  with a phone on the same Wi-Fi and the same group opens there.
//    GET  /            the settings page (phone_page.h)
//    GET  /eyes        the eye lab (eyelab_page.h)
//    GET  /api/all     every setting, the sports, the news sources
//    POST /api/all     {"set":{...}} and/or {"sports":bits,"ticker":0/1} and/or {"feeds":"..."}
//    GET  /api/eyes, POST /api/eyes    the eye lab's numbers
//  They only change preferences. Wi-Fi details, installing updates and starting
//  over aren't reachable from here: those stay on Buddy's own screen.
// ============================================================================
#pragma once
#include "eyelab_page.h"
#include "phone_page.h"

void settingsInto(JsonObject d);                            // (both are further down the main sketch)
void cfgApply(JsonObject c, bool fromPhone);
void memoRoutes();                                          // memos.h

static WebServer* lab = nullptr;
static uint8_t labBits[256], labN = 0;
static char    labUrl[48] = "";
static const char* labTitle = "";
uint32_t       labOpenedAt = 0;

static void labSendPage(const uint8_t* p, size_t n) {
  lab->sendHeader("Content-Encoding", "gzip");
  lab->sendHeader("Cache-Control", "no-cache");
  lab->sendHeader("X-Frame-Options", "DENY");
  lab->send_P(200, "text/html", (const char*)p, n);
}
static void labPage() {
  if (lab->hasArg("v")) labSendPage(EYELAB_PAGE, sizeof(EYELAB_PAGE));       // a look sent from the eye lab on claude.ai
  else labSendPage(PHONE_PAGE, sizeof(PHONE_PAGE));
}
static void labEyes() { labSendPage(EYELAB_PAGE, sizeof(EYELAB_PAGE)); }

// Only Buddy's own pages may talk to him: another website open on your phone can't add this header, or use his address.
static bool labOurs(bool change) {
  String host = lab->hostHeader();
  int c = host.indexOf(':'); if (c >= 0) host = host.substring(0, c);
  if (host == WiFi.localIP().toString().c_str() && (!change || lab->header("X-Buddy") == "1")) return true;
  lab->send(403, "text/plain", "Please open this from the code on Buddy's screen.");
  return false;
}

static void labGet() {
  if (!labOurs(false)) return;
  char b[300]; int n = snprintf(b, sizeof(b), "{\"v\":[");
  for (int i = 0; i < EK_COUNT; i++) n += snprintf(b + n, sizeof(b) - n, i ? ",%u" : "%u", EL[i]);
  snprintf(b + n, sizeof(b) - n, "],\"shape\":%u,\"pupils\":%u,\"mouth\":%u,\"colour\":\"%06lx\",\"pupil\":\"%06lx\",\"look\":%u,\"board\":\"%s\",\"version\":\"%s\"}",
           ST.eyeStyle, ST.pupils, ST.mouthStyle, (unsigned long)(ST.eyeColor & 0xFFFFFF), (unsigned long)(ST.pupilColor & 0xFFFFFF), ST.look, BUDDY_S3 ? "s3" : "c3", DESK_BUDDY_VERSION);
  lab->sendHeader("Cache-Control", "no-store");
  lab->send(200, "application/json", b);
}

static bool labNum(const char* name, int top, uint8_t& out) {               // a whole number from 0 to top, or leave it alone
  if (!lab->hasArg(name)) return true;
  String s = lab->arg(name);
  if (!s.length() || s.length() > 3 || !isdigit((unsigned char)s.c_str()[0])) return false;
  int v = s.toInt();
  if (v < 0 || v > top) return false;
  out = v;
  return true;
}

// He turns to what you just changed, unless he's in the middle of something.
static void labShowOff(Page p) {
  interacted();
  if (game != G_NONE || rem || pomo != PO_IDLE) return;
  if (page != p) { careMode = CM_MENU; goPage(p, 1); }
  if (p != PG_FACE) return;
  actFinish();
  setMood(M_HAPPY, 2200);
  blinkStart = 0; nextBlink = millis() + 250;
  nextSaccade = millis() + 700;
}

static void labPost() {
  if (!labOurs(true)) return;
  uint8_t e[EK_COUNT], shape = ST.eyeStyle, pupils = ST.pupils, mouth = ST.mouthStyle;
  uint32_t colour = ST.eyeColor;
  memcpy(e, EL, sizeof(e));
  bool ok = labNum("shape", 8, shape) && labNum("pupils", 4, pupils) && labNum("mouth", 4, mouth);
  if (lab->hasArg("v")) {
    String v = lab->arg("v");
    const char* p = v.c_str(); int i = 0;
    while (i < EK_COUNT && isdigit((unsigned char)*p)) {
      long k = strtol(p, (char**)&p, 10);
      if (k > 100) break;
      e[i++] = k;
      if (*p == ',') p++;
    }
    if (i != EK_COUNT || *p) ok = false;
  }
  if (lab->hasArg("colour")) {
    String c = lab->arg("colour");
    char* end; unsigned long k = strtoul(c.c_str(), &end, 16);
    if (c.length() != 6 || *end) ok = false; else colour = k;
  }
  if (!ok) { lab->send(400, "text/plain", "Those settings didn't make sense, so nothing changed."); return; }
  memcpy(EL, e, sizeof(e)); eyesSave();
  ST.eyeStyle = shape; ST.pupils = pupils; ST.mouthStyle = mouth; ST.eyeColor = colour;
  ST.motion = 1;                                                            // (the new movement needs "Lively")
  settingsChangedHere();
  lab->send(200, "text/plain", "ok");
  Con.println("Eye lab: new look from the phone");
  labShowOff(PG_FACE);
}

// ---- everything else
static void labAll() {
  if (!labOurs(false)) return;
  JsonDocument d;
  settingsInto(d["set"].to<JsonObject>());
  for (int i = 0; i < LEAGUE_COUNT; i++) d["sports"][i] = LEAGUES[i].name;
  d["picked"] = scPicked; d["ticker"] = scTicker ? 1 : 0;
  d["feeds"] = newsFeeds;
  for (int i = 0; i < NEWS_FEEDS_MAX; i++) d["got"][i] = newsGot[i];
  { char w[24]; d["who"] = charText(w, sizeof(w)); d["today"] = FEEL_NAMES[SL.feel]; d["why"] = SL.why; lifeJson(d); }
  char b[24]; d["battery"] = batteryText(b, sizeof(b));
  d["wifi"] = wifiSsid; d["board"] = BUDDY_S3 ? "s3" : "c3"; d["relay"] = relaySeen ? 1 : 0; d["update"] = updNewVer;
  String out; serializeJson(d, out);
  lab->sendHeader("Cache-Control", "no-store");
  lab->send(200, "application/json", out);
}

static bool labColour(JsonObject s, const char* k) {                        // "#RRGGBB", or not there
  const char* v = s[k] | "";
  if (!v[0]) return true;
  if (v[0] != '#' || strlen(v) != 7) return false;
  for (int i = 1; i < 7; i++) if (!isxdigit((unsigned char)v[i])) return false;
  return true;
}
static bool labCoord(JsonObject s, const char* k, float top) {              // these go into a web address, so: digits only
  const char* v = s[k] | "";
  if (!v[0]) return true;
  if (strlen(v) > 11 || strspn(v, "-.0123456789") != strlen(v)) return false;
  return fabsf(atof(v)) <= top;
}
static bool labText(JsonObject s, const char* k, size_t top) {              // plain letters his screen can show
  const char* v = s[k] | "";
  if (strlen(v) > top) return false;
  for (; *v; v++) if (*v < 32 || *v > 126) return false;
  return true;
}

static void labAllPost() {
  if (!labOurs(true)) return;
  String body = lab->arg("plain");
  JsonDocument d;
  if (body.length() > 4000 || deserializeJson(d, body.c_str())) { lab->send(400, "text/plain", "Buddy couldn't read that, so nothing changed."); return; }
  JsonObject s = d["set"];
  if (!labColour(s, "eye") || !labColour(s, "pupilColor") || !labColour(s, "blush") || !labCoord(s, "lat", 90) || !labCoord(s, "lon", 180) ||
      !labText(s, "place", 23) || !labText(s, "tz", 47) || !labText(s, "name", 10)) {
    lab->send(400, "text/plain", "Those settings didn't make sense, so nothing changed."); return;
  }
  const char* feeds = d["feeds"] | "";
  if (feeds[0] && !newsFromPhone(feeds)) { lab->send(400, "text/plain", "That news source doesn't look right, so nothing changed."); return; }
  if (!s.isNull()) {
    uint8_t grow = ST.petGrowth;
    cfgApply(s, true);
    if (ST.petGrowth == 2 && grow != 2) P.stage = ST_ADULT;                  // levels: he's his normal grown-up self
    petDirty = true;
  }
  int picks = d["sports"] | -1, tick = d["ticker"] | -1;
  if (picks >= 0) { scPicked = (uint32_t)picks & ((1UL << LEAGUE_COUNT) - 1); prefs.putUInt("scPick", scPicked); }
  if (tick >= 0) { scTicker = tick != 0; prefs.putUChar("scTick", scTicker ? 1 : 0); }
  lab->send(200, "text/plain", "ok");
  const char* show = d["show"] | "";
  if (!strcmp(show, "face")) labShowOff(PG_FACE);
  else if (!strcmp(show, "clock") && ST.clockOn) labShowOff(PG_CLOCK);
}

void labStop() {
  if (!lab) return;
  lab->stop(); delete lab; lab = nullptr;
  labOn = false;
}

void labBrain() {                                                           // main loop
  bool want = WiFi.status() == WL_CONNECTED && !portalOn && !updPhoneUntil && !upSrv && !updating && !wifiTesting;
  if (!want) { labStop(); return; }
  if (!lab) {
    lab = new WebServer(80);
    static const char* KEEP[] = { "X-Buddy" };
    lab->collectHeaders(KEEP, 1);
    lab->on("/", HTTP_GET, labPage);
    lab->on("/eyes", HTTP_GET, labEyes);
    lab->on("/api/all", HTTP_GET, labAll);
    lab->on("/api/all", HTTP_POST, labAllPost);
    lab->on("/api/eyes", HTTP_GET, labGet);
    lab->on("/api/eyes", HTTP_POST, labPost);
#if BUDDY_S3
    memoRoutes();
#endif
    lab->onNotFound([]() { lab->send(404, "text/plain", "Not here"); });
    lab->begin();
    labOn = true;
    Con.printf("Settings page: http://%s/\n", WiFi.localIP().toString().c_str());
  }
  lab->handleClient();
  if (page == PG_CARE && careMode == CM_LAB && millis() - labOpenedAt < 180000) pageLastTouch = millis();   // time to find your phone
}

// ---- the screen with the code to scan
void labUiOpen(const char* path, const char* title) {
  labN = 0; labUrl[0] = 0; labTitle = title;
  if (WiFi.status() == WL_CONNECTED) {
    snprintf(labUrl, sizeof(labUrl), "http://%s/%s", WiFi.localIP().toString().c_str(), path);
    qrg::make(labUrl, labBits, &labN);
  }
  careMode = CM_LAB; labOpenedAt = millis();
  blTarget = max<int>(BRIGHTNESS, 200);                                     // a bright screen scans better
}
void labUiClose() { careMode = CM_SETTINGS; blTarget = BRIGHTNESS; }

void drawLabUI(float X, float t) {
  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(COL_GOLD); spr.drawString(labTitle, X, 22, 2);
  if (!labN) {
    spr.setTextColor(COL_TEXT); spr.drawString("Needs Wi-Fi first", X, 112, 2);
    spr.setTextColor(COL_DIM);  spr.drawString("tap to go back", X, 140, 1);
    return;
  }
  int px = 145 / (labN + 4), side = px * (labN + 4), x0 = (int)X - side / 2, y0 = 108 - side / 2;
  spr.fillRect(x0, y0, side, side, TFT_WHITE);
  for (int r = 0; r < labN; r++)
    for (int c = 0; c < labN; c++) {
      int k = r * labN + c;
      if (labBits[k >> 3] & (0x80 >> (k & 7))) spr.fillRect(x0 + (c + 2) * px, y0 + (r + 2) * px, px, px, TFT_BLACK);
    }
  char ip[20]; strlcpy(ip, labUrl + 7, sizeof(ip)); char* sl = strchr(ip, '/'); if (sl) *sl = 0;
  spr.setTextColor(COL_EYE); spr.drawString(ip, X, y0 + side + 13, 2);
  spr.setTextColor(COL_DIM); spr.drawString("same Wi-Fi as me", X, y0 + side + 30, 2);
}
