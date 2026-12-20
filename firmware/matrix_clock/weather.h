// Weather from open-meteo.com (free, no API key for non-commercial use).
// Runs in its own FreeRTOS task so a slow download never freezes the display.
#pragma once
#include <Arduino.h>

struct Weather {
  bool   valid = false;
  uint32_t fetchedMs = 0;
  float  temp = 0, feels = 0, wind = 0;
  int    humidity = 0;
  int    code = 0;            // WMO weather code
  bool   isDay = true;
  float  todayMax = 0, todayMin = 0;
  int    todayCode = 0, todayRainProb = 0;
  float  tomorrowMax = 0, tomorrowMin = 0;
  int    tomorrowCode = 0, tomorrowRainProb = 0;
  int    sunrise = -1, sunset = -1;   // today, minutes after local midnight
  // next 12 hours
  int    hourRainProb[12] = {0};
  float  hourRain[12] = {0};  // mm
  float  hourTemp[12] = {0};  // C
  int    hourStart = 0;       // local hour of hourRainProb[0]
};

void weatherBegin();
Weather weatherGet();          // thread-safe copy
void weatherRefreshNow();
const char* weatherText(int wmo, uint8_t lang);   // short upper-case words for the 3x5 font
