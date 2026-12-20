#include "anim.h"
#include <math.h>

static uint8_t style = 0;
static uint32_t start = 0, seed = 1;
static bool active = false;
static const uint32_t DUR[AN_COUNT] = {2200, 2000, 1600, 1500, 2200, 2400, 2800};

const char* animName(uint8_t s) {
  static const char* n[AN_COUNT] = {"rain", "sparkle", "ripple", "wipe", "sunrise", "tv-off", "sleepy"};
  return n[s % AN_COUNT];
}

static uint32_t hash(uint32_t a, uint32_t b, uint32_t c) {
  uint32_t h = a * 374761393u + b * 668265263u + c * 2246822519u + seed * 3266489917u;
  h = (h ^ (h >> 13)) * 1274126177u;
  return h ^ (h >> 16);
}

void animPlay(uint8_t s) {
  style = s % AN_COUNT;
  start = millis();
  seed = random(1, 1000000);
  active = true;
}

void animTrigger(AnimEvent e) {
  static const uint8_t arrive[] = {AN_RAIN, AN_SPARKLE, AN_RIPPLE, AN_WIPE};
  static const uint8_t on[] = {AN_SUNRISE, AN_SPARKLE, AN_RIPPLE};
  static const uint8_t off[] = {AN_TVOFF, AN_SLEEPY};
  switch (e) {
    case EV_ARRIVE:   animPlay(arrive[random(0, sizeof(arrive))]); break;
    case EV_LIGHT_ON: animPlay(on[random(0, sizeof(on))]); break;
    default:          animPlay(off[random(0, sizeof(off))]); break;
  }
}

bool animActive() { return active; }

void animApply(Frame& f, uint32_t now) {
  if (!active) return;
  float t = (now - start) / (float)DUR[style];
  if (t >= 1) { active = false; return; }
  static Frame c;
  c = f;                      // the normal screen ("content")
  f.clear();
  const float cx = (MATRIX_W - 1) / 2.0f, cy = (MATRIX_H - 1) / 2.0f;

  switch (style) {
    case AN_RAIN: {           // green code rain falls and leaves the screen behind
      for (int x = 0; x < MATRIX_W; x++) {
        float delay = (hash(x, 0, 0) % 100) / 160.0f;           // 0..0.62
        float head = (t * 1.7f - delay) * 26.0f - 3;
        for (int y = 0; y < MATRIX_H; y++) {
          float d = head - y;
          if (d < 0) continue;                                  // not reached yet
          if (d < 1) f.px[y][x] = CRGB(200, 255, 200);          // bright head
          else if (d < 5) f.px[y][x] = mix(CRGB(0, 180, 40), c.px[y][x], (uint8_t)((d - 1) * 63));
          else f.px[y][x] = c.px[y][x];
        }
      }
      break;
    }
    case AN_SPARKLE: {        // burst of coloured sparks, screen fades in underneath
      uint8_t fade = (uint8_t)(constrain(t * 1.6f, 0.0f, 1.0f) * 255);
      int frame = (now - start) / 60;
      for (int y = 0; y < MATRIX_H; y++)
        for (int x = 0; x < MATRIX_W; x++) {
          CRGB px = dim(c.px[y][x], fade);
          uint32_t h = hash(x, y, frame);
          float density = (1 - t) * 0.35f;
          if ((h % 1000) < density * 1000) px = hsv(h >> 8, 180, 160 + (h >> 24) % 96);
          f.px[y][x] = px;
        }
      break;
    }
    case AN_RIPPLE:
    case AN_SUNRISE: {        // ring grows from the centre (ripple) or from below (sunrise)
      bool sun = style == AN_SUNRISE;
      float ox = cx, oy = sun ? MATRIX_H + 4 : cy;
      float r = t * (sun ? 62 : 34);
      for (int y = 0; y < MATRIX_H; y++)
        for (int x = 0; x < MATRIX_W; x++) {
          float d = sqrtf((x - ox) * (x - ox) + (y - oy) * (y - oy) * (sun ? 1.0f : 2.2f));
          if (d > r) continue;
          float edge = r - d;
          if (edge < 3) {
            CRGB ring = sun ? CRGB(255, (uint8_t)(120 + edge * 30), 20) : hsv((uint8_t)(d * 6 + now / 8), 220, 255);
            f.px[y][x] = mix(ring, c.px[y][x], (uint8_t)(edge * 70));
          } else if (sun) {
            uint8_t warm = (uint8_t)max(0.0f, 90 - (edge - 3) * 6);   // warm glow fades behind the front
            f.px[y][x] = c.px[y][x];
            f.px[y][x] += CRGB(warm, warm / 2, 0);
          } else f.px[y][x] = c.px[y][x];
        }
      break;
    }
    case AN_WIPE: {           // rainbow band sweeps diagonally and reveals the screen
      float p = t * (MATRIX_W + MATRIX_H + 10) - 5;
      for (int y = 0; y < MATRIX_H; y++)
        for (int x = 0; x < MATRIX_W; x++) {
          float k = x + y * 0.8f;
          if (k < p - 5) f.px[y][x] = c.px[y][x];
          else if (k < p) f.px[y][x] = hsv((uint8_t)(k * 8), 230, 255);
        }
      break;
    }
    case AN_TVOFF: {          // old TV switching off: squash to a line, a dot, then the screen returns
      if (t < 0.4f) {
        float s = 1 - t / 0.4f;
        for (int y = 0; y < MATRIX_H; y++) {
          float src = cy + (y - cy) / max(s, 0.05f);
          int sy = lroundf(src);
          if (sy < 0 || sy >= MATRIX_H) continue;
          for (int x = 0; x < MATRIX_W; x++) {
            f.px[y][x] = c.px[sy][x];
            f.px[y][x] += CRGB(40, 40, 40);
          }
        }
      } else if (t < 0.55f) {
        float w = (1 - (t - 0.4f) / 0.15f) * MATRIX_W / 2;
        for (int x = 0; x < MATRIX_W; x++)
          if (fabsf(x - cx) <= w) { f.px[7][x] = CRGB(230, 230, 255); f.px[8][x] = CRGB(230, 230, 255); }
      } else if (t < 0.72f) {
        uint8_t v = (uint8_t)((1 - (t - 0.55f) / 0.17f) * 255);
        f.rect(23, 7, 2, 2, CRGB(v, v, v));
      } else {
        uint8_t v = (uint8_t)((t - 0.72f) / 0.28f * 255);
        for (int y = 0; y < MATRIX_H; y++) for (int x = 0; x < MATRIX_W; x++) f.px[y][x] = dim(c.px[y][x], v);
      }
      break;
    }
    default: {                // SLEEPY: screen dims, three Z's float up
      uint8_t v = (uint8_t)(255 - 170 * sinf(t * PI));
      for (int y = 0; y < MATRIX_H; y++) for (int x = 0; x < MATRIX_W; x++) f.px[y][x] = dim(c.px[y][x], v);
      for (int i = 0; i < 3; i++) {
        float zt = t * 1.4f - i * 0.18f;
        if (zt < 0 || zt > 1) continue;
        int y = lroundf(14 - zt * 20);
        int x = 30 + i * 5 + lroundf(sinf(zt * 6 + i) * 1.5f);
        uint8_t a = (uint8_t)(255 * sinf(zt * PI));
        drawText(f, x, y, "Z", CRGB(a / 3, a / 2, a));
      }
      break;
    }
  }
}
