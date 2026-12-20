#include "settings.h"
#include <Preferences.h>

Settings cfg;
static Preferences prefs;

// One NVS key per field keeps old saves valid when fields are added later.
#define FIELDS(X)                                                    \
  X(Float, lat) X(Float, lon) X(UChar, lang)                         \
  X(Bool, colMajor) X(Bool, serpentine) X(Bool, flipX) X(Bool, flipY) \
  X(Bool, chainRev) X(Bool, altFlip)                                 \
  X(UShort, maxMilliamps) X(UChar, briMin) X(UChar, briMax)          \
  X(UChar, briMovie) X(UChar, briNight) X(Char, briOffset)           \
  X(UInt, colTime) X(UInt, colText) X(UInt, colMovie) X(UInt, colNight) \
  X(UShort, awayDelayS) X(UShort, movieLuxOn) X(UShort, movieLuxOff) \
  X(UShort, nightStart) X(UShort, nightEnd) X(Bool, autoMovie)       \
  X(Bool, autoNight) X(Bool, micPresence) X(Bool, animations)                            \
  X(UChar, pgClock) X(UChar, pgWeather) X(UChar, pgForecast)         \
  X(UChar, pgDate) X(UChar, pgIndoor) X(Float, tempOffset) X(Bool, rainAlert) \
  X(UChar, app) X(UChar, face) X(UChar, theme) X(UChar, wView) X(UChar, iView) \
  X(UChar, mStyle) X(UChar, mPal) X(UChar, timerMin) \
  X(Bool, sound) X(UChar, buzVol) X(Bool, keyClick) X(UInt, appMask) \
  X(UChar, cdMonth) X(UChar, cdDay) X(UChar, lifeSpeed)

#define STRINGS(X) X(bkkKey) X(bkkStop) X(bkkFilter) X(bkkLabel) X(fhKey) X(stocks) X(cdName)

// NVS keys are limited to 15 characters; all names above are shorter.

void settingsLoad() {
  prefs.begin("clock", true);
  Settings d;  // defaults
  cfg.ssid = prefs.getString("ssid", d.ssid);
  cfg.pass = prefs.getString("pass", d.pass);
  cfg.tz   = prefs.getString("tz", d.tz);
  cfg.otaPass = prefs.getString("otaPass", d.otaPass);
#define LOADS(n) cfg.n = prefs.getString(#n, d.n);
  STRINGS(LOADS)
#undef LOADS
#define LOAD(T, n) cfg.n = prefs.get##T(#n, d.n);
  FIELDS(LOAD)
#undef LOAD
  prefs.end();
}

void settingsSave() {
  prefs.begin("clock", false);
  prefs.putString("ssid", cfg.ssid);
  prefs.putString("pass", cfg.pass);
  prefs.putString("tz", cfg.tz);
  prefs.putString("otaPass", cfg.otaPass);
#define SAVES(n) prefs.putString(#n, cfg.n);
  STRINGS(SAVES)
#undef SAVES
#define SAVE(T, n) prefs.put##T(#n, cfg.n);
  FIELDS(SAVE)
#undef SAVE
  prefs.end();
}

void settingsReset() {
  prefs.begin("clock", false);
  prefs.clear();
  prefs.end();
  cfg = Settings();
}
