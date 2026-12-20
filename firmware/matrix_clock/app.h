// Modes, apps, alerts, timer and the frame loop.
#pragma once
#include <Arduino.h>

enum Mode : uint8_t { M_AWAY, M_ACTIVE, M_MOVIE, M_NIGHT };
enum Force : uint8_t { F_AUTO, F_ACTIVE, F_MOVIE, F_NIGHT, F_OFF };
enum App : uint8_t { A_CLOCK, A_WEATHER, A_INDOOR, A_TIMER, A_STOPWATCH, A_MUSIC, A_METRO, A_STOCKS, A_AIR,
                     A_COUNTDOWN, A_LIFE, A_AUTO, A_COUNT };

void appBegin();
void appLoop();                       // call as often as possible

Mode appMode();
Force appForce();
void appSetForce(Force f);
const char* modeName(Mode m);
const char* forceName(Force f);

// apps: knob 1 selects, knob 2 controls. The web page uses the same calls.
const char* appName(uint8_t a);
void appSelect(uint8_t a);
void appControlTurn(int steps);       // what knob 2 turning does in the current app
void appControlPress();               // what knob 2 pressing does
const char* appDetail();              // e.g. current face / view name

void appNotify(const char* text, uint32_t color, bool sticky);
void appDismiss();
int  appAlertCount();

void appStartTimer(uint32_t seconds); // 0 cancels
void appTimerPause();                 // toggles pause
uint32_t appTimerLeft();              // seconds
uint32_t appTimerTotal();
bool appTimerRunning();
bool appTimerPaused();

// stopwatch
void appSwStartStop();
void appSwLap();
void appSwReset();
uint32_t appSwMs();                   // elapsed
bool appSwRunning();

void appTestPattern(bool on);
bool appTestPatternOn();
void appBanner(const char* text);     // persistent scrolling text ("" to clear)
void appOsd(const char* text);        // short on-screen message
void appSaveSoon();                   // delayed settings save
