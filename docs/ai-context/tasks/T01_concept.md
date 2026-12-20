# T01 Concept (OPEN)

## Parts (CANDIDATE)
- 3x 16x16 WS2812B-class panels, side by side
- ESP32 mini board (A01)
- 5 V supply, sized with firmware current cap (see 00)
- 1000 uF cap at power input, ~330 ohm data resistor (Adafruit guide)
- Level shifter 3.3 V -> 5 V data (e.g. 74AHCT125 family) - CANDIDATE, safe practice
- Power injection to each panel

## Addons (CANDIDATE)
- mmWave presence (LD2410 family): 0.75-6 m, +/-60 deg, detects stationary people, 5-12 V, UART (DFRobot SEN0557 wiki)
- Ambient light sensor (I2C lux type) for auto brightness
- I2S MEMS mic (INMP441) for clap/noise level/music mode
- Optional: piezo buzzer for alarm/timer, temp/humidity sensor, 1 rotary encoder or touch buttons

## Look (ideas)
- Printed pixel grid + diffuser for crisp square pixels; or dark smoked front for "hidden until lit"
- House front = screen, roof hides sensors, chimney = light sensor window

## Modes (CANDIDATE)
- Away: off/very dim when nobody present
- Ambient/movie: time only, warm, dim, no animation; trigger TV playing / button / schedule
- Active: someone present, rotates pages (time, weather, calendar...)
- Night: red, very dim
- Alert: timers, doorbell, washer done; in Ambient shown as a small dot only

## Update 2026-12-20
- DECIDED: no HA (standalone + web UI), under TV, crisp grid + thin printed diffuser.
- CANDIDATE movie-mode triggers: dark room + presence; TV reachable on Wi-Fi; IR receiver so the TV remote's spare buttons switch modes.
- CANDIDATE: under-TV placement means display should be dim by default and sensor faces the couch.

## Open
- 3 vs 4 panels; info pages wanted; diffuser test coupon (needs panel pitch)
