// Small drawing layer: a logical 48x16 frame buffer, two pixel fonts and
// procedural weather icons. Nothing here touches the LEDs directly.
#pragma once
#include <FastLED.h>
#include "config.h"

struct Frame {
  CRGB px[MATRIX_H][MATRIX_W];

  void clear() { memset(px, 0, sizeof(px)); }
  void set(int x, int y, CRGB c) {
    if (x >= 0 && x < MATRIX_W && y >= 0 && y < MATRIX_H) px[y][x] = c;
  }
  void add(int x, int y, CRGB c) {
    if (x >= 0 && x < MATRIX_W && y >= 0 && y < MATRIX_H) px[y][x] += c;
  }
  void rect(int x, int y, int w, int h, CRGB c) {
    for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) set(x + i, y + j, c);
  }
  void hline(int x, int y, int w, CRGB c) { rect(x, y, w, 1, c); }
  void disc(float cx, float cy, float r, CRGB c);
};

// Tiny 3x5 font (upper case, digits, punctuation; '`' draws a degree sign).
// scale 1 = 3x5 glyphs, scale 2 = 6x10. Returns the x after the last glyph.
int textWidth(const char* s, int scale = 1);
int drawText(Frame& f, int x, int y, const char* s, CRGB c, int scale = 1);
int drawTextCentered(Frame& f, int y, const char* s, CRGB c, int scale = 1);

// Big clock digits: 4x7 design drawn at 2x = 8x14 pixels.
void drawBigDigit(Frame& f, int x, int y, int d, CRGB c);
void drawBigColon(Frame& f, int x, int y, CRGB c);

// Weather icon in a 16x16 box. WMO weather code, day/night, animation phase
// (pass a constant to freeze it, e.g. in movie mode).
void drawWeatherIcon(Frame& f, int x0, int y0, int wmo, bool isDay, uint32_t phase);

// Scale a 0xRRGGBB colour.
inline CRGB rgb(uint32_t c) { return CRGB((c >> 16) & 255, (c >> 8) & 255, c & 255); }

// Colour helpers
CRGB hsv(uint8_t h, uint8_t s, uint8_t v);              // h 0..255 around the wheel
CRGB mix(CRGB a, CRGB b, uint8_t t);                  // t 0 = a, 255 = b
// Palettes for gradients / visualizer: 0 classic (green-yellow-red), 1 ocean,
// 2 sunset, 3 rainbow (moves with time). t = position 0..255.
CRGB palette(uint8_t pal, uint8_t t, uint32_t now);
CRGB dim(CRGB c, uint8_t v);                            // scale copy

// HH:MM:SS style string in the 3x5 font at 2x (6x10), tight spacing so
// "12:34:56" fits in 47 px. Only digits, ':', '.' and ' '.
int  time6x10Width(const char* s);
void drawTime6x10(Frame& f, int x, int y, const char* s, CRGB c);
