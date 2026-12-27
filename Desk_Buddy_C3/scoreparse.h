// ============================================================================
//  scoreparse.h (2.8) - reads a live scoreboard (JSON) one character at a time.
//  Some are 400 KB, far more than the buddy could hold, so he keeps only what he
//  shows: teams, scores, the clock and the start time. Plain C++, tested on a PC.
// ============================================================================
#pragma once
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include "feedparse.h"                 // for turning accents into plain letters

enum GameState : uint8_t { GS_PRE, GS_LIVE, GS_POST };

struct ScoreGame {
  uint32_t id;
  uint32_t start;                      // UTC, seconds
  uint8_t  league;                     // which sport it came from
  uint8_t  state;                      // GameState
  int8_t   winner;                     // -1 nobody (yet), 0 home, 1 away
  char     abbr[2][6];                 // 0 = home, 1 = away
  char     name[2][28];
  char     score[2][16];
  char     note[36];                   // "3:12 - 3rd", "Final", "Perth won by 5 wickets"
  char     comp[20];                   // competition name (for World cricket)
  uint32_t col[2][2];                  // team colours, main and other: 0x1RRGGBB (0 = not given)
};

class ScoreParser {
public:
  typedef void (*GameFn)(const ScoreGame& g, void* ctx);
  ScoreParser() { reset(nullptr, nullptr); }
  void reset(GameFn fn, void* ctx) {
    fn_ = fn; ctx_ = ctx; depth_ = 0; inStr_ = esc_ = false; uni_ = 0; key_[0] = 0; tl_ = 0; isKey_ = true; lit_ = false;
    comp_[0] = 0; over_ = 0; games = 0; started_ = closed_ = false; compet_ = 0;
    memset(&g_, 0, sizeof(g_)); 
  }
  int  games;
  bool finished() const { return depth_ == 0 && games >= 0 && started_ && closed_; }

  void feed(char c) {
    if (inStr_) { strChar(c); return; }
    switch (c) {
      case '"': inStr_ = true; esc_ = false; uni_ = 0; tl_ = 0; break;
      case '{': case '[': open(c); break;
      case '}': case ']': literal(); close(); break;
      case ':': isKey_ = false; break;
      case ',': literal(); isKey_ = top('{'); break;
      default:
        if (!isspace((unsigned char)c)) { if (!lit_) { lit_ = true; tl_ = 0; } put(c); }
    }
  }

private:
  static const int MAXD = 14;
  struct Frame { char type; char name[13]; };
  Frame f_[MAXD]; int depth_, over_;
  bool inStr_, esc_, isKey_, lit_, started_ = false, closed_ = false;
  uint8_t uni_; uint32_t cp_;
  char key_[20], t_[100]; int tl_;
  char comp_[20];
  ScoreGame g_; uint8_t compet_ = 0;
  struct Team { char abbr[6], name[28], score[16], overs[14]; uint32_t col[2]; int8_t home; bool win; } tm_;
  char overs_[2][14];
  char longNote_[60];
  GameFn fn_; void* ctx_;

  bool top(char type) const { return depth_ > 0 && depth_ <= MAXD && f_[depth_ - 1].type == type; }
  bool topIs(char type, const char* name) const { return !over_ && top(type) && !strcmp(f_[depth_ - 1].name, name); }
  bool inEvent() const { for (int i = 0; i < depth_ && i < MAXD; i++) if (f_[i].type == '{' && !strcmp(f_[i].name, "events")) return true; return false; }
  void put(char c) { if (tl_ < (int)sizeof(t_) - 1) t_[tl_++] = c; }

  void strChar(char c) {
    if (uni_) {                                              // \uXXXX
      int v = isdigit((unsigned char)c) ? c - '0' : (tolower(c) - 'a' + 10);
      cp_ = (cp_ << 4) | (v & 15);
      if (--uni_ == 0) {                                     // back to UTF-8; decode() tidies it later
        if (cp_ < 0x80) put((char)cp_);
        else if (cp_ < 0x800) { put((char)(0xC0 | (cp_ >> 6))); put((char)(0x80 | (cp_ & 0x3F))); }
        else { put((char)(0xE0 | (cp_ >> 12))); put((char)(0x80 | ((cp_ >> 6) & 0x3F))); put((char)(0x80 | (cp_ & 0x3F))); }
      }
      return;
    }
    if (esc_) {
      esc_ = false;
      if (c == 'u') { uni_ = 4; cp_ = 0; }
      else put(c == 'n' || c == 't' || c == 'r' ? ' ' : c);
      return;
    }
    if (c == '\\') { esc_ = true; return; }
    if (c != '"') { put(c); return; }
    inStr_ = false; t_[tl_] = 0;
    if (isKey_ && top('{')) copy(key_, t_, sizeof(key_));
    else value(true);
    tl_ = 0;
  }
  void literal() { if (lit_) { lit_ = false; t_[tl_] = 0; value(false); tl_ = 0; } }

  void open(char type) {
    started_ = true;
    if (depth_ >= MAXD) { over_++; return; }
    Frame& fr = f_[depth_];
    fr.type = type;
    if (top('[')) copy(fr.name, f_[depth_ - 1].name, sizeof(fr.name));       // things in a list share its name
    else copy(fr.name, depth_ ? key_ : "", sizeof(fr.name));
    depth_++;
    isKey_ = type == '{'; key_[0] = 0;
    if (type == '{') {
      if (topIs('{', "events"))      { memset(&g_, 0, sizeof(g_)); g_.winner = -1; compet_ = 0; longNote_[0] = 0; memset(overs_, 0, sizeof(overs_)); }
      if (topIs('{', "competitors")) { memset(&tm_, 0, sizeof(tm_)); tm_.home = -1; }
      if (topIs('{', "leagues"))     comp_[0] = 0;
    }
  }
  void close() {
    if (over_) { over_--; return; }
    if (!depth_) return;
    if (topIs('{', "competitors") && inEvent()) endTeam();
    if (topIs('{', "events")) endGame();
    depth_--;
    isKey_ = false; key_[0] = 0;
    if (!depth_) closed_ = true;
  }
  static void copy(char* d, const char* s, size_t n) { strncpy(d, s, n - 1); d[n - 1] = 0; }
  void text(char* d, size_t n) { char b[104]; FeedParser::decode(t_, b, sizeof(b)); copy(d, b, n); }

  void value(bool str) {
    if (over_ || !top('{')) return;
    const char* k = key_;
    if (topIs('{', "events")) {
      if (!strcmp(k, "id")) g_.id = strtoul(t_, nullptr, 10);
      else if (!strcmp(k, "date")) g_.start = isoTime(t_);
      else if (!strcmp(k, "status") && str) state(t_);
      else if (!strcmp(k, "summary")) text(g_.note, sizeof(g_.note));
    } else if (topIs('{', "competitors")) {
      if (!strcmp(k, "abbreviation")) text(tm_.abbr, sizeof(tm_.abbr));
      else if (!strcmp(k, "displayName")) text(tm_.name, sizeof(tm_.name));
      else if (!strcmp(k, "score")) setScore();
      else if (!strcmp(k, "homeAway")) tm_.home = !strcmp(t_, "home") ? 1 : 0;
      else if (!strcmp(k, "color")) tm_.col[0] = hexCol(t_);
      else if (!strcmp(k, "alternateColor")) tm_.col[1] = hexCol(t_);
      else if (!strcmp(k, "winner")) tm_.win = !strcmp(t_, "true");
    } else if (topIs('{', "fullStatus") || topIs('{', "status")) {
      if (!strcmp(k, "longSummary")) text(longNote_, sizeof(longNote_));
    } else if (topIs('{', "type") && inEvent()) {
      if (!strcmp(k, "state")) state(t_);
    } else if (topIs('{', "leagues")) {
      if (!strcmp(k, "shortName") || (!strcmp(k, "name") && !comp_[0])) text(comp_, sizeof(comp_));
    }
  }
  void state(const char* s) { if (!strcmp(s, "in")) g_.state = GS_LIVE; else if (!strcmp(s, "post")) g_.state = GS_POST; else if (!strcmp(s, "pre")) g_.state = GS_PRE; }
  static uint32_t hexCol(const char* s) { if (*s == '#') s++; char* e; uint32_t v = strtoul(s, &e, 16); return e - s == 6 && !*e ? v | 0x1000000 : 0; }
  void setScore() {                                          // "276 (35.1/50 ov, target 425)" -> 276 and 35.1
    char b[104]; FeedParser::decode(t_, b, sizeof(b));
    char* p = strstr(b, " (");
    if (p) { *p = 0; p += 2; size_t i = 0; while (p[i] && (isdigit((unsigned char)p[i]) || p[i] == '.') && i < sizeof(tm_.overs) - 1) { tm_.overs[i] = p[i]; i++; } tm_.overs[i] = 0; if (!strstr(p, "ov")) tm_.overs[0] = 0; }
    copy(tm_.score, b, sizeof(tm_.score));
  }
  void endTeam() {
    if (compet_ >= 2) { compet_++; return; }
    int s = tm_.home == 1 ? 0 : tm_.home == 0 ? 1 : compet_;
    if (g_.name[s][0] || g_.abbr[s][0]) s ^= 1;              // (both marked the same: take the free side)
    if (!tm_.abbr[0]) { int j = 0; for (int i = 0; tm_.name[i] && j < 3; i++) if (isalnum((unsigned char)tm_.name[i])) tm_.abbr[j++] = toupper(tm_.name[i]); }
    if (!tm_.name[0]) copy(tm_.name, tm_.abbr, sizeof(tm_.name));
    copy(g_.abbr[s], tm_.abbr, sizeof(g_.abbr[s]));
    copy(g_.name[s], tm_.name, sizeof(g_.name[s]));
    copy(g_.score[s], tm_.score, sizeof(g_.score[s]));
    copy(overs_[s], tm_.overs, sizeof(overs_[s]));
    g_.col[s][0] = tm_.col[0]; g_.col[s][1] = tm_.col[1];
    if (tm_.win) g_.winner = s;
    compet_++;
  }
  void endGame() {
    if (compet_ != 2 || !g_.abbr[0][0] || !g_.abbr[1][0]) return;             // races, golf and so on have no two sides
    if (g_.state != GS_POST) g_.winner = -1;
    if (g_.state == GS_POST && longNote_[0] && strstr(longNote_, " won ")) {     // cricket: the result in words
      copy(g_.note, longNote_, sizeof(g_.note));
    } else if (g_.state == GS_LIVE) {                                           // cricket: overs of the side batting
      int b = strchr(g_.score[1], '/') ? 1 : 0;
      if (overs_[0][0] && !overs_[1][0]) b = 0; else if (overs_[1][0] && !overs_[0][0]) b = 1;
      if (overs_[b][0]) snprintf(g_.note, sizeof(g_.note), "%s: %s overs", g_.abbr[b], overs_[b]);
    }
    if (g_.state == GS_PRE) g_.score[0][0] = g_.score[1][0] = 0;
    copy(g_.comp, comp_, sizeof(g_.comp));
    games++;
    if (fn_) fn_(g_, ctx_);
  }
public:
  static uint32_t isoTime(const char* s) {                    // "2026-12-26T10:15:00Z" or "...T10:15Z"
    int y, mo, d, h = 0, mi = 0;
    if (sscanf(s, "%d-%d-%dT%d:%d", &y, &mo, &d, &h, &mi) < 3) return 0;
    y -= mo <= 2;
    int era = y / 400; unsigned yoe = y - era * 400;
    unsigned doy = (153 * (mo + (mo > 2 ? -3 : 9)) + 2) / 5 + d - 1, doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return (uint32_t)((era * 146097L + (long)doe - 719468L) * 86400L + h * 3600L + mi * 60L);
  }
};
