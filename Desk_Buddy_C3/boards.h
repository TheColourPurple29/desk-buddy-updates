// ============================================================================
//  boards.h (3.2) - six scoreboards with character, and what he does when your
//  team scores. Included from scores.h. The plain one from 2.8 is still there.
// ============================================================================
#pragma once

enum ScoreLook : uint8_t { SB_MATCH, SB_LAMPS, SB_FLIP, SB_PAINT, SB_TV, SB_GYM, SB_TERM, SB_SIMPLE, SB_COUNT };
static const char* SB_NAMES[] = { "Match sport", "Stadium lights", "Flip board", "Village green", "TV broadcast", "Gym board", "Green screen", "Simple" };

// What a board needs to know, tidied up. Side 0 is on the left (or on top).
struct BoardG {
  char     comp[20], ab[2][6], nm[2][28], sc[2][16], mid[40], clock[10], per[8];
  uint32_t dark[2], light[2];                                // team colours: behind white writing, and as writing on black
  bool     live, pre, plain, cricket;
  int8_t   fan, lead;                                        // -1: nobody
  int      runs, wkts, need; char ov[8]; int8_t bat;
  uint8_t  period; uint32_t id;
};

static void upTo(char* d, const char* s, size_t n) { size_t i = 0; for (; s[i] && i < n - 1; i++) d[i] = toupper((unsigned char)s[i]); d[i] = 0; }
static uint32_t teamDark(uint32_t c)  { int l = aLuma(c); return l > 105 ? aMix(c, 0x000000, 1 - 105.0f / l) : l < 22 ? aMix(c, 0x5A7088, 0.4f) : c; }
static uint32_t teamLight(uint32_t c) {                       // as bright as it goes before any white is added, so it stays colourful
  int m = max(max((int)(c >> 16 & 255), (int)(c >> 8 & 255)), max(1, (int)(c & 255)));
  c = ((uint32_t)((c >> 16 & 255) * 255 / m) << 16) | ((uint32_t)((c >> 8 & 255) * 255 / m) << 8) | ((c & 255) * 255 / m);
  int l = aLuma(c); return l < 150 ? aMix(c, 0xFFFFFF, min(0.7f, (150.0f - l) / (255 - l))) : c;
}
static int colDist(uint32_t a, uint32_t b) { return abs((int)(a >> 16 & 255) - (int)(b >> 16 & 255)) + abs((int)(a >> 8 & 255) - (int)(b >> 8 & 255)) + abs((int)(a & 255) - (int)(b & 255)); }
static uint32_t teamCol(const ScoreGame& g, int s) {         // its real colour, or a made-up one that never changes
  if (g.col[s][0]) return g.col[s][0] & 0xFFFFFF;
  static const uint32_t P[8] = { 0x1D3F8F, 0x0B6F6A, 0xC2501A, 0x5B2F9C, 0xA3202F, 0x14713A, 0x8A6A12, 0x174A7C };
  uint8_t h = 0; for (const char* p = g.abbr[s]; *p; p++) h = h * 31 + *p;
  return P[h & 7];
}

static void boardMake(const ScoreGame& g, BoardG& b) {
  memset(&b, 0, sizeof(b));
  const League& L = LEAGUES[g.league];
  const int a = L.awayFirst ? 1 : 0;
  b.id = g.id; b.fan = b.lead = b.bat = -1;
  b.live = g.state == GS_LIVE; b.pre = g.state == GS_PRE;
  upTo(b.comp, g.league == 3 && g.comp[0] ? g.comp : g.league == 2 ? "Big Bash" : L.label, sizeof(b.comp));
  uint32_t c0 = teamCol(g, a), c1 = teamCol(g, 1 - a);
  if (colDist(teamDark(c0), teamDark(c1)) < 90) { uint32_t alt = g.col[1 - a][1] & 0xFFFFFF; c1 = g.col[1 - a][1] && colDist(teamDark(c0), teamDark(alt)) >= 90 ? alt : aLuma(teamDark(c0)) > 60 ? 0x26303A : 0x8A5A12; }
  for (int k = 0; k < 2; k++) {
    int s = k ? 1 - a : a;
    upTo(b.ab[k], g.abbr[s], sizeof(b.ab[k])); strlcpy(b.nm[k], g.name[s], sizeof(b.nm[k])); strlcpy(b.sc[k], g.score[s], sizeof(b.sc[k]));
    uint32_t c = k ? c1 : c0; b.dark[k] = teamDark(c); b.light[k] = teamLight(c);
    if (scFollowAt(g.league, g.abbr[s]) >= 0) b.fan = k;
  }
  b.plain = scPlainNumber(b.sc[0]) && scPlainNumber(b.sc[1]);
  if (b.plain) { int d = atoi(b.sc[0]) - atoi(b.sc[1]); b.lead = d > 0 ? 0 : d < 0 ? 1 : -1; }
  if (g.state == GS_POST && g.winner >= 0) b.lead = g.winner == a ? 0 : 1;
  if (b.pre) scWhen(g, b.mid, sizeof(b.mid)); else strlcpy(b.mid, g.note, sizeof(b.mid));
  // "6:12 - 3rd" -> a clock and a period
  const char* col = strchr(b.mid, ':');
  if (b.live && col && col > b.mid && isdigit((unsigned char)col[-1]) && isdigit((unsigned char)col[1])) {
    const char* p = col; while (p > b.mid && isdigit((unsigned char)p[-1])) p--;
    size_t i = 0; while (i < sizeof(b.clock) - 1 && (isdigit((unsigned char)*p) || *p == ':')) b.clock[i++] = *p++;
  }
  for (const char* p = b.mid; *p; p++) if (isdigit((unsigned char)*p) && ((p > b.mid && toupper((unsigned char)p[-1]) == 'Q') || (isalpha((unsigned char)p[1]) && strchr("snrt", tolower(p[1]))))) { b.period = *p - '0'; break; }
  if (b.period) snprintf(b.per, sizeof(b.per), "Q%u", b.period);
  // cricket: whose innings, and how it stands
  b.cricket = g.league == 2 || g.league == 3;
  if (b.cricket && b.live) {
    for (int k = 0; k < 2; k++) { size_t n = strlen(b.ab[k]); if (!strncasecmp(b.mid, b.ab[k], n) && b.mid[n] == ':') b.bat = k; }
    if (b.bat < 0) b.bat = strchr(b.sc[1], '/') && !strchr(b.sc[0], '/') ? 1 : b.sc[0][0] ? 0 : b.sc[1][0] ? 1 : -1;
    if (b.bat >= 0) {
      const char* s = strrchr(b.sc[b.bat], ' '); s = s ? s + 1 : b.sc[b.bat];                                          // "276 & 120/3": the innings being played
      b.runs = atoi(s); const char* w = strchr(s, '/'); b.wkts = w ? atoi(w + 1) : 0;
      const char* o = strchr(b.mid, ':'); if (o) { while (*o && !isdigit((unsigned char)*o)) o++; size_t i = 0; while (i < sizeof(b.ov) - 1 && (isdigit((unsigned char)*o) || *o == '.')) b.ov[i++] = *o++; }
      if (g.league == 2 && b.sc[1 - b.bat][0]) { int t = atoi(b.sc[1 - b.bat]) + 1 - b.runs; if (t > 0) b.need = t; }
    }
  }
}
static uint8_t boardFor(uint8_t lg) {                        // "Match sport"
  switch (lg) {
    case 2: case 3: return SB_PAINT;                         // cricket
    case 1: case 6: return SB_TV;                            // rugby league and union
    case 4: case 12: case 13: case 14: return SB_FLIP;       // soccer
    case 5: case 9: case 11: return SB_GYM;                  // basketball, ice hockey
    default: return SB_LAMPS;                                // AFL, NFL, college football, baseball
  }
}
static void midUp(const BoardG& b, char* o, size_t n) { upTo(o, b.mid[0] ? b.mid : b.live ? "Live" : "", n); }

// ---- stadium lights
static void sbLamps(const BoardG& b, float t) {
  aFill(0x070A08);
  const int n = CANVAS_PX > 240 ? 62 : 48; const float st = 466.0f / n, d = CANVAS_PX > 240 ? 4 : 1.95f;
  for (int j = 0; j < n; j++) for (int i = 0; i < n; i++) aRect((i + 0.5f) * st - d / 2, (j + 0.5f) * st - d / 2, d, d, 0x1A201C);
  char m[48];
  aLampsFit(b.comp, 233, 46, 4.6f, 230, 0xFFB52E);
  for (int k = 0; k < 2; k++) {
    float x = k ? 337 : 129;
    aLampsFit(b.ab[k], x, 108, 7, 168, b.light[k]);
    if (b.sc[k][0]) aLampsFit(b.sc[k], x, 186, 9.6f, 186, b.lead == 1 - k && !b.live ? 0x8A938D : 0xFFFFFF);
  }
  if (b.pre) aLamps("V", 233, 190, 9, 0x59FF8A);
  midUp(b, m, sizeof(m)); aLampsFit(m, 233, 284, 5.6f, 356, 0x59FF8A);
  // the rolling message
  char go[40]; snprintf(go, sizeof(go), "GO %s!", b.fan >= 0 ? scName(b.nm[b.fan], 12) : "TEAMS");
  int len = strlen(go) + 3 + (scN > 1 ? (int)(scTickW / 7) : 0); (void)len;
  const float p = 4.2f; float x = 466 - fmodf(t * 74, 466 + (strlen(go) + 8 + strlen(b.nm[0]) + strlen(b.nm[1])) * 6 * p);
  aLamps(go, x, 348, p, b.fan >= 0 ? b.light[b.fan] : 0xFFB52E, false, true); x += (strlen(go) + 2) * 6 * p;
  aLamps(b.nm[0], x, 348, p, b.light[0], false, true); x += (strlen(b.nm[0]) + 1) * 6 * p;
  aLamps("V", x, 348, p, 0xFFFFFF, false, true); x += 12 * p;
  aLamps(b.nm[1], x, 348, p, b.light[1], false, true);
}

// ---- flip board
static uint32_t flipAt = 0; static char flipWas[2][4] = { "", "" }; static bool flipAll = true;
static void flap(float x, float y, float w, float h, char c, uint32_t col, float turn) {        // turn: 0..1 while it flips, 1 = still
  const bool big = h > 50; const float r = 7;
  char now[2] = { c, 0 };
  aRect(x, y, w, h, 0x26282C, r); aRect(x, y, w, h / 2, 0x34373D, r); aRect(x, y + h / 4, w, h / 4, 0x34373D);
  if (turn >= 0.5f || turn <= 0) { if (c != ' ') { if (big) aBig(now, x + w / 2, y + h / 2, h * 0.56f, col, 0.2f); else aText(x + w / 2, y + h / 2 + 1, now, col, h > 34 ? 2 : 1); } }
  if (turn > 0 && turn < 1) {                                // the leaf coming down
    float k = turn < 0.5f ? 1 - turn * 2 : turn * 2 - 1;
    if (turn < 0.5f) aRect(x, y + h / 2 - h / 2 * k, w, h / 2 * k, 0x4A4E56, 3); else aRect(x, y + h / 2, w, h / 2 * (1 - k), 0x3A3D44, 3);
  }
  if (big) { aRect(x, y + h / 2 - 1, w, 2.4f, 0x0C0D0F); aRect(x - 1, y + h / 2 - 7, 4, 14, 0x6D7178); aRect(x + w - 3, y + h / 2 - 7, 4, 14, 0x6D7178); }
}
static void flapRow(const char* s, float cy, float W, float H, float gap, uint32_t col, float maxW) {
  int n = strlen(s); if (!n) return;
  float tot = n * W + (n - 1) * gap; if (tot > maxW) { float q = maxW / tot; W *= q; gap *= q; tot = maxW; }
  for (int i = 0; i < n; i++) if (s[i] != ' ') flap(233 - tot / 2 + i * (W + gap), cy - H / 2, W, H, s[i], col, 1);
}
static void sbFlip(const BoardG& b, bool still) {
  static uint32_t shown = 0; uint32_t now = millis();
  aFill(0x101113); aRect(14, 116, 438, 218, 0x1A1C1F, 20);
  flapRow(b.comp, 70, 27, 38, 4, 0xFFCF5A, 330);
  if (!still) {
    if (shown != b.id) { shown = b.id; flipAll = true; flipAt = now; for (int k = 0; k < 2; k++) strlcpy(flipWas[k], b.sc[k], 4); }
    for (int k = 0; k < 2; k++) if (strncmp(flipWas[k], b.sc[k], 3)) { strlcpy(flipWas[k], b.sc[k], 4); flipAll = false; flipAt = now; }
  }
  for (int k = 0; k < 2; k++) {
    char s[9]; const bool fit = strlen(b.sc[k]) <= 3;
    snprintf(s, sizeof(s), "%-4.4s%4.4s", b.ab[k], fit ? b.sc[k] : "");
    const int n = 8; const float W = 44, gap = 5, y = k ? 230 : 132;
    for (int i = 0; i < n; i++) {
      if (s[i] == ' ' && (i == 3 || i == 4 || (i > 4 && b.pre))) continue;
      if (s[i] == ' ') { if (i < 4) continue; }
      if (!fit && i > 3) continue;
      float e = still ? 1 : clampf(((float)(now - flipAt) - (flipAll ? i * 55 + k * 90 : 0)) / 420.0f, 0.01f, 1);
      flap(36 + i * (W + gap) + (i > 3 ? 4 : 0), y, W, 84, s[i], i < 4 ? b.light[k] : 0xF5EFDF, !flipAll && i < 4 ? 1 : e);
    }
    if (!fit) { aRect(236, y, 194, 84, 0x26282C, 7); aRect(236, y + 41, 194, 2.4f, 0x0C0D0F); aBigFit(b.sc[k], 333, y + 42, 44, 176, 0xF5EFDF, 0.2f); }
  }
  char m[40]; midUp(b, m, sizeof(m)); flapRow(m, 364, 25, 36, 3, 0xF5EFDF, 330);
}

// ---- village green
static void plate(float x, float y, float w, float h, char c) { char s[2] = { c, 0 }; aRect(x, y, w, h, 0x131512, 4); aDot(x + w / 2, y + 5, 2.4f, 0x8B8F86); aBig(s, x + w / 2, y + h / 2 + 3, h * 0.58f, 0xF7F0D9, 0.17f); }
static float plates(const char* s, float right, float y, float w, float h) { int n = strlen(s); for (int i = 0; i < n; i++) plate(right - (n - i) * (w + 4), y, w, h, s[i]); return right - n * (w + 4); }
static void sbPaint(const BoardG& b, float t) {
  aGrad(0, 380, 0x5DB4EA, 0xCDEBF5);
  float dr = sinf(t * 0.12f) * 10;
  aEll(96 + dr, 96, 44, 15, 0xF4FBFF); aEll(120 + dr, 84, 28, 16, 0xF4FBFF); aEll(386 - dr, 112, 36, 11, 0xF0F8FC);
  aEll(233, 424, 330, 92, 0x5FAE4B); aRect(0, 420, 466, 46, 0x4C9A3C);
  aRect(104, 330, 14, 60, 0x6B4A2C); aRect(348, 330, 14, 60, 0x6B4A2C);
  aBud(300, 122 - fabsf(sinf(t * 2.2f)) * 3, 0.62f, b.lead >= 0 && b.fan >= 0 && b.lead != b.fan ? BM_O : BM_HAPPY);
  aTri(44, 134, 233, 96, 422, 134, 0x8A2F24); aRect(44, 133, 378, 9, 0x8A2F24);
  aRect(54, 140, 358, 206, 0xF7F0D9, 5); aRect(58, 144, 350, 198, 0x1F5138, 3);
  for (int i = 0; i < 5; i++) aRect(58, 178 + i * 34, 350, 1.8f, 0x17402B);
  const uint32_t W = 0xF7F0D9; char s[40];
  if (b.cricket && b.bat >= 0) {
    upTo(s, scName(b.nm[b.bat], 16), sizeof(s)); aBigFit(s, 233, 166, 21, 320, W, 0.17f);
    spr.setTextDatum(ML_DATUM);
    snprintf(s, sizeof(s), "%d", b.runs); plates(s, 398, 184, 38, 52); aBig("TOTAL", 76 + bigW("TOTAL", 21) / 2, 211, 21, W, 0.17f);
    snprintf(s, sizeof(s), "%d", min(10, b.wkts)); float wx = plates(s, 236, 246, 30, 42); aBigFit("WICKETS", (74 + wx - 8) / 2, 268, 17, wx - 84, W, 0.17f);
    snprintf(s, sizeof(s), "%d", atoi(b.ov)); if (b.ov[0]) { float ox = plates(s, 398, 246, 30, 42); aBigFit("OVERS", (246 + ox - 6) / 2, 268, 17, ox - 256, W, 0.17f); }
    if (b.need) snprintf(s, sizeof(s), "NEED %d TO WIN", b.need); else { char u[28]; upTo(u, b.ab[1 - b.bat], sizeof(u)); if (b.sc[1 - b.bat][0]) snprintf(s, sizeof(s), "%s %s", u, b.sc[1 - b.bat]); else snprintf(s, sizeof(s), "V %s", u); }
    aBigFit(s, 233, 318, 18, 320, W, 0.17f);
  } else {
    aBigFit(b.comp, 233, 163, 20, 320, W, 0.17f);
    for (int k = 0; k < 2; k++) {
      float y = k ? 252 : 184, left = 396;
      if (b.sc[k][0]) { if (strlen(b.sc[k]) <= 3) left = plates(b.sc[k], 398, y, 40, 56); else { left = 250; aRect(252, y, 144, 56, 0x131512, 4); aBigFit(b.sc[k], 324, y + 29, 30, 130, W, 0.17f); } }
      upTo(s, scName(b.nm[k], 11), sizeof(s)); if (strlen(s) > 11) upTo(s, b.ab[k], sizeof(s));
      float mw = left - 84, h = 22, w = bigW(s, h); if (w > mw) { h *= mw / w; w = mw; }
      aBig(s, 74 + w / 2, y + 28, h, b.fan == k ? 0xFFE27A : W, 0.17f);
    }
    midUp(b, s, sizeof(s)); aBigFit(s, 233, 327, 15, 320, W, 0.17f);
  }
  for (int i = 0; i < 16; i++) { float x = i * 30 - 6; aTri(x, 372, x + 8, 361, x + 16, 372, 0xFFFFFF); aRect(x, 371, 16, 42, 0xFFFFFF); }
  aRect(0, 381, 466, 6, 0xFFFFFF); aRect(0, 399, 466, 6, 0xFFFFFF);
}

// ---- TV broadcast
static void sbTv(const BoardG& b, float t) {
  static const uint32_t CR[5] = { 0x33475F, 0x4A607C, 0x8A4D5A, 0xC7B58A, 0x5B7F9C };
  aFill(0x122033);
  for (int i = 0; i < 230; i++) { float x = (i * 97) % 466, y = 62 + (i * 53) % 100; int hop = (i * 7 + (int)(t * 3)) % 23 == 0 ? 4 : 0; aRect(x - 3.4f, y - 3.4f - hop, 6.8f, 6.8f, CR[i % 5], BUDDY_S3 ? 3.4f : 0); }
  for (int d = 0; d < 2; d++) { float x = d ? 328 : 138; aRect(x - 3, 60, 6, 74, 0x6D7F95); aEll(x, 56, 56, 30, 0xFFFFFF, 0.12f); aRect(x - 24, 44, 48, 22, 0xEAF4FF, 4); }
  aGrad(160, 306, 0x2F7D3B, 0x174F25);
  for (int i = 0; i < 3; i++) aTri(90 + i * 110, 160, 130 + i * 110, 160, 60 + i * 190, 466, 0x37884A);
  for (int k = 0; k < 2; k++) {
    float x = k ? 346 : 120, l = k ? 233 : 0; uint32_t c = b.dark[k];
    aRect(k ? 244 : 0, 208, 222, 130, c); (void)l;
    if (k) aTri(244, 208, 244, 338, 220, 338, c); else { aTri(222, 208, 236, 208, 222, 338, c); }
    aRect(k ? 236 : 0, 326, 230, 12, aMix(c, 0x000000, 0.3f)); if (!k) aRect(0, 326, 213, 12, aMix(c, 0x000000, 0.3f));
    aBigFit(b.ab[k], x, 234, 25, 150, 0xFFFFFF, 0.17f);
    if (b.sc[k][0]) aBigFit(b.sc[k], x, 288, 50, 176, b.lead == 1 - k && !b.live ? 0xB8C4CC : 0xFFFFFF, 0.2f);
    if (b.fan == k) aTri(x - 9, 344, x + 9, 344, x, 356, b.light[k]);
  }
  if (b.pre) { aDot(233, 272, 26, 0x10161F); aBig("V", 233, 272, 24, 0xFFFFFF); }
  aRect(152, 164, 162, 40, 0xFFFFFF, 6); aBigFit(b.comp, 233, 184, 20, 140, 0x16202B, 0.18f);
  char m[40]; midUp(b, m, sizeof(m)); float w = clampf(bigW(m, 19) + 40, 120, 330);
  aRect(233 - w / 2, 346, w, 42, 0x10161F, 8); aBigFit(m, 233, 367, 19, w - 30, 0xFFD34D, 0.18f);
  if (b.live) { float p = 0.5f + 0.5f * sinf(t * 4); aRect(202, 134, 62, 24, aMix(0x9A1D18, 0xE0322B, p), 6); aText(233, 147, "LIVE", 0xFFFFFF, 1); }
}

// ---- gym scoreboard
static void sbGym(const BoardG& b) {
  for (int i = 0; i < 12; i++) aRect(i * 40, 0, 40, 466, i % 3 ? 0x5A3A20 : 0x62401F);
  for (int i = 1; i < 12; i++) aRect(i * 40 - 1.5f, 0, 2, 466, 0x3A2414);
  aLine(120, 88, 150, 0, 5, 0x9AA1AB); aLine(346, 88, 316, 0, 5, 0x9AA1AB);
  aRect(24, 86, 418, 266, 0xC9CED6, 20); aRect(29, 91, 408, 256, 0x0D0E10, 16);
  aRect(140, 104, 186, 70, 0x050505, 8);
  char m[40]; midUp(b, m, sizeof(m));
  if (b.clock[0]) aSegs(b.clock, 233, 116, 46, 0xFFC02E); else if (b.ov[0]) aSegs(b.ov, 233, 116, 46, 0xFFC02E); else aLampsFit(m, 233, 122, 4.6f, 170, 0xFFC02E);
  const bool wide = strlen(b.sc[0]) > 2 || strlen(b.sc[1]) > 2; const float h = wide ? 58 : 76;
  for (int k = 0; k < 2; k++) {
    float x = k ? 345 : 121;
    aBigFit(b.ab[k], x, 206, 21, 120, b.fan == k ? b.light[k] : 0xFFFFFF, 0.18f);
    if (b.sc[k][0]) { if (scPlainNumber(b.sc[k])) aSegs(b.sc[k], x, wide ? 246 : 236, h, 0xFF3B2E); else aLampsFit(b.sc[k], x, 246, 7, 170, 0xFF3B2E); }
  }
  if (b.cricket && b.bat >= 0) { char w[4]; snprintf(w, sizeof(w), "%d", min(10, b.wkts)); aText(233, 206, "OUT", 0xC9CED6, 1); aSegs(w, 233, 226, 34, 0xFFC02E); }
  else if (b.period) { aText(233, 206, "PERIOD", 0xC9CED6, 1); for (int i = 0; i < 4; i++) aDot(206 + i * 18, 230, 6, i < b.period ? 0xFFC02E : 0x2A2413); }
  if (b.lead >= 0) { float x = b.lead ? 345 : 121; aTri(x - 10, 325, x + 10, 325, x, 337, 0x59FF8A); }
  aBigFit(b.comp, 233, 384, 22, 260, 0xFFE9C9, 0.18f);
}

// ---- green screen
static void sbTerm(const BoardG& b, float t) {
  const uint32_t G = 0x4DFF7C, P = 0xFF7AC8, Y = 0xFFE14D, B = 0x5CC8FF;
  aFill(0x020A04);
  const bool longName = strlen(b.comp) > 8; aLamps(longName ? b.comp : "SCORES V3.2", 233, 58, 3, Y, true); aLamps("-------------------", 233, 88, 2.9f, G, true);
  if (!longName) aLamps(b.comp, 72, 120, 2.9f, B, true, true);
  char m[40]; midUp(b, m, sizeof(m)); { int n = strlen(m); float p = min(2.9f, (longName ? 322.0f : 215.0f) / max(1, n * 6 - 1)); aLamps(m, 394 - (n * 6 - 1) * p, 120, p, B, true, true); }
  int top = b.plain ? max(1, max(atoi(b.sc[0]), atoi(b.sc[1]))) : 1;
  for (int k = 0; k < 2; k++) {
    float y = k ? 236 : 158; uint32_t c = k ? P : G;
    aLamps(b.ab[k], 72, y, strlen(b.ab[k]) > 3 ? 4.4f : 5.4f, c, true, true);
    int n = strlen(b.sc[k]); if (n) { float p = min(5.4f, 190.0f / (n * 6 - 1)); aLamps(b.sc[k], 394 - (n * 6 - 1) * p, y, p, c, true, true); }
    int v = b.plain ? (atoi(b.sc[k]) * 17 + top / 2) / top : 0;
    for (int i = 0; i < 17; i++) aRect(74 + i * 19, y + 46, 14, 14, i < v ? c : aMix(c, 0x020A04, 0.85f));
  }
  aLamps("-------------------", 233, 316, 2.9f, G, true);
  char go[20]; snprintf(go, sizeof(go), "GO %s GO", b.fan >= 0 ? b.ab[b.fan] : "TEAM"); aLamps(go, 233 - 12, 350, 3, Y, true);
  if (((int)(t * 2)) & 1) aRect(233 - 6 + strlen(go) * 9, 350, 14, 21, G);
  if (CANVAS_PX > 240) for (int y = 0; y < 466; y += 4) spr.fillRect(aOx, y / EKS, 240, 1 / EKS, aC(0x010402));     // (scan lines: the S3 has the pixels for them)
}

static void drawBoard(uint8_t look, const BoardG& b, float t, bool still = false) {
  epBegin();
  switch (look) { case SB_FLIP: sbFlip(b, still); break; case SB_PAINT: sbPaint(b, t); break; case SB_TV: sbTv(b, t); break; case SB_GYM: sbGym(b); break; case SB_TERM: sbTerm(b, t); break; default: sbLamps(b, t); break; }
}

// ================================================= your team scores! =======
enum PartyKind : uint8_t { PY_FLAGS, PY_STUMPS, PY_TRY, PY_NET, PY_HOOP, PY_ARMS, PY_WIN };
static uint8_t  pyKind = 0; static char pyCry[14] = ""; static uint32_t pyFrom = 0, pyDark = 0, pyLight = 0; static bool pyPuck = false;
bool partyOn() { return pyFrom && millis() - pyFrom < PARTY_MS; }
void partyEnd() { pyFrom = 0; }
void partyStart(uint8_t kind, const char* cry, uint32_t col, bool puck = false) { pyKind = kind; strlcpy(pyCry, cry, sizeof(pyCry)); pyDark = teamDark(col); if (aLuma(pyDark) < 34) pyDark = aMix(pyDark, 0x2E5C9A, 0.45f); pyLight = teamLight(col); pyPuck = puck; pyFrom = millis(); }

void drawParty() {
  const float t = (millis() - pyFrom) / 1000.0f;
  const uint32_t d = pyDark, c = pyLight;
  epBegin(); aOx = 0;
  aFill(d); aRays(233, 233, t * 0.45f, aMix(d, 0xFFFFFF, 0.16f)); aConfetti(t + 1, c);
  const float hop = fabsf(sinf(t * 4.6f)) * 22;
  aEll(233, 396, 150, 16, aMix(d, 0x000000, 0.35f));
  switch (pyKind) {
    case PY_FLAGS: {                                         // goal umpire: two flags
      for (int s = -1; s <= 1; s += 2) {
        float a = sinf(t * 7) * 0.45f * s + s * 0.3f, x = 233 + s * 73, y = 306, X = x + sinf(a) * 108, Y = y - cosf(a) * 108;
        aLine(x, y, X, Y, 8, 0xD8B27A);
        float fx = cosf(a) * s, fy = sinf(a) * s, dx = -sinf(a), dy = cosf(a);
        aTri(X, Y, X + fx * 74, Y + fy * 74, X + dx * 48, Y + dy * 48, 0xFFFFFF); aTri(X + fx * 74, Y + fy * 74, X + dx * 48, Y + dy * 48, X + fx * 64 + dx * 52, Y + fy * 64 + dy * 52, 0xFFFFFF);
      }
      aBud(233, 392, 1.65f, BM_HAPPY); aRect(154, 207, 158, 15, 0xFFFFFF, 7); aRect(184, 172, 98, 42, 0xFFFFFF, 13); aRect(184, 200, 98, 8, 0x26303A);
      break; }
    case PY_STUMPS: {
      float k = clampf((t - 0.35f) * 2.2f, 0, 1), a = 0.66f * (1 - (1 - k) * (1 - k));
      aLine(118, 392, 118, 262, 13, 0xF3E2B8); aLine(148, 392, 148, 262, 13, 0xF3E2B8); aLine(182, 392, 182 + sinf(a) * 130, 392 - cosf(a) * 130, 13, 0xF3E2B8);
      float bx = 133 + 74 * k, by = 252 - sinf(k * 2.4f) * 90; aLine(bx - 13, by + sinf(t * 14) * 7, bx + 13, by - sinf(t * 14) * 7, 9, 0xE5C98F);
      float q = min(1.0f, t / 0.35f); aDot(20 + 160 * q + 14 * k, 340 - 20 * sinf(q * PI), 15, 0xC0242C);
      aBud(322, 392 - (k > 0 ? hop : 0), 1.35f, k > 0 ? BM_HAPPY : BM_O, -6, 0); break; }
    case PY_TRY: aBud(233, 392 - hop, 1.6f, BM_HAPPY); aEll(304, 366 - hop, 42, 26, 0xB5652C); aLine(288, 366 - hop, 320, 366 - hop, 4, 0xFFFFFF); for (int i = -1; i <= 1; i++) aLine(304 + i * 9, 359 - hop, 304 + i * 9, 373 - hop, 4, 0xFFFFFF); break;
    case PY_NET: {
      uint32_t n = aMix(d, 0xFFFFFF, 0.5f); float k = min(1.0f, t * 2.4f), g = sinf(min(1.0f, max(0.0f, t - 0.4f)) * PI) * 12;
      for (int i = 0; i < 12; i++) aLine(78 + i * 28, 222, 78 + i * 28 + (i > 6 && i < 10 ? g : 0), 392, 1.8f, n);
      for (int i = 0; i < 6; i++) aLine(66, 244 + i * 26, 400, 244 + i * 26, 1.8f, n);
      aLine(62, 392, 62, 218, 11, 0xFFFFFF); aLine(404, 392, 404, 218, 11, 0xFFFFFF); aLine(62, 218, 404, 218, 11, 0xFFFFFF);
      float x = 500 - 170 * k, y = 420 - 144 * k;
      if (pyPuck) { aEll(x, y + 6, 28, 13, 0x05070A); aRect(x - 28, y - 4, 56, 10, 0x05070A); aEll(x, y - 4, 28, 13, 0x26303A); }
      else { aDot(x, y, 27, 0xFFFFFF); aTri(x, y - 12, x - 12, y - 2, x + 12, y - 2, 0x16202B); aTri(x - 12, y - 2, x + 12, y - 2, x, y + 14, 0x16202B); }
      aBud(188, 396 - hop, 1.4f, BM_HAPPY); aRect(119, 368 - hop, 138, 20, c, 9); aRect(210, 378 - hop, 24, 42, c, 6); break; }
    case PY_HOOP: {
      float k = fmodf(t * 0.9f, 1), x = 344, y = 262;
      aRect(300, 168, 92, 66, 0xFFFFFF, 6); aRect(324, 194, 44, 34, d, 3); aRect(328, 198, 36, 26, 0xFFFFFF, 2);
      float by = k < 0.5f ? 150 + 110 * k * 2 : 260 + 90 * (k - 0.5f) * 2;
      aDot(x, by, 27, 0xF0822E); aLine(x - 26, by, x + 26, by, 3, 0x5A2A10); aLine(x, by - 26, x, by + 26, 3, 0x5A2A10);
      aLine(x - 44, y, x + 44, y, 9, 0xFF6A2C); for (int i = 0; i < 5; i++) aLine(x - 40 + i * 20, y + 5, x - 26 + i * 13, y + 62, 2.4f, 0xE8EEF2);
      aBud(166, 396 - hop, 1.4f, BM_HAPPY, 5, -5); aRect(99, 268 - hop, 134, 17, 0xFFFFFF, 7); break; }
    case PY_ARMS: { float w = sinf(t * 7) * 8; for (int s = -1; s <= 1; s += 2) aArm(233 + s * 66, 320, 233 + s * (96 + w), 198, 1.8f); aBud(233, 392, 1.6f, BM_HAPPY); aRect(160, 338, 146, 38, 0xFFFFFF, 11); for (int i = 0; i < 4; i++) aRect(176 + i * 32, 338, 17, 38, 0x16202B); break; }
    default: {                                               // won it: the cup
      for (int s = -1; s <= 1; s += 2) aArm(233 + s * 64, 330, 233 + s * 40, 236 - hop * 0.4f, 1.7f);
      aBud(233, 392, 1.5f, BM_HAPPY); float y = 236 - hop * 0.4f;
      aRing(196, y - 46, 17, 7, 0xE0A92A); aRing(270, y - 46, 17, 7, 0xE0A92A); aRect(198, y - 74, 70, 34, 0xFFD34D); aEll(233, y - 41, 35, 31, 0xFFD34D); aRect(227, y - 14, 12, 20, 0xE0A92A); aRect(208, y + 2, 50, 11, 0xFFD34D, 4); aRect(208, y - 68, 9, 30, 0xFFF0B8, 4); break; }
  }
  float z = 1 + 0.08f * sinf(t * 6), in = min(1.0f, t * 5);
  float h = 62; float w = bigW(pyCry, h); if (w > 330) h *= 330 / w;
  aBig(pyCry, 233, 104, h * z * (0.4f + 0.6f * in), 0xFFFFFF, 0.21f, 5.5f, aMix(d, 0x000000, 0.6f));
}

// Is this change worth a party? Works out what it was from how much the score moved.
static bool scParty(const ScoreGame& was, const ScoreGame& g, int me) {
  const uint8_t lg = g.league; uint32_t c = teamCol(g, me);
  if (was.state != GS_POST && g.state == GS_POST && g.winner == me) { partyStart(PY_WIN, "WINNERS!", c); return true; }
  if (g.state != GS_LIVE || was.state != GS_LIVE) return false;
  if (lg == 2 || lg == 3) {                                  // cricket: a wicket for your side
    const char *a = strrchr(was.score[1 - me], '/'), *b = strrchr(g.score[1 - me], '/');
    int w0 = a ? atoi(a + 1) : was.score[1 - me][0] ? -1 : 0, w1 = b ? atoi(b + 1) : -1;
    if (w0 >= 0 && w1 > w0) { partyStart(PY_STUMPS, "WICKET!", c); return true; }
    return false;
  }
  if (!scPlainNumber(g.score[0]) || !scPlainNumber(g.score[1]) || !scPlainNumber(was.score[me])) return false;
  int up = atoi(g.score[me]) - atoi(was.score[me]), lead = atoi(g.score[me]) - atoi(g.score[1 - me]), wl = atoi(was.score[me]) - atoi(was.score[1 - me]);
  if (up <= 0) return false;
  switch (lg) {
    case 0: if (up < 6) return false; partyStart(PY_FLAGS, "GOAL!", c); return true;
    case 1: if (up < 4) return false; partyStart(PY_TRY, "TRY!", c); return true;
    case 6: if (up < 5) return false; partyStart(PY_TRY, "TRY!", c); return true;
    case 7: case 8: if (up >= 6) partyStart(PY_ARMS, "TOUCHDOWN!", c); else if (up == 3) partyStart(PY_ARMS, "FIELD GOAL!", c); else return false; return true;
    case 5: case 9: if (lead > 0 && wl <= 0) { partyStart(PY_HOOP, "IN FRONT!", c); return true; } return false;
    case 10: partyStart(PY_ARMS, up > 1 ? "RUNS!" : "RUN!", c); return true;
    default: partyStart(PY_NET, "GOAL!", c, lg == 11); return true;
  }
}

// ---- for the menu: the board with your own game on it, or a made-up one
const char* boardLabel() { return SB_NAMES[ST.scoreLook % SB_COUNT]; }
void boardPreview(float t) {
  epBegin(); aOx = 0;
  if (ST.scoreLook == SB_MATCH) {                            // four sports, four boards
    aFill(0x16324F); aRect(0, 0, 233, 233, 0x1F5138); aRect(233, 233, 233, 233, 0x1F5138); aRect(233, 0, 233, 233, 0x5A3A20); aRect(0, 233, 233, 233, 0x26282C);
    aDot(146, 146, 50, 0xC0242C); for (int i = -2; i <= 2; i++) { aLine(134, 146 + i * 17, 140, 146 + i * 17, 5, 0xFFE3E0); aLine(152, 146 + i * 17, 158, 146 + i * 17, 5, 0xFFE3E0); }
    aDot(320, 146, 50, 0xF0822E); aLine(270, 146, 370, 146, 5, 0x5A2A10); aLine(320, 96, 320, 196, 5, 0x5A2A10); aRing(258, 146, 40, 5, 0x5A2A10); aRing(382, 146, 40, 5, 0x5A2A10); for (int d = -1; d <= 1; d += 2) aRect(320 + d * 84 - 26, 86, 52, 120, 0x5A3A20);
    aDot(146, 320, 50, 0xFFFFFF); for (int i = 0; i < 5; i++) { float a = i * 1.2566f - PI / 2; aDot(146 + 40 * cosf(a), 320 + 40 * sinf(a), 11, 0x16202B); } aDot(146, 320, 15, 0x16202B);
    aEll(320, 320, 58, 38, 0xC8372F); aLine(296, 320, 344, 320, 6, 0xFFFFFF); for (int i = -1; i <= 1; i++) aLine(320 + i * 14, 310, 320 + i * 14, 330, 6, 0xFFFFFF);
    return;
  }
  ScoreGame g; memset(&g, 0, sizeof(g));
  if (scN) g = SC[scIdx % scN];
  else { g.league = 0; g.state = GS_LIVE; g.winner = -1; strcpy(g.abbr[0], "HOM"); strcpy(g.abbr[1], "AWY"); strcpy(g.name[0], "Home"); strcpy(g.name[1], "Away"); strcpy(g.score[0], "78"); strcpy(g.score[1], "71"); strcpy(g.note, "6:12 - 3rd"); }
  if (ST.scoreLook == SB_SIMPLE) {
    BoardG b; boardMake(g, b); spr.fillSprite(COL_BG); spr.setTextDatum(MC_DATUM);
    spr.setTextColor(COL_GOLD); spr.drawString(b.comp, 120, 34, 4);
    for (int k = 0; k < 2; k++) { float x = k ? 174 : 66; spr.setTextColor(b.fan == k ? COL_LEAF : COL_EYE); spr.drawString(b.ab[k], x, 78, 4); spr.setTextColor(COL_TEXT); if (b.plain) spr.drawString(b.sc[k], x, 122, 6); else scFit(b.sc[k], x, 118, 100); }
    spr.setTextColor(COL_TEXT); spr.drawString(b.mid, 120, 168, 2);
    return;
  }
  static BoardG b; boardMake(g, b); drawBoard(ST.scoreLook, b, t, true);
}
