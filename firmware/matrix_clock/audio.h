// Spectrum analyser for the music visualizer (INMP441, 16 kHz, 256-point FFT).
#pragma once
#include <Arduino.h>

#define AUDIO_BANDS 24
// Fills bands[0..23] with 0..1 levels (log-spaced 60 Hz..8 kHz, auto gain).
// Returns overall level 0..1.
float audioSpectrum(float* bands);
