// Short event animations (about 2 s) drawn over the normal screen:
// someone arrives, the room light goes on, the room light goes off.
// A random one of a few styles is picked each time. Only in ACTIVE mode.
#pragma once
#include "gfx.h"

enum AnimEvent : uint8_t { EV_ARRIVE, EV_LIGHT_ON, EV_LIGHT_OFF };
enum AnimStyle : uint8_t { AN_RAIN, AN_SPARKLE, AN_RIPPLE, AN_WIPE, AN_SUNRISE, AN_TVOFF, AN_SLEEPY, AN_COUNT };

void animTrigger(AnimEvent e);           // random style that suits the event
void animPlay(uint8_t style);            // specific style (web preview)
bool animActive();
void animApply(Frame& f, uint32_t now);  // f = normal screen, gets the effect drawn over it
const char* animName(uint8_t style);
