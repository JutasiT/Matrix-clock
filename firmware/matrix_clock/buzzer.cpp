#include "buzzer.h"
#include "config.h"
#include "settings.h"

struct Note { uint16_t hz, ms; };   // hz 0 = pause
static const Note N_CLICK[] = {{4000, 4}};
static const Note N_BEEP[]  = {{3500, 90}};
static const Note N_START[] = {{2600, 60}, {0, 30}, {3900, 80}};
static const Note N_STOP[]  = {{3900, 60}, {0, 30}, {2600, 80}};
static const Note N_LAP[]   = {{3200, 40}};
static const Note N_ALARM[] = {{4000, 120}, {0, 80}, {4000, 120}, {0, 80}, {4000, 120}, {0, 80}, {4000, 120}, {0, 600}};
static const Note N_CHIME[] = {{2637, 120}, {3136, 120}, {4186, 220}};   // E7 G7 C8 (piezo is loudest near 4 kHz)
struct Tune { const Note* n; uint8_t len; };
static const Tune TUNES[] = {{N_CLICK, 1}, {N_BEEP, 1}, {N_START, 3}, {N_STOP, 3}, {N_LAP, 1}, {N_ALARM, 8}, {N_CHIME, 3}};

static const Tune* cur = nullptr;
static uint8_t idx = 0;
static uint32_t noteEnd = 0, alarmUntil = 0;
static bool ringing = false;
static uint16_t freqNow = 0;

static void toneOut(uint16_t hz) {
  freqNow = hz;
#if HAVE_BUZZER && !defined(SIM)
  if (PIN_BUZZER < 0) return;
  if (hz) {
    ledcWriteTone(PIN_BUZZER, hz);
    // volume = duty cycle (10-bit): 50 % is loudest for a square wave
    static const uint16_t duty[4] = {0, 40, 160, 512};
    ledcWrite(PIN_BUZZER, duty[constrain(cfg.buzVol, 0, 3)]);
  } else {
    ledcWrite(PIN_BUZZER, 0);
  }
#endif
}

void buzzerBegin() {
#if HAVE_BUZZER && !defined(SIM)
  if (PIN_BUZZER >= 0) { ledcAttach(PIN_BUZZER, 2700, 10); ledcWrite(PIN_BUZZER, 0); }
#endif
}

void buzzerPlay(Sound s) {
  if (!cfg.sound || cfg.buzVol == 0) return;
  if (ringing && s != SND_ALARM) return;          // the ringing wins
  cur = &TUNES[s]; idx = 0;
  ringing = (s == SND_ALARM);
  if (ringing) alarmUntil = millis() + 60000;     // gives up after a minute
  noteEnd = millis() + cur->n[0].ms;
  toneOut(cur->n[0].hz);
}

void buzzerStop() { cur = nullptr; ringing = false; toneOut(0); }
bool buzzerAlarmOn() { return ringing; }
uint16_t buzzerFreq() { return freqNow; }

void buzzerLoop() {
  if (!cur) return;
  uint32_t now = millis();
  if ((int32_t)(now - noteEnd) < 0) return;
  if (++idx >= cur->len) {
    if (ringing && (int32_t)(now - alarmUntil) < 0) idx = 0;
    else { buzzerStop(); return; }
  }
  noteEnd = now + cur->n[idx].ms;
  toneOut(cur->n[idx].hz);
}
