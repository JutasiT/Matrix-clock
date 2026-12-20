#include "knobs.h"
#include "config.h"

#if HAVE_KNOBS
struct Knob {
  uint8_t a, b, sw;
  volatile int16_t acc = 0;
  volatile uint8_t prev = 0;
  // button
  bool down = false;
  bool longSent = false;
  uint32_t changeMs = 0, downMs = 0;
};

static Knob knobs[2] = {{PIN_KNOB_L_A, PIN_KNOB_L_B, PIN_KNOB_L_SW},
                        {PIN_KNOB_R_A, PIN_KNOB_R_B, PIN_KNOB_R_SW}};

// Quadrature table: index = prev state << 2 | new state.
static const int8_t QDEC[16] = {0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0};

static void IRAM_ATTR knobIsr(void* arg) {
  Knob* k = (Knob*)arg;
  uint8_t s = (digitalRead(k->a) << 1) | digitalRead(k->b);
  k->acc += QDEC[(k->prev << 2) | s];
  k->prev = s;
}
#endif

void knobsBegin() {
#if HAVE_KNOBS
  for (auto& k : knobs) {
    pinMode(k.a, INPUT_PULLUP);
    pinMode(k.b, INPUT_PULLUP);
    pinMode(k.sw, INPUT_PULLUP);
    k.prev = (digitalRead(k.a) << 1) | digitalRead(k.b);
    attachInterruptArg(k.a, knobIsr, &k, CHANGE);
    attachInterruptArg(k.b, knobIsr, &k, CHANGE);
  }
#endif
}

KnobInput knobsPoll() {
  KnobInput out;
#if HAVE_KNOBS
  uint32_t now = millis();
  for (int i = 0; i < 2; i++) {
    Knob& k = knobs[i];
    // rotation
    noInterrupts();
    int16_t det = k.acc / KNOB_STEPS_PER_DETENT;
    k.acc -= det * KNOB_STEPS_PER_DETENT;
    interrupts();
    if (det != 0) {
      out.ev = i == 0 ? K_LEFT_TURN : K_RIGHT_TURN;
      out.steps = constrain(det, -10, 10);
      return out;
    }
    // button with 30 ms debounce, long press at 700 ms
    bool pressed = digitalRead(k.sw) == LOW;
    if (pressed != k.down && now - k.changeMs > 30) {
      k.down = pressed;
      k.changeMs = now;
      if (pressed) { k.downMs = now; k.longSent = false; }
      else if (!k.longSent) { out.ev = i == 0 ? K_LEFT_PRESS : K_RIGHT_PRESS; return out; }
    }
    if (k.down && !k.longSent && now - k.downMs > 700) {
      k.longSent = true;
      out.ev = i == 0 ? K_LEFT_LONG : K_RIGHT_LONG;
      return out;
    }
  }
#endif
  return out;
}
