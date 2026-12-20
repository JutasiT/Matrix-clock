#include "audio.h"
#include "sensors.h"
#include <math.h>

static const int N = 256;          // 16 kHz / 256 = 62.5 Hz per bin
static float re[N], im[N], win[N];
static bool ready = false;
static float agc = 1e-4f;          // running maximum for auto gain
static uint8_t edges[AUDIO_BANDS + 1];

static void prepare() {
  for (int i = 0; i < N; i++) win[i] = 0.5f - 0.5f * cosf(2 * PI * i / (N - 1));   // Hann
  // log-spaced band edges between bin 1 and bin 127, each band >= 1 bin
  int prev = 0;
  for (int b = 0; b <= AUDIO_BANDS; b++) {
    int e = lroundf(powf(127.0f, (float)b / AUDIO_BANDS));
    if (e <= prev) e = prev + 1;
    if (e > 127) e = 127;
    edges[b] = e;
    prev = e;
  }
  ready = true;
}

static void fft() {   // in-place radix-2
  for (int i = 1, j = 0; i < N; i++) {
    int bit = N >> 1;
    for (; j & bit; bit >>= 1) j ^= bit;
    j ^= bit;
    if (i < j) { float t = re[i]; re[i] = re[j]; re[j] = t; t = im[i]; im[i] = im[j]; im[j] = t; }
  }
  for (int len = 2; len <= N; len <<= 1) {
    float ang = -2 * PI / len, wr = cosf(ang), wi = sinf(ang);
    for (int i = 0; i < N; i += len) {
      float cr = 1, ci = 0;
      for (int k = 0; k < len / 2; k++) {
        int a = i + k, b = a + len / 2;
        float tr = re[b] * cr - im[b] * ci, ti = re[b] * ci + im[b] * cr;
        re[b] = re[a] - tr; im[b] = im[a] - ti;
        re[a] += tr; im[a] += ti;
        float nr = cr * wr - ci * wi;
        ci = cr * wi + ci * wr;
        cr = nr;
      }
    }
  }
}

float audioSpectrum(float* bands) {
  if (!ready) prepare();
  micSnapshot(re, N);
  for (int i = 0; i < N; i++) { re[i] *= win[i]; im[i] = 0; }
  fft();
  float peak = 0, total = 0;
  for (int b = 0; b < AUDIO_BANDS; b++) {
    float m = 0;
    int lo = edges[b], hi = max<int>(edges[b + 1], lo + 1);
    if (b + 1 <= AUDIO_BANDS && edges[b + 1] == edges[b]) hi = lo + 1;
    for (int k = lo; k < hi && k < N / 2; k++) m = max(m, sqrtf(re[k] * re[k] + im[k] * im[k]));
    m *= 1.0f + b * 0.08f;          // gentle tilt: highs are naturally weaker
    bands[b] = m;
    peak = max(peak, m);
    total += m;
  }
  // auto gain: fast attack, slow release; floor so silence stays dark
  agc = max(peak, agc * 0.995f);
  agc = max(agc, 2e-4f);
  for (int b = 0; b < AUDIO_BANDS; b++) bands[b] = constrain(sqrtf(bands[b] / agc), 0.0f, 1.0f);
  return constrain(sqrtf(total / AUDIO_BANDS / agc), 0.0f, 1.0f);
}
