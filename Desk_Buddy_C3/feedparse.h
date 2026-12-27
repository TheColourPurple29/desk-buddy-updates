// ============================================================================
//  feedparse.h - reads RSS and Atom news feeds one character at a time (so a
//  big feed never has to fit in memory) and hands back each story's headline,
//  link and the publisher's site. Plain C++ so it can be tested on a PC.
// ============================================================================
#pragma once
#include <stdint.h>
#include <string.h>
#include <ctype.h>

struct FeedItem {
  char title[112];
  char link[320];
  char site[100];          // Google News: the publisher's home page (<source url=...>)
  char guid[160];
  char desc[112];          // for posts with no title (Bluesky, Mastodon)
  bool linkLong;           // the link was longer than we keep
};

class FeedParser {
public:
  // called for each finished story; return false to stop reading
  typedef bool (*ItemFn)(const FeedItem& it, void* ctx);
  FeedParser(ItemFn fn, void* ctx) : fn_(fn), ctx_(ctx) { reset(); }

  void reset() {
    st_ = TEXT; inItem_ = false; done_ = false; tagLen_ = 0; capture_ = CAP_NONE; textLen_ = 0; cdataMatch_ = 0;
    memset(&it_, 0, sizeof(it_));
  }
  bool done() const { return done_; }

  void feed(char c) {
    if (done_) return;
    switch (st_) {
      case TEXT:
        if (c == '<') { st_ = TAG; tagLen_ = 0; }
        else addText(c);
        break;
      case TAG:
        if (tagLen_ == 8 && !strncmp(tag_, "![CDATA[", 8)) { st_ = CDATA; cdataMatch_ = 0; feed(c); return; }
        if (tagLen_ >= 3 && !strncmp(tag_, "!--", 3)) { st_ = COMMENT; cdataMatch_ = 0; feed(c); return; }
        if (c == '>') { st_ = TEXT; tag_[tagLen_] = 0; onTag(); }
        else if (tagLen_ < (int)sizeof(tag_) - 1) tag_[tagLen_++] = c;
        break;
      case CDATA:                                   // ...]]>
        if (c == ']') { if (cdataMatch_ < 2) cdataMatch_++; else addRaw(']'); }
        else if (c == '>' && cdataMatch_ == 2) { st_ = TEXT; cdataMatch_ = 0; }
        else { while (cdataMatch_) { addRaw(']'); cdataMatch_--; } addRaw(c); }
        break;
      case COMMENT:                                 // ...-->
        if (c == '-') { if (cdataMatch_ < 2) cdataMatch_++; }
        else if (c == '>' && cdataMatch_ == 2) st_ = TEXT;
        else cdataMatch_ = 0;
        break;
    }
  }

private:
  enum St { TEXT, TAG, CDATA, COMMENT };
  enum Cap { CAP_NONE, CAP_TITLE, CAP_LINK, CAP_GUID, CAP_DESC };
  St st_; bool inItem_, done_;
  char tag_[400]; int tagLen_;
  Cap capture_; char text_[400]; int textLen_; int cdataMatch_;
  FeedItem it_;
  ItemFn fn_; void* ctx_;

  void addRaw(char c) { if (capture_ != CAP_NONE && textLen_ < (int)sizeof(text_) - 1) text_[textLen_++] = c; else if (capture_ == CAP_LINK) it_.linkLong = true; }
  void addText(char c) { addRaw(c); }

  static bool nameIs(const char* tag, const char* name) {        // tag "title", "/title", "atom:link href=..." etc
    const char* t = tag;
    if (*t == '/') t++;
    const char* colon = nullptr;
    for (const char* p = t; *p && *p != ' ' && *p != '/' && *p != '\t' && *p != '\n' && *p != '\r'; p++) if (*p == ':') colon = p;
    if (colon) t = colon + 1;
    size_t n = strlen(name);
    return !strncmp(t, name, n) && (t[n] == 0 || t[n] == ' ' || t[n] == '/' || t[n] == '\t' || t[n] == '\n' || t[n] == '\r');
  }
  static bool attr(const char* tag, const char* name, char* out, size_t cap) {
    size_t n = strlen(name);
    for (const char* p = tag; *p; p++) {
      if ((p == tag || p[-1] == ' ' || p[-1] == '\t' || p[-1] == '\n') && !strncmp(p, name, n) && p[n] == '=') {
        char q = p[n + 1];
        if (q != '"' && q != '\'') continue;
        const char* s = p + n + 2; size_t i = 0;
        while (*s && *s != q && i < cap - 1) out[i++] = *s++;
        out[i] = 0;
        return true;
      }
    }
    return false;
  }
  void finishCapture() {
    text_[textLen_] = 0;
    char clean[400];
    decode(text_, clean, sizeof(clean));
    switch (capture_) {
      case CAP_TITLE: if (!it_.title[0]) strncpy(it_.title, clean, sizeof(it_.title) - 1); break;
      case CAP_LINK:  if (!it_.link[0]) strncpy(it_.link, clean, sizeof(it_.link) - 1); break;
      case CAP_GUID:  if (!it_.guid[0]) strncpy(it_.guid, clean, sizeof(it_.guid) - 1); break;
      case CAP_DESC:  if (!it_.desc[0]) { char t2[400]; stripTags(clean, t2, sizeof(t2)); strncpy(it_.desc, t2, sizeof(it_.desc) - 1); } break;
      default: break;
    }
    capture_ = CAP_NONE; textLen_ = 0;
  }
  void onTag() {
    if (tag_[0] == '?' || tag_[0] == '!') return;
    bool closing = tag_[0] == '/';
    bool selfClose = tagLen_ > 0 && tag_[tagLen_ - 1] == '/';
    if (nameIs(tag_, "item") || nameIs(tag_, "entry")) {
      if (closing) { if (inItem_) { inItem_ = false; trimAll(); if (!fn_(it_, ctx_)) done_ = true; } }
      else { inItem_ = true; memset(&it_, 0, sizeof(it_)); capture_ = CAP_NONE; }
      return;
    }
    if (!inItem_) return;
    if (closing) { if (capture_ != CAP_NONE) finishCapture(); return; }
    if (capture_ != CAP_NONE) return;                            // (a tag inside the text we're reading)
    if (nameIs(tag_, "title")) capture_ = CAP_TITLE;
    else if (nameIs(tag_, "link")) {
      char href[320], rel[24] = "";
      if (attr(tag_, "href", href, sizeof(href))) {                // Atom: <link href="..." rel="alternate"/>
        attr(tag_, "rel", rel, sizeof(rel));
        if ((!rel[0] || !strcmp(rel, "alternate")) && strncmp(it_.link, "http", 4)) {
          char d[320]; decode(href, d, sizeof(d)); strncpy(it_.link, d, sizeof(it_.link) - 1);
          it_.linkLong = strlen(href) >= sizeof(href) - 1;
        }
      } else if (!selfClose) capture_ = CAP_LINK;
    }
    else if (nameIs(tag_, "guid") || nameIs(tag_, "id") || nameIs(tag_, "origLink")) { if (!selfClose) capture_ = CAP_GUID; }
    else if (nameIs(tag_, "description") || nameIs(tag_, "content") || nameIs(tag_, "summary")) { if (!selfClose) capture_ = CAP_DESC; }
    else if (nameIs(tag_, "source")) {
      char u[100];
      if (attr(tag_, "url", u, sizeof(u)) && !strncmp(u, "http", 4)) strncpy(it_.site, u, sizeof(it_.site) - 1);
    }
    textLen_ = 0;
  }
  static void trim(char* s) {
    size_t n = strlen(s), a = 0;
    while (a < n && isspace((unsigned char)s[a])) a++;
    while (n > a && isspace((unsigned char)s[n - 1])) n--;
    memmove(s, s + a, n - a); s[n - a] = 0;
  }
  void trimAll() {
    trim(it_.title); trim(it_.link); trim(it_.guid); trim(it_.desc);
    if (strncmp(it_.link, "http", 4) && !strncmp(it_.guid, "http", 4)) strncpy(it_.link, it_.guid, sizeof(it_.link) - 1);
    if (!it_.title[0] && it_.desc[0]) strncpy(it_.title, it_.desc, sizeof(it_.title) - 1);
    // collapse runs of spaces
    char* s = it_.title; char* o = s; bool sp = false;
    for (; *s; s++) { if (isspace((unsigned char)*s)) { if (!sp) *o++ = ' '; sp = true; } else { *o++ = *s; sp = false; } }
    *o = 0;
  }
public:
  // &amp; &#39; etc, and UTF-8 turned into plain ASCII the screen can show
  static void decode(const char* in, char* out, size_t cap) {
    size_t o = 0;
    for (const unsigned char* p = (const unsigned char*)in; *p && o < cap - 4; ) {
      if (*p == '&') {
        const char* semi = strchr((const char*)p, ';');
        if (semi && semi - (const char*)p < 10) {
          char ent[12]; size_t l = semi - (const char*)p - 1; memcpy(ent, p + 1, l); ent[l] = 0;
          long cp = -1;
          if (!strcmp(ent, "amp")) cp = '&'; else if (!strcmp(ent, "lt")) cp = '<'; else if (!strcmp(ent, "gt")) cp = '>';
          else if (!strcmp(ent, "quot")) cp = '"'; else if (!strcmp(ent, "apos")) cp = '\''; else if (!strcmp(ent, "nbsp")) cp = ' ';
          else if (ent[0] == '#') cp = (ent[1] == 'x' || ent[1] == 'X') ? strtol(ent + 2, nullptr, 16) : strtol(ent + 1, nullptr, 10);
          if (cp >= 0) { o += putCp(cp, out + o); p = (const unsigned char*)semi + 1; continue; }
        }
        out[o++] = *p++;
      } else if (*p < 0x80) { out[o++] = *p == '\t' || *p == '\n' || *p == '\r' ? ' ' : *p; p++; }
      else {                                                   // a UTF-8 sequence
        long cp = 0; int extra = 0;
        if ((*p & 0xE0) == 0xC0) { cp = *p & 0x1F; extra = 1; }
        else if ((*p & 0xF0) == 0xE0) { cp = *p & 0x0F; extra = 2; }
        else if ((*p & 0xF8) == 0xF0) { cp = *p & 0x07; extra = 3; }
        p++;
        for (int i = 0; i < extra && *p && (*p & 0xC0) == 0x80; i++, p++) cp = (cp << 6) | (*p & 0x3F);
        o += putCp(cp, out + o);
      }
    }
    out[o] = 0;
  }
private:
  static size_t putCp(long cp, char* out) {
    if (cp >= 32 && cp < 127) { out[0] = (char)cp; return 1; }
    switch (cp) {
      case 0x2018: case 0x2019: case 0x201B: case 0x2032: out[0] = '\''; return 1;
      case 0x201C: case 0x201D: case 0x201E: case 0x2033: out[0] = '"'; return 1;
      case 0x2013: case 0x2014: case 0x2012: case 0x2212: out[0] = '-'; return 1;
      case 0x2026: memcpy(out, "...", 3); return 3;
      case 0xA0: case 0x2009: case 0x200A: case 0x202F: case 9: case 10: case 13: out[0] = ' '; return 1;
      case 0xE9: case 0xE8: case 0xEA: case 0xEB: out[0] = 'e'; return 1;
      case 0xE1: case 0xE0: case 0xE2: case 0xE4: case 0xE3: out[0] = 'a'; return 1;
      case 0xED: case 0xEC: case 0xEE: case 0xEF: out[0] = 'i'; return 1;
      case 0xF3: case 0xF2: case 0xF4: case 0xF6: case 0xF5: out[0] = 'o'; return 1;
      case 0xFA: case 0xF9: case 0xFB: case 0xFC: out[0] = 'u'; return 1;
      case 0xE7: out[0] = 'c'; return 1;
      case 0xF1: out[0] = 'n'; return 1;
      case 0xC9: out[0] = 'E'; return 1;
      case 0x20AC: memcpy(out, "EUR", 3); return 3;
      case 0xA3: memcpy(out, "GBP", 3); return 3;
      case 0xB0: memcpy(out, " deg", 4); return 4;
      default: return 0;                                       // (emoji and other scripts are left out)
    }
  }
  static void stripTags(const char* in, char* out, size_t cap) {
    size_t o = 0; bool tag = false;
    for (const char* p = in; *p && o < cap - 1; p++) {
      if (*p == '<') { tag = true; if (o && out[o - 1] != ' ') out[o++] = ' '; continue; }
      if (*p == '>') { tag = false; continue; }
      if (!tag) out[o++] = *p;
    }
    out[o] = 0;
    // "word !" -> "word!"
    char* s = out; char* w = out;
    for (; *s; s++) { if (*s == ' ' && strchr("!?.,;:'", s[1]) && s[1]) continue; *w++ = *s; }
    *w = 0;
  }
};
