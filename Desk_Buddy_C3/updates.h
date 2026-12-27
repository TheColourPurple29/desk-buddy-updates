// ============================================================================
//  updates.h (2.7) - updates that work on any Wi-Fi, no PC needed.
//
//  1. From GitHub: Buddy looks at buddy.json in your updates repository every
//     6 hours. If it names a newer version for this board, he downloads the
//     .bin from the same place and installs it (when he's idle, or straight away
//     if you pressed "Check now").
//  2. From your phone: Settings > Updates > "Upload from phone" opens a page on
//     Buddy himself for 10 minutes. Open the address he shows (phone or laptop on
//     the same Wi-Fi as him), pick the .bin and upload.
//  The relay's Install button still works too.
//  Included from Desk_Buddy_C3.ino.
// ============================================================================
#pragma once
#include <Update.h>

#define UPD_BOARD        BOARD_ID                // the update note must say this, so a file for another board is never installed
#define UPD_EVERY_HOURS  6
#define UPD_PHONE_MIN    10                      // the upload page stays open this long

// ---- state
char     updBase[160] = "";                      // ".../main/" - where buddy.json and the .bin live
bool     updAuto = true;
char     updStatus[48] = "Not checked yet";
char     updNewVer[16] = "";                     // a newer version found on GitHub
char     updNewFile[200] = "";
char     updFailedVer[16] = "";                  // gave up on this one (until you press Check now)
uint32_t updCheckedAt = 0;
volatile bool updCheckReq = false, updInstallNow = false;
volatile bool updIdleOk = false;                 // set by the main loop: nothing going on, fine to install
volatile uint32_t updPhoneUntil = 0;             // upload page open until (millis)
volatile uint8_t  updPhonePct = 0;

enum UpdItem : uint8_t { UI_CHECK, UI_AUTO, UI_PHONE, UI_BACK, UI_COUNT };
static const char* UPD_LABELS[UI_COUNT] = { "Check now", "Auto updates", "Upload from phone", "Back" };
uint8_t  updIdx = 0;
bool     updPhoneScreen = false;

// ---- helpers
// "2.10" > "2.9", "2.6.1" > "2.6"
int verCompare(const char* a, const char* b) {
  while (*a || *b) {
    long x = strtol(a, (char**)&a, 10), y = strtol(b, (char**)&b, 10);
    if (x != y) return x > y ? 1 : -1;
    if (*a == '.') a++;
    if (*b == '.') b++;
    if (!isdigit((unsigned char)*a) && !isdigit((unsigned char)*b)) break;
  }
  return 0;
}

void updLoad() {
  String b = prefs.getString("ubase", "");
  strlcpy(updBase, b.length() ? b.c_str() : UPDATE_BASE, sizeof(updBase));
  updAuto = prefs.getUChar("uauto", 1) != 0;
}

void updSetBase(const char* s) {
  char b[160]; strlcpy(b, s, sizeof(b));
  size_t n = strlen(b);
  if (n && b[n - 1] != '/' && n < sizeof(b) - 1) { b[n] = '/'; b[n + 1] = 0; }
  strlcpy(updBase, b, sizeof(updBase));
  prefs.putString("ubase", updBase);
  updNewVer[0] = 0; updFailedVer[0] = 0;
  strlcpy(updStatus, updBase[0] ? "Not checked yet" : "Not set up", sizeof(updStatus));
}

static void updTimeStamp(char* out, size_t n) {
  struct tm tmv;
  if (getLocalTime(&tmv, 10)) strftime(out, n, "%H:%M", &tmv); else strlcpy(out, "just now", n);
}

// ---- GitHub (runs on netTask)
void updCheck(bool manual) {
  if (!updBase[0]) { strlcpy(updStatus, "Not set up - see the README", sizeof(updStatus)); return; }
  if (!netRoom("Updates")) { netRoomDone(); strlcpy(updStatus, "Low memory - will try again", sizeof(updStatus)); return; }
  if (manual) updFailedVer[0] = 0;
  strlcpy(updStatus, "Checking...", sizeof(updStatus));
  char url[200]; snprintf(url, sizeof(url), "%s" BOARD_NOTE, updBase);
  WiFiClientSecure sec; sec.setInsecure(); sec.setTimeout(12);
  HTTPClient http;
  http.setTimeout(12000);
  http.setUserAgent("Mozilla/5.0 (DeskBuddy/" DESK_BUDDY_VERSION ")");
  if (!http.begin(sec, url)) { strlcpy(updStatus, "Bad update address", sizeof(updStatus)); return; }
  int code = http.GET();
  updCheckedAt = millis();
  if (code != 200) {
    snprintf(updStatus, sizeof(updStatus), code == 404 ? BOARD_NOTE " not found (404)" : "Can't reach GitHub (%d)", code);
    Con.printf("Updates: %s -> %d\n", url, code);
    http.end();
    return;
  }
  String body = http.getString();
  http.end();
  JsonDocument doc;
  if (deserializeJson(doc, body.c_str())) { strlcpy(updStatus, BOARD_NOTE " isn't valid", sizeof(updStatus)); return; }
  const char* board = doc["board"] | "";
  const char* ver = doc["version"] | "";
  const char* file = doc["file"] | BOARD_BIN;
  if (strcmp(board, UPD_BOARD)) { strlcpy(updStatus, BOARD_NOTE ": wrong board", sizeof(updStatus)); return; }
  char t[12]; updTimeStamp(t, sizeof(t));
  if (!ver[0] || verCompare(ver, DESK_BUDDY_VERSION) <= 0) {
    updNewVer[0] = 0;
    snprintf(updStatus, sizeof(updStatus), "Up to date (checked %s)", t);
    Con.printf("Updates: up to date (GitHub has %s)\n", ver[0] ? ver : "?");
    return;
  }
  strlcpy(updNewVer, ver, sizeof(updNewVer));
  if (!strncmp(file, "http", 4)) strlcpy(updNewFile, file, sizeof(updNewFile));
  else snprintf(updNewFile, sizeof(updNewFile), "%s%s", updBase, file);
  if (!strcmp(updFailedVer, updNewVer)) { snprintf(updStatus, sizeof(updStatus), "%s failed - press Check now", ver); return; }
  snprintf(updStatus, sizeof(updStatus), manual ? "Installing %s..." : "%s found - installs when I'm idle", ver);
  Con.printf("Updates: %s is on GitHub (I'm on %s)\n", ver, DESK_BUDDY_VERSION);
  if (manual) updInstallNow = true;
}

void installFrom(const char* url, const char* ver, bool viaRelay);   // (in the .ino)

void updBrain() {                                       // netTask, every pass while Wi-Fi is up
  static uint32_t nextCheck = 180000;                   // first look 3 minutes after starting
  if (updating) return;
  if (updCheckReq) { updCheckReq = false; updCheck(true); netRoomDone(); nextCheck = millis() + UPD_EVERY_HOURS * 3600000UL; }
  else if (updAuto && updBase[0] && (int32_t)(millis() - nextCheck) >= 0) {
    nextCheck = millis() + UPD_EVERY_HOURS * 3600000UL;
    updCheck(false);
    netRoomDone();
  }
  if (updNewVer[0] && strcmp(updFailedVer, updNewVer) && (updInstallNow || (updAuto && updIdleOk))) {
    updInstallNow = false;
    installFrom(updNewFile, updNewVer, false);          // restarts him if it works
    strlcpy(updFailedVer, updNewVer, sizeof(updFailedVer));
    snprintf(updStatus, sizeof(updStatus), "%s didn't install (%s)", updNewVer, fwStatus);
  }
}

// ---- upload from phone (runs on netTask)
static WebServer* upSrv = nullptr;
volatile bool labOn = false;                      // the eye lab page is being served (eyelab.h)
static bool upOk = false, upStarted = false;
static char upErr[64] = "";

static const char UP_PAGE[] PROGMEM = R"HTML(<!doctype html><html><head><meta name=viewport content="width=device-width,initial-scale=1">
<title>Update Buddy</title><style>body{font-family:system-ui,sans-serif;background:#0b1218;color:#e8f1f5;max-width:460px;margin:auto;padding:24px}
h1{font-size:1.4em}.c{background:#16222b;border-radius:14px;padding:18px}input,button{font-size:1em;margin:10px 0;width:100%}
button{background:#00b8d4;color:#001;border:0;border-radius:10px;padding:12px}progress{width:100%;height:18px}small{color:#8aa0ad}</style></head>
<body><h1>Update %NAME%</h1><div class=c><p>He's on version <b>%VER%</b>.</p>
<p>Pick <b>Desk_Buddy_C3.ino.bin</b> (in Arduino: Sketch &gt; Export Compiled Binary, then the build folder). Not the "merged" one.</p>
<input type=file id=f accept=".bin"><button onclick="go()">Upload</button><progress id=p max=100 value=0 hidden></progress><p id=m></p>
<small>This page closes by itself %MIN% minutes after you opened it on the buddy.</small></div>
<script>function go(){var f=document.getElementById('f').files[0],m=document.getElementById('m'),p=document.getElementById('p');
if(!f){m.textContent='Pick the .bin file first.';return}var x=new XMLHttpRequest(),d=new FormData();d.append('fw',f,f.name);
x.upload.onprogress=function(e){if(e.lengthComputable){p.hidden=false;p.value=e.loaded*100/e.total}};
x.onload=function(){m.textContent=x.responseText};x.onerror=function(){m.textContent='The upload stopped. Try again.'};
m.textContent='Sending... keep this page open.';x.open('POST','/update');x.send(d)}</script></body></html>)HTML";

static void upPage() {
  String s = FPSTR(UP_PAGE);
  s.replace("%NAME%", buddyName);
  s.replace("%VER%", DESK_BUDDY_VERSION);
  s.replace("%MIN%", String(UPD_PHONE_MIN));
  upSrv->send(200, "text/html", s);
}

static void upChunk() {
  HTTPUpload& u = upSrv->upload();
  if (u.status == UPLOAD_FILE_START) {
    upOk = false; upStarted = true; upErr[0] = 0; updPhonePct = 0;
    String fn = u.filename; fn.toLowerCase();
    if (!fn.endsWith(".bin")) { strlcpy(upErr, "That isn't a .bin file.", sizeof(upErr)); upStarted = false; return; }
    if (fn.indexOf("merged") >= 0) { strlcpy(upErr, "That's the merged file - pick the other .bin.", sizeof(upErr)); upStarted = false; return; }
    updating = true;
    vTaskDelay(pdMS_TO_TICKS(400));                     // let the main loop finish its frame
    setBacklight(BRIGHTNESS);
    fwScreen("Updating...", "from your phone", COL_DIM);
    Con.printf("Update: from phone (%s)\n", u.filename.c_str());
    if (!Update.begin(UPDATE_SIZE_UNKNOWN)) { strlcpy(upErr, "No room for the update.", sizeof(upErr)); upStarted = false; return; }
  } else if (u.status == UPLOAD_FILE_WRITE && upStarted) {
    if (u.totalSize == 0 && u.currentSize >= 16) {      // first piece: is this really for this board?
      uint16_t chip = u.buf[12] | (u.buf[13] << 8);
      if (u.buf[0] != 0xE9 || chip != BOARD_CHIP) {     // 0xE9 = an ESP32 program, then the chip it was made for
        Update.abort(); upStarted = false;
        strlcpy(upErr, u.buf[0] != 0xE9 ? "That isn't a Buddy program file." : "That file is for a different board.", sizeof(upErr));
        return;
      }
    }
    if (Update.write(u.buf, u.currentSize) != u.currentSize) { Update.abort(); upStarted = false; strlcpy(upErr, "Writing failed.", sizeof(upErr)); return; }
    size_t total = upSrv->clientContentLength();
    if (total) fwProgress(u.totalSize + u.currentSize, (int)total);
  } else if (u.status == UPLOAD_FILE_END && upStarted) {
    upOk = Update.end(true);
    if (!upOk) snprintf(upErr, sizeof(upErr), "Check failed (%s).", Update.errorString());
    upStarted = false;
  } else if (u.status == UPLOAD_FILE_ABORTED) {
    if (upStarted) Update.abort();
    upStarted = false;
    strlcpy(upErr, "The upload stopped.", sizeof(upErr));
  }
}

static void upDone() {
  if (upOk) {
    upSrv->send(200, "text/plain", "Done! Buddy is restarting with the new version.");
    fwScreen("Updated!", "restarting...", COL_LEAF);
    vTaskDelay(pdMS_TO_TICKS(1500));
    ESP.restart();
  }
  upSrv->send(200, "text/plain", String("Not installed: ") + (upErr[0] ? upErr : "something went wrong.") + " He's still on " DESK_BUDDY_VERSION ".");
  Con.printf("Update from phone failed: %s\n", upErr);
  if (updating) {
    fwScreen("Update failed", upErr[0] ? "see your phone" : "try again", COL_TOMATO);
    vTaskDelay(pdMS_TO_TICKS(4000));
    updating = false;
  }
}

// Returns true while the upload page is open (netTask then skips its slow jobs so the page answers quickly).
bool updPhoneBrain() {
  bool want = updPhoneUntil && (int32_t)(updPhoneUntil - millis()) > 0 && !portalOn;
  if (want && !upSrv && labOn) return true;                 // the eye lab page is closing first (main loop)
  if (want && !upSrv) {
    upSrv = new WebServer(80);
    upSrv->on("/", HTTP_GET, upPage);
    upSrv->on("/update", HTTP_POST, upDone, upChunk);
    upSrv->onNotFound(upPage);
    upSrv->begin();
    Con.printf("Updates: upload page open at http://%s/\n", WiFi.localIP().toString().c_str());
  } else if (!want && upSrv) {
    upSrv->stop(); delete upSrv; upSrv = nullptr;
    updPhoneUntil = 0;
    Con.println("Updates: upload page closed");
  }
  if (upSrv) upSrv->handleClient();
  return upSrv != nullptr;
}

// ---- the screen (Care > hold > Settings > Updates)
void updUiOpen() { careMode = CM_UPDATES; updIdx = 0; updPhoneScreen = updPhoneUntil != 0; }

void updOpenPhone() {
  if (WiFi.status() != WL_CONNECTED) { strlcpy(updStatus, "Needs Wi-Fi first", sizeof(updStatus)); return; }
  updPhoneUntil = millis() + UPD_PHONE_MIN * 60000UL;
  if (!updPhoneUntil) updPhoneUntil = 1;
  updPhoneScreen = true;
}

void updTap(int16_t x, int16_t y) {
  if (updPhoneScreen) { updPhoneUntil = 0; updPhoneScreen = false; return; }    // tap = close the upload page
  int z = x < 80 ? 0 : (x > 160 ? 2 : 1);
  if (z == 0) { updIdx = (updIdx + UI_COUNT - 1) % UI_COUNT; return; }
  if (z == 2) { updIdx = (updIdx + 1) % UI_COUNT; return; }
  switch (updIdx) {
    case UI_CHECK:
      if (WiFi.status() != WL_CONNECTED) strlcpy(updStatus, "Needs Wi-Fi first", sizeof(updStatus));
      else { updCheckReq = true; strlcpy(updStatus, "Checking...", sizeof(updStatus)); }
      break;
    case UI_AUTO:  updAuto = !updAuto; prefs.putUChar("uauto", updAuto ? 1 : 0); break;
    case UI_PHONE: updOpenPhone(); break;
    default:       careMode = CM_SETTINGS; break;
  }
}

void updLong() {
  if (updPhoneScreen) { updPhoneScreen = false; return; }          // (the page stays open until its time runs out)
  careMode = CM_SETTINGS;
}

void drawUpdatesUI(float X, float t) {
  char b[64];
  spr.setTextDatum(MC_DATUM);
  if (updPhoneScreen) {
    bool open = updPhoneUntil != 0;
    spr.setTextColor(COL_GOLD); spr.drawString("Upload from phone", X, 34, 2);
    if (!open) {
      spr.setTextColor(COL_DIM); spr.drawString("The page has closed", X, 110, 2);
      spr.drawString("tap to go back", X, 140, 1);
      return;
    }
    spr.setTextColor(COL_DIM); spr.drawString("On a phone or laptop on", X, 62, 1);
    snprintf(b, sizeof(b), "%s, open:", WiFi.SSID().c_str());
    spr.drawString(b, X, 76, 1);
    snprintf(b, sizeof(b), "%s", WiFi.localIP().toString().c_str());
    spr.setTextColor(COL_EYE); spr.drawString(b, X, 106, spr.textWidth(b, 4) < 200 ? 4 : 2);
    uint32_t left = (updPhoneUntil - millis()) / 1000;
    snprintf(b, sizeof(b), "open for %lu:%02lu more", (unsigned long)(left / 60), (unsigned long)(left % 60));
    spr.setTextColor(COL_DIM); spr.drawString(b, X, 140, 1);
    spr.drawString("then pick the .bin and Upload", X, 156, 1);
    spr.drawString("tap to close it", X, 178, 1);
    return;
  }
  spr.setTextColor(COL_GOLD); spr.drawString("Updates", X, 30, 2);
  snprintf(b, sizeof(b), "Version %s", DESK_BUDDY_VERSION);
  spr.setTextColor(COL_TEXT); spr.drawString(b, X, 58, 4);
  spr.setTextColor(updNewVer[0] ? COL_LEAF : COL_DIM);
  spr.drawString(updStatus, X, 86, 1);
  if (!updBase[0]) { spr.setTextColor(COL_DIM); spr.drawString("(GitHub not set up yet)", X, 100, 1); }
  spr.fillTriangle(X - 98, 128, X - 98, 152, X - 110, 140, COL_DIM);
  spr.fillTriangle(X + 98, 128, X + 98, 152, X + 110, 140, COL_DIM);
  spr.setTextColor(COL_TEXT); spr.drawString(UPD_LABELS[updIdx], X, 140, 2);
  if (updIdx == UI_AUTO) { spr.setTextColor(updAuto ? COL_LEAF : COL_DIM); spr.drawString(updAuto ? "On" : "Off", X, 160, 2); }
  spr.setTextColor(COL_DIM);
  spr.drawString(updIdx == UI_BACK ? "tap to go back" : "tap the middle to choose", X, 182, 1);
  spr.drawString("hold to go back", X, 196, 1);
}
