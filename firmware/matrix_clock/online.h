// Other online data, fetched in one background task (like the weather):
// public transport departures (BKK FUTAR), stock quotes (Finnhub), air quality (open-meteo).
#pragma once
#include <Arduino.h>

struct Departures {
  bool     ok = false;          // last fetch worked
  char     err[16] = "";        // short reason shown on screen ("NO KEY", "HTTP 401"...)
  uint32_t fetchedMs = 0;
  int      n = 0;
  uint32_t when[3] = {0};       // departure, unix time (UTC)
  bool     live[3] = {false};   // predicted (real-time) vs timetable
  char     headsign[24] = "";   // ASCII upper case, e.g. "UJPEST-KOZPONT"
};

#define MAX_STOCKS 6
#define STOCK_HIST 48
struct Stock {
  char  sym[8] = "";
  bool  ok = false;
  float price = 0, change = 0, pct = 0, prevClose = 0;
  float hist[STOCK_HIST] = {0};   // price samples, every 10 min (oldest first)
  int   histN = 0;
};
struct Stocks {
  int   n = 0;
  char  err[16] = "";
  Stock s[MAX_STOCKS];
};

struct Air {
  bool  ok = false;
  int   eaqi = -1;              // European AQI
  float pm25 = NAN, pm10 = NAN;
};

void onlineBegin();
void onlineRefreshNow();
Departures departuresGet();
Stocks stocksGet();
Air airGet();
void asciiUpper(const char* in, char* out, size_t n);   // "Újpest-Központ" -> "UJPEST-KOZPONT"
