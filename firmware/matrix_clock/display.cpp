#include "display.h"
#include "settings.h"

static CRGB leds[NUM_LEDS];
static Frame lastFrame;
static float bri = 0;

void displayBegin() {
  FastLED.addLeds<LED_TYPE, PIN_LEDS, LED_ORDER>(leds, NUM_LEDS);
  FastLED.setCorrection(TypicalSMD5050);
  FastLED.clear(true);
}

uint16_t displayXY(int x, int y) {
  int panel = x / PANEL_W;
  int px = x % PANEL_W;
  int py = y;
  if (cfg.chainRev) panel = PANELS - 1 - panel;
  bool flipX = cfg.flipX, flipY = cfg.flipY;
  if (cfg.altFlip && (panel & 1)) { flipX = !flipX; flipY = !flipY; }
  if (flipX) px = PANEL_W - 1 - px;
  if (flipY) py = PANEL_H - 1 - py;
  int idx;
  if (cfg.colMajor) idx = px * PANEL_H + ((cfg.serpentine && (px & 1)) ? PANEL_H - 1 - py : py);
  else              idx = py * PANEL_W + ((cfg.serpentine && (py & 1)) ? PANEL_W - 1 - px : px);
  return panel * PANEL_W * PANEL_H + idx;
}

void displayShow(const Frame& f, uint8_t target, bool dither) {
  // smooth brightness changes (~0.5 s time constant at 50 fps)
  bri += (target - bri) * 0.06f;
  if (fabsf(target - bri) < 0.5f) bri = target;

  for (int y = 0; y < MATRIX_H; y++)
    for (int x = 0; x < MATRIX_W; x++) leds[displayXY(x, y)] = f.px[y][x];
  lastFrame = f;

  uint16_t ma = min<uint16_t>(cfg.maxMilliamps, PSU_HARD_LIMIT_MA);
  FastLED.setMaxPowerInVoltsAndMilliamps(5, ma);
  // Temporal dithering flickers at very low brightness, so modes that run
  // dim (movie, night) switch it off.
  FastLED.setDither(dither ? BINARY_DITHER : DISABLE_DITHER);
  FastLED.setBrightness((uint8_t)lroundf(bri));
  FastLED.show();
}

uint8_t displayBrightness() { return (uint8_t)lroundf(bri); }
const Frame& displayLastFrame() { return lastFrame; }

// Each panel gets its number and colour; a white dot runs along the top row
// from left to right. If the dot or digits look wrong, change the layout
// options on the web page until they are right.
void drawTestPattern(Frame& f, uint32_t ms) {
  static const CRGB tint[4] = {CRGB(40, 0, 0), CRGB(0, 40, 0), CRGB(0, 0, 40), CRGB(30, 30, 0)};
  f.clear();
  for (int p = 0; p < PANELS; p++) {
    f.rect(p * PANEL_W, 0, PANEL_W, PANEL_H, tint[p & 3]);
    char n[2] = {char('1' + p), 0};
    drawText(f, p * PANEL_W + 5, 4, n, CRGB::White, 2);
  }
  f.set(0, MATRIX_H - 1, CRGB::Yellow);                 // bottom-left marker
  f.set((ms / 100) % MATRIX_W, 0, CRGB::White);        // runner on the top row
}
