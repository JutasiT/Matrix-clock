#include "sensors.h"
#include "config.h"
#include "settings.h"

SensorState sens;

#if HAVE_RADAR
#include <ld2410.h>
static ld2410 radar;
static HardwareSerial RadarSerial(1);   // UART1 exists on ESP32 and ESP32-C3
#endif

#if HAVE_LIGHT
#include <Wire.h>
#include <BH1750.h>
static BH1750 lightMeter;
#endif

#if HAVE_CLIMATE
#include <Wire.h>
// Raw drivers for common I2C temp/humidity sensors (Sensirion SHT3x / SHT4x
// datasheets, Aosong AHT20 datasheet). No extra library needed.
static uint32_t climateMs = 0;
static bool climatePending = false;

static uint8_t crc8(const uint8_t* d, int n) {
  uint8_t c = 0xFF;
  for (int i = 0; i < n; i++) {
    c ^= d[i];
    for (int b = 0; b < 8; b++) c = (c & 0x80) ? (c << 1) ^ 0x31 : c << 1;
  }
  return c;
}

static bool i2cWrite(uint8_t addr, std::initializer_list<uint8_t> bytes) {
  Wire.beginTransmission(addr);
  for (uint8_t b : bytes) Wire.write(b);
  return Wire.endTransmission() == 0;
}

static bool i2cRead(uint8_t addr, uint8_t* buf, uint8_t n) {
  if (Wire.requestFrom(addr, n) != n) return false;
  for (int i = 0; i < n; i++) buf[i] = Wire.read();
  return true;
}

static bool climateTrigger() {
  switch (sens.climate) {
    case 1: return i2cWrite(0x44, {0x24, 0x00});       // SHT3x single shot, high repeatability
    case 2: return i2cWrite(0x44, {0xFD});             // SHT4x high precision
    case 3: return i2cWrite(0x38, {0xAC, 0x33, 0x00}); // AHT2x trigger
  }
  return false;
}

static bool climateRead(float& t, float& h) {
  uint8_t d[7];
  if (sens.climate == 1 || sens.climate == 2) {
    if (!i2cRead(0x44, d, 6) || crc8(d, 2) != d[2] || crc8(d + 3, 2) != d[5]) return false;
    uint16_t rt = (d[0] << 8) | d[1], rh = (d[3] << 8) | d[4];
    t = -45.0f + 175.0f * rt / 65535.0f;
    h = sens.climate == 1 ? 100.0f * rh / 65535.0f : -6.0f + 125.0f * rh / 65535.0f;
    h = constrain(h, 0.0f, 100.0f);
    return true;
  }
  if (sens.climate == 3) {
    if (!i2cRead(0x38, d, 7) || (d[0] & 0x80) || crc8(d, 6) != d[6]) return false;
    uint32_t rh = ((uint32_t)d[1] << 12) | ((uint32_t)d[2] << 4) | (d[3] >> 4);
    uint32_t rt = ((uint32_t)(d[3] & 0x0F) << 16) | ((uint32_t)d[4] << 8) | d[5];
    h = rh * 100.0f / 1048576.0f;
    t = rt * 200.0f / 1048576.0f - 50.0f;
    return true;
  }
  return false;
}

static void climateDetect() {
  float t, h;
  // SHT4x first (the fitted part), then SHT3x (2-byte command); both answer with CRC
  sens.climate = 2;
  if (climateTrigger()) { delay(15); if (climateRead(t, h)) return; }
  sens.climate = 1;
  if (climateTrigger()) { delay(20); if (climateRead(t, h)) return; }
  // AHT2x: calibrate if needed (status bit 3), then test a measurement
  sens.climate = 3;
  uint8_t st;
  if (i2cRead(0x38, &st, 1)) {
    if (!(st & 0x08)) { i2cWrite(0x38, {0xBE, 0x08, 0x00}); delay(10); }
    if (climateTrigger()) { delay(90); if (climateRead(t, h)) return; }
  }
  sens.climate = 0;
}
#endif

const char* climateName() {
  static const char* n[] = {"none", "SHT3x", "SHT4x", "AHT2x"};
  return n[sens.climate];
}

#if HAVE_MIC
#include "driver/i2s_std.h"
static i2s_chan_handle_t micRx = nullptr;
#endif

void sensorsBegin() {
  sens.lastPresentMs = millis();

#if HAVE_RADAR
  if (PIN_RADAR_OUT >= 0) pinMode(PIN_RADAR_OUT, INPUT);
  // LD2410C default UART: 256000 baud 8N1 (Hi-Link manual)
  RadarSerial.begin(256000, SERIAL_8N1, PIN_RADAR_RX, PIN_RADAR_TX);
  radar.begin(RadarSerial, false);   // don't block boot if the radar is missing
#endif

#if HAVE_LIGHT
  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);
  sens.lightOk = lightMeter.begin(BH1750::CONTINUOUS_HIGH_RES_MODE, 0x23, &Wire);
  Serial.printf("[sens] BH1750 %s\n", sens.lightOk ? "ok" : "NOT FOUND");
#endif

#if HAVE_CLIMATE
#if !HAVE_LIGHT
  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);
#endif
  climateDetect();
  Serial.printf("[sens] temp/humidity sensor: %s\n", climateName());
#endif

#if HAVE_MIC
  i2s_chan_config_t cc = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0, I2S_ROLE_MASTER);
  if (i2s_new_channel(&cc, nullptr, &micRx) == ESP_OK) {
    i2s_std_config_t sc = {};
    sc.clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(16000);
    sc.slot_cfg = I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_32BIT, I2S_SLOT_MODE_MONO);
    sc.slot_cfg.slot_mask = I2S_STD_SLOT_LEFT;     // INMP441 L/R pin tied to GND
    sc.gpio_cfg.mclk = I2S_GPIO_UNUSED;
    sc.gpio_cfg.bclk = (gpio_num_t)PIN_MIC_SCK;
    sc.gpio_cfg.ws   = (gpio_num_t)PIN_MIC_WS;
    sc.gpio_cfg.dout = I2S_GPIO_UNUSED;
    sc.gpio_cfg.din  = (gpio_num_t)PIN_MIC_SD;
    sens.micOk = i2s_channel_init_std_mode(micRx, &sc) == ESP_OK && i2s_channel_enable(micRx) == ESP_OK;
  }
  Serial.printf("[sens] I2S mic %s\n", sens.micOk ? "started" : "FAILED");
#endif
}

// ring buffer of the newest samples for the music visualizer
static const int RING = 512;
static int32_t ring[RING];
static volatile int ringPos = 0;

void micSnapshot(float* out, int n) {
  int p = ringPos;
  for (int i = 0; i < n; i++) out[i] = ring[(p - n + i + RING) % RING] / 8388608.0f;
}

static void readMic() {
#if HAVE_MIC
  if (!sens.micOk) return;
  static int32_t buf[256];
  size_t got = 0;
  if (i2s_channel_read(micRx, buf, sizeof(buf), &got, 0) != ESP_OK || got == 0) return;
  size_t n = got / 4;
  // remove DC with a slow running mean, then RMS
  static float dc = 0;
  double acc = 0;
  for (size_t i = 0; i < n; i++) {
    float s = (float)(buf[i] >> 8);          // 24-bit sample, left-justified in 32
    dc += (s - dc) * 0.001f;
    float v = s - dc;
    acc += (double)v * v;
    ring[ringPos] = (int32_t)v;
    ringPos = (ringPos + 1) % RING;
  }
  float rms = sqrt(acc / n);
  float db = 20.0f * log10f(rms / 8388608.0f + 1e-9f);
  sens.soundPeakDb = db;
  sens.soundDb += (db - sens.soundDb) * 0.05f;
  // A sound clearly louder than the room's background counts as presence
  // if enabled (CANDIDATE: helps when the radar misses someone sitting still).
  if (cfg.micPresence && db > sens.soundDb + 12 && db > -50) sens.lastPresentMs = millis();
#endif
}

void sensorsLoop() {
  uint32_t now = millis();

#if HAVE_RADAR
  radar.read();
  bool uartOk = radar.isConnected();
  bool pin = (PIN_RADAR_OUT >= 0) && digitalRead(PIN_RADAR_OUT);
  // Hi-Link protocol V1.07 Table 13: target state 1 = moving, 2 = stationary, 3 = both.
  // 4..6 are background-noise-calibration states, so don't use presenceDetected() (state != 0).
  bool det = uartOk ? (radar.movingTargetDetected() || radar.stationaryTargetDetected()) : pin;
  sens.radarOk = uartOk || pin || sens.radarOk;  // OUT pin only proves itself once high
  if (uartOk && det) {
    sens.distanceCm = radar.movingTargetDetected() ? radar.movingTargetDistance()
                                                   : radar.stationaryTargetDistance();
  }
  if (det) sens.lastPresentMs = now;
#endif

#if HAVE_LIGHT
  static uint32_t lastLux = 0;
  if (sens.lightOk && now - lastLux > 250 && lightMeter.measurementReady()) {
    lastLux = now;
    float l = lightMeter.readLightLevel();
    if (l >= 0) sens.lux = (sens.lux < 0) ? l : sens.lux + (l - sens.lux) * 0.15f;
  }
#endif

  readMic();

#if HAVE_CLIMATE
  // trigger every 5 s, read 120 ms later (longest conversion: AHT2x 80 ms)
  if (sens.climate) {
    if (!climatePending && now - climateMs > 5000) {
      climatePending = climateTrigger();
      climateMs = now;
    } else if (climatePending && now - climateMs > 120) {
      climatePending = false;
      float t, h;
      if (climateRead(t, h)) { sens.tempC = t + cfg.tempOffset; sens.humidity = h; }
    }
  }
#endif

  // Without a working radar we treat the room as always occupied.
  if (!sens.radarOk) sens.lastPresentMs = now;
  sens.present = (now - sens.lastPresentMs) < 3000;
}
