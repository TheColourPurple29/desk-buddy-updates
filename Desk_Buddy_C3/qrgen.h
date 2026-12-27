// ============================================================================
//  qrgen.h - makes QR codes on the buddy himself (byte mode, versions 1-7,
//  medium error correction when it fits in a version 5 code or smaller, else low).
//  Output: qrMake(text, bits, &n) fills bits row by row, first module = highest bit.
//  The same maths as the relay's encoder, so the codes are identical.
// ============================================================================
#pragma once
#include <stdint.h>
#include <string.h>

namespace qrg {

static const uint8_t EC_M[8][2] = { {0,0}, {10,1}, {16,1}, {26,1}, {18,2}, {24,2}, {16,4}, {18,4} };
static const uint8_t EC_L[8][2] = { {0,0}, {7,1},  {10,1}, {15,1}, {20,1}, {26,1}, {18,2}, {20,2} };
static const uint8_t TOTAL[8]   = { 0, 26, 44, 70, 100, 134, 172, 196 };
static const uint8_t ALIGN[8][3] = { {0,0,0}, {0,0,0}, {6,18,0}, {6,22,0}, {6,26,0}, {6,30,0}, {6,34,0}, {6,22,38} };
static const uint8_t ALIGN_N[8] = { 0, 0, 2, 2, 2, 2, 2, 3 };
#define QRG_MAXN 45

static uint8_t gexp[512], glog[256];
static bool tablesReady = false;

static void tables() {
  if (tablesReady) return;
  int x = 1;
  for (int i = 0; i < 255; i++) { gexp[i] = x; glog[x] = i; x <<= 1; if (x & 0x100) x ^= 0x11D; }
  for (int i = 255; i < 512; i++) gexp[i] = gexp[i - 255];
  tablesReady = true;
}

static void rsEcc(const uint8_t* data, int len, int n, uint8_t* out) {
  uint8_t gen[32] = { 1 }; int gl = 1;
  for (int i = 0; i < n; i++) {
    uint8_t nxt[32] = { 0 };
    for (int j = 0; j < gl; j++) {
      nxt[j] ^= gen[j];
      if (gen[j]) nxt[j + 1] ^= gexp[glog[gen[j]] + i];
    }
    gl++; memcpy(gen, nxt, gl);
  }
  uint8_t rem[256]; memcpy(rem, data, len); memset(rem + len, 0, n);
  for (int i = 0; i < len; i++) {
    uint8_t c = rem[i];
    if (c) for (int j = 1; j < gl; j++) if (gen[j]) rem[i + j] ^= gexp[glog[gen[j]] + glog[c]];
  }
  memcpy(out, rem + len, n);
}

// grid storage: 1 byte per module, bit0 = value, bit1 = fixed (function pattern)
static uint8_t G[QRG_MAXN][QRG_MAXN];
static int N;

static inline void put(int r, int c, int v) { G[r][c] = (v ? 1 : 0) | 2; }

static bool maskBit(int m, int r, int c) {
  switch (m) {
    case 0: return (r + c) % 2 == 0;
    case 1: return r % 2 == 0;
    case 2: return c % 3 == 0;
    case 3: return (r + c) % 3 == 0;
    case 4: return (r / 2 + c / 3) % 2 == 0;
    case 5: return (r * c) % 2 + (r * c) % 3 == 0;
    case 6: return ((r * c) % 2 + (r * c) % 3) % 2 == 0;
    default: return ((r + c) % 2 + (r * c) % 3) % 2 == 0;
  }
}

static uint8_t W[QRG_MAXN][QRG_MAXN];          // a candidate with a mask and the format applied

static void withFormat(int m, bool levelL) {
  int d = ((levelL ? 1 : 0) << 3) | m, rem = d;
  for (int i = 0; i < 10; i++) rem = (rem << 1) ^ ((rem >> 9) * 0x537);
  int f = ((d << 10) | rem) ^ 0x5412;
  uint8_t fb[15]; for (int i = 0; i < 15; i++) fb[i] = (f >> i) & 1;
  for (int i = 0; i < 6; i++) W[i][8] = fb[i];
  W[7][8] = fb[6]; W[8][8] = fb[7]; W[8][7] = fb[8];
  for (int i = 9; i < 15; i++) W[8][14 - i] = fb[i];
  for (int i = 0; i < 8; i++) W[8][N - 1 - i] = fb[i];
  for (int i = 8; i < 15; i++) W[N - 15 + i][8] = fb[i];
  W[N - 8][8] = 1;
}

static int countPat(const uint8_t* line, int n, const char* pat) {
  int pl = strlen(pat), cnt = 0;
  for (int i = 0; i + pl <= n; i++) {
    bool ok = true;
    for (int k = 0; k < pl; k++) if (line[i + k] != (pat[k] - '0')) { ok = false; break; }
    if (ok) cnt++;
  }
  return cnt;
}

static int penalty() {
  int p = 0;
  uint8_t line[QRG_MAXN];
  for (int dir = 0; dir < 2; dir++) {
    for (int a = 0; a < N; a++) {
      for (int b = 0; b < N; b++) line[b] = dir ? W[b][a] : W[a][b];
      int run = 0, prev = -1;
      for (int b = 0; b < N; b++) {
        if (line[b] == prev) run++;
        else { if (run >= 5) p += run - 2; run = 1; prev = line[b]; }
      }
      if (run >= 5) p += run - 2;
      if (countPat(line, N, "1011101")) p += 40 * (countPat(line, N, "00001011101") + countPat(line, N, "10111010000"));
    }
  }
  for (int r = 0; r < N - 1; r++)
    for (int c = 0; c < N - 1; c++)
      if (W[r][c] == W[r][c + 1] && W[r][c] == W[r + 1][c] && W[r][c] == W[r + 1][c + 1]) p += 3;
  int dark = 0;
  for (int r = 0; r < N; r++) for (int c = 0; c < N; c++) dark += W[r][c];
  int dd = dark * 20 - N * N * 10; if (dd < 0) dd = -dd;
  p += dd / (N * N) * 10;
  return p;
}

// Can this text fit in a code the buddy can show?
static bool fits(const char* text) {
  int len = strlen(text);
  for (int v = 1; v <= 7; v++) if (len <= TOTAL[v] - EC_L[v][0] * EC_L[v][1] - 2) return true;
  return false;
}

// Make a QR code. bits must hold at least 256 bytes. Returns false if the text is too long.
static bool make(const char* text, uint8_t* bits, uint8_t* nOut) {
  tables();
  int len = strlen(text);
  int ver = 0; bool levelL = false;
  for (int lv = 0; lv < 2 && !ver; lv++) {
    for (int v = 1; v <= 7; v++) {
      const uint8_t* ec = lv ? EC_L[v] : EC_M[v];
      if (len <= TOTAL[v] - ec[0] * ec[1] - 2) {
        if (lv == 1 || v <= 5) { ver = v; levelL = lv == 1; }
        break;
      }
    }
  }
  if (!ver) {                                                  // medium didn't fit within version 5, and low didn't fit at all
    for (int v = 1; v <= 7; v++) if (len <= TOTAL[v] - EC_M[v][0] * EC_M[v][1] - 2) { ver = v; levelL = false; break; }
    if (!ver) return false;
  }
  const uint8_t* ec = levelL ? EC_L[ver] : EC_M[ver];
  int ecPer = ec[0], blocks = ec[1];
  int nData = TOTAL[ver] - ecPer * blocks;

  // data codewords
  uint8_t words[200]; int nb = 0;                              // bit writer
  memset(words, 0, sizeof(words));
  auto putBits = [&](uint32_t v, int count) { for (int i = count - 1; i >= 0; i--) { if ((v >> i) & 1) words[nb >> 3] |= 0x80 >> (nb & 7); nb++; } };
  putBits(4, 4); putBits(len, 8);
  for (int i = 0; i < len; i++) putBits((uint8_t)text[i], 8);
  int term = nData * 8 - nb; if (term > 4) term = 4; if (term > 0) nb += term;
  nb = (nb + 7) & ~7;
  int nw = nb / 8;
  int bitsBytes = nw;
  while (nw < nData) { words[nw] = ((nw - bitsBytes) % 2) ? 0x11 : 0xEC; nw++; }

  // blocks + error correction, interleaved
  int sizeB = nData / blocks;
  uint8_t ecw[4][32];
  for (int b = 0; b < blocks; b++) rsEcc(words + b * sizeB, sizeB, ecPer, ecw[b]);
  uint8_t fin[200]; int fn = 0;
  for (int i = 0; i < sizeB; i++) for (int b = 0; b < blocks; b++) fin[fn++] = words[b * sizeB + i];
  for (int i = 0; i < ecPer; i++) for (int b = 0; b < blocks; b++) fin[fn++] = ecw[b][i];

  // function patterns
  N = ver * 4 + 17;
  memset(G, 0, sizeof(G));
  const int orig[3][2] = { {0, 0}, {0, N - 7}, {N - 7, 0} };
  for (int f = 0; f < 3; f++)
    for (int r = -1; r < 8; r++) for (int c = -1; c < 8; c++) {
      int rr = orig[f][0] + r, cc = orig[f][1] + c;
      if (rr < 0 || rr >= N || cc < 0 || cc >= N) continue;
      bool on = r >= 0 && r <= 6 && c >= 0 && c <= 6 && (r == 0 || r == 6 || c == 0 || c == 6 || (r >= 2 && r <= 4 && c >= 2 && c <= 4));
      put(rr, cc, on);
    }
  for (int i = 8; i < N - 8; i++) { put(6, i, 1 - i % 2); put(i, 6, 1 - i % 2); }
  for (int a = 0; a < ALIGN_N[ver]; a++) for (int b = 0; b < ALIGN_N[ver]; b++) {
    int r = ALIGN[ver][a], c = ALIGN[ver][b];
    if ((r < 9 && c < 9) || (r < 9 && c > N - 10) || (r > N - 10 && c < 9)) continue;
    for (int dr = -2; dr <= 2; dr++) for (int dc = -2; dc <= 2; dc++) {
      int m = abs(dr) > abs(dc) ? abs(dr) : abs(dc);
      put(r + dr, c + dc, m != 1);
    }
  }
  for (int i = 0; i < 9; i++) { if (!(G[8][i] & 2)) put(8, i, 0); if (!(G[i][8] & 2)) put(i, 8, 0); }
  for (int i = 0; i < 8; i++) { put(8, N - 1 - i, 0); put(N - 1 - i, 8, 0); }
  put(N - 8, 8, 1);
  if (ver >= 7) {
    int rem = ver;
    for (int i = 0; i < 12; i++) rem = (rem << 1) ^ ((rem >> 11) * 0x1F25);
    int vinfo = (ver << 12) | rem;
    for (int i = 0; i < 18; i++) { int b = (vinfo >> i) & 1; put(i / 3, N - 11 + i % 3, b); put(N - 11 + i % 3, i / 3, b); }
  }

  // data, zig-zag
  int k = 0, total = fn * 8, col = N - 1; bool up = true;
  while (col > 0) {
    if (col == 6) col--;
    for (int i = 0; i < N; i++) {
      int r = up ? N - 1 - i : i;
      for (int cc = 0; cc < 2; cc++) {
        int c = col - cc;
        if (!(G[r][c] & 2)) {
          int v = k < total ? (fin[k >> 3] >> (7 - (k & 7))) & 1 : 0;
          G[r][c] = v; k++;
        }
      }
    }
    up = !up; col -= 2;
  }

  // the best of the 8 masks
  int best = -1, bestP = 0;
  for (int m = 0; m < 8; m++) {
    for (int r = 0; r < N; r++) for (int c = 0; c < N; c++)
      W[r][c] = (G[r][c] & 1) ^ ((!(G[r][c] & 2) && maskBit(m, r, c)) ? 1 : 0);
    withFormat(m, levelL);
    int p = penalty();
    if (best < 0 || p < bestP) { best = m; bestP = p; }
  }
  for (int r = 0; r < N; r++) for (int c = 0; c < N; c++)
    W[r][c] = (G[r][c] & 1) ^ ((!(G[r][c] & 2) && maskBit(best, r, c)) ? 1 : 0);
  withFormat(best, levelL);

  memset(bits, 0, 256);
  for (int r = 0; r < N; r++) for (int c = 0; c < N; c++) {
    int i = r * N + c;
    if (W[r][c]) bits[i >> 3] |= 0x80 >> (i & 7);
  }
  *nOut = N;
  return true;
}

}  // namespace qrg
