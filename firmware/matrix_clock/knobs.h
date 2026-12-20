// Two EC11 rotary encoders with push buttons.
#pragma once
#include <Arduino.h>

enum KnobEvent : uint8_t { K_NONE, K_LEFT_TURN, K_RIGHT_TURN, K_LEFT_PRESS, K_LEFT_LONG,
                           K_RIGHT_PRESS, K_RIGHT_LONG };

struct KnobInput {
  KnobEvent ev = K_NONE;
  int8_t steps = 0;   // for *_TURN: +clockwise / -counter-clockwise detents
};

void knobsBegin();
KnobInput knobsPoll();   // returns one event per call (K_NONE if nothing)
