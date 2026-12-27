// ============================================================================
//  art.h (3.2) - the drawing kit for his scoreboards and games: big cartoon
//  lettering, lamp and seven-segment numbers, pills, stars, and the little
//  full-body Buddy. Positions here are in the drawings' own 466 x 466 grid, so
//  they match the approved mock-ups; aOx slides everything while pages move.
// ============================================================================
#pragma once

static const float AK = 240.0f / 466.0f;
float aOx = 0;                                               // page offset, in Buddy's 240 grid
static inline float ax_(float x) { return x * AK + aOx; }
static inline float ay_(float y) { return y * AK; }
static float aDimK = 1;                                      // below 1: everything is drawn darker (3.5)
static uint32_t aMix(uint32_t a, uint32_t b, float k) {
  k = clampf(k, 0, 1);
  int r = (a >> 16 & 255) + (int)((int)(b >> 16 & 255) - (int)(a >> 16 & 255)) * k, g = (a >> 8 & 255) + ((int)(b >> 8 & 255) - (int)(a >> 8 & 255)) * k, l = (a & 255) + ((int)(b & 255) - (int)(a & 255)) * k;
  return ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)l;
}
static inline uint16_t aC(uint32_t c) { return aDimK < 1 ? RGB565(aMix(0, c, aDimK)) : RGB565(c); }
static int aLuma(uint32_t c) { return ((c >> 16 & 255) * 77 + (c >> 8 & 255) * 150 + (c & 255) * 29) >> 8; }

static void aRect(float x, float y, float w, float h, uint32_t c, float r = 0) {
  if (r <= 0) spr.fillRect(ax_(x), ay_(y), w * AK + 0.4f, h * AK + 0.4f, aC(c));
  else spr.fillSmoothRoundRect(ax_(x), ay_(y), w * AK, h * AK, min(r, min(w, h) / 2) * AK, aC(c));
}
static void aEll(float x, float y, float rx, float ry, uint32_t c, float a = 1) { epEllipse(ax_(x), ay_(y), rx * AK, ry * AK, aC(c), a); }
static void aDot(float x, float y, float r, uint32_t c, float a = 1) { epEllipse(ax_(x), ay_(y), r * AK, r * AK, aC(c), a); }
static void aLine(float x0, float y0, float x1, float y1, float w, uint32_t c) {
  if (fabsf(x0 - x1) + fabsf(y0 - y1) < 0.5f) { aDot(x0, y0, w / 2, c); return; }
  spr.drawWideLine(ax_(x0), ay_(y0), ax_(x1), ay_(y1), w * AK, aC(c));
}
static void aTri(float x0, float y0, float x1, float y1, float x2, float y2, uint32_t c) { spr.fillTriangle(ax_(x0), ay_(y0), ax_(x1), ay_(y1), ax_(x2), ay_(y2), aC(c)); }
static void aRing(float x, float y, float r, float w, uint32_t c) { spr.drawSmoothArc(ax_(x), ay_(y), (r + w / 2) * AK, (r - w / 2) * AK, 0, 360, aC(c), aC(c)); }
static void aFill(uint32_t c) { spr.fillRect(aOx, 0, 240, 240, aC(c)); }
static void aGrad(float y, float h, uint32_t c0, uint32_t c1) {               // top to bottom
  int n = max(2, (int)(h * AK * (BUDDY_S3 ? 1 : 0.5f)));
  for (int i = 0; i < n; i++) { float a = ay_(y) + h * AK * i / n, b = ay_(y) + h * AK * (i + 1) / n; spr.fillRect(aOx, a, 240, b - a + 0.6f, aC(aMix(c0, c1, (float)i / (n - 1)))); }
}
static void aText(float x, float y, const char* s, uint32_t c, uint8_t f = 2) { spr.setTextDatum(MC_DATUM); spr.setTextColor(aC(c)); spr.drawString(s, ax_(x), ay_(y), f); }
static void aPill(float x, float y, const char* s, uint32_t bg = 0x16202B, uint32_t fg = 0xFFFFFF, uint8_t f = 2) {
  float w = spr.textWidth(s, f) / AK + 30, h = f == 1 ? 27 : f == 2 ? 38 : 58;
  aRect(x - w / 2, y - h / 2, w, h, bg, h / 2); aText(x, y + 1, s, fg, f);
}
static void aSpark(float x, float y, float r, uint32_t c = 0xFFD34D) {        // four-pointed twinkle
  float q = r * 0.24f;
  aTri(x, y - r, x - q, y, x + q, y, c); aTri(x, y + r, x - q, y, x + q, y, c); aTri(x - r, y, x, y - q, x, y + q, c); aTri(x + r, y, x, y - q, x, y + q, c);
  aDot(x, y, q * 1.25f, c);
}
static void aStar(float x, float y, float r, float deg, uint32_t c) {          // five points
  float px[10], py[10];
  for (int k = 0; k < 10; k++) { float R = k & 1 ? r * 0.48f : r, t = k * PI / 5 - PI / 2 + deg * DEG_TO_RAD; px[k] = x + R * cosf(t); py[k] = y + R * sinf(t); }
  for (int k = 0; k < 10; k++) aTri(x, y, px[k], py[k], px[(k + 1) % 10], py[(k + 1) % 10], c);
  for (int k = 0; k < 10; k++) aLine(px[k], py[k], px[(k + 1) % 10], py[(k + 1) % 10], r * 0.12f, c);
}
static void aRays(float x, float y, float turn, uint32_t c) {                 // a slowly turning sunburst
  for (int i = 0; i < 12; i++) { float a = turn + i * PI / 6, b = a + 0.26f; aTri(x, y, x + 420 * cosf(a), y + 420 * sinf(a), x + 420 * cosf(b), y + 420 * sinf(b), c); }
}
static void aConfetti(float t, uint32_t c) {
  const uint32_t C[4] = { 0xFFFFFF, c, 0xFFD34D, 0xFF7AC8 };
  for (int i = 0; i < 20; i++) {
    float p = fmodf(t / (1.8f + (i % 5) * 0.3f) + (i % 7) * 0.19f, 1), x = (i * 71) % 440 + (i & 1 ? 26 : -26) * p, y = -20 + p * 510, w = 4 + 5 * fabsf(sinf(t * 5 + i));
    aRect(x, y, w, 13, C[i % 4]);
  }
}
// A piece of a ring built from thin slices. Far cheaper than a smooth arc, which visits every pixel in the square around it.
// Radii are in Buddy's 240 grid, angles in radians from 3 o'clock going clockwise. gap trims both ends in a straight line.
static float aSlX = 0, aSlY = 0;                             // slides the slices, for shadows
static void aSlice(float r0, float r1, float a, float b, float gap, int n, uint32_t c) {
  const uint16_t col = aC(c); const float cx = 120 + aOx + aSlX, cy = 120 + aSlY, g1 = gap / r1, g0 = gap / r0;
  float x0 = 0, y0 = 0, x1 = 0, y1 = 0;
  for (int i = 0; i <= n; i++) {
    float k = (float)i / n, u = a + g1 + (b - a - 2 * g1) * k, v = a + g0 + (b - a - 2 * g0) * k;
    float X1 = cx + cosf(u) * r1, Y1 = cy + sinf(u) * r1, X0 = cx + cosf(v) * r0, Y0 = cy + sinf(v) * r0;
    if (i) { spr.fillTriangle(x0, y0, x1, y1, X1, Y1, col); spr.fillTriangle(x0, y0, X1, Y1, X0, Y0, col); }
    x0 = X0; y0 = Y0; x1 = X1; y1 = Y1;
  }
}
static void aTimeRing(float k, uint32_t c) {                                  // time left, round the edge
  k = clampf(k, 0, 1); if (k <= 0.003f) return;
  aSlice(112, 118, -HALF_PI, -HALF_PI + TWO_PI * k, 0, max(1, (int)(72 * k)), c);
}

// ---- big cartoon lettering: each letter is a few thick strokes on a 4 x 6 grid
static const char* glyph(char ch) {
  if (ch >= 'a' && ch <= 'z') ch -= 32;
  static const char* const AZ[26] = { "062046 1434", "00063645443303 3342413000", "4130100105163645", "00062644422000", "40000646 0333", "400006 0333", "41301001051636454323", "0006 4046 0343", "2026", "4045361605",
    "0006 400346", "000646", "0600234046", "06004640", "100105163645413010", "06003041423303", "100105163645413010 3446", "06003041423303 2346", "413010010213334445361605", "0040 2026", "000516364540", "002640",
    "0016233640", "0046 4006", "002340 2326", "00400646" };
  static const char* const N[10] = { "100105163645413010", "112026", "01103041420646", "01103041423323 334445361605", "36300444", "400002324345361605", "413010010516364544331304", "004016",
    "103041423313020110 1304051636454433", "051636454130100102133342" };
  if (ch >= 'A' && ch <= 'Z') return AZ[ch - 'A'];
  if (ch >= '0' && ch <= '9') return N[ch - '0'];
  switch (ch) { case '!': return "2024 26"; case '?': return "01103041423324 26"; case '-': return "1333"; case '/': return "4006"; case ':': return "22 25"; case '.': return "26"; case '\'': return "2021"; case '+': return "1333 2224"; case '*': return "2125 1234 3214"; }
  return "";
}
static bool glyphThin(char c) { return c == 'I' || c == '!' || c == ':' || c == '.' || c == '\'' || c == '1' || c == 'i'; }
static float bigW(const char* s, float h) { float w = 0; for (; *s; s++) w += (*s == ' ' ? 2.6f : glyphThin(*s) ? 3.0f : 5.6f) * h / 6; return w - 1.6f * h / 6; }
static void bigPass(const char* s, float cx, float cy, float h, float w, uint32_t c) {
  const float u = h / 6; float x = cx - bigW(s, h) / 2, y = cy - h / 2;
  for (; *s; s++) {
    bool thin = glyphThin(*s);
    const char* g = glyph(*s); float gx = x - (thin ? 1.3f * u : 0), px = 0, py = 0; bool pen = false; int n = 0;
    for (; ; g += 2) {
      if (!*g || *g == ' ') { if (n == 1) aDot(px, py, w * 0.55f, c); pen = false; n = 0; if (!*g) break; g--; continue; }
      float qx = gx + (g[0] - '0') * u, qy = y + (g[1] - '0') * u;
      if (pen) aLine(px, py, qx, qy, w, c);
      px = qx; py = qy; pen = true; n++;
    }
    x += (*s == ' ' ? 2.6f : thin ? 3.0f : 5.6f) * u;
  }
}
// h: height of the letters. weight: stroke, as a share of the height. edge: outline width (0 = none).
static void aBig(const char* s, float cx, float cy, float h, uint32_t c, float weight = 0.19f, float edge = 0, uint32_t ec = 0) {
  if (edge > 0) bigPass(s, cx, cy, h, h * weight + edge * 2, ec);
  bigPass(s, cx, cy, h, h * weight, c);
}
static void aBigFit(const char* s, float cx, float cy, float h, float maxW, uint32_t c, float weight = 0.19f, float edge = 0, uint32_t ec = 0) { float w = bigW(s, h); if (w > maxW) h *= maxW / w; aBig(s, cx, cy, h, c, weight, edge, ec); }

// ---- lettering made of lamps (5 x 7)
static const uint8_t F5[][5] = {                             // 0-9, A-Z, then - : . / ! '
  {0x3E,0x51,0x49,0x45,0x3E},{0x00,0x42,0x7F,0x40,0x00},{0x42,0x61,0x51,0x49,0x46},{0x21,0x41,0x45,0x4B,0x31},{0x18,0x14,0x12,0x7F,0x10},{0x27,0x45,0x45,0x45,0x39},{0x3C,0x4A,0x49,0x49,0x30},{0x01,0x71,0x09,0x05,0x03},{0x36,0x49,0x49,0x49,0x36},{0x06,0x49,0x49,0x29,0x1E},
  {0x7E,0x11,0x11,0x11,0x7E},{0x7F,0x49,0x49,0x49,0x36},{0x3E,0x41,0x41,0x41,0x22},{0x7F,0x41,0x41,0x22,0x1C},{0x7F,0x49,0x49,0x49,0x41},{0x7F,0x09,0x09,0x09,0x01},{0x3E,0x41,0x49,0x49,0x7A},{0x7F,0x08,0x08,0x08,0x7F},{0x00,0x41,0x7F,0x41,0x00},{0x20,0x40,0x41,0x3F,0x01},{0x7F,0x08,0x14,0x22,0x41},{0x7F,0x40,0x40,0x40,0x40},{0x7F,0x02,0x0C,0x02,0x7F},
  {0x7F,0x04,0x08,0x10,0x7F},{0x3E,0x41,0x41,0x41,0x3E},{0x7F,0x09,0x09,0x09,0x06},{0x3E,0x41,0x51,0x21,0x5E},{0x7F,0x09,0x19,0x29,0x46},{0x46,0x49,0x49,0x49,0x31},{0x01,0x01,0x7F,0x01,0x01},{0x3F,0x40,0x40,0x40,0x3F},{0x1F,0x20,0x40,0x20,0x1F},{0x3F,0x40,0x38,0x40,0x3F},{0x63,0x14,0x08,0x14,0x63},{0x07,0x08,0x70,0x08,0x07},{0x61,0x51,0x49,0x45,0x43},
  {0x08,0x08,0x08,0x08,0x08},{0x00,0x00,0x36,0x00,0x00},{0x00,0x00,0x60,0x00,0x00},{0x20,0x10,0x08,0x04,0x02},{0x00,0x00,0x5F,0x00,0x00},{0x00,0x05,0x03,0x00,0x00} };
static const uint8_t* f5(char c) { if (c >= 'a' && c <= 'z') c -= 32; return c >= '0' && c <= '9' ? F5[c - '0'] : c >= 'A' && c <= 'Z' ? F5[10 + c - 'A'] : nullptr; }
static int f5At(char c) { const char* k = "-:./!'"; const char* p = c ? strchr(k, c) : nullptr; return p ? (int)(p - k) : -1; }
// p: distance between lamps. square: pixels instead of lamps (the green screen).
static void aLamps(const char* s, float cx, float y, float p, uint32_t c, bool square = false, bool left = false) {
  int n = strlen(s); float x = left ? cx : cx - (n * 6 - 1) * p / 2;
  const uint32_t hot = aMix(c, 0xFFFFFF, 0.55f);
  for (; *s; s++, x += 6 * p) {
    if (x > 480 || x + 5 * p < -14) continue;
    const uint8_t* f = nullptr; int k = f5At(*s); if (k >= 0) f = F5[36 + k]; else if (isalnum((unsigned char)*s)) f = f5(*s);
    if (!f) continue;
    for (int i = 0; i < 5; i++)
      for (int r = 0; r < 7; r++) if (f[i] >> r & 1) {
        float X = x + (i + 0.5f) * p, Y = y + (r + 0.5f) * p;
        if (square) aRect(X - p / 2, Y - p / 2, p, p, c);
        else if (p * AK * EKS < 3.2f) aRect(X - p * 0.4f, Y - p * 0.4f, p * 0.8f, p * 0.8f, c);
        else { spr.fillCircle(ax_(X) - 0.5f, ay_(Y) - 0.5f, max(1.0f, p * (BUDDY_S3 ? 0.40f : 0.47f) * AK), aC(c)); if (p > 5) aRect(X - p * 0.14f, Y - p * 0.14f, p * 0.28f, p * 0.28f, hot); }
      }
  }
}
static void aLampsFit(const char* s, float cx, float y, float p, float maxW, uint32_t c, bool square = false) {
  int n = strlen(s); if (!n) return;
  float q = min(p, maxW / (n * 6 - 1)); aLamps(s, cx, y + (p - q) * 3.5f, q, c, square);
}

// ---- seven-segment numbers
static void aSegs(const char* s, float cx, float y, float h, uint32_t c, uint32_t off = 0x2A1512) {
  static const uint8_t S[10] = { 63, 6, 91, 79, 102, 109, 125, 7, 127, 111 };
  const float w = h * 0.52f, g = h * 0.2f, th = h * 0.12f, k = th * 0.62f, H = h / 2;
  float W = -g; for (const char* q = s; *q; q++) W += *q == ':' || *q == '.' ? g * 1.6f : w + g;
  float x = cx - W / 2;
  for (; *s; s++) {
    if (*s == ':' || *s == '.') { if (*s == ':') aDot(x + g * 0.3f, y + h * 0.3f, th * 0.6f, c); aDot(x + g * 0.3f, y + h * (*s == ':' ? 0.7f : 1.0f), th * 0.6f, c); x += g * 1.6f; continue; }
    uint8_t v = *s >= '0' && *s <= '9' ? S[*s - '0'] : *s == '-' ? 64 : 0;
    for (int pass = 0; pass < 2; pass++)
      for (int i = 0; i < 7; i++) {
        bool on = v >> i & 1; if (on != (pass == 1)) continue;
        uint32_t q = on ? c : off;
        switch (i) {
          case 0: aLine(x + k, y, x + w - k, y, th, q); break;            case 1: aLine(x + w, y + k, x + w, y + H - k, th, q); break;
          case 2: aLine(x + w, y + H + k, x + w, y + h - k, th, q); break; case 3: aLine(x + k, y + h, x + w - k, y + h, th, q); break;
          case 4: aLine(x, y + H + k, x, y + h - k, th, q); break;         case 5: aLine(x, y + k, x, y + H - k, th, q); break;
          default: aLine(x + k, y + H, x + w - k, y + H, th, q); break;
        }
      }
    x += w + g;
  }
}

// ---- the little full-body Buddy. x, y: between his feet. s: size (1 = 100 tall in the 466 grid)
enum BudM : uint8_t { BM_SMILE, BM_HAPPY, BM_OPEN, BM_O, BM_X, BM_GRIM, BM_SLEEP, BM_SAD, BM_WINK };
static uint32_t budCol = 0;                                  // 0 = his own eye colour
static void aBud(float x, float y, float s, uint8_t m = BM_SMILE, float lx = 0, float ly = 0, float step = 0) {
  if (!epBegin()) return;
  const uint32_t c = budCol ? budCol : (ST.eyeColor & 0xFFFFFF), foot = aMix(c, 0x003A5A, 0.5f), ink = aLuma(c) < 70 ? 0xF2F8FA : 0x05252D;
  auto X = [&](float v) { return x + v * s; }; auto Y = [&](float v) { return y + v * s; };
  aRect(X(-30), Y(-14 - max(0.0f, step) * 8), 20 * s, 14 * s, foot, 6 * s); aRect(X(10), Y(-14 - max(0.0f, -step) * 8), 20 * s, 14 * s, foot, 6 * s);
  // body: a rounded block, lit from above
  static uint16_t rows[(CANVAS_PX > 240 ? 280 : 144) * 2];
  Cols& q = eyeCols[0];
  const float x0 = ax_(X(-46)), x1 = ax_(X(46)), y0 = ay_(Y(-98)), y1 = ay_(Y(-10)), r = 30 * s * AK;
  int rowY = (int)floorf(y0 * EKS), rowN = clampf(ceilf((y1 - y0) * EKS) + 1, 1, (float)(sizeof(rows) / 4));
  uint32_t top = aMix(c, 0xFFFFFF, 0.6f), low = aMix(c, 0x003A5A, 0.45f);
  for (int k = 0; k < rowN; k++) { float u = (float)k / rowN; float v[3]; rgbOf(u < 0.35f ? aMix(top, c, u / 0.35f) : aMix(c, low, (u - 0.35f) / 0.65f), v); rows[k * 2] = pack565(v[0], v[1], v[2], 0); rows[k * 2 + 1] = pack565(v[0], v[1], v[2], 1); }
  colsStart(q, x0 * EKS, x1 * EKS);
  for (int k = 0; k <= q.n; k++) {
    float p = clampf((q.x0 + k) / EKS, x0, x1), d = max(r - (p - x0), r - (x1 - p)), in = d > 0 ? r - sqrtf(max(0.0f, r * r - d * d)) : 0;
    q.top[k] = (int16_t)(clampf(y0 + in, -30, 270) * EKS * 16); q.bot[k] = (int16_t)(clampf(y1 - in, -30, 270) * EKS * 16);
  }
  for (int k = 0; k < q.n; k++) epColumn(q.x0 + k, q.top[k], q.top[k + 1], q.bot[k], q.bot[k + 1], colSide(q, k), 0, rows, rowY, rowN);
  if (s > 0.55f) epTilted(ax_(X(-24)), ay_(Y(-84)), 11 * s * AK, 6 * s * AK, -20, 0xFFFF, 0.75f, nullptr);
  // face
  for (int d = -1; d <= 1; d += 2) {
    aEll(X(d * 33), Y(-38), 8 * s, 4.5f * s, 0xFF5A8C, 0.8f);
    float ex = X(d * 19);
    if (m == BM_X) { aLine(ex - 8 * s, Y(-66), ex + 8 * s, Y(-48), 5 * s, ink); aLine(ex + 8 * s, Y(-66), ex - 8 * s, Y(-48), 5 * s, ink); }
    else if (m == BM_SLEEP) epCurve(ax_(ex - 10 * s), ax_(ex + 10 * s), 2.6f * s * AK, aC(ink), [=](float p) { float u = (p - ax_(ex)) / (10 * s * AK); return ay_(y - 51 * s) - u * u * 6 * s * AK; });
    else if (m == BM_HAPPY || (m == BM_WINK && d < 0)) epCurve(ax_(ex - 10 * s), ax_(ex + 10 * s), 3 * s * AK, aC(ink), [=](float p) { float u = (p - ax_(ex)) / (10 * s * AK); return ay_(y - 60 * s) + u * u * 8 * s * AK; });
    else {
      aRect(ex - 8 * s + lx * s, Y(-72 + ly), 16 * s, (m == BM_SAD ? 22 : 28) * s, ink, 8 * s);
      aDot(ex - 2 * s + lx * s, Y(-64 + ly), 4 * s, ink == 0x05252D ? 0xFFFFFF : 0x05252D);
    }
  }
  switch (m) {
    case BM_SAD: epCurve(ax_(X(-10)), ax_(X(10)), 2.3f * s * AK, aC(ink), [=](float p) { float u = (p - ax_(x)) / (10 * s * AK); return ay_(y - 35 * s) + u * u * 5 * s * AK; }); break;
    case BM_SLEEP: aEll(x, Y(-36), 5 * s, 5 * s, ink); break;
    case BM_SMILE: case BM_WINK: epCurve(ax_(X(-10)), ax_(X(10)), 2.3f * s * AK, aC(ink), [=](float p) { float u = (p - ax_(x)) / (10 * s * AK); return ay_(y - 30 * s) - u * u * 5 * s * AK; }); break;
    case BM_HAPPY: case BM_OPEN: {
      float w = (m == BM_HAPPY ? 13 : 11) * s, h = (m == BM_HAPPY ? 17 : 11) * s, my = Y(m == BM_HAPPY ? -39 : -30);
      Cols& a = eyeCols[0]; colsStart(a, ax_(x - w) * EKS, ax_(x + w) * EKS);
      for (int k = 0; k <= a.n; k++) { float u = clampf(((a.x0 + k) / EKS - ax_(x)) / (w * AK), -1, 1), e = sqrtf(1 - u * u); a.top[k] = (int16_t)(clampf(ay_(m == BM_HAPPY ? my : my - h * e), -30, 270) * EKS * 16); a.bot[k] = (int16_t)(clampf(ay_(my + h * e), -30, 270) * EKS * 16); }
      colsFill(a, aC(ink)); epEllipse(ax_(x), ay_(my + h * 0.85f), w * 0.62f * AK, h * 0.42f * AK, aC(0xFF6F96), 1, &a); break; }
    case BM_O: aEll(x, Y(-32), 6 * s, 7 * s, ink); break;
    case BM_X: epCurve(ax_(X(-10)), ax_(X(10)), 2.3f * s * AK, aC(ink), [=](float p) { return ay_(y - 31 * s) + sinf((p - ax_(x)) / (s * AK) * 0.5f) * 3 * s * AK; }); break;
    default: aLine(X(-9), Y(-32), X(9), Y(-32), 4.5f * s, ink); break;
  }
}
static void aArm(float x0, float y0, float x1, float y1, float s) { aLine(x0, y0, x1, y1, 14 * s, aMix(budCol ? budCol : (ST.eyeColor & 0xFFFFFF), 0x003A5A, 0.18f)); }
