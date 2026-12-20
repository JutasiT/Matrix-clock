// More apps: stopwatch, public transport departures, stocks, air quality,
// countdown to a date and Conway's Game of Life.
#include "faces.h"
#include "settings.h"
#include "online.h"
#include <math.h>

// ------------------------------------------------------------------ stopwatch
// MM:SS.t (or H:MM:SS after an hour) on top; bottom: lap number + a dot
// sweeping once per second.
void renderStopwatch(Frame& f, uint32_t ms, bool running, int laps, uint32_t lapMs, bool showLap, uint32_t now) {
  f.clear();
  uint32_t t = showLap ? lapMs : ms;
  char b[16];
  if (t >= 3600000UL) snprintf(b, sizeof(b), "%u:%02u:%02u", (unsigned)(t / 3600000UL), (unsigned)((t / 60000) % 60), (unsigned)((t / 1000) % 60));
  else snprintf(b, sizeof(b), "%02u:%02u.%u", (unsigned)(t / 60000), (unsigned)((t / 1000) % 60), (unsigned)((t / 100) % 10));
  CRGB col = showLap ? CRGB(80, 200, 255) : running ? CRGB(255, 255, 255) : CRGB(255, 170, 60);
  if (!running && ms > 0 && !showLap && ((now / 600) & 1)) col = dim(col, 90);   // stopped: slow blink
  drawTime6x10(f, (MATRIX_W - time6x10Width(b)) / 2, 0, b, col);

  int x0 = 0;
  if (laps > 0) {
    char l[12];
    snprintf(l, sizeof(l), "L%d", laps);
    x0 = drawText(f, 0, 11, l, showLap ? CRGB(80, 200, 255) : CRGB(70, 110, 140)) + 2;
  }
  // seconds track: dim rail with a bright dot and a short trail
  int len = MATRIX_W - x0;
  for (int x = 0; x < len; x++) f.set(x0 + x, 14, CRGB(14, 14, 18));
  if (ms > 0 || running) {
    float p = (ms % 1000) / 1000.0f * len;
    for (int k = 0; k < 6; k++) {
      int x = (int)p - k;
      if (x < 0) x += len;
      CRGB c = dim(running ? CRGB(255, 120, 30) : CRGB(120, 120, 120), 255 - k * 40);
      f.set(x0 + x, 14, c);
      if (k == 0) { f.set(x0 + x, 13, dim(c, 90)); f.set(x0 + x, 15, dim(c, 90)); }
    }
  }
}

// ------------------------------------------------------------------ departures
static void metroBadge(Frame& f, int x, int y, const char* label) {
  CRGB blue(0, 80, 200);   // BKK M3 is blue
  f.rect(x + 1, y, 11, 9, blue);
  f.rect(x, y + 1, 13, 7, blue);
  int w = textWidth(label);
  drawText(f, x + (13 - w) / 2, y + 2, label, CRGB(255, 255, 255));
}

void renderMetro(Frame& f, uint32_t now) {
  f.clear();
  Departures d = departuresGet();
  metroBadge(f, 0, 0, cfg.bkkLabel.c_str());
  // little train running under the badge
  int tx = (int)((now / 90) % 26) - 13;
  for (int x = 0; x < 13; x++) f.set(x, 15, CRGB(25, 25, 30));
  for (int i = 0; i < 9; i++) {
    int x = tx + i;
    if (x < 0 || x > 12) continue;
    CRGB c = (i == 8) ? CRGB(255, 230, 120) : CRGB(0, 70, 170);
    f.set(x, 12, c); f.set(x, 13, c);
    if (i % 3 == 1) f.set(x, 12, CRGB(150, 200, 255));   // windows
  }

  // headsign, scrolls if it does not fit
  const char* hs = d.n ? d.headsign : "";
  int area = MATRIX_W - 15, w = textWidth(hs);
  CRGB hc(150, 170, 200);
  if (w <= area) drawText(f, 15, 0, hs, hc);
  else {
    Frame tmp; tmp.clear();
    int span = w + 10, off = (int)((now / 70) % span);
    drawText(tmp, -off, 0, hs, hc);
    drawText(tmp, -off + span, 0, hs, hc);
    for (int y = 0; y < 5; y++) for (int x = 0; x < area; x++) f.px[y][15 + x] = tmp.px[y][x];
  }

  if (!d.ok || d.n == 0) {
    const char* m = d.err[0] ? d.err : d.ok ? (cfg.lang ? "NINCS JARAT" : "NO TRAINS") : (cfg.lang ? "BETOLTES" : "LOADING");
    drawText(f, 15, 9, m, CRGB(255, 120, 60));
    return;
  }
  time_t nowT = time(nullptr);
  auto mins = [&](int i) { long s = (long)d.when[i] - (long)nowT; return s < 0 ? 0 : (int)(s / 60); };
  // first departure big, the next two small on the right
  int m0 = mins(0);
  CRGB big = m0 <= 1 ? CRGB(255, 80, 40) : m0 <= 4 ? CRGB(255, 190, 40) : CRGB(120, 255, 140);
  char b[16];
  if (m0 == 0) {
    bool on = (now / 400) & 1;
    drawText(f, 15, 9, cfg.lang ? "MOST" : "NOW", on ? big : dim(big, 70));
  } else {
    snprintf(b, sizeof(b), "%d", m0);
    drawTime6x10(f, 15, 6, b, big);
    drawText(f, 15 + time6x10Width(b) + 2, 11, "'", big);
  }
  if (d.live[0]) { uint8_t v = 120 + scale8(sin8(now / 4), 135); f.set(14, 6, CRGB(0, v, 0)); }
  for (int i = 1; i < d.n && i < 3; i++) {
    snprintf(b, sizeof(b), "%d'", mins(i));
    int y = i == 1 ? 6 : 11;
    int x = MATRIX_W - textWidth(b);
    drawText(f, x, y, b, CRGB(170, 190, 210));
    if (d.live[i]) f.set(x - 2, y + 2, CRGB(0, 160, 0));
  }
}

// ------------------------------------------------------------------ stocks
int stocksCount() { Stocks s = stocksGet(); return s.n; }

static void fmtPrice(char* b, size_t n, float p) {
  if (p >= 10000) snprintf(b, n, "%.0fK", p / 1000);
  else if (p >= 1000) snprintf(b, n, "%.0f", p);
  else if (p >= 100) snprintf(b, n, "%.1f", p);
  else snprintf(b, n, "%.2f", p);
}

void renderStocks(Frame& f, int idx, uint32_t now) {
  f.clear();
  Stocks all = stocksGet();
  if (all.n == 0 || all.err[0] == 'N') {
    drawText(f, 0, 1, cfg.lang ? "TOZSDE" : "STOCKS", CRGB(150, 170, 200));
    drawText(f, 0, 9, all.err[0] ? all.err : "LOADING", CRGB(255, 120, 60));
    return;
  }
  const Stock& s = all.s[((idx % all.n) + all.n) % all.n];
  bool up = s.change >= 0;
  CRGB col = up ? CRGB(40, 230, 90) : CRGB(255, 60, 50);
  drawText(f, 0, 0, s.sym, CRGB(230, 230, 240));
  if (!s.ok) { drawText(f, 0, 6, "?", CRGB(255, 120, 60)); return; }
  char b[12];
  fmtPrice(b, sizeof(b), s.price);
  drawText(f, 0, 6, b, CRGB(255, 255, 255));
  snprintf(b, sizeof(b), "%+.1f%%", s.pct);
  // arrow
  int ax = 0, ay = 11;
  if (up) { f.set(ax + 1, ay, col); f.rect(ax, ay + 1, 3, 1, col); f.rect(ax + 1, ay + 2, 1, 3, col); }
  else { f.rect(ax + 1, ay, 1, 3, col); f.rect(ax, ay + 3, 3, 1, col); f.set(ax + 1, ay + 4, col); }
  drawText(f, 4, 11, b, col);

  // sparkline, right 19 columns, with the previous close as a dotted line
  const int gx = 29, gw = MATRIX_W - gx;
  float lo = s.prevClose, hi = s.prevClose;
  int n = s.histN;
  for (int i = 0; i < n; i++) { lo = min(lo, s.hist[i]); hi = max(hi, s.hist[i]); }
  if (hi - lo < 1e-3f) { hi += 1; lo -= 1; }
  auto yOf = [&](float v) { return 15 - (int)lroundf((v - lo) / (hi - lo) * 15); };
  int yp = yOf(s.prevClose);
  for (int x = 0; x < gw; x += 2) f.set(gx + x, yp, CRGB(50, 50, 60));
  if (n >= 2) {
    for (int x = 0; x < gw; x++) {
      float pos = (float)x / (gw - 1) * (n - 1);
      int i = (int)pos;
      float v = i + 1 < n ? s.hist[i] + (s.hist[i + 1] - s.hist[i]) * (pos - i) : s.hist[n - 1];
      int y = yOf(v);
      for (int yy = y + 1; yy < 16; yy++) f.set(gx + x, yy, dim(col, 18 + (15 - yy) * 3));   // soft area
      f.set(gx + x, y, col);
    }
    uint8_t v = 150 + scale8(sin8(now / 4), 105);
    f.set(MATRIX_W - 1, yOf(s.hist[n - 1]), CRGB(v, v, v));
  }
}

// ------------------------------------------------------------------ air quality
void renderAir(Frame& f, uint32_t now) {
  f.clear();
  Air a = airGet();
  if (!a.ok) {
    drawText(f, 0, 1, cfg.lang ? "LEVEGO" : "AIR", CRGB(150, 170, 200));
    drawText(f, 0, 9, cfg.lang ? "BETOLTES" : "LOADING", CRGB(255, 120, 60));
    return;
  }
  // European AQI bands (EEA): 0-20 good ... >100 extremely poor
  static const char* en[] = {"GOOD", "FAIR", "MODERATE", "POOR", "VERY POOR", "EXTREME"};
  static const char* hu[] = {"KIVALO", "JO", "KOZEPES", "ROSSZ", "NAGYON ROSSZ", "EXTREM"};
  static const CRGB bc[] = {CRGB(80, 240, 230), CRGB(80, 220, 120), CRGB(240, 230, 60), CRGB(255, 120, 40), CRGB(255, 40, 40), CRGB(170, 40, 200)};
  int band = a.eaqi <= 20 ? 0 : a.eaqi <= 40 ? 1 : a.eaqi <= 60 ? 2 : a.eaqi <= 80 ? 3 : a.eaqi <= 100 ? 4 : 5;
  CRGB c = bc[band];
  // soft background glow that breathes
  uint8_t g = 10 + scale8(sin8(now / 20), 14);
  for (int y = 0; y < MATRIX_H; y++) for (int x = 0; x < MATRIX_W; x++) f.px[y][x] = dim(c, g);
  drawTextCentered(f, 0, (cfg.lang ? hu : en)[band], c);
  char b[8];
  snprintf(b, sizeof(b), "%d", a.eaqi);
  drawTime6x10(f, 0, 6, b, CRGB(255, 255, 255));
  int x = time6x10Width(b) + 2;
  drawText(f, x, 6, "AQI", dim(c, 200));
  if (!isnan(a.pm25)) {
    snprintf(b, sizeof(b), "%.0f", a.pm25);
    drawText(f, x, 11, "PM2", CRGB(150, 150, 160));
    drawText(f, x + 13, 11, b, CRGB(230, 230, 230));
  }
  // scale on the right: 6 coloured blocks, current one tall (skipped if the numbers need the room)
  int used = x + 13 + (isnan(a.pm25) ? 0 : textWidth(b));
  if (used <= MATRIX_W - 13) for (int i = 0; i < 6; i++) {
    int bx = MATRIX_W - 12 + i * 2, h = i == band ? 9 : 4;
    f.rect(bx, 15 - h + 1, 2, h, dim(bc[i], i == band ? 255 : 110));
  }
}

// ------------------------------------------------------------------ countdown
void renderCountdown(Frame& f, uint32_t now) {
  f.clear();
  struct tm t;
  if (!localNow(t)) { drawTextCentered(f, 5, "SYNC...", CRGB(150, 150, 150)); return; }
  // next occurrence of cdMonth/cdDay (this year or next)
  struct tm target = {};
  target.tm_year = t.tm_year; target.tm_mon = cfg.cdMonth - 1; target.tm_mday = cfg.cdDay; target.tm_isdst = -1;
  time_t nowT = time(nullptr);
  time_t tt = mktime(&target);
  struct tm endOfDay = target; endOfDay.tm_mday += 1; time_t te = mktime(&endOfDay);
  if (te <= nowT) { target.tm_year++; tt = mktime(&target); }
  bool today = tt <= nowT;
  long secs = (long)(tt - nowT);

  // twinkling stars background
  for (int i = 0; i < 14; i++) {
    int x = (i * 37 + 11) % MATRIX_W, y = (i * 23 + 5) % MATRIX_H;
    uint8_t v = scale8(sin8(now / 9 + i * 40), today ? 160 : 60);
    f.set(x, y, CRGB(v, v, v / 2 + 20));
  }
  CRGB nc(255, 200, 80);
  drawTextCentered(f, 0, cfg.cdName.c_str(), today ? hsv(now / 10, 200, 255) : nc);
  char b[16];
  if (today) {
    drawTextCentered(f, 8, cfg.lang ? "MA VAN!" : "TODAY!", hsv(now / 10 + 80, 200, 255));
  } else if (secs < 86400) {
    snprintf(b, sizeof(b), "%02ld:%02ld:%02ld", secs / 3600, (secs / 60) % 60, secs % 60);
    drawTime6x10(f, (MATRIX_W - time6x10Width(b)) / 2, 6, b, CRGB(255, 255, 255));
  } else {
    long days = (secs + 86399) / 86400;   // calendar-ish: tomorrow = 1
    // days from date difference, so it flips at midnight
    struct tm a = t; a.tm_hour = 12; a.tm_min = a.tm_sec = 0;
    struct tm z = target; z.tm_hour = 12;
    days = lround(difftime(mktime(&z), mktime(&a)) / 86400.0);
    snprintf(b, sizeof(b), "%ld", days);
    const char* unit = cfg.lang ? "NAP" : (days == 1 ? "DAY" : "DAYS");
    int w = time6x10Width(b) + 2 + textWidth(unit);
    int x = (MATRIX_W - w) / 2;
    drawTime6x10(f, x, 6, b, CRGB(255, 255, 255));
    drawText(f, x + time6x10Width(b) + 2, 11, unit, nc);
  }
}

// ------------------------------------------------------------------ Game of Life
static uint8_t cell[MATRIX_H][MATRIX_W], nxt[MATRIX_H][MATRIX_W];   // 0 dead, else age (1..255)
static uint8_t glow[MATRIX_H][MATRIX_W];
static uint32_t lifeLast = 0, lifeHist[12];
static int lifeGen = 0;

void lifeReseed() {
  for (int y = 0; y < MATRIX_H; y++) for (int x = 0; x < MATRIX_W; x++) cell[y][x] = (random(0, 100) < 30) ? 1 : 0;
  lifeGen = 0;
  memset(lifeHist, 0, sizeof(lifeHist));
}

static void lifeStep() {
  uint32_t h = 2166136261u;   // FNV hash of the board, to spot loops
  int pop = 0;
  for (int y = 0; y < MATRIX_H; y++) for (int x = 0; x < MATRIX_W; x++) {
    int n = 0;
    for (int dy = -1; dy <= 1; dy++) for (int dx = -1; dx <= 1; dx++) {
      if (!dx && !dy) continue;
      if (cell[(y + dy + MATRIX_H) % MATRIX_H][(x + dx + MATRIX_W) % MATRIX_W]) n++;
    }
    uint8_t c = cell[y][x];
    nxt[y][x] = (c && (n == 2 || n == 3)) ? (c < 255 ? c + 1 : 255) : (!c && n == 3) ? 1 : 0;
    if (nxt[y][x]) { pop++; h = (h ^ (y * MATRIX_W + x)) * 16777619u; }
  }
  memcpy(cell, nxt, sizeof(cell));
  lifeGen++;
  bool loop = false;
  for (int i = 0; i < 12; i++) if (lifeHist[i] == h) loop = true;
  lifeHist[lifeGen % 12] = h;
  if (pop < 6 || (loop && lifeGen > 30) || lifeGen > 1500) lifeReseed();
}

void renderLife(Frame& f, uint32_t now) {
  static const uint16_t STEP[LIFE_SPEEDS] = {600, 350, 200, 110, 60};
  if (lifeGen == 0 && lifeLast == 0) lifeReseed();
  if (now - lifeLast >= STEP[cfg.lifeSpeed % LIFE_SPEEDS]) { lifeLast = now; lifeStep(); }
  for (int y = 0; y < MATRIX_H; y++) for (int x = 0; x < MATRIX_W; x++) {
    uint8_t a = cell[y][x];
    if (a) glow[y][x] = 255;
    else if (glow[y][x] > 12) glow[y][x] -= 12; else glow[y][x] = 0;
    // newborn = bright cyan, old cells drift to purple; dead cells leave a fading ember
    CRGB c = a ? hsv(130 + min<int>(a * 3, 90), 200, 255) : dim(CRGB(120, 30, 60), glow[y][x] / 3);
    f.px[y][x] = c;
  }
}
