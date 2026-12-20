// Everything that draws a screen: clock faces, weather, indoor, timer, music.
#pragma once
#include "gfx.h"
#include "weather.h"
#include <time.h>

#define CLOCK_FACES   7
#define CLOCK_THEMES  5
#define WEATHER_VIEWS 3
#define INDOOR_VIEWS  2
#define MUSIC_STYLES  3
#define MUSIC_PALS    4

const char* clockFaceName(uint8_t i);
const char* clockThemeName(uint8_t i);
const char* weatherViewName(uint8_t i);
const char* indoorViewName(uint8_t i);
const char* musicStyleName(uint8_t i);

bool localNow(struct tm& t);
CRGB tempColor(float c);
int isoWeek(const struct tm& t);

void renderClockFace(Frame& f, uint8_t face, uint8_t theme, uint32_t now);
void renderCalmClock(Frame& f, CRGB c);                 // movie / night
void renderWeather(Frame& f, uint8_t view, const Weather& w, uint32_t now);
void renderIndoor(Frame& f, uint8_t view, uint32_t now);
void renderTimer(Frame& f, uint32_t leftS, uint32_t totalS, bool running, bool paused, uint32_t now);
void renderMusic(Frame& f, uint8_t style, uint8_t pal, uint32_t now);

void indoorHistoryTick();

// faces_more.cpp: stopwatch, departures, stocks, air quality, countdown, Game of Life
#define LIFE_SPEEDS 5
void renderStopwatch(Frame& f, uint32_t ms, bool running, int laps, uint32_t lapMs, bool showLap, uint32_t now);
void renderMetro(Frame& f, uint32_t now);
void renderStocks(Frame& f, int idx, uint32_t now);
int  stocksCount();
void renderAir(Frame& f, uint32_t now);
void renderCountdown(Frame& f, uint32_t now);
void renderLife(Frame& f, uint32_t now);
void lifeReseed();     // call often; samples every 15 min
