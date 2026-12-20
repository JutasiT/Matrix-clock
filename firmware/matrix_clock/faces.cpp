#include "faces.h"
#include "settings.h"
#include "sensors.h"
#include "audio.h"

// ------------------------------------------------------------------ names
const char* clockFaceName(uint8_t i) {
  static const char* n[CLOCK_FACES] = {"CLASSIC", "FULL", "CUT-OUT", "FILL", "ORBIT", "INFO", "DETAIL"};
  return n[i % CLOCK_FACES];
}
const char* clockThemeName(uint8_t i) {
  static const char* n[CLOCK_THEMES] = {"CUSTOM", "ICE", "MINT", "BERRY", "RAINBOW"};
  return n[i % CLOCK_THEMES];
}
const char* weatherViewName(uint8_t i) {
  static const char* n[WEATHER_VIEWS] = {"NOW", "12 HOURS", "FORECAST"};
  return n[i % WEATHER_VIEWS];
}
const char* indoorViewName(uint8_t i) {
  static const char* n[INDOOR_VIEWS] = {"NOW", "12H GRAPH"};
  return n[i % INDOOR_VIEWS];
}
const char* musicStyleName(uint8_t i) {
  static const char* n[MUSIC_STYLES] = {"BARS", "MIRROR", "WATERFALL"};
  return n[i % MUSIC_STYLES];
}

static const char* WD_EN[7] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};
static const char* WD_HU[7] = {"VAS", "HET", "KED", "SZE", "CSU", "PEN", "SZO"};
static const char* MO_EN[12] = {"JAN", "FEB", "MAR", "APR", "MAY", "JUN", "JUL", "AUG", "SEP", "OCT", "NOV", "DEC"};
static const char* MO_HU[12] = {"JAN", "FEB", "MAR", "APR", "MAJ", "JUN", "JUL", "AUG", "SZEP", "OKT", "NOV", "DEC"};

// ------------------------------------------------------------------ helpers
bool localNow(struct tm& t) {
  time_t now = time(nullptr);
  if (now < 1700000000) return false;   // not synced yet
  localtime_r(&now, &t);
  return true;
}

CRGB tempColor(float c) {
  // blue (-10) -> white (10) -> orange (30)
  float t = constrain((c + 10.0f) / 40.0f, 0.0f, 1.0f);
  if (t < 0.5f) { uint8_t k = t * 2 * 255; return CRGB(60 + k * 195 / 255, 120 + k * 135 / 255, 255); }
  uint8_t k = (t - 0.5f) * 2 * 255;
  return CRGB(255, 255 - k * 135 / 255, 255 - k * 225 / 255);
}

// ISO 8601 week number (Monday first, week 1 holds the first Thursday)
int isoWeek(const struct tm& t) {
  int wd = (t.tm_wday + 6) % 7;                 // Monday = 0
  int w = (t.tm_yday - wd + 10) / 7;
  auto p = [](int y) { return (y + y / 4 - y / 100 + y / 400) % 7; };
  auto weeksIn = [&](int y) { return (p(y) == 4 || p(y - 1) == 3) ? 53 : 52; };   // Wikipedia "ISO week date"
  int year = t.tm_year + 1900;
  if (w < 1) return weeksIn(year - 1);
  if (w > weeksIn(year)) return 1;
  return w;
}

// tiny 5x3 sun-on-horizon icon with an arrow: up = sunrise, down = sunset
static void sunIcon(Frame& f, int x, int y, bool up, CRGB c) {
  f.set(x + 2, y + (up ? 0 : 2), c);                       // arrow tip
  f.set(x + 1, y + 1, c); f.set(x + 2, y + 1, c); f.set(x + 3, y + 1, c);
  f.set(x + 2, y + (up ? 2 : 0), c);
  f.hline(x, y + 4, 5, dim(c, 140));                       // horizon
  f.set(x + 1, y + 3, c); f.set(x + 2, y + 3, c); f.set(x + 3, y + 3, c);   // half sun
}

// Smooth seconds: fraction of the current second from millis().
static float secFraction(int sec, uint32_t now) {
  static int lastSec = -1;
  static uint32_t secStart = 0;
  if (sec != lastSec) { lastSec = sec; secStart = now; }
  return constrain((now - secStart) / 1000.0f, 0.0f, 0.999f);
}

static Frame mask;   // text drawn white here, then coloured pixel by pixel

template <class FG, class BG>
static void compose(Frame& f, FG fg, BG bg) {
  for (int y = 0; y < MATRIX_H; y++)
    for (int x = 0; x < MATRIX_W; x++)
      f.px[y][x] = mask.px[y][x].r ? fg(x, y) : bg(x, y);
}

static CRGB themeColor(uint8_t theme, int x, uint32_t now) {
  switch (theme) {
    case 1:  return hsv(135, 190, 255);
    case 2:  return hsv(96, 190, 255);
    case 3:  return hsv(215, 210, 255);
    case 4:  return hsv(x * 5 + now / 25, 230, 255);
    default: return rgb(cfg.colTime);
  }
}

// gently moving gradient in the theme colour, v between lo and hi
static CRGB themeBg(uint8_t theme, int x, int y, uint32_t now, uint8_t lo, uint8_t hi) {
  uint8_t w = sin8(x * 7 + y * 11 + now / 12);
  return dim(themeColor(theme, x, now), lo + scale8(w, hi - lo));
}

// big HH:MM (8x14 digits) at x0; optional small seconds at the right
static void maskBig(int x0, int h, int m, int sec) {
  const CRGB W = CRGB(255, 255, 255);
  drawBigDigit(mask, x0, 1, h / 10, W);
  drawBigDigit(mask, x0 + 9, 1, h % 10, W);
  drawBigColon(mask, x0 + 18, 1, W);
  drawBigDigit(mask, x0 + 21, 1, m / 10, W);
  drawBigDigit(mask, x0 + 30, 1, m % 10, W);
  if (sec >= 0) {
    char b[3] = {char('0' + sec / 10 % 10), char('0' + sec % 10), 0};
    drawText(mask, x0 + 40, 10, b, CRGB(255, 0, 0));   // red channel only = "seconds" marker
  }
}

static int perimeterLen() { return 2 * (MATRIX_W + MATRIX_H) - 4; }
static void perimeterXY(int i, int& x, int& y) {   // clockwise from top-left
  int W = MATRIX_W, H = MATRIX_H;
  i %= perimeterLen();
  if (i < W) { x = i; y = 0; return; }
  i -= W;
  if (i < H - 1) { x = W - 1; y = i + 1; return; }
  i -= H - 1;
  if (i < W - 1) { x = W - 2 - i; y = H - 1; return; }
  i -= W - 1;
  x = 0; y = H - 2 - i;
}

// ------------------------------------------------------------------ clock
void renderCalmClock(Frame& f, CRGB c) {
  f.clear();
  struct tm t;
  if (!localNow(t)) { drawTextCentered(f, 5, "SYNC...", c); return; }
  const int x = (MATRIX_W - 39) / 2;
  if (t.tm_hour >= 10) drawBigDigit(f, x, 1, t.tm_hour / 10, c);
  drawBigDigit(f, x + 9, 1, t.tm_hour % 10, c);
  drawBigColon(f, x + 18, 1, c);
  drawBigDigit(f, x + 21, 1, t.tm_min / 10, c);
  drawBigDigit(f, x + 30, 1, t.tm_min % 10, c);
}

void renderClockFace(Frame& f, uint8_t face, uint8_t theme, uint32_t now) {
  f.clear();
  mask.clear();
  struct tm t;
  if (!localNow(t)) {
    drawTextCentered(f, 5, "SYNC...", themeColor(theme, 24, now));
    return;
  }
  int h = t.tm_hour, m = t.tm_min, s = t.tm_sec;
  float frac = secFraction(s, now);
  float minuteFrac = (s + frac) / 60.0f;
  char hms[12];
  snprintf(hms, sizeof(hms), "%02d:%02d:%02d", h, m, s);
  const CRGB BLACK(0, 0, 0);

  switch (face % CLOCK_FACES) {
    case 0: {  // CLASSIC: big HH:MM + small seconds
      maskBig(0, h, m, s);
      compose(f, [&](int x, int y) {
        CRGB c = themeColor(theme, x, now);
        return mask.px[y][x].g ? c : dim(c, 150);   // seconds a bit dimmer
      }, [&](int, int) { return BLACK; });
      break;
    }
    case 1: {  // FULL: HH:MM:SS + seconds line
      drawTime6x10(mask, 0, 2, hms, CRGB(255, 255, 255));
      int len = lroundf(minuteFrac * MATRIX_W);
      compose(f, [&](int x, int) { return themeColor(theme, x, now); },
              [&](int x, int y) { return (y == MATRIX_H - 2 && x < len) ? dim(themeColor(theme, x, now), 70) : BLACK; });
      break;
    }
    case 2: {  // CUT-OUT: lit moving background, digits are dark LEDs
      maskBig(0, h, m, s);
      compose(f, [&](int, int) { return BLACK; },
              [&](int x, int y) { return themeBg(theme, x, y, now, 120, 170); });
      break;
    }
    case 3: {  // FILL: the minute fills from the left, digits invert inside it
      drawTime6x10(mask, 0, 3, hms, CRGB(255, 255, 255));
      float edge = minuteFrac * MATRIX_W;
      compose(f, [&](int x, int) { return x < edge ? BLACK : themeColor(theme, x, now); },
              [&](int x, int y) {
                if (x < (int)edge) return themeBg(theme, x, y, now, 90, 150);
                if (x == (int)edge) return dim(themeColor(theme, x, now), (uint8_t)((edge - x) * 150));
                return BLACK;
              });
      break;
    }
    case 4: {  // ORBIT: seconds run round the border as a comet
      maskBig((MATRIX_W - 39) / 2, h, m, -1);
      compose(f, [&](int x, int) { return themeColor(theme, x, now); }, [&](int, int) { return BLACK; });
      int L = perimeterLen();
      float head = minuteFrac * L;
      for (int i = 0; i < L; i++) {
        int x, y;
        perimeterXY(i, x, y);
        float back = head - i;
        if (back < 0) back += L;
        uint8_t v = back < 24 ? (uint8_t)(255 - back * 10) : 14;   // tail fades, faint ring elsewhere
        f.px[y][x] = dim(themeColor(theme, x, now), v);
      }
      break;
    }
    case 6: {  // DETAIL: HH:MM:SS + week, day + month + outside temp, sunrise / sunset
      for (int y = 0; y < MATRIX_H; y++)
        for (int x = 0; x < MATRIX_W; x++) f.px[y][x] = dim(themeColor(theme, x, now), 26 - y);
      drawText(f, 0, 0, hms, themeColor(theme, 10, now));
      char b[24];
      snprintf(b, sizeof(b), cfg.lang ? "%d.H" : "WK%d", isoWeek(t));
      drawText(f, MATRIX_W - textWidth(b), 0, b, dim(rgb(cfg.colText), 150));
      if (cfg.lang) snprintf(b, sizeof(b), "%s %d", MO_HU[t.tm_mon], t.tm_mday);
      else snprintf(b, sizeof(b), "%s %d", WD_EN[t.tm_wday], t.tm_mday);
      drawText(f, 0, 6, b, rgb(cfg.colText));
      Weather w = weatherGet();
      if (w.valid) {
        snprintf(b, sizeof(b), "%d`", (int)lroundf(w.temp));
        drawText(f, MATRIX_W - textWidth(b), 6, b, tempColor(w.temp));
        if (w.sunrise >= 0 && w.sunset >= 0) {
          const CRGB rise(255, 190, 40), set(255, 90, 30);
          sunIcon(f, 0, 11, true, rise);
          snprintf(b, sizeof(b), "%d:%02d", w.sunrise / 60, w.sunrise % 60);
          drawText(f, 6, 11, b, rise);
          snprintf(b, sizeof(b), "%d:%02d", w.sunset / 60, w.sunset % 60);
          int x = MATRIX_W - textWidth(b);
          drawText(f, x, 11, b, set);
          sunIcon(f, x - 6, 11, false, set);
        }
      }
      break;
    }
    default: {  // INFO: time, date, outside + inside temperature
      for (int y = 0; y < MATRIX_H; y++)
        for (int x = 0; x < MATRIX_W; x++) f.px[y][x] = dim(themeColor(theme, x, now), 34 - y * 2);
      drawTextCentered(f, 0, hms, themeColor(theme, 24, now));
      char b[24];
      if (cfg.lang) snprintf(b, sizeof(b), "%s. %d. %s", MO_HU[t.tm_mon], t.tm_mday, WD_HU[t.tm_wday]);
      else snprintf(b, sizeof(b), "%s %d %s", WD_EN[t.tm_wday], t.tm_mday, MO_EN[t.tm_mon]);
      drawTextCentered(f, 6, b, rgb(cfg.colText));
      Weather w = weatherGet();
      int x = 1;
      if (w.valid) {
        snprintf(b, sizeof(b), "%d`", (int)lroundf(w.temp));
        x = drawText(f, x, 11, b, tempColor(w.temp)) + 3;
      }
      if (!isnan(sens.tempC)) {
        snprintf(b, sizeof(b), "%s %d`", cfg.lang ? "BENT" : "IN", (int)lroundf(sens.tempC));
        drawText(f, MATRIX_W - textWidth(b) - 1, 11, b, tempColor(sens.tempC));
      }
      (void)x;
      break;
    }
  }
}

// ------------------------------------------------------------------ weather
static void sky(Frame& f, const Weather& w, uint32_t now) {
  CRGB top, bot;
  int c = w.code;
  bool snow = (c >= 71 && c <= 77) || c == 85 || c == 86;
  bool wet = (c >= 51 && c <= 67) || (c >= 80 && c <= 82);
  if (c >= 95)                 { top = CRGB(18, 8, 32);  bot = CRGB(36, 24, 56); }
  else if (snow)               { top = CRGB(30, 38, 60); bot = CRGB(60, 70, 95); }
  else if (wet)                { top = CRGB(12, 16, 34); bot = CRGB(28, 36, 64); }
  else if (c == 3 || c >= 45)  { top = CRGB(34, 38, 48); bot = CRGB(16, 18, 24); }
  else if (w.isDay)            { top = CRGB(0, 22, 85);  bot = CRGB(30, 80, 150); }
  else                         { top = CRGB(0, 0, 16);   bot = CRGB(4, 8, 36); }
  for (int y = 0; y < MATRIX_H; y++) {
    CRGB row = mix(top, bot, y * 255 / (MATRIX_H - 1));
    for (int x = 0; x < MATRIX_W; x++) f.px[y][x] = row;
  }
  if (!w.isDay && c <= 2) {   // twinkling stars at fixed spots
    static const uint8_t stars[][2] = {{3, 2}, {12, 1}, {20, 5}, {27, 2}, {33, 8}, {41, 1}, {46, 6}, {8, 12}, {16, 14}, {38, 13}};
    for (auto& s : stars) {
      uint8_t v = 60 + scale8(sin8(now / 9 + s[0] * 37), 160);
      f.set(s[0], s[1], CRGB(v, v, v * 9 / 10));
    }
  }
  if (c >= 95 && ((now / 90) % 47) == 0) {   // occasional lightning flash
    for (int y = 0; y < MATRIX_H; y++) for (int x = 0; x < MATRIX_W; x++) f.px[y][x] += CRGB(60, 60, 80);
  }
}

static void shadowText(Frame& f, int x, int y, const char* s, CRGB c, int scale = 1) {
  drawText(f, x + 1, y + 1, s, CRGB(0, 0, 0), scale);
  drawText(f, x, y, s, c, scale);
}

void renderWeather(Frame& f, uint8_t view, const Weather& w, uint32_t now) {
  f.clear();
  if (!w.valid) { drawTextCentered(f, 5, cfg.lang ? "IDOJARAS..." : "WEATHER...", rgb(cfg.colText)); return; }
  char b[24];
  switch (view % WEATHER_VIEWS) {
    case 0: {  // NOW: sky background, icon, temperature, words
      sky(f, w, now);
      drawWeatherIcon(f, 0, 0, w.code, w.isDay, now / 20);
      snprintf(b, sizeof(b), "%d`", (int)lroundf(w.temp));
      shadowText(f, 18, 0, b, tempColor(w.temp), 2);
      shadowText(f, 18, 11, weatherText(w.code, cfg.lang), CRGB(230, 235, 255));
      break;
    }
    case 1: {  // 12 HOURS: temperature bars, rain strip, low/high labels
      float lo = w.hourTemp[0], hi = w.hourTemp[0];
      for (int i = 1; i < 12; i++) { lo = min(lo, w.hourTemp[i]); hi = max(hi, w.hourTemp[i]); }
      float span = max(hi - lo, 2.0f);
      for (int i = 0; i < 12; i++) {
        int x = i * 4;
        int hgt = 1 + lroundf((w.hourTemp[i] - lo) / span * 6);   // rows 6..12
        CRGB c = tempColor(w.hourTemp[i]);
        for (int k = 0; k < hgt; k++) f.rect(x, 12 - k, 3, 1, dim(c, 150 + k * 15));
        uint8_t p = w.hourRainProb[i];
        CRGB rc = p ? mix(CRGB(10, 20, 50), CRGB(40, 120, 255), p * 255 / 100) : CRGB(6, 8, 14);
        f.rect(x, 14, 3, 2, rc);
      }
      f.rect(0, 13, 3, 1, CRGB(80, 80, 80));   // "now" marker under the first bar
      snprintf(b, sizeof(b), "%d`", (int)lroundf(lo));
      drawText(f, 0, 0, b, tempColor(lo));
      snprintf(b, sizeof(b), "%d`", (int)lroundf(hi));
      drawText(f, MATRIX_W - textWidth(b), 0, b, tempColor(hi));
      drawTextCentered(f, 0, "12H", dim(rgb(cfg.colText), 120));
      break;
    }
    default: {  // FORECAST: today, tomorrow, next rain
      for (int y = 0; y < MATRIX_H; y++)
        for (int x = 0; x < MATRIX_W; x++) f.px[y][x] = y < 5 ? CRGB(10, 14, 26) : y < 11 ? CRGB(5, 7, 14) : CRGB(0, 0, 0);
      CRGB tc = rgb(cfg.colText);
      snprintf(b, sizeof(b), "%s %d/%d`", cfg.lang ? "MA" : "TDY", (int)lroundf(w.todayMax), (int)lroundf(w.todayMin));
      drawText(f, 1, 0, b, tc);
      snprintf(b, sizeof(b), "%s %d/%d`", cfg.lang ? "HOL" : "TMR", (int)lroundf(w.tomorrowMax), (int)lroundf(w.tomorrowMin));
      drawText(f, 1, 6, b, dim(tc, 170));
      int hit = -1;
      for (int i = 0; i < 12; i++) if (w.hourRainProb[i] >= 50) { hit = i; break; }
      if (hit < 0) snprintf(b, sizeof(b), "%s", cfg.lang ? "NINCS ESO" : "NO RAIN");
      else snprintf(b, sizeof(b), "%s %02dH %d%%", cfg.lang ? "ESO" : "RAIN", (w.hourStart + hit) % 24, w.hourRainProb[hit]);
      drawText(f, 1, 11, b, hit < 0 ? CRGB(60, 160, 60) : CRGB(60, 120, 255));
      break;
    }
  }
}

// ------------------------------------------------------------------ indoor
static float hist[48];
static int histN = 0;
static uint32_t histMs = 0;

void indoorHistoryTick() {
  if (isnan(sens.tempC)) return;
  uint32_t now = millis();
  if (histN && now - histMs < 15UL * 60 * 1000) return;
  histMs = now;
  if (histN == 48) { memmove(hist, hist + 1, sizeof(float) * 47); histN--; }
  hist[histN++] = sens.tempC;
}

void renderIndoor(Frame& f, uint8_t view, uint32_t now) {
  f.clear();
  if (isnan(sens.tempC)) { drawTextCentered(f, 5, "NO SENSOR", rgb(cfg.colText)); return; }
  char b[16];
  float tC = sens.tempC;
  CRGB tc = tempColor(tC);

  if (view % INDOOR_VIEWS == 0) {
    // left: temperature on a tinted panel, scale bar with marker
    for (int y = 0; y < MATRIX_H; y++)
      for (int x = 0; x < 28; x++) f.px[y][x] = dim(tc, 16 + y * 2);
    int whole = (int)floorf(tC), dec = (int)floorf((tC - whole) * 10 + 0.5f);
    if (dec == 10) { whole++; dec = 0; }
    snprintf(b, sizeof(b), "%d", whole);
    int x = drawText(f, 1, 1, b, tc, 2);
    snprintf(b, sizeof(b), ".%d", dec);
    drawText(f, x + 1, 6, b, tc);
    drawText(f, x + 1, 1, "`C", dim(tc, 160));
    for (int i = 0; i < 26; i++) f.set(1 + i, 13, dim(tempColor(15 + i * 15.0f / 25), 90));   // 15..30 C
    int mk = 1 + constrain(lroundf((tC - 15) * 25 / 15), 0, 25);
    f.rect(mk, 12, 1, 3, CRGB(255, 255, 255));

    // right: humidity as a water tank with a moving surface, text cut out of the water
    if (!isnan(sens.humidity)) {
      float level = constrain(sens.humidity, 0.0f, 100.0f) / 100.0f * MATRIX_H;
      mask.clear();
      snprintf(b, sizeof(b), "%d%%", (int)lroundf(sens.humidity));
      drawText(mask, 29 + (19 - textWidth(b)) / 2, 5, b, CRGB(255, 255, 255));
      for (int xx = 29; xx < MATRIX_W; xx++) {
        float surf = MATRIX_H - level + 0.7f * sinf(xx * 0.6f + now / 400.0f);
        for (int y = 0; y < MATRIX_H; y++) {
          bool water = y >= surf;
          bool txt = mask.px[y][xx].r;
          CRGB wc = mix(CRGB(0, 60, 160), CRGB(0, 20, 70), y * 255 / 15);
          f.px[y][xx] = water ? (txt ? CRGB(0, 0, 0) : wc) : (txt ? CRGB(120, 190, 255) : CRGB(3, 5, 10));
        }
      }
    }
    return;
  }

  // 12 h graph
  if (histN < 2) {
    drawTextCentered(f, 2, cfg.lang ? "GYUJTES" : "COLLECTING", rgb(cfg.colText));
    snprintf(b, sizeof(b), "%.1f`", tC);
    drawTextCentered(f, 9, b, tc);
    return;
  }
  float lo = hist[0], hi = hist[0];
  for (int i = 1; i < histN; i++) { lo = min(lo, hist[i]); hi = max(hi, hist[i]); }
  if (hi - lo < 2) { float m = (hi + lo) / 2; lo = m - 1; hi = m + 1; }
  int x0 = MATRIX_W - histN;
  for (int i = 0; i < histN; i++) {
    int top = 15 - lroundf((hist[i] - lo) / (hi - lo) * 9);   // rows 6..15
    CRGB c = tempColor(hist[i]);
    for (int y = top; y < MATRIX_H; y++) f.set(x0 + i, y, dim(c, y == top ? 255 : 30 + (15 - y) * 6));
  }
  snprintf(b, sizeof(b), "%.1f`", tC);
  drawText(f, 0, 0, b, tc);
  drawText(f, MATRIX_W - textWidth("12H"), 0, "12H", dim(rgb(cfg.colText), 120));
}

// ------------------------------------------------------------------ timer
// Timer: H:MM:SS / MM:SS on top, progress bar (remaining time) at the bottom.
static void fmtDuration(char* b, size_t n, uint32_t s) {
  if (s >= 3600) snprintf(b, n, "%u:%02u:%02u", (unsigned)(s / 3600), (unsigned)((s / 60) % 60), (unsigned)(s % 60));
  else snprintf(b, n, "%02u:%02u", (unsigned)(s / 60), (unsigned)(s % 60));
}

void renderTimer(Frame& f, uint32_t left, uint32_t total, bool running, bool paused, uint32_t now) {
  f.clear();
  bool active = running || paused;
  float frac = (active && total) ? (float)left / total : 1.0f;
  char b[24];
  fmtDuration(b, sizeof(b), left);
  CRGB col = !active ? CRGB(255, 160, 40)
           : (left <= 10 && running) ? CRGB(255, 40, 30)
           : hsv((uint8_t)(frac * 96), 220, 255);                // green -> yellow -> red
  bool blinkOff = (paused && ((now / 500) & 1)) || (running && left <= 10 && ((now / 250) & 1) && left > 0);
  int w = time6x10Width(b), x = (MATRIX_W - w) / 2;
  if (!blinkOff) drawTime6x10(f, x, 0, b, col);
  else drawTime6x10(f, x, 0, b, dim(col, 50));

  // progress bar, rows 12..15: lit part = time left, with a moving shimmer
  const int y0 = 12, h = 4;
  float exact = frac * MATRIX_W;
  if (active && running && total) {   // smooth between seconds
    exact = constrain(((float)left - (now % 1000) / 1000.0f) / total * MATRIX_W, 0.0f, (float)MATRIX_W);
  }
  int full = (int)exact;
  for (int xx = 0; xx < MATRIX_W; xx++) {
    CRGB c;
    if (!active) c = dim(col, 25 + scale8(sin8(xx * 6 - now / 8), 40));               // setting: soft wave
    else if (xx < full) c = dim(col, 120 + scale8(sin8(xx * 10 - now / 6), 90));
    else if (xx == full) c = dim(col, (uint8_t)((exact - full) * 230));
    else c = CRGB(10, 10, 12);
    for (int yy = 0; yy < h; yy++) f.set(xx, y0 + yy, (yy == 0 || yy == h - 1) ? dim(c, 150) : c);
  }
  // quarter marks
  for (int q = 1; q < 4; q++) f.set(q * MATRIX_W / 4, y0 + h - 1, CRGB(0, 0, 0));
  if (!active) {   // setting: arrows left/right of the digits = "turn me"
    uint8_t v = 80 + scale8(sin8(now / 6), 150);
    CRGB a(v, v / 2, 0);
    f.set(x - 4, 4, a); f.set(x - 3, 3, a); f.set(x - 3, 5, a);
    f.set(x + w + 3, 4, a); f.set(x + w + 2, 3, a); f.set(x + w + 2, 5, a);
  }
}

// ------------------------------------------------------------------ music
static float lvl[AUDIO_BANDS], peak[AUDIO_BANDS];
static Frame waterfall;

void renderMusic(Frame& f, uint8_t style, uint8_t pal, uint32_t now) {
  float bands[AUDIO_BANDS];
  float loud = audioSpectrum(bands);
  for (int i = 0; i < AUDIO_BANDS; i++) {
    lvl[i] = bands[i] > lvl[i] ? bands[i] : lvl[i] * 0.85f;   // fast up, smooth down
    peak[i] = max(peak[i] - 0.015f, lvl[i]);
  }
  f.clear();
  switch (style % MUSIC_STYLES) {
    case 0: {  // BARS: 16 bars, gradient by height, falling peak dots
      for (int i = 0; i < 16; i++) {
        int b = i * AUDIO_BANDS / 16;
        int h = lroundf(lvl[b] * MATRIX_H);
        for (int k = 0; k < h; k++) f.rect(i * 3, MATRIX_H - 1 - k, 2, 1, palette(pal, k * 255 / (MATRIX_H - 1), now));
        int py = MATRIX_H - 1 - lroundf(peak[b] * (MATRIX_H - 1));
        if (peak[b] > 0.05f) f.rect(i * 3, py, 2, 1, CRGB(200, 200, 200));
      }
      break;
    }
    case 1: {  // MIRROR: from the centre out and up/down, background breathes with loudness
      CRGB glow = dim(palette(pal, 30, now), (uint8_t)(loud * 45));
      for (int y = 0; y < MATRIX_H; y++) for (int x = 0; x < MATRIX_W; x++) f.px[y][x] = glow;
      for (int i = 0; i < AUDIO_BANDS; i++) {
        int h = lroundf(lvl[i] * 8);
        CRGB c = palette(pal, i * 255 / AUDIO_BANDS, now);
        for (int k = 0; k < h; k++) {
          CRGB cc = dim(c, 255 - k * 20);
          f.set(23 - i, 7 - k, cc); f.set(23 - i, 8 + k, cc);
          f.set(24 + i, 7 - k, cc); f.set(24 + i, 8 + k, cc);
        }
      }
      break;
    }
    default: {  // WATERFALL: spectrogram scrolling left, bass at the bottom
      static uint32_t lastShift = 0;
      if (now - lastShift >= 40) {
        lastShift = now;
        for (int y = 0; y < MATRIX_H; y++) {
          memmove(&waterfall.px[y][0], &waterfall.px[y][1], sizeof(CRGB) * (MATRIX_W - 1));
          int b = (MATRIX_H - 1 - y) * AUDIO_BANDS / MATRIX_H;
          float v = lvl[b];
          waterfall.px[y][MATRIX_W - 1] = dim(palette(pal, (uint8_t)(v * 255), now), (uint8_t)(v * 255));
        }
      }
      f = waterfall;
      break;
    }
  }
}
