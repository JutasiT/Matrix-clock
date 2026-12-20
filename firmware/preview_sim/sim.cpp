// Renders screens of the real firmware drawing code on a PC (no hardware).
// Build: g++ -std=gnu++17 -Istub -I../matrix_clock sim.cpp -o sim && ./sim
#include "../matrix_clock/gfx.cpp"
#include "../matrix_clock/settings.h"
#include "../matrix_clock/sensors.h"
#include "../matrix_clock/display.h"
#include "../matrix_clock/knobs.h"
#include "../matrix_clock/weather.h"
uint32_t g_ms = 1000; SerialStub Serial; Settings cfg; SensorState sens;
static Frame shown;
void displayShow(const Frame& f, uint8_t, bool) { shown = f; }
void drawTestPattern(Frame&, uint32_t) {}
KnobInput knobsPoll() { return KnobInput(); }
void settingsSave() {}
const char* climateName() { return "SHT4x"; }
void micSnapshot(float* out, int n) {   // fake music: bass + mid + high tones moving
  for (int i = 0; i < n; i++) { float t = (g_ms * 16 + i) / 16000.0f;
    out[i] = 0.3f * sinf(2 * PI * 90 * t) * (0.5f + 0.5f * sinf(g_ms / 300.0f)) + 0.12f * sinf(2 * PI * (600 + 300 * sinf(g_ms / 700.0f)) * t) + 0.05f * sinf(2 * PI * 3000 * t); }
}
Weather W; Weather weatherGet() { return W; }
void weatherRefreshNow() {}
const char* weatherText(int c, uint8_t) { if (c == 0) return "CLEAR"; if (c == 2) return "CLOUDS"; if (c == 3) return "GREY"; if (c >= 61 && c <= 65) return "RAIN"; if (c >= 71 && c <= 77) return "SNOW"; if (c >= 95) return "STORM"; return "?"; }
time_t fakeNow = 1797771937;   // 2026-12-20 14:25:37 local
time_t time(time_t*) { return fakeNow + (g_ms - 1000) / 1000; }
#include "../matrix_clock/audio.cpp"
#include "../matrix_clock/faces.cpp"
#include "../matrix_clock/anim.cpp"
#include "../matrix_clock/app.cpp"
static void dumpF(const Frame& f, const char* name) { FILE* o = fopen(name, "wb"); for (int y = 0; y < MATRIX_H; y++) for (int x = 0; x < MATRIX_W; x++) { CRGB c = f.px[y][x]; fputc(c.r, o); fputc(c.g, o); fputc(c.b, o); } fclose(o); }
int mainScreens();
int mainAnims() {
  setenv("TZ", "CET-1CEST,M3.5.0,M10.5.0/3", 1); tzset();
  W.valid = true; W.temp = -2.3; sens.tempC = 22.4;
  g_ms = 38400; Frame base; renderClockFace(base, 1, 0, g_ms);
  FILE* o = fopen("anims.raw", "wb");
  for (int s = 0; s < AN_COUNT; s++) { animPlay(s); uint32_t t0 = g_ms; for (int k = 0; k < 8; k++) { g_ms = t0 + DUR[s] * k / 8 + 60; Frame f = base; animApply(f, g_ms); for (int y = 0; y < MATRIX_H; y++) for (int x = 0; x < MATRIX_W; x++) { fputc(f.px[y][x].r, o); fputc(f.px[y][x].g, o); fputc(f.px[y][x].b, o); } } g_ms = t0 + 5000; }
  fclose(o); return 0;
}
int main(int argc, char**) { return argc > 1 ? mainAnims() : mainScreens(); }
int mainScreens() {
  setenv("TZ", "CET-1CEST,M3.5.0,M10.5.0/3", 1); tzset();
  sens.lux = 200; sens.lightOk = true; sens.tempC = 22.4; sens.humidity = 41;
  W.valid = true; W.temp = -2.3; W.code = 71; W.isDay = true; W.todayMax = 1; W.todayMin = -4; W.tomorrowMax = 3; W.tomorrowMin = -2; W.hourStart = 15;
  float ht[12] = {-2, -2.5, -3, -3.4, -3.8, -4, -4.2, -4, -3.5, -3, -2, -1}; int hp[12] = {10, 20, 40, 70, 80, 60, 30, 10, 0, 0, 5, 10};
  for (int i = 0; i < 12; i++) { W.hourTemp[i] = ht[i]; W.hourRainProb[i] = hp[i]; }
  Frame f; char n[64];
  g_ms = 1000 + 37 * 1000 + 400;   // so the seconds read 14:25:37 + a bit
  for (int face = 0; face < CLOCK_FACES; face++) { renderClockFace(f, face, face == 2 ? 1 : face == 4 ? 4 : 0, g_ms); snprintf(n, 64, "face%d.raw", face); dumpF(f, n); }
  renderClockFace(f, 3, 3, g_ms + 15000); dumpF(f, "face3b.raw");
  W.sunrise = 7 * 60 + 28; W.sunset = 15 * 60 + 56; renderClockFace(f, 6, 0, g_ms); dumpF(f, "face6.raw"); renderClockFace(f, 6, 1, g_ms); dumpF(f, "face6b.raw");
  renderClockFace(f, 0, 4, g_ms); dumpF(f, "face0r.raw");
  renderWeather(f, 0, W, g_ms); dumpF(f, "w0.raw");
  W.code = 0; W.isDay = false; renderWeather(f, 0, W, g_ms); dumpF(f, "w0n.raw");
  W.code = 2; W.isDay = true; renderWeather(f, 0, W, g_ms); dumpF(f, "w0p.raw");
  renderWeather(f, 1, W, g_ms); dumpF(f, "w1.raw");
  renderWeather(f, 2, W, g_ms); dumpF(f, "w2.raw");
  renderIndoor(f, 0, g_ms); dumpF(f, "i0.raw");
  for (int i = 0; i < 48; i++) { sens.tempC = 21 + 1.6f * sinf(i / 9.0f) + i * 0.02f; histMs = 0; histN = (i == 0 ? 0 : histN); hist[histN++ < 48 ? histN - 1 : 47] = sens.tempC; }
  sens.tempC = 22.4; renderIndoor(f, 1, g_ms); dumpF(f, "i1.raw");
  renderTimer(f, 5 * 60, 0, false, false, g_ms); dumpF(f, "t0.raw");
  renderTimer(f, 3 * 60 + 12, 10 * 60, true, false, g_ms); dumpF(f, "t1.raw");
  for (int s = 0; s < MUSIC_STYLES; s++) { for (int k = 0; k < 80; k++) { g_ms += 20; renderMusic(f, s, s == 0 ? 0 : s == 1 ? 3 : 2, g_ms); } snprintf(n, 64, "m%d.raw", s); dumpF(f, n); }
  // app loop paths: alert, movie with dot, brightness OSD
  cfg.app = A_CLOCK; cfg.face = 1;
  appNotify("Washer done", 0x40FF60, false); g_ms += 30; appLoop(); g_ms += 1300; appLoop(); dumpF(shown, "alert.raw");
  appDismiss(); appNotify("x", 0xFFC040, false); alerts[0].shown = true;
  force = F_MOVIE; g_ms += 30; appLoop(); dumpF(shown, "movie.raw");
  force = F_AUTO; appDismiss(); briUiUntil = g_ms + 3000; cfg.briOffset = 2; showBrightness(); g_ms += 30; appLoop(); dumpF(shown, "bri.raw");
}
