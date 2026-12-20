// Runtime settings, stored in flash (Preferences / NVS) and edited from the web page.
#pragma once
#include <Arduino.h>

struct Settings {
  // network
  String ssid;
  String pass;
  String otaPass;        // optional: protects firmware upload (/update, Arduino OTA). Empty = none
  // location + time (defaults: Budapest)
  float  lat = 47.4979f;
  float  lon = 19.0402f;
  String tz  = "CET-1CEST,M3.5.0,M10.5.0/3";   // POSIX TZ for Europe/Budapest
  uint8_t lang = 0;                            // 0 = English, 1 = Hungarian (no accents)

  // panel layout (fix orientation with the test pattern)
  bool colMajor   = false;   // pixels run in columns instead of rows
  bool serpentine = true;    // zigzag wiring inside a panel
  bool flipX      = false;
  bool flipY      = false;
  bool chainRev   = false;   // data enters the right-hand panel first
  bool altFlip    = false;   // every 2nd panel mounted upside down

  // power + brightness (0..255 FastLED scale)
  uint16_t maxMilliamps = 5000;   // firmware current cap (CANDIDATE, see ai-context)
  uint8_t  briMin   = 4;          // ACTIVE mode, dark room
  uint8_t  briMax   = 120;        // ACTIVE mode, bright room
  uint8_t  briMovie = 3;
  uint8_t  briNight = 2;
  int8_t   briOffset = 0;         // right knob, -8..+8

  // colours (0xRRGGBB)
  uint32_t colTime  = 0xFF9A3C;   // warm amber-white
  uint32_t colText  = 0xBFD8FF;
  uint32_t colMovie = 0xFF5A10;
  uint32_t colNight = 0xFF0000;

  // modes
  uint16_t awayDelayS   = 600;    // nobody seen for 10 min -> AWAY (display off)
  uint16_t movieLuxOn   = 5;      // room darker than this (lux) + presence -> MOVIE
  uint16_t movieLuxOff  = 15;     // brighter than this -> back to ACTIVE
  uint16_t nightStart   = 23 * 60;        // minutes after midnight
  uint16_t nightEnd     = 6 * 60 + 30;
  bool     autoMovie    = true;
  bool     autoNight    = true;
  bool     micPresence  = false;
  bool     animations   = true;   // arrival / lights on / lights off animations  // count loud sound as presence (CANDIDATE)

  // what is on screen (knob 1 = app, knob 2 = app control); remembered
  uint8_t app    = 0;     // 0 clock, 1 weather, 2 indoor, 3 timer, 4 music, 5 auto (carousel)
  uint8_t face   = 0;     // clock face
  uint8_t theme  = 0;     // clock colour theme
  uint8_t wView  = 0;     // weather view
  uint8_t iView  = 0;     // indoor view
  uint8_t mStyle = 0;     // visualizer style
  uint8_t mPal   = 0;     // visualizer palette
  uint8_t timerMin = 5;   // last timer setting

  // "auto" app carousel (seconds shown, 0 = skip)
  uint8_t pgClock    = 20;
  uint8_t pgWeather  = 7;
  uint8_t pgForecast = 7;
  uint8_t pgDate     = 5;         // INFO face (date) in the carousel
  uint8_t pgIndoor   = 5;         // indoor temperature + humidity
  float   tempOffset = 0.0f;      // correction for self-heating inside the house (measure, then set)
  bool    rainAlert   = true;     // subtle "rain soon" alert

  // sound (optional buzzer)
  bool    sound    = true;
  uint8_t buzVol   = 2;           // 0 off, 1 quiet, 2 medium, 3 loud
  bool    keyClick = false;       // tiny click on every knob detent

  // which apps knob 1 visits (bit per App, see app.h); all on by default
  uint32_t appMask = 0xFFFFFFFF;

  // public transport (BKK FUTAR API, free key from opendata.bkk.hu)
  String  bkkKey;
  String  bkkStop   = "BKK_F01878";   // M3 Pottyos utca, platform towards Ujpest-Kozpont (ASSUMPTION, see README)
  String  bkkFilter = "jpest";        // only departures whose headsign contains this ("" = all)
  String  bkkLabel  = "M3";

  // stocks (Finnhub, free key from finnhub.io); comma separated symbols
  String  fhKey;
  String  stocks = "AAPL,MSFT,NVDA,SPY";

  // countdown app
  String  cdName = "XMAS";
  uint8_t cdMonth = 12, cdDay = 24;

  uint8_t lifeSpeed = 2;          // Game of Life: 0 slow .. 4 fast
};

extern Settings cfg;

void settingsLoad();
void settingsSave();
void settingsReset();
