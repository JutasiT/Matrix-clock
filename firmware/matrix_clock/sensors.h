// LD2410C presence radar, BH1750 light sensor, INMP441 microphone.
#pragma once
#include <Arduino.h>

struct SensorState {
  bool   radarOk = false;      // radar answered on UART or OUT pin wired
  bool   present = true;       // someone in the room right now
  uint32_t lastPresentMs = 0;  // millis() when presence was last seen
  uint16_t distanceCm = 0;
  bool   lightOk = false;
  float  lux = -1;             // smoothed, -1 = no sensor
  bool   micOk = false;
  float  soundDb = -99;        // dBFS, smoothed level
  float  soundPeakDb = -99;    // fast level for "loud event" detection
  uint8_t climate = 0;         // 0 none, 1 SHT3x, 2 SHT4x, 3 AHT2x
  float  tempC = NAN;          // indoor, offset from settings applied
  float  humidity = NAN;       // %RH
};

extern SensorState sens;

void sensorsBegin();
void sensorsLoop();            // call every loop
const char* climateName();
void micSnapshot(float* out, int n);   // newest n mic samples, -1..1
