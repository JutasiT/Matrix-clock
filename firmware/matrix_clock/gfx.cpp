#include "gfx.h"

void Frame::disc(float cx, float cy, float r, CRGB c) {
  int x0 = floorf(cx - r), x1 = ceilf(cx + r), y0 = floorf(cy - r), y1 = ceilf(cy + r);
  float rr = r * r + r * 0.5f;
  for (int y = y0; y <= y1; y++)
    for (int x = x0; x <= x1; x++) {
      float dx = x - cx, dy = y - cy;
      if (dx * dx + dy * dy <= rr) set(x, y, c);
    }
}

// ------------------------------------------------------------------ 3x5 font
// Each glyph = 5 rows of 3 bits (value 0..7, 4 = left pixel).
#define G(a, b, c, d, e) (uint16_t)((a << 12) | (b << 9) | (c << 6) | (d << 3) | (e))
static const uint16_t FONT3x5[65] PROGMEM = {
  G(0,0,0,0,0), G(2,2,2,0,2), G(5,5,0,0,0), G(5,7,5,7,5),  //  !"#
  G(3,6,2,3,6), G(5,1,2,4,5), G(2,5,2,5,3), G(2,2,0,0,0),  // $%&'
  G(1,2,2,2,1), G(4,2,2,2,4), G(0,5,2,5,0), G(0,2,7,2,0),  // ()*+
  G(0,0,0,2,4), G(0,0,7,0,0), G(0,0,0,0,2), G(1,1,2,4,4),  // ,-./
  G(7,5,5,5,7), G(2,6,2,2,7), G(7,1,7,4,7), G(7,1,7,1,7),  // 0123
  G(5,5,7,1,1), G(7,4,7,1,7), G(7,4,7,5,7), G(7,1,1,2,2),  // 4567
  G(7,5,7,5,7), G(7,5,7,1,7), G(0,2,0,2,0), G(0,2,0,2,4),  // 89:;
  G(1,2,4,2,1), G(0,7,0,7,0), G(4,2,1,2,4), G(7,1,3,0,2),  // <=>?
  G(2,5,7,4,3), G(2,5,7,5,5), G(6,5,6,5,6), G(3,4,4,4,3),  // @ABC
  G(6,5,5,5,6), G(7,4,6,4,7), G(7,4,6,4,4), G(3,4,5,5,3),  // DEFG
  G(5,5,7,5,5), G(7,2,2,2,7), G(1,1,1,5,2), G(5,5,6,5,5),  // HIJK
  G(4,4,4,4,7), G(5,7,7,5,5), G(6,5,5,5,5), G(2,5,5,5,2),  // LMNO
  G(6,5,6,4,4), G(2,5,5,6,3), G(6,5,6,5,5), G(3,4,2,1,6),  // PQRS
  G(7,2,2,2,2), G(5,5,5,5,7), G(5,5,5,5,2), G(5,5,7,7,5),  // TUVW
  G(5,5,2,5,5), G(5,5,2,2,2), G(7,1,2,4,7), G(6,4,4,4,6),  // XYZ[
  G(4,4,2,1,1), G(3,1,1,1,3), G(2,5,0,0,0), G(0,0,0,0,7),  // \]^_
  G(2,5,2,0,0)                                             // ` = degree
};
#undef G

static uint16_t glyph(char ch) {
  if (ch >= 'a' && ch <= 'z') ch -= 32;
  if (ch < 32 || ch > 96) ch = '?';
  return pgm_read_word(&FONT3x5[ch - 32]);
}

static int glyphW(char ch) {
  // narrow punctuation looks better with less space
  if (ch == ' ') return 2;
  if (ch == '.' || ch == ':' || ch == '!' || ch == '\'' || ch == ',') return 1;
  return 3;
}

static int glyphXoff(char ch) {
  // the narrow glyphs above are drawn from their middle column
  return (ch == '.' || ch == ':' || ch == '!' || ch == '\'' ) ? -1 : (ch == ',' ? -1 : 0);
}

int textWidth(const char* s, int scale) {
  int w = 0;
  for (const char* p = s; *p; p++) w += (glyphW(*p) + 1) * scale;
  return w > 0 ? w - scale : 0;
}

int drawText(Frame& f, int x, int y, const char* s, CRGB c, int scale) {
  for (const char* p = s; *p; p++) {
    uint16_t g = glyph(*p);
    int xo = glyphXoff(*p);
    for (int row = 0; row < 5; row++) {
      uint8_t bits = (g >> (12 - row * 3)) & 7;
      for (int col = 0; col < 3; col++)
        if (bits & (4 >> col)) {
          int px = x + (col + xo) * scale, py = y + row * scale;
          for (int sy = 0; sy < scale; sy++)
            for (int sx = 0; sx < scale; sx++) f.set(px + sx, py + sy, c);
        }
    }
    x += (glyphW(*p) + 1) * scale;
  }
  return x;
}

int drawTextCentered(Frame& f, int y, const char* s, CRGB c, int scale) {
  int x = (MATRIX_W - textWidth(s, scale)) / 2;
  return drawText(f, x, y, s, c, scale);
}

// ----------------------------------------------------------- big digits 4x7
static const uint8_t BIG[10][7] PROGMEM = {
  {0x6, 0x9, 0x9, 0x9, 0x9, 0x9, 0x6},  // 0
  {0x2, 0x6, 0x2, 0x2, 0x2, 0x2, 0x7},  // 1
  {0x6, 0x9, 0x1, 0x2, 0x4, 0x8, 0xF},  // 2
  {0x6, 0x9, 0x1, 0x6, 0x1, 0x9, 0x6},  // 3
  {0x1, 0x3, 0x5, 0x9, 0xF, 0x1, 0x1},  // 4
  {0xF, 0x8, 0xE, 0x1, 0x1, 0x9, 0x6},  // 5
  {0x6, 0x8, 0x8, 0xE, 0x9, 0x9, 0x6},  // 6
  {0xF, 0x1, 0x1, 0x2, 0x4, 0x4, 0x4},  // 7
  {0x6, 0x9, 0x9, 0x6, 0x9, 0x9, 0x6},  // 8
  {0x6, 0x9, 0x9, 0x7, 0x1, 0x1, 0x6},  // 9
};

void drawBigDigit(Frame& f, int x, int y, int d, CRGB c) {
  if (d < 0 || d > 9) return;
  for (int row = 0; row < 7; row++) {
    uint8_t bits = pgm_read_byte(&BIG[d][row]);
    for (int col = 0; col < 4; col++)
      if (bits & (8 >> col)) f.rect(x + col * 2, y + row * 2, 2, 2, c);
  }
}

void drawBigColon(Frame& f, int x, int y, CRGB c) {
  f.rect(x, y + 3, 2, 2, c);
  f.rect(x, y + 9, 2, 2, c);
}

// ------------------------------------------------------------ weather icons
// WMO codes: 0 clear, 1-3 partly/overcast, 45/48 fog, 51-57 drizzle,
// 61-67 rain, 71-77 snow, 80-82 showers, 85-86 snow showers, 95-99 thunder.
static void cloud(Frame& f, int x, int y, CRGB c) {
  f.disc(x + 4.5f, y + 7.5f, 2.6f, c);
  f.disc(x + 8.0f, y + 5.5f, 3.4f, c);
  f.disc(x + 11.5f, y + 7.5f, 2.6f, c);
  f.rect(x + 3, y + 7, 10, 3, c);
}

static void sun(Frame& f, float cx, float cy, float r, CRGB c, uint32_t phase) {
  f.disc(cx, cy, r, c);
  // 8 rays, every other one blinks gently with phase
  static const int8_t d[8][2] = {{0,-1},{1,-1},{1,0},{1,1},{0,1},{-1,1},{-1,0},{-1,-1}};
  for (int i = 0; i < 8; i++) {
    float k = r + 2.0f + ((i + phase / 8) & 1 ? 0.0f : 0.6f);
    f.set(lroundf(cx + d[i][0] * k), lroundf(cy + d[i][1] * k), c);
  }
}

void drawWeatherIcon(Frame& f, int x, int y, int wmo, bool isDay, uint32_t phase) {
  const CRGB SUN(255, 170, 0), MOON(200, 200, 140), CLOUD(150, 160, 175),
      DARK(90, 95, 110), RAIN(40, 110, 255), SNOW(230, 230, 255), BOLT(255, 230, 0);

  if (wmo == 0 || wmo == 1) {
    if (isDay) sun(f, x + 7.5f, y + 7.5f, 3.2f, SUN, phase);
    else {
      f.disc(x + 7.5f, y + 7.5f, 5.0f, MOON);
      f.disc(x + 10.0f, y + 5.5f, 4.2f, CRGB::Black);
    }
    if (wmo == 1) cloud(f, x + 2, y + 5, CLOUD);
    return;
  }
  if (wmo == 2) {
    if (isDay) sun(f, x + 5.0f, y + 5.0f, 2.5f, SUN, phase);
    else { f.disc(x + 5, y + 5, 3.5f, MOON); f.disc(x + 7, y + 3.5f, 3.0f, CRGB::Black); }
    cloud(f, x + 1, y + 5, CLOUD);
    return;
  }
  if (wmo == 3) { cloud(f, x, y + 2, CLOUD); return; }
  if (wmo == 45 || wmo == 48) {
    for (int i = 0; i < 4; i++) {
      int off = ((phase / 6) + i) % 3;
      f.hline(x + 1 + off, y + 4 + i * 3, 12, CLOUD);
    }
    return;
  }

  bool snow = (wmo >= 71 && wmo <= 77) || wmo == 85 || wmo == 86;
  bool thunder = wmo >= 95;
  bool heavy = wmo == 65 || wmo == 67 || wmo == 82 || wmo == 75 || wmo == 86;
  cloud(f, x, y - 1, thunder ? DARK : CLOUD);

  // falling drops / flakes in rows 10..15, animated by phase
  int n = heavy ? 5 : 3;
  for (int i = 0; i < n; i++) {
    int dx = x + 2 + i * (12 / n) + (i & 1);
    int fall = (phase / (snow ? 4 : 2) + i * 3) % 6;
    if (snow) f.set(dx + ((fall >> 1) & 1), y + 10 + fall, SNOW);
    else { f.set(dx, y + 10 + fall, RAIN); if (heavy) f.set(dx, y + 9 + fall, RAIN); }
  }
  if (thunder && ((phase / 10) % 4) != 0) {
    f.set(x + 8, y + 9, BOLT); f.set(x + 7, y + 10, BOLT); f.set(x + 7, y + 11, BOLT);
    f.set(x + 8, y + 11, BOLT); f.set(x + 8, y + 12, BOLT); f.set(x + 7, y + 13, BOLT);
  }
}

// ------------------------------------------------------------ colour helpers
CRGB hsv(uint8_t h, uint8_t s, uint8_t v) {
  uint8_t region = h / 43, rem = (h - region * 43) * 6;
  uint8_t p = (v * (255 - s)) >> 8, q = (v * (255 - ((s * rem) >> 8))) >> 8,
          t = (v * (255 - ((s * (255 - rem)) >> 8))) >> 8;
  switch (region) {
    case 0: return CRGB(v, t, p);
    case 1: return CRGB(q, v, p);
    case 2: return CRGB(p, v, t);
    case 3: return CRGB(p, q, v);
    case 4: return CRGB(t, p, v);
    default: return CRGB(v, p, q);
  }
}

CRGB mix(CRGB a, CRGB b, uint8_t t) {
  return CRGB(a.r + ((b.r - a.r) * t) / 255, a.g + ((b.g - a.g) * t) / 255, a.b + ((b.b - a.b) * t) / 255);
}

CRGB dim(CRGB c, uint8_t v) { return c.nscale8(v); }

CRGB palette(uint8_t pal, uint8_t t, uint32_t now) {
  switch (pal) {
    case 0:  return t < 128 ? mix(CRGB(0, 200, 40), CRGB(255, 200, 0), t * 2) : mix(CRGB(255, 200, 0), CRGB(255, 20, 0), (t - 128) * 2);
    case 1:  return t < 128 ? mix(CRGB(0, 10, 120), CRGB(0, 170, 255), t * 2) : mix(CRGB(0, 170, 255), CRGB(200, 255, 255), (t - 128) * 2);
    case 2:  return t < 128 ? mix(CRGB(90, 0, 140), CRGB(255, 60, 30), t * 2) : mix(CRGB(255, 60, 30), CRGB(255, 210, 60), (t - 128) * 2);
    default: return hsv(t + now / 30, 255, 255);
  }
}

int time6x10Width(const char* s) {
  int w = 0;
  for (const char* p = s; *p; p++) w += (*p == ':' || *p == '.') ? 3 : 7;
  return w > 0 ? w - 1 : 0;
}

void drawTime6x10(Frame& f, int x, int y, const char* s, CRGB c) {
  for (const char* p = s; *p; p++) {
    if (*p == '.') {
      f.rect(x, y + 8, 2, 2, c);
      x += 3;
    } else if (*p == ':') {
      f.rect(x, y + 2, 2, 2, c);
      f.rect(x, y + 6, 2, 2, c);
      x += 3;
    } else {
      char ch[2] = {*p, 0};
      drawText(f, x, y, ch, c, 2);
      x += 7;
    }
  }
}
