// ============================================================================
//  news.h (2.6) - Buddy gets the news himself, no PC needed.
//  He reads each feed straight from the internet (HTTPS), takes the newest few
//  stories from each, mixes them together and makes the QR codes himself.
//  The list of feeds is saved on the buddy. If the relay is running, its News
//  sources page still works: any change there is copied to the buddy.
// ============================================================================
#pragma once
#include <WiFiClientSecure.h>
#include "feedparse.h"
#include "qrgen.h"

#define NEWS_EVERY_MIN  15            // fresh headlines this often
#define NEWS_FEEDS_MAX  6
#define NEWS_POOL       20            // stories kept (with their links) for the QR codes

// One feed per line: short name <tab> feed address <tab> how many stories to take
static const char NEWS_DEFAULT_FEEDS[] =
  "ABC\thttps://www.abc.net.au/news/feed/10719986/rss.xml\t6\n"
  "ABC WA\thttps://www.abc.net.au/news/feed/5313390/rss.xml\t5\n"
  "Eyre Pen.\thttps://news.google.com/rss/search?q=%22Eyre%20Peninsula%22%20when%3A3d&hl=en-AU&gl=AU&ceid=AU%3Aen\t5\n";

// (newsFeeds, newsForce and newsStatus live in the .ino, next to the QR code globals)

struct NewsStory {
  char src[12];
  char title[112];
  char link[240];                     // "" = the feed had no link (we search for the headline instead)
  char site[64];                      // the publisher's home page, when the feed says (Google News does)
  uint8_t feed, rank;
};
static NewsStory newsPool[NEWS_POOL];
static uint8_t   newsPoolN = 0;
static uint8_t   newsOrder[NEWS_MAX];
static uint8_t   newsOrderN = 0;

uint32_t crc32str(const char* s) {
  uint32_t c = 0xFFFFFFFF;
  for (; *s; s++) {
    c ^= (uint8_t)*s;
    for (int k = 0; k < 8; k++) c = (c >> 1) ^ (0xEDB88320 & (0 - (c & 1)));
  }
  return ~c;
}

void newsLoadFeeds() {
  String s = prefs.getString("feeds", "");
  if (s.length() > 10 && s.length() < sizeof(newsFeeds)) strlcpy(newsFeeds, s.c_str(), sizeof(newsFeeds));
  else strlcpy(newsFeeds, NEWS_DEFAULT_FEEDS, sizeof(newsFeeds));
}

static portMUX_TYPE newsMux = portMUX_INITIALIZER_UNLOCKED;     // the list is changed by the web page and read by netTask
int8_t newsGot[NEWS_FEEDS_MAX] = { -2, -2, -2, -2, -2, -2 };      // stories from each source last time (-1 no answer, -2 not tried yet, -3 off)

// Which of the relay's lists we've already taken. The relay only sends its list when this doesn't match, so
// sources changed on the phone stay until someone changes the list on the PC as well.
static uint32_t newsRelay = 0;
uint32_t newsRelayCrc() {
  if (!newsRelay) newsRelay = prefs.getUInt("fdR", 0);
  return newsRelay ? newsRelay : crc32str(newsFeeds);
}
void newsStore(const char* s) {
  portENTER_CRITICAL(&newsMux);
  strlcpy(newsFeeds, s, sizeof(newsFeeds));
  for (int i = 0; i < NEWS_FEEDS_MAX; i++) newsGot[i] = -2;
  portEXIT_CRITICAL(&newsMux);
  prefs.putString("feeds", s);
  newsForce = true;
}

// From the phone page. Every line has to be right, or nothing changes.
bool newsFromPhone(const char* s) {
  if (strlen(s) >= sizeof(newsFeeds)) return false;
  int n = 0;
  for (const char* p = s; *p; n++) {
    const char* e = strchr(p, '\n');
    const char* t1 = strchr(p, '\t');
    const char* t2 = t1 ? strchr(t1 + 1, '\t') : nullptr;
    if (!e || !t2 || t2 > e || n >= NEWS_FEEDS_MAX) return false;
    if (t1 == p || t1 - p > 11 || t2 - t1 > 300) return false;
    if (strncmp(t1 + 1, "https://", 8) && strncmp(t1 + 1, "http://", 7)) return false;
    if (!isdigit((unsigned char)t2[1])) return false;
    for (const char* q = p; q < e; q++) if ((unsigned char)*q < 32 && *q != '\t') return false;
    for (const char* q = t1 + 1; q < t2; q++) if (*q == ' ') return false;
    p = e + 1;
  }
  if (!n) return false;
  if (!prefs.getUInt("fdR", 0)) prefs.putUInt("fdR", newsRelay = newsRelayCrc());   // what the relay had until now
  newsStore(s);
  return true;
}

// From the relay: a new list of feeds (same format). Called from netTask.
void newsSetFeeds(const char* s) {
  if (!s || strlen(s) >= sizeof(newsFeeds)) return;
  uint32_t c = crc32str(s);
  if (c == newsRelayCrc() && prefs.getUInt("fdR", 0)) return;
  prefs.putUInt("fdR", newsRelay = c);
  if (!strcmp(s, newsFeeds)) return;
  newsStore(s);
  int n = 0; for (const char* p = newsFeeds; *p; p++) if (*p == '\n') n++;
  Con.printf("News: %d sources copied from the relay\n", n);
}

// shorten to fit, at a word, with "..."
static void newsTrim(char* t, size_t lim) {
  if (strlen(t) <= lim) return;
  t[lim - 3] = 0;
  char* sp = strrchr(t, ' ');
  if (sp && sp - t > (int)lim / 2) *sp = 0;
  size_t n = strlen(t);
  while (n && strchr(" ,;:-", t[n - 1])) t[--n] = 0;
  strcat(t, "...");
}

struct NewsCtx { uint8_t feed, take, got; bool google; const char* name; };

static bool newsOnItem(const FeedItem& it, void* vctx) {
  NewsCtx* c = (NewsCtx*)vctx;
  if (!it.title[0]) return true;
  if (newsPoolN >= NEWS_POOL) return false;
  NewsStory& s = newsPool[newsPoolN];
  memset(&s, 0, sizeof(s));
  strlcpy(s.title, it.title, sizeof(s.title));
  if (c->google) {                                     // drop the " - Outlet" on the end
    char* d = strstr(s.title, " - ");
    char* last = nullptr;
    while (d) { last = d; d = strstr(d + 3, " - "); }
    if (last && last > s.title + 10) *last = 0;
  }
  newsTrim(s.title, 110);
  strlcpy(s.src, c->name, sizeof(s.src));
  if (!strncmp(it.link, "http", 4)) {
    if (strlen(it.link) < sizeof(s.link) && !it.linkLong) strlcpy(s.link, it.link, sizeof(s.link));
    else {                                              // too long to keep: the story without its tracking bits
      char tmp[320]; strlcpy(tmp, it.link, sizeof(tmp));
      char* q = strpbrk(tmp, "?#"); if (q) *q = 0;
      if (strlen(tmp) < sizeof(s.link)) strlcpy(s.link, tmp, sizeof(s.link));
    }
  }
  strlcpy(s.site, it.site, sizeof(s.site));
  s.feed = c->feed; s.rank = c->got;
  newsPoolN++;
  return ++c->got < c->take;
}

// Read one feed straight from the internet. Returns how many stories it gave.
static int newsFetchFeed(uint8_t idx, const char* name, const char* url, uint8_t take) {
  bool tls = !strncmp(url, "https://", 8);
  if (tls && !netRoom("News")) return -1;
  WiFiClientSecure sec;
  WiFiClient plain;
  if (tls) { sec.setInsecure(); sec.setTimeout(12); }   // (no certificate checks: it's only public headlines)
  HTTPClient http;
  http.setTimeout(12000);
  http.useHTTP10(true);                                 // no chunks, so the feed can be read straight through
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  http.setUserAgent("Mozilla/5.0 (DeskBuddy/" DESK_BUDDY_VERSION ")");
  bool ok = tls ? http.begin(sec, url) : http.begin(plain, url);
  if (!ok) { Con.printf("News: bad address for %s\n", name); return -1; }
  int code = http.GET();
  if (code != 200) {
    netExplain(code);
    Con.printf("News: %s answered %d%s\n", name, code, code < 0 ? (tls ? " (couldn't connect)" : "") : "");
    http.end();
    return -1;
  }
  NewsCtx ctx = { idx, take, 0, strstr(url, "news.google.") != nullptr, name };
  static FeedParser parser(newsOnItem, nullptr);
  parser = FeedParser(newsOnItem, &ctx);
  WiFiClient* st = http.getStreamPtr();
  uint8_t buf[256];
  uint32_t start = millis(), lastData = millis();
  size_t total = 0;
  while (!parser.done() && millis() - start < 25000 && total < 400000 && !updating) {
    int a = st->available();
    if (a > 0) {
      int n = st->read(buf, a > (int)sizeof(buf) ? sizeof(buf) : a);
      for (int i = 0; i < n; i++) parser.feed((char)buf[i]);
      total += n > 0 ? n : 0;
      lastData = millis();
    } else if (!st->connected() || millis() - lastData > 6000) break;
    else vTaskDelay(pdMS_TO_TICKS(5));
  }
  http.end();
  return ctx.got;
}

// Fetch every feed, then mix them: the top story from each, then the second from each, and so on.
bool newsRefresh() {
  static char feeds[sizeof(newsFeeds)];
  portENTER_CRITICAL(&newsMux);
  strlcpy(feeds, newsFeeds, sizeof(feeds));
  portEXIT_CRITICAL(&newsMux);
  newsFeedsChanged = false;
  uint8_t oldN = newsPoolN;
  newsPoolN = 0;
  int nFeeds = 0, okFeeds = 0, offFeeds = 0;
  char* save = nullptr;
  for (char* line = strtok_r(feeds, "\n", &save); line && nFeeds < NEWS_FEEDS_MAX; line = strtok_r(nullptr, "\n", &save)) {
    char* t1 = strchr(line, '\t'); if (!t1) continue; *t1 = 0;
    char* url = t1 + 1;
    char* t2 = strchr(url, '\t'); int take = 5;
    if (t2) { *t2 = 0; take = atoi(t2 + 1); }
    if (t2 && !take) { newsGot[nFeeds++] = -3; offFeeds++; continue; }      // switched off
    if (take < 1) take = 1;
    if (take > 10) take = 10;
    if (strncmp(url, "http", 4)) continue;
    int got = newsFetchFeed(nFeeds, line, url, take);
    if (got < 0 && !updating && !strncmp(url, "https://", 8) && netRoom("News", true)) got = newsFetchFeed(nFeeds, line, url, take);   // once more, with more memory
    if (got > 0) okFeeds++;
    if (!newsForce) newsGot[nFeeds] = got < 0 ? -1 : got;
    nFeeds++;
    if (updating) return false;
  }
  netRoomDone();
  if (!okFeeds) {
    if (nFeeds == offFeeds) { oldN = newsOrderN = 0; if (rdTask.newsCount) { rdTask.newsCount = 0; rdTask.nv = rdTask.nv % 60000 + 1; } }   // every source is off
    newsPoolN = oldN;                                   // (what's in the pool past oldN may be half-written; keep the old order)
    strlcpy(newsStatus, nFeeds > offFeeds ? "Can't reach the news" : "No news sources set", sizeof(newsStatus));
    return false;
  }
  // mix, skipping repeats
  newsOrderN = 0;
  for (int rank = 0; rank < 10 && newsOrderN < NEWS_MAX; rank++)
    for (int f = 0; f < nFeeds && newsOrderN < NEWS_MAX; f++)
      for (int i = 0; i < newsPoolN; i++) {
        if (newsPool[i].feed != f || newsPool[i].rank != rank) continue;
        bool dup = false;
        for (int k = 0; k < newsOrderN; k++) if (!strcasecmp(newsPool[newsOrder[k]].title, newsPool[i].title)) dup = true;
        if (!dup) newsOrder[newsOrderN++] = i;
      }
  // hand the headlines to the screen
  bool same = newsOrderN == rdTask.newsCount;
  for (int k = 0; k < newsOrderN && same; k++) same = !strcmp(rdTask.news[k], newsPool[newsOrder[k]].title);
  if (!same) {
    for (int k = 0; k < newsOrderN; k++) {
      strlcpy(rdTask.news[k], newsPool[newsOrder[k]].title, sizeof(rdTask.news[k]));
      strlcpy(rdTask.newsSrc[k], newsPool[newsOrder[k]].src, sizeof(rdTask.newsSrc[k]));
    }
    rdTask.newsCount = newsOrderN;
    rdTask.nv = rdTask.nv % 60000 + 1;
  }
  Con.printf("News: %d headlines from %d of %d sources\n", newsOrderN, okFeeds, nFeeds);
  return true;
}

// host of a link, without "www."
static void newsHost(const char* url, char* out, size_t cap) {
  const char* h = strstr(url, "://"); h = h ? h + 3 : url;
  if (!strncasecmp(h, "www.", 4)) h += 4;
  size_t i = 0;
  while (h[i] && h[i] != '/' && h[i] != '?' && h[i] != '#' && h[i] != ':' && i < cap - 1) { out[i] = tolower((unsigned char)h[i]); i++; }
  out[i] = 0;
}

// The QR code for headline i: the story if its address fits, else the story without its tracking bits,
// else the news site's home page. Runs on netTask.
void newsQr(int i) {
  static char target[260];
  target[0] = 0; qrSite[0] = 0; qrHome = false;
  const NewsStory* s = nullptr;
  const char* want = (i >= 0 && i < rdTask.newsCount) ? rdTask.news[i] : "";
  if (i >= 0 && i < newsOrderN && !strcmp(newsPool[newsOrder[i]].title, want)) s = &newsPool[newsOrder[i]];
  for (int k = 0; !s && k < newsPoolN; k++) if (!strcmp(newsPool[k].title, want)) s = &newsPool[k];

  if (s && s->link[0]) {
    char site[90];
    if (s->site[0]) strlcpy(site, s->site, sizeof(site));
    else {
      const char* h = strstr(s->link, "://");
      size_t n = h ? (size_t)(strchr(h + 3, '/') ? strchr(h + 3, '/') - s->link : strlen(s->link)) : 0;
      if (n && n < sizeof(site) - 1) { memcpy(site, s->link, n); site[n] = '/'; site[n + 1] = 0; } else site[0] = 0;
    }
    newsHost(site[0] ? site : s->link, qrSite, sizeof(qrSite));
    if (strstr(s->link, "news.google.") && s->site[0]) { strlcpy(target, site, sizeof(target)); qrHome = true; }
    else if (qrg::fits(s->link)) strlcpy(target, s->link, sizeof(target));
    else {
      strlcpy(target, s->link, sizeof(target));
      char* q = strpbrk(target, "?#"); if (q) *q = 0;
      if (!qrg::fits(target)) { strlcpy(target, site, sizeof(target)); qrHome = true; }
    }
  } else if (want[0]) {                                   // no link: a web search for the headline
    strlcpy(target, "https://www.google.com/search?q=", sizeof(target));
    size_t o = strlen(target);
    for (size_t k = 0; want[k] && k < 60 && o < sizeof(target) - 4; k++) {
      char c = want[k];
      if (isalnum((unsigned char)c)) target[o++] = c;
      else if (c == ' ') target[o++] = '+';
      else { snprintf(target + o, 4, "%%%02X", (uint8_t)c); o += 3; }
    }
    target[o] = 0;
    qrSite[0] = 0;                                        // ("Scan with your camera")
  }
  uint8_t n = 0;
  if (target[0] && !qrg::make(target, qrBits, &n)) n = 0;
  qrN = n;
  qrFail = n ? 0 : 1;
  qrReady = true;
  if (n) Con.printf("News QR: %s\n", target);
  else Con.println("News: no link for that story");
}
