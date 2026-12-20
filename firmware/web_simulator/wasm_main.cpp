// Browser simulator: compiles the REAL firmware app code (app, faces, anim, gfx, audio)
// to WebAssembly. Hardware (LEDs, sensors, knobs, Wi-Fi, weather download) is replaced
// by the small stand-ins below, driven from the web page.
// Build: see build.sh
#include <emscripten/emscripten.h>
#define SIM 1
#include "../matrix_clock/gfx.cpp"
#include "../matrix_clock/settings.h"
#include "../matrix_clock/sensors.h"
#include "../matrix_clock/display.h"
#include "../matrix_clock/knobs.h"
#include "../matrix_clock/weather.h"
#include "../matrix_clock/online.h"

uint32_t g_ms = 1000; SerialStub Serial; Settings cfg; SensorState sens;

// ---- display: keep the last frame + brightness for the page
static Frame shown; static uint8_t shownBri = 0;
static uint8_t rgbOut[MATRIX_W * MATRIX_H * 3];
void displayShow(const Frame& f, uint8_t b, bool) { shown = f; shownBri = b; }
void drawTestPattern(Frame& f, uint32_t ms) {
  for (int y = 0; y < MATRIX_H; y++) for (int x = 0; x < MATRIX_W; x++)
    f.set(x, y, (x / 16 == 0) ? CRGB(255, 0, 0) : (x / 16 == 1) ? CRGB(0, 255, 0) : CRGB(0, 0, 255));
  f.set((ms / 50) % MATRIX_W, 0, CRGB(255, 255, 255));
}
void settingsSave() {}

// ---- knobs: a small queue filled by the page
static KnobInput q[32]; static int qh = 0, qt = 0;
KnobInput knobsPoll() { if (qh == qt) return KnobInput(); KnobInput k = q[qh]; qh = (qh + 1) % 32; return k; }

// ---- sensors (set from the page)
const char* climateName() { return "SHT4x (sim)"; }
static float micLevel = 0.5f; static bool music = false;
void micSnapshot(float* out, int n) {   // synthetic music: kick drum + bass + moving melody + hi-hat
  for (int i = 0; i < n; i++) {
    if (!music) { out[i] = micLevel * 0.002f * ((rand() % 2000) / 1000.0f - 1); continue; }
    float t = (g_ms * 16 + i) / 16000.0f;
    float beat = fmodf(g_ms / 500.0f, 1.0f);
    float kick = (beat < 0.15f) ? (1 - beat / 0.15f) : 0;
    float mel = 440.0f * powf(2.0f, (int)(3 * sinf(g_ms / 1100.0f) + 4 * sinf(g_ms / 2900.0f)) / 12.0f);
    float noise = (rand() % 2000) / 1000.0f - 1;
    out[i] = micLevel * (0.35f * kick * sinf(2 * PI * 60 * t)
           + 0.15f * sinf(2 * PI * 110 * t) * (0.6f + 0.4f * sinf(g_ms / 900.0f))
           + 0.10f * sinf(2 * PI * mel * t) + 0.05f * sinf(2 * PI * 2 * mel * t) + 0.03f * sinf(2 * PI * 3 * mel * t)
           + 0.04f * sinf(2 * PI * (1800 + 900 * sinf(g_ms / 1700.0f)) * t) * (0.5f + 0.5f * sinf(g_ms / 400.0f))
           + noise * (((beat > 0.5f && beat < 0.58f) ? 0.10f : 0.0f) + 0.015f));
  }
}

// ---- weather (set from the page)
Weather W; Weather weatherGet() { return W; }
void weatherRefreshNow() {}
const char* weatherText(int c, uint8_t lang) {
  if (c == 0) return lang ? "DERULT" : "CLEAR";
  if (c <= 2) return lang ? "FELHOS" : "CLOUDS";
  if (c == 3) return lang ? "BORULT" : "GREY";
  if (c == 45 || c == 48) return lang ? "KOD" : "FOG";
  if (c >= 51 && c <= 67) return lang ? "ESO" : "RAIN";
  if (c >= 71 && c <= 77) return lang ? "HO" : "SNOW";
  if (c >= 80 && c <= 82) return lang ? "ZAPOR" : "SHOWERS";
  if (c >= 95) return lang ? "VIHAR" : "STORM";
  return "?";
}

// ---- time: the page gives "local wall clock" seconds; TZ is UTC inside the sim
static double clockBase = 1797771937; static uint32_t clockBaseMs = 1000; static double speed = 1;
time_t time(time_t*) { return (time_t)(clockBase + (g_ms - clockBaseMs) / 1000.0 * speed); }

// ---- online data: demo values (the real clock downloads them)
static int simAqi = 32;
void onlineRefreshNow() {}
void asciiUpper(const char* in, char* out, size_t n) { strncpy(out, in, n); out[n - 1] = 0; }
Departures departuresGet() {
  Departures d; d.ok = true; d.n = 3; strcpy(d.headsign, "UJPEST-KOZPONT");
  time_t now = time(nullptr);
  // a train every 4 or 6 minutes
  time_t base = now - now % 600;
  static const int offs[] = {75, 315, 675, 915, 1275, 1515};
  int k = 0;
  for (int i = 0; i < 6 && k < 3; i++) if (base + offs[i] > now) { d.when[k] = base + offs[i]; d.live[k] = (k != 2); k++; }
  return d;
}
Stocks stocksGet() {
  static Stocks st; static bool init = false;
  if (!init) {
    init = true;
    const char* sym[] = {"AAPL", "MSFT", "NVDA", "OTP"};
    const float base[] = {231.4f, 452.8f, 138.2f, 24850.0f};
    st.n = 4;
    for (int i = 0; i < 4; i++) {
      Stock& s = st.s[i]; strcpy(s.sym, sym[i]); s.ok = true; s.prevClose = base[i];
      float p = base[i];
      for (int k = 0; k < STOCK_HIST; k++) { p *= 1 + ((rand() % 1000) / 1000.0f - (i == 2 ? 0.53f : 0.47f)) * 0.006f; s.hist[k] = p; }
      s.histN = STOCK_HIST; s.price = p; s.change = p - base[i]; s.pct = s.change / base[i] * 100;
    }
  }
  return st;
}
Air airGet() { Air a; a.ok = true; a.eaqi = simAqi; a.pm25 = simAqi * 0.4f; a.pm10 = simAqi * 0.7f; return a; }

#include "../matrix_clock/buzzer.cpp"
#include "../matrix_clock/faces_more.cpp"
#include "../matrix_clock/audio.cpp"
#include "../matrix_clock/faces.cpp"
#include "../matrix_clock/anim.cpp"
#include "../matrix_clock/app.cpp"

static void fillWeather(int code, float temp) {
  W.valid = true; W.fetchedMs = g_ms; W.code = code; W.temp = temp; W.feels = temp - 2; W.wind = 12; W.humidity = 70;
  time_t now = time(nullptr); struct tm t; gmtime_r(&now, &t);
  W.isDay = t.tm_hour >= 7 && t.tm_hour < 16;
  W.todayMax = temp + 3; W.todayMin = temp - 4; W.todayCode = code; W.todayRainProb = (code >= 51) ? 80 : 10;
  W.tomorrowMax = temp + 1; W.tomorrowMin = temp - 5; W.tomorrowCode = (code >= 51) ? 3 : 61; W.tomorrowRainProb = (code >= 51) ? 30 : 70;
  W.sunrise = 7 * 60 + 29; W.sunset = 15 * 60 + 56;
  W.hourStart = t.tm_hour;
  for (int i = 0; i < 12; i++) {
    W.hourTemp[i] = temp + 3 * sinf((t.tm_hour + i - 8) / 24.0f * 2 * PI);
    W.hourRainProb[i] = (code >= 51) ? 90 - i * 6 : (i > 6 ? 20 + i * 5 : 5);
    W.hourRain[i] = W.hourRainProb[i] > 50 ? W.hourRainProb[i] / 40.0f : 0;
  }
}

extern "C" {
EMSCRIPTEN_KEEPALIVE void sim_init(double localEpoch) {
  setenv("TZ", "UTC0", 1); tzset();
  clockBase = localEpoch; clockBaseMs = g_ms;
  sens.radarOk = true; sens.present = true; sens.lastPresentMs = g_ms;
  sens.lightOk = true; sens.lux = 150; sens.micOk = true; sens.soundDb = -50;
  sens.climate = 2; sens.tempC = 22.4f; sens.humidity = 45;
  fillWeather(2, 3.5f);
  appBegin();
}
// advance simulated time by ms (in small steps so the app sees every frame)
EMSCRIPTEN_KEEPALIVE void sim_tick(int ms) {
  while (ms > 0) {
    int s = ms > 10 ? 10 : ms; g_ms += s; ms -= s;
    if (sens.present) sens.lastPresentMs = g_ms;
    if (music) sens.soundDb = -20 + 20 * log10f(micLevel + 0.01f); else sens.soundDb = -60;
    sens.soundPeakDb = sens.soundDb;
    appLoop();
  }
}
EMSCRIPTEN_KEEPALIVE uint8_t* sim_frame() {
  int i = 0;
  for (int y = 0; y < MATRIX_H; y++) for (int x = 0; x < MATRIX_W; x++) {
    CRGB c = shown.px[y][x]; rgbOut[i++] = c.r; rgbOut[i++] = c.g; rgbOut[i++] = c.b;
  }
  return rgbOut;
}
EMSCRIPTEN_KEEPALIVE int sim_brightness() { return shownBri; }
EMSCRIPTEN_KEEPALIVE void sim_knob(int ev, int steps) {
  int n = (qt + 1) % 32; if (n == qh) return;
  q[qt].ev = (KnobEvent)ev; q[qt].steps = steps; qt = n;
}
EMSCRIPTEN_KEEPALIVE void sim_presence(int on) {
  sens.present = on;
  if (on) sens.lastPresentMs = g_ms;
  else sens.lastPresentMs = g_ms - cfg.awayDelayS * 1000UL + 3000;   // sim: "away" after 3 s instead of 10 min
}
EMSCRIPTEN_KEEPALIVE void sim_lux(float lux) { sens.lux = lux; }
EMSCRIPTEN_KEEPALIVE void sim_climate(float t, float h) { sens.tempC = t; sens.humidity = h; }
EMSCRIPTEN_KEEPALIVE void sim_mic(int musicOn, float level) { music = musicOn; micLevel = level; }
EMSCRIPTEN_KEEPALIVE void sim_weather(int code, float temp) { fillWeather(code, temp); }
EMSCRIPTEN_KEEPALIVE void sim_set_clock(double localEpoch, double spd) { clockBase = (double)time(nullptr); clockBaseMs = g_ms; if (localEpoch > 0) clockBase = localEpoch; speed = spd; }
EMSCRIPTEN_KEEPALIVE double sim_clock() { return (double)time(nullptr); }
EMSCRIPTEN_KEEPALIVE void sim_force(int f) { appSetForce((Force)f); }
EMSCRIPTEN_KEEPALIVE void sim_notify(const char* text, int color, int sticky) { appNotify(text, (uint32_t)color, sticky); }
EMSCRIPTEN_KEEPALIVE void sim_anim(int s) { animPlay(s); }
EMSCRIPTEN_KEEPALIVE void sim_timer(int sec) { appStartTimer(sec); }
EMSCRIPTEN_KEEPALIVE void sim_lang(int l) { cfg.lang = l; }
EMSCRIPTEN_KEEPALIVE void sim_animations(int on) { cfg.animations = on; }
EMSCRIPTEN_KEEPALIVE int sim_mode() { return appMode(); }
EMSCRIPTEN_KEEPALIVE int sim_force_get() { return appForce(); }
EMSCRIPTEN_KEEPALIVE int sim_app() { return cfg.app; }
EMSCRIPTEN_KEEPALIVE const char* sim_app_name() { return appName(cfg.app); }
EMSCRIPTEN_KEEPALIVE const char* sim_detail() { return appDetail(); }
EMSCRIPTEN_KEEPALIVE const char* sim_mode_name() { return modeName(appMode()); }
EMSCRIPTEN_KEEPALIVE int sim_buzzer() { return buzzerFreq(); }
EMSCRIPTEN_KEEPALIVE void sim_aqi(int v) { simAqi = v; }
EMSCRIPTEN_KEEPALIVE void sim_app_select(int a) { appSelect(a); }
EMSCRIPTEN_KEEPALIVE int sim_app_count() { return A_COUNT; }
EMSCRIPTEN_KEEPALIVE const char* sim_app_name_i(int a) { return appName(a); }
EMSCRIPTEN_KEEPALIVE const char* sim_version() { return FW_VERSION; }
}
