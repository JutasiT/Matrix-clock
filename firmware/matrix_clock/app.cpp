#include "app.h"
#include "config.h"
#include "settings.h"
#include "display.h"
#include "sensors.h"
#include "knobs.h"
#include "weather.h"
#include "faces.h"
#include "anim.h"
#include "buzzer.h"
#include "online.h"

// ------------------------------------------------------------------ state
static Mode  mode = M_ACTIVE;
static Force force = F_AUTO;
static uint32_t forceMs = 0;
static bool  testOn = false;
static char  banner[96] = "";
static char  osd[24] = "";
static uint32_t osdUntil = 0;
static bool  osdBar = false;          // brightness bar under the OSD text

struct Alert {
  char text[64];
  uint32_t color;
  uint32_t created;
  uint32_t lastPlayed;
  bool sticky;
  bool shown;
};
static const int MAX_ALERTS = 4;
static Alert alerts[MAX_ALERTS];
static int nAlerts = 0;
static int playing = -1;
static uint32_t playStart = 0;

// timer
static uint32_t timerEndMs = 0;       // running: millis() when it fires
static uint32_t timerTotalS = 0;
static uint32_t timerPausedLeft = 0;  // paused: seconds left (0 = not paused)

// apps + carousel
enum Item : uint8_t { C_CLOCK, C_WNOW, C_W12, C_INDOOR, C_INFO, C_TIMER, C_COUNT };
static uint8_t item = C_CLOCK;
static uint32_t itemStart = 0;
static uint32_t peekUntil = 0;        // app shown for a while in movie/night mode
static uint32_t briUiUntil = 0;       // knob 2 adjusts brightness until then
static bool slidePending = false;
static uint32_t transStart = 0;
static bool inTransition = false;

static uint32_t saveAt = 0;
static bool rainAlerted = false;
static uint32_t lastWeatherMs = 0;

static Frame fa, fb, out;

// ------------------------------------------------------------------ small helpers
static bool inWindow(int m, int start, int end) {
  return start <= end ? (m >= start && m < end) : (m >= start || m < end);
}

const char* modeName(Mode m) {
  static const char* n[] = {"away", "active", "movie", "night"};
  return n[m];
}
const char* forceName(Force f) {
  static const char* n[] = {"auto", "active", "movie", "night", "off"};
  return n[f];
}
const char* appName(uint8_t a) {
  static const char* en[A_COUNT] = {"CLOCK", "WEATHER", "INDOOR", "TIMER", "STOPWATCH", "MUSIC", "METRO", "STOCKS",
                                     "AIR", "COUNTDOWN", "LIFE", "AUTO"};
  static const char* hu[A_COUNT] = {"ORA", "IDOJARAS", "BENT", "IDOZITO", "STOPPER", "ZENE", "METRO", "TOZSDE",
                                     "LEVEGO", "SZAMLALO", "ELET", "AUTO"};
  if (a == A_METRO && cfg.bkkLabel.length() && cfg.bkkLabel != "M3") return "TRANSIT";
  return (cfg.lang ? hu : en)[a % A_COUNT];
}

void appOsd(const char* text) {
  strlcpy(osd, text, sizeof(osd));
  osdUntil = millis() + 900;
  osdBar = false;
}
void appBanner(const char* text) { strlcpy(banner, text, sizeof(banner)); }
void appTestPattern(bool on) { testOn = on; }
bool appTestPatternOn() { return testOn; }
void appSaveSoon() { saveAt = millis() + 5000; }

// ------------------------------------------------------------------ alerts
void appNotify(const char* text, uint32_t color, bool sticky) {
  if (nAlerts == MAX_ALERTS) {
    memmove(&alerts[0], &alerts[1], sizeof(Alert) * (MAX_ALERTS - 1));
    nAlerts--;
    playing = -1;
  }
  Alert& a = alerts[nAlerts++];
  strlcpy(a.text, text, sizeof(a.text));
  for (char* p = a.text; *p; p++) *p = toupper(*p);
  a.color = color;
  a.created = millis();
  a.lastPlayed = 0;
  a.sticky = sticky;
  a.shown = false;
}

void appDismiss() { nAlerts = 0; playing = -1; buzzerStop(); }
int appAlertCount() { return nAlerts; }

static void expireAlerts() {
  uint32_t now = millis();
  for (int i = 0; i < nAlerts;) {
    if (!alerts[i].sticky && alerts[i].shown && now - alerts[i].created > 30UL * 60 * 1000) {
      memmove(&alerts[i], &alerts[i + 1], sizeof(Alert) * (nAlerts - i - 1));
      nAlerts--;
      playing = -1;
    } else i++;
  }
}

// ------------------------------------------------------------------ timer
void appStartTimer(uint32_t s) {
  timerPausedLeft = 0;
  timerTotalS = s;
  timerEndMs = s ? millis() + s * 1000UL : 0;
}
uint32_t appTimerLeft() {
  if (timerPausedLeft) return timerPausedLeft;
  if (!timerEndMs) return 0;
  int32_t left = (int32_t)(timerEndMs - millis());
  return left > 0 ? (left + 999) / 1000 : 0;
}
void appTimerPause() {
  if (timerEndMs) { timerPausedLeft = max<uint32_t>(appTimerLeft(), 1); timerEndMs = 0; }
  else if (timerPausedLeft) { timerEndMs = millis() + timerPausedLeft * 1000UL; timerPausedLeft = 0; }
}
uint32_t appTimerTotal() { return timerTotalS; }
bool appTimerRunning() { return timerEndMs != 0; }
bool appTimerPaused() { return timerPausedLeft != 0; }

static void timerAdjust(int minutes) {
  int32_t left = (int32_t)appTimerLeft() + minutes * 60;
  left = constrain(left, 10, 600 * 60);
  if (timerPausedLeft) timerPausedLeft = left;
  else timerEndMs = millis() + left * 1000UL;
  timerTotalS = max<uint32_t>(timerTotalS, left);
}

// ------------------------------------------------------------------ stopwatch
static uint32_t swStart = 0, swAccum = 0, swLastLap = 0, swLapShowUntil = 0, swLapMs = 0;
static bool swRun = false;
static int swLaps = 0;
uint32_t appSwMs() { return swAccum + (swRun ? millis() - swStart : 0); }
bool appSwRunning() { return swRun; }
void appSwStartStop() {
  if (swRun) { swAccum += millis() - swStart; swRun = false; buzzerPlay(SND_STOP); }
  else { swStart = millis(); swRun = true; buzzerPlay(SND_START); }
}
void appSwLap() {
  if (!swRun) return;
  uint32_t t = appSwMs();
  swLapMs = t - swLastLap; swLastLap = t; swLaps++;
  swLapShowUntil = millis() + 2500;
  buzzerPlay(SND_LAP);
}
void appSwReset() { swRun = false; swAccum = 0; swLastLap = 0; swLaps = 0; swLapShowUntil = 0; buzzerPlay(SND_BEEP); }

static uint8_t stockIdx = 0;
static uint32_t stockShown = 0;

// ------------------------------------------------------------------ modes
static Mode autoMode() {
  uint32_t now = millis();
  if (now - sens.lastPresentMs > cfg.awayDelayS * 1000UL) return M_AWAY;

  struct tm t;
  if (cfg.autoNight && localNow(t) && inWindow(t.tm_hour * 60 + t.tm_min, cfg.nightStart, cfg.nightEnd))
    return M_NIGHT;

  // dark room with hysteresis and dwell time; never while the music app is on
  static bool dark = false;
  static uint32_t candSince = 0;
  if (cfg.autoMovie && sens.lightOk && sens.lux >= 0) {
    bool want = dark ? (sens.lux < cfg.movieLuxOff) : (sens.lux < cfg.movieLuxOn);
    if (want != dark) {
      if (!candSince) candSince = now;
      if (now - candSince > (want ? 60000UL : 20000UL)) { dark = want; candSince = 0; }
    } else candSince = 0;
    if (dark && cfg.app != A_MUSIC) return M_MOVIE;
  }
  return M_ACTIVE;
}

static void updateMode() {
  uint32_t now = millis();
  Mode a = autoMode();
  if (force != F_AUTO && force != F_OFF) {
    if (now - forceMs > 6UL * 3600 * 1000 || a == M_AWAY) force = F_AUTO;
  }
  Mode m;
  switch (force) {
    case F_ACTIVE: m = M_ACTIVE; break;
    case F_MOVIE:  m = M_MOVIE; break;
    case F_NIGHT:  m = M_NIGHT; break;
    case F_OFF:    m = M_AWAY; break;
    default:       m = a;
  }
  if (m != mode) {
    Serial.printf("[mode] %s -> %s\n", modeName(mode), modeName(m));
    if (m == M_ACTIVE) for (int i = 0; i < nAlerts; i++) alerts[i].shown = false;   // replay missed
    if (mode == M_AWAY && m == M_ACTIVE && cfg.animations) animTrigger(EV_ARRIVE);   // welcome back
    mode = m;
    peekUntil = 0;
  }
}

Mode appMode() { return mode; }
Force appForce() { return force; }

void appSetForce(Force f) {
  force = f;
  forceMs = millis();
  if (f != F_AUTO && f != F_OFF) {
    Mode want = f == F_ACTIVE ? M_ACTIVE : f == F_MOVIE ? M_MOVIE : M_NIGHT;
    if (want == autoMode()) force = F_AUTO;
  }
  sens.lastPresentMs = millis();
  appOsd(force == F_AUTO ? "AUTO" : f == F_MOVIE ? "MOVIE" : f == F_NIGHT ? "NIGHT" : f == F_OFF ? "OFF" : "ACTIVE");
}

// ------------------------------------------------------------------ apps
static bool itemEnabled(uint8_t i) {
  Weather w = weatherGet();
  switch (i) {
    case C_CLOCK:  return cfg.pgClock > 0;
    case C_WNOW:   return cfg.pgWeather > 0 && w.valid;
    case C_W12:    return cfg.pgForecast > 0 && w.valid;
    case C_INDOOR: return cfg.pgIndoor > 0 && !isnan(sens.tempC);
    case C_INFO:   return cfg.pgDate > 0;
    case C_TIMER:  return appTimerRunning() || appTimerPaused();
  }
  return false;
}

static uint32_t itemDuration(uint8_t i) {
  switch (i) {
    case C_CLOCK:  return cfg.pgClock * 1000UL;
    case C_WNOW:   return cfg.pgWeather * 1000UL;
    case C_W12:    return cfg.pgForecast * 1000UL;
    case C_INDOOR: return cfg.pgIndoor * 1000UL;
    case C_INFO:   return cfg.pgDate * 1000UL;
  }
  return 5000;
}

static void startSlide() {
  fa = out;             // slide away from whatever is on screen now
  transStart = millis();
  inTransition = true;
}

static void stepItem(int dir) {
  uint8_t next = item;
  for (int i = 0; i < C_COUNT; i++) {
    next = (next + C_COUNT + dir) % C_COUNT;
    if (itemEnabled(next)) break;
  }
  if (next != item) { item = next; startSlide(); }
  itemStart = millis();
}

static void renderApp(Frame& f, uint32_t now) {
  Weather w;
  switch (cfg.app) {
    case A_CLOCK:   renderClockFace(f, cfg.face, cfg.theme, now); break;
    case A_WEATHER: w = weatherGet(); renderWeather(f, cfg.wView, w, now); break;
    case A_INDOOR:  renderIndoor(f, cfg.iView, now); break;
    case A_TIMER: {
      uint32_t left = (appTimerRunning() || appTimerPaused()) ? appTimerLeft() : cfg.timerMin * 60UL;
      renderTimer(f, left, timerTotalS, appTimerRunning(), appTimerPaused(), now);
      break;
    }
    case A_MUSIC:   renderMusic(f, cfg.mStyle, cfg.mPal, now); break;
    case A_STOPWATCH: renderStopwatch(f, appSwMs(), swRun, swLaps, swLapMs, now < swLapShowUntil, now); break;
    case A_METRO:   renderMetro(f, now); break;
    case A_STOCKS:
      if (now - stockShown > 6000) { stockShown = now; if (stockShown > 6000) stockIdx++; }   // next symbol every 6 s
      renderStocks(f, stockIdx, now);
      break;
    case A_AIR:     renderAir(f, now); break;
    case A_COUNTDOWN: renderCountdown(f, now); break;
    case A_LIFE:    renderLife(f, now); break;
    default:
      switch (item) {
        case C_CLOCK:  renderClockFace(f, cfg.face, cfg.theme, now); break;
        case C_WNOW:   w = weatherGet(); renderWeather(f, 0, w, now); break;
        case C_W12:    w = weatherGet(); renderWeather(f, 1, w, now); break;
        case C_INDOOR: renderIndoor(f, 0, now); break;
        case C_INFO:   renderClockFace(f, 5, cfg.theme, now); break;
        default:       renderTimer(f, appTimerLeft(), timerTotalS, appTimerRunning(), appTimerPaused(), now);
      }
  }
}

void appSelect(uint8_t a) {
  cfg.app = a % A_COUNT;
  item = C_CLOCK;
  itemStart = millis();
  appOsd(appName(cfg.app));
  slidePending = true;          // slide from the name into the app
  appSaveSoon();
}

const char* appDetail() {
  static char b[40];
  switch (cfg.app) {
    case A_CLOCK:   snprintf(b, sizeof(b), "%s / %s", clockFaceName(cfg.face), clockThemeName(cfg.theme)); break;
    case A_WEATHER: snprintf(b, sizeof(b), "%s", weatherViewName(cfg.wView)); break;
    case A_INDOOR:  snprintf(b, sizeof(b), "%s", indoorViewName(cfg.iView)); break;
    case A_TIMER:   snprintf(b, sizeof(b), "%s", appTimerRunning() ? "RUNNING" : appTimerPaused() ? "PAUSED" : "SET"); break;
    case A_MUSIC:   snprintf(b, sizeof(b), "%s / PALETTE %d", musicStyleName(cfg.mStyle), cfg.mPal + 1); break;
    case A_STOPWATCH: snprintf(b, sizeof(b), "%s / %d LAPS", swRun ? "RUNNING" : appSwMs() ? "STOPPED" : "READY", swLaps); break;
    case A_METRO:   snprintf(b, sizeof(b), "%s", cfg.bkkStop.c_str()); break;
    case A_STOCKS:  { Stocks st = stocksGet(); snprintf(b, sizeof(b), "%s", st.n ? st.s[stockIdx % st.n].sym : "-"); break; }
    case A_AIR:     snprintf(b, sizeof(b), "EUROPEAN AQI"); break;
    case A_COUNTDOWN: snprintf(b, sizeof(b), "%s %02d-%02d", cfg.cdName.c_str(), cfg.cdMonth, cfg.cdDay); break;
    case A_LIFE:    snprintf(b, sizeof(b), "SPEED %d", cfg.lifeSpeed + 1); break;
    default:        snprintf(b, sizeof(b), "CAROUSEL"); break;
  }
  return b;
}

static uint8_t wrap(uint8_t v, int d, int n) { return (uint8_t)((((int)v + d) % n + n) % n); }

void appControlTurn(int steps) {
  switch (cfg.app) {
    case A_CLOCK:
      cfg.face = wrap(cfg.face, steps, CLOCK_FACES);
      appOsd(clockFaceName(cfg.face)); osdUntil = millis() + 500;
      break;
    case A_WEATHER: cfg.wView = wrap(cfg.wView, steps, WEATHER_VIEWS); startSlide(); break;
    case A_INDOOR:  cfg.iView = wrap(cfg.iView, steps, INDOOR_VIEWS); startSlide(); break;
    case A_MUSIC:
      cfg.mStyle = wrap(cfg.mStyle, steps, MUSIC_STYLES);
      appOsd(musicStyleName(cfg.mStyle)); osdUntil = millis() + 500;
      break;
    case A_TIMER:
      if (appTimerRunning() || appTimerPaused()) timerAdjust(steps);
      else {
        int m = cfg.timerMin;
        for (int i = 0; i < abs(steps); i++) {
          if (steps > 0) m += m >= 10 ? 5 : 1;
          else m -= m > 10 ? 5 : 1;
        }
        cfg.timerMin = constrain(m, 1, 180);
      }
      break;
    case A_STOPWATCH: if (swRun) appSwLap(); else if (appSwMs()) appSwReset(); break;
    case A_STOCKS:  stockIdx += steps > 0 ? 1 : -1; stockShown = millis(); startSlide(); break;
    case A_LIFE:
      cfg.lifeSpeed = constrain(cfg.lifeSpeed + (steps > 0 ? 1 : -1), 0, LIFE_SPEEDS - 1);
      { char o[12]; snprintf(o, sizeof(o), "SPEED %d", cfg.lifeSpeed + 1); appOsd(o); osdUntil = millis() + 600; }
      break;
    case A_METRO: case A_AIR: case A_COUNTDOWN: break;
    default: stepItem(steps > 0 ? 1 : -1); break;
  }
  appSaveSoon();
}

void appControlPress() {
  switch (cfg.app) {
    case A_CLOCK:
      cfg.theme = (cfg.theme + 1) % CLOCK_THEMES;
      appOsd(clockThemeName(cfg.theme)); osdUntil = millis() + 500;
      break;
    case A_WEATHER: weatherRefreshNow(); appOsd(cfg.lang ? "FRISSITES" : "UPDATING"); break;
    case A_INDOOR:  cfg.iView = (cfg.iView + 1) % INDOOR_VIEWS; startSlide(); break;
    case A_TIMER:
      if (appTimerRunning() || appTimerPaused()) { appTimerPause(); buzzerPlay(appTimerRunning() ? SND_START : SND_STOP); }
      else { appStartTimer(cfg.timerMin * 60UL); buzzerPlay(SND_START); }
      break;
    case A_MUSIC:   cfg.mPal = (cfg.mPal + 1) % MUSIC_PALS; break;
    case A_STOPWATCH: appSwStartStop(); break;
    case A_METRO: case A_STOCKS: case A_AIR: onlineRefreshNow(); appOsd(cfg.lang ? "FRISSITES" : "UPDATING"); break;
    case A_COUNTDOWN: break;
    case A_LIFE:    lifeReseed(); break;
    default:        stepItem(1); break;
  }
  appSaveSoon();
}

// ------------------------------------------------------------------ knobs
static bool calm() { return (mode == M_MOVIE || mode == M_NIGHT) && millis() > peekUntil; }

static void showBrightness() {
  char b[12];
  snprintf(b, sizeof(b), "BRI %+d", cfg.briOffset);
  appOsd(b);
  osdBar = true;
  osdUntil = briUiUntil;
}

static uint8_t nextEnabledApp(uint8_t a, int dir) {
  for (int i = 0; i < A_COUNT; i++) {
    a = (a + A_COUNT + dir) % A_COUNT;
    if (a == A_CLOCK || (cfg.appMask & (1UL << a))) return a;
  }
  return A_CLOCK;
}

static void handleKnobs() {
  KnobInput k = knobsPoll();
  if (k.ev == K_NONE) return;
  uint32_t now = millis();

  if (buzzerAlarmOn()) {                       // ringing: any touch silences it (and clears TIME UP)
    buzzerStop();
    appDismiss();
    return;
  }
  if (cfg.keyClick && (k.ev == K_LEFT_TURN || k.ev == K_RIGHT_TURN) && mode == M_ACTIVE) buzzerPlay(SND_CLICK);

  if (mode == M_AWAY) {                        // any touch wakes it up
    sens.lastPresentMs = now;
    if (force == F_OFF) force = F_AUTO;
    return;
  }

  // In movie/night mode the first touch of knob 2 only "peeks" (shows the
  // app for 15 s) or dismisses an alert; knob 1 turning switches app + peeks.
  if ((mode == M_MOVIE || mode == M_NIGHT) && now >= briUiUntil &&
      (k.ev == K_LEFT_TURN || k.ev == K_RIGHT_TURN || k.ev == K_RIGHT_PRESS)) {
    bool wasCalm = calm();
    peekUntil = now + 15000;
    if (wasCalm && k.ev != K_LEFT_TURN) {
      if (k.ev == K_RIGHT_PRESS && nAlerts) { appDismiss(); appOsd("OK"); }
      return;
    }
  }

  // brightness adjust: hold knob 2, then turn either knob
  if (now < briUiUntil) {
    if (k.ev == K_RIGHT_TURN || k.ev == K_LEFT_TURN) {
      cfg.briOffset = constrain(cfg.briOffset + k.steps, -8, 8);
      briUiUntil = now + 3000;
      showBrightness();
      appSaveSoon();
      return;
    }
    if (k.ev == K_RIGHT_PRESS || k.ev == K_LEFT_PRESS) { briUiUntil = 0; osdUntil = 0; return; }
  }

  switch (k.ev) {
    case K_LEFT_TURN:
      appSelect(nextEnabledApp(cfg.app, k.steps > 0 ? 1 : -1));
      break;
    case K_LEFT_PRESS:
      appSetForce(mode == M_MOVIE ? F_ACTIVE : F_MOVIE);
      break;
    case K_LEFT_LONG:
      appSetForce(mode == M_NIGHT ? F_ACTIVE : F_NIGHT);
      break;
    case K_RIGHT_TURN:
      appControlTurn(k.steps);
      break;
    case K_RIGHT_PRESS:
      if (nAlerts) { appDismiss(); appOsd("OK"); }
      else appControlPress();
      break;
    case K_RIGHT_LONG:
      if (cfg.app == A_STOPWATCH && (swRun || appSwMs())) {
        appSwReset();
        appOsd(cfg.lang ? "NULLAZVA" : "RESET");
      } else if (cfg.app == A_TIMER && (appTimerRunning() || appTimerPaused())) {
        appStartTimer(0);
        appOsd(cfg.lang ? "LEALLITVA" : "STOPPED");
      } else {
        briUiUntil = now + 3000;
        showBrightness();
      }
      break;
    default: break;
  }
}

// ------------------------------------------------------------------ overlays
static void drawAlertDot(Frame& f, uint32_t now) {
  if (!nAlerts) return;
  uint8_t pulse = 80 + (sin8(now / 8) * 175 / 255);
  CRGB c = rgb(alerts[nAlerts - 1].color);
  c.nscale8(pulse);
  f.set(MATRIX_W - 2, 0, CRGB(0, 0, 0));   // small dark gap so it reads on lit faces
  f.set(MATRIX_W - 1, 1, CRGB(0, 0, 0));
  f.set(MATRIX_W - 1, 0, c);
}

static bool playAlerts(Frame& f, uint32_t now) {
  if (playing < 0) {
    for (int i = 0; i < nAlerts; i++) {
      bool replay = alerts[i].sticky && now - alerts[i].lastPlayed > 60000;
      if (!alerts[i].shown || replay) { playing = i; playStart = now; break; }
    }
    if (playing < 0) return false;
  }
  Alert& a = alerts[playing];
  int w = textWidth(a.text, 2);
  int span = MATRIX_W + w;
  int px = (now - playStart) * 30 / 1000;
  if (px > span * 2) { a.shown = true; a.lastPlayed = now; playing = -1; return false; }
  CRGB c = rgb(a.color);
  // lit, slowly moving background in the alert colour; text cut out of it
  for (int y = 0; y < MATRIX_H; y++)
    for (int x = 0; x < MATRIX_W; x++) f.px[y][x] = dim(c, 50 + scale8(sin8(x * 6 - now / 4), 60));
  drawText(f, MATRIX_W - (px % span), 3, a.text, CRGB(0, 0, 0), 2);
  return true;
}

static void drawOsd(Frame& f, CRGB c) {
  f.clear();
  drawTextCentered(f, osdBar ? 2 : 5, osd, c);
  if (osdBar) {
    for (int i = 0; i < 17; i++) {
      bool on = i <= cfg.briOffset + 8;
      f.rect(7 + i * 2, 10, 1, 3, on ? dim(c, 120 + i * 8) : CRGB(12, 12, 12));
    }
  } else {
    int w = textWidth(osd);
    f.hline((MATRIX_W - w) / 2, 11, w, dim(c, 90));
  }
}

// ------------------------------------------------------------------ brightness
static uint8_t targetBrightness() {
  int b;
  switch (mode) {
    case M_AWAY:  return 0;
    case M_MOVIE: b = cfg.briMovie + cfg.briOffset; break;
    case M_NIGHT: b = cfg.briNight + cfg.briOffset / 2; break;
    default: {
      float base;
      if (sens.lightOk && sens.lux >= 0) {
        float t = constrain(log10f(sens.lux + 1.0f) / 3.0f, 0.0f, 1.0f);   // 1000 lx = max
        base = cfg.briMin + t * (cfg.briMax - cfg.briMin);
      } else base = (cfg.briMin + cfg.briMax) / 2.0f;
      b = lroundf(base * powf(1.25f, cfg.briOffset));
    }
  }
  return constrain(b, 1, 255);
}

// ------------------------------------------------------------------ main loop
void appBegin() {
  itemStart = millis();
  if (cfg.app >= A_COUNT) cfg.app = A_CLOCK;
}

static void checkWeatherAlerts() {
  Weather w = weatherGet();
  if (!w.valid || w.fetchedMs == lastWeatherMs) return;
  lastWeatherMs = w.fetchedMs;
  if (!cfg.rainAlert) return;
  bool rainingNow = (w.code >= 51 && w.code <= 67) || (w.code >= 80 && w.code <= 82) || w.code >= 95;
  int soon = max(w.hourRainProb[0], w.hourRainProb[1]);
  if (!rainAlerted && !rainingNow && soon >= 60) {
    appNotify(cfg.lang ? "ESO JON" : "RAIN SOON", 0x3C78FF, false);
    rainAlerted = true;
  }
  if (soon < 30) rainAlerted = false;
}

// Room light switched on/off: a jump of 4x against a slow baseline (~5 s).
static void checkLightEvents(uint32_t now) {
  static float base = -1;
  static uint32_t lastEv = 0;
  if (!sens.lightOk || sens.lux < 0) return;
  float l = sens.lux;
  if (base < 0) base = l;
  if (cfg.animations && mode == M_ACTIVE && now - lastEv > 20000) {
    if (l > max(base * 4, base + 25)) { animTrigger(EV_LIGHT_ON); lastEv = now; base = l; }
    else if (base > 25 && l < base / 4) { animTrigger(EV_LIGHT_OFF); lastEv = now; base = l; }
  }
  base += (l - base) * 0.004f;
}

void appLoop() {
  static uint32_t lastFrame = 0;
  uint32_t now = millis();
  handleKnobs();
  buzzerLoop();
  if (now - lastFrame < FRAME_MS) return;
  lastFrame = now;

  updateMode();
  expireAlerts();
  checkWeatherAlerts();
  checkLightEvents(now);
  indoorHistoryTick();
  if (saveAt && now > saveAt) { settingsSave(); saveAt = 0; }
  if (timerEndMs && (int32_t)(now - timerEndMs) >= 0) {
    timerEndMs = 0;
    appNotify(cfg.lang ? "LEJART AZ IDO" : "TIME UP", 0xFF8C00, true);
    buzzerPlay(SND_ALARM);
  }

  Frame& f = out;
  if (testOn) {
    drawTestPattern(f, now);
    displayShow(f, min<uint8_t>(cfg.briMax, 40), true);
    return;
  }
  if (banner[0]) {
    f.clear();
    int w = textWidth(banner), span = MATRIX_W + w;
    drawText(f, MATRIX_W - (int)((now / 40) % span), 5, banner, rgb(cfg.colText));
    displayShow(f, 30, true);
    return;
  }

  bool osdOn = now < osdUntil;
  if (!osdOn && slidePending) { slidePending = false; startSlide(); }

  if (mode == M_AWAY) {
    f.clear();
  } else if (calm()) {
    // calm: big clock only, one colour, nothing moves; alerts are a single dot
    CRGB c = rgb(mode == M_MOVIE ? cfg.colMovie : cfg.colNight);
    if (osdOn) drawOsd(f, c);
    else renderCalmClock(f, c);
    drawAlertDot(f, now);
  } else if (osdOn) {
    drawOsd(f, mode == M_ACTIVE ? rgb(cfg.colText) : rgb(mode == M_MOVIE ? cfg.colMovie : cfg.colNight));
  } else if (mode == M_ACTIVE && playAlerts(f, now)) {
    // an alert is scrolling
  } else {
    if (cfg.app == A_AUTO && !inTransition) {
      if (!itemEnabled(item)) { item = C_CLOCK; itemStart = now; }
      else if (now - itemStart > itemDuration(item)) stepItem(1);
    }
    if (inTransition) {
      uint32_t dt = now - transStart;
      if (dt >= 320) inTransition = false;
      else {
        renderApp(fb, now);
        float p = dt / 320.0f;
        p = p * p * (3 - 2 * p);
        int off = lroundf(p * MATRIX_H);
        for (int y = 0; y < MATRIX_H; y++) {
          int ya = y + off, yb = y + off - MATRIX_H;
          for (int x = 0; x < MATRIX_W; x++) f.px[y][x] = ya < MATRIX_H ? fa.px[ya][x] : fb.px[yb][x];
        }
      }
    }
    if (!inTransition) renderApp(f, now);
    drawAlertDot(f, now);
  }
  if (mode == M_ACTIVE && !calm()) animApply(f, now);   // never in movie / night / away

  // movie/night keep their own brightness, also during a peek
  displayShow(f, targetBrightness(), mode == M_ACTIVE);
}
