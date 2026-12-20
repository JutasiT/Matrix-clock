// LED output: maps the logical frame to the physical panel chain,
// applies brightness with smoothing and the firmware current cap.
#pragma once
#include "gfx.h"

void displayBegin();
void displayShow(const Frame& f, uint8_t targetBrightness, bool dither);
uint16_t displayXY(int x, int y);     // logical -> LED index
uint8_t displayBrightness();          // current (smoothed) brightness
const Frame& displayLastFrame();      // for the web live preview
void drawTestPattern(Frame& f, uint32_t ms);
