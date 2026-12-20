// Matrix clock - compile-time hardware configuration.
// Everything that can change at runtime (Wi-Fi, location, colours, panel
// orientation, thresholds) lives in settings.h and is edited from the web page.
#pragma once
#include <Arduino.h>

#define FW_VERSION "0.3.0"
#define HOSTNAME   "matrixclock"          // http://matrixclock.local

// ---------------------------------------------------------------- display
#define PANEL_W   16
#define PANEL_H   16
#define PANELS    3                       // 3 side by side = 48x16 (set 4 for 64x16)
#define MATRIX_W  (PANEL_W * PANELS)
#define MATRIX_H  PANEL_H
#define NUM_LEDS  (MATRIX_W * MATRIX_H)
#define LED_TYPE  WS2812B
#define LED_ORDER GRB                     // ASSUMPTION: most WS2812B panels are GRB

// Absolute upper limit for the power cap, whatever the web page says.
// LRS-50-5 is rated 10 A; keep 20 % margin (CANDIDATE, see ai-context 00).
#define PSU_HARD_LIMIT_MA 8000

// ---------------------------------------------------------------- pins
#if CONFIG_IDF_TARGET_ESP32S3
// ---- Waveshare ESP32-S3-Zero = schematic "Matrix clock schematic" Rev F GPIO map
// 4 MB flash, 2 MB quad PSRAM. Onboard WS2812 on GPIO21 is unused.
// GPIO43 (UART0 TX) has a 499 ohm series resistor and prints the boot log; Serial
// goes over native USB (USB CDC On Boot), so UART0 pins are free for the radar.
// The 5V pad is VBUS with no diode: flash with the PSU OFF, then update over Wi-Fi.
// Spare pads: GPIO14-18, 38-42.
#define PIN_LEDS         1   // -> Pixel Shifter DAT
#define PIN_RADAR_RX    44   // S3 RX <- LD2410C TX
#define PIN_RADAR_TX    43   // S3 TX -> LD2410C RX
#define PIN_RADAR_OUT    7   // LD2410C OUT
#define PIN_I2C_SDA      2   // BH1750 (0x23) + SHT40 (0x44); passed explicitly to Wire
#define PIN_I2C_SCL      3
#define PIN_MIC_SCK      4   // INMP441 SCK
#define PIN_MIC_WS       5   // INMP441 WS
#define PIN_MIC_SD       6   // INMP441 SD (L/R to GND = left)
#define PIN_KNOB_L_A     8   // knob 1 S1/A: turn = app, press = movie, hold = night
#define PIN_KNOB_L_B     9   // knob 1 S2/B
#define PIN_KNOB_L_SW   10   // knob 1 KEY
#define PIN_KNOB_R_A    11   // knob 2 S1/A: app control, hold = brightness
#define PIN_KNOB_R_B    12   // knob 2 S2/B
#define PIN_KNOB_R_SW   13   // knob 2 KEY
#define PIN_BUZZER      14   // CANDIDATE (spare pad): passive buzzer via NPN; harmless if not fitted

#elif CONFIG_IDF_TARGET_ESP32C3
// ---- (previous board) ESP32-C3 SuperMini (Tamas's board, Hestore prod_10048018)
// = schematic "Matrix clock schematic" Rev C/D, sheet 4 GPIO map (all 13 GPIOs used).
// Radar is read-only (LD2410C TX -> GPIO20; RX and OUT open; change radar
// settings with its Bluetooth app). GPIO2 has an external 10k pull-up (strapping pin).
// GPIO8/9 are strapping pins too (I2C pull-ups keep them high at reset).
// GPIO18/19 = native USB. Never connect USB and the 5 V supply at once:
// flash once over USB, then update over Wi-Fi (Arduino OTA or /update page).
#define PIN_LEDS         2   // -> SN74AHCT125N 1A (wire 203)
#define PIN_RADAR_RX    20   // ESP RX <- LD2410C TX (wire 206)
#define PIN_RADAR_TX    -1   // not wired
#define PIN_RADAR_OUT   -1   // not wired
#define PIN_I2C_SDA      8   // BH1750 + SHT40 (wire 204)
#define PIN_I2C_SCL      9   // (wire 205)
#define PIN_MIC_SCK     21   // INMP441 SCK (wire 207). UART0 TX at boot: the mic ignores it
#define PIN_MIC_WS       0   // INMP441 WS (wire 208)
#define PIN_MIC_SD       1   // INMP441 SD (wire 209)
#define PIN_KNOB_L_A     3   // knob 1 S1/A, "CLK" (wire 210): turn = page, press = movie, hold = night
#define PIN_KNOB_L_B     4   // knob 1 S2/B, "DT"  (wire 211)
#define PIN_KNOB_L_SW    5   // knob 1 KEY, "SW"  (wire 212)
#define PIN_KNOB_R_A     6   // knob 2 S1/A, "CLK" (wire 213): turn = brightness, press = dismiss, hold = timer
#define PIN_KNOB_R_B     7   // knob 2 S2/B, "DT"  (wire 214)
#define PIN_KNOB_R_SW   10   // knob 2 KEY, "SW"  (wire 215)
#define PIN_BUZZER      -1   // no free GPIO on the C3

#else
// ---- classic ESP32-WROOM-32 (fallback if the board changes; schematic Rev A map)
// Avoid strapping pins 0, 2, 5, 12, 15 and flash pins 6-11.
#define PIN_LEDS        16   // -> SN74AHCT125N 1A, 1Y -> 330 ohm -> panel 1 DIN
#define PIN_RADAR_RX    26   // ESP RX <- LD2410C TX
#define PIN_RADAR_TX    27   // ESP TX -> LD2410C RX
#define PIN_RADAR_OUT   35   // LD2410C OUT, input-only pin. -1 = not wired
#define PIN_I2C_SDA     21   // BH1750 + temp/humidity sensor share the bus
#define PIN_I2C_SCL     22
#define PIN_MIC_SCK     32
#define PIN_MIC_WS      25
#define PIN_MIC_SD      33   // INMP441 L/R to GND = left channel
#define PIN_KNOB_L_A    18
#define PIN_KNOB_L_B    19
#define PIN_KNOB_L_SW   23
#define PIN_KNOB_R_A     4
#define PIN_KNOB_R_B    13
#define PIN_KNOB_R_SW   14
#define PIN_BUZZER      15
#endif
// Knob modules are powered from 3V3 (their pull-ups must never see 5 V).

#define KNOB_STEPS_PER_DETENT 4   // EC11 usually 4 quadrature steps per click; try 2 if it skips

// Set to 0 to compile without a part that is not fitted yet.
#define HAVE_RADAR  1
#define HAVE_LIGHT  1
#define HAVE_MIC    1
#define HAVE_KNOBS  1
#define HAVE_BUZZER 1    // optional passive buzzer on PIN_BUZZER (timer alarm, stopwatch, clicks)
#define HAVE_CLIMATE 1   // indoor temp/humidity on I2C: SHT40 per schematic Rev C; SHT3x / AHT20 also auto-detected

// ---------------------------------------------------------------- timing
#define WEATHER_INTERVAL_MS   (15UL * 60UL * 1000UL)   // open-meteo refresh
#define FRAME_MS              20                       // 50 fps
