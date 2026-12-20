// Optional passive piezo (SFN-1207PA5.0 per schematic rev K, DECIDED 2026-12-20) driven by LEDC through a BC337
// low-side switch on PIN_BUZZER (active high). Loudest near 4 kHz, so tones sit at 2.6-4.2 kHz.
// Everything here is non-blocking: buzzerLoop() steps through the notes.
#pragma once
#include <Arduino.h>

enum Sound : uint8_t { SND_CLICK, SND_BEEP, SND_START, SND_STOP, SND_LAP, SND_ALARM, SND_CHIME };

void buzzerBegin();
void buzzerLoop();
void buzzerPlay(Sound s);     // respects the "sound" setting; SND_ALARM repeats until buzzerStop()
void buzzerStop();
bool buzzerAlarmOn();
uint16_t buzzerFreq();        // current tone in Hz, 0 = silent (used by the simulator)
