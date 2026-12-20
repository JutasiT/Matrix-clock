# Matrix clock firmware v0.3.0

Custom Arduino firmware for the 48x16 clock (3x 16x16 WS2812B), **Waveshare ESP32-S3-Zero** (DECIDED 2026-12-20; the C3 SuperMini map is kept in config.h as a fallback).
Pins = schematic "Matrix clock schematic" Rev F (https://claude.ai/artifact/V4rzEFXm3hBkBjvKofwYk2), see `matrix_clock/config.h`:
LED data GPIO1 (through the Pixel Shifter) · I2C SDA 2 / SCL 3 (BH1750 + SHT40) · mic SCK 4 / WS 5 / SD 6 · radar OUT 7, UART RX 44 / TX 43 · left knob 8/9/10 · right knob 11/12/13.

Status: CANDIDATE. It compiles clean for ESP32-S3 (68% of app space), ESP32-C3 and classic ESP32 (Arduino-ESP32 core 3.3.13, 2026-12-20), but it has **not run on hardware yet**.
`images/screens_preview_v0.2.png` shows the real drawing code, rendered on a PC (v0.1 screens: `images/screens_preview.png`).

## Why custom firmware (not AWTRIX / WLED)
| Project | Why not used as-is | What we took |
|---|---|---|
| AWTRIX 3 (blueforcer) | Discontinued; built for 32x8; content is pushed via MQTT/HTTP (made for Home Assistant) | App rotation, notification API idea |
| AWTRIX NG | Successor, but licence unclear and focused on Ulanzi/MQTT | - |
| PixelIt | ESP8266/Ulanzi, 8x8-tile sizes, no built-in weather | Web UI with live preview, BH1750 support idea |
| WLED | Effects engine; clock/text is an add-on, no page logic, modes or presence | Current limiter, INMP441 I2S hookup |
| mkgeiger matrix-weather-clock | ESP8266, HUB75 32x16, OpenWeatherMap key | Printed grid + diffuser look, weather icons + forecast page |
| Resinchem Matrix-Clock-ESP32 | Fixed 25x16 layout, author won't support other layouts | Knob for brightness, web app instead of HA |

Our mix (radar + light + mic + knobs, movie/night/away modes, 48x16, no HA) does not exist ready-made, so custom is less work than bending one of these.

## Build
Arduino IDE 2 or arduino-cli:
1. Boards: "esp32 by Espressif" 3.3.x. Board **ESP32S3 Dev Module**, *USB CDC On Boot: Enabled*, *PSRAM: QSPI PSRAM* (the S3-Zero has 2 MB), *Partition Scheme: Minimal SPIFFS (1.9MB APP with OTA)* (default partition is too small).
2. Libraries: **FastLED** (3.10), **ArduinoJson** (7.x), **ld2410** by ncmreynolds, **BH1750** by claws.
3. Open `matrix_clock/matrix_clock.ino`, upload.

CLI: `arduino-cli compile --fqbn "esp32:esp32:esp32s3:PartitionScheme=min_spiffs,CDCOnBoot=cdc,PSRAM=enabled" matrix_clock`

First flash: hold BOOT while plugging in USB (empty board), with the 5 V supply off. **Never connect USB while the 5 V supply is on** (schematic note). After the first flash, update over Wi-Fi: Arduino IDE network port `matrixclock`, or upload the .bin at `http://matrixclock.local/update`.

## First start
1. No Wi-Fi saved -> it opens Wi-Fi **MatrixClock-Setup** and scrolls the hint. Join it, open http://192.168.4.1, enter Wi-Fi, Save. It restarts.
2. Open http://matrixclock.local (or the IP) on any phone/PC on your LAN: the control panel.
3. Settings > Panel layout + **Test pattern on**: you should see panels 1-2-3 left to right, a yellow dot bottom-left and a white dot running left->right on the top row. Tick the options until it is right.
4. Set the current cap (default 5000 mA, hard limit 8000 mA in code). Lit backgrounds use many LEDs; the cap dims the whole frame automatically when needed.

## Apps and knobs (v0.3)
Knob 1 **turn** = choose app: CLOCK, WEATHER, INDOOR, TIMER, STOPWATCH, MUSIC, METRO, STOCKS, AIR, COUNTDOWN, LIFE, AUTO (apps can be hidden under Settings > Apps on the left knob). Knob 2 = control for that app.

| App | Knob 2 turn | Knob 2 press | Knob 2 hold |
|---|---|---|---|
| Clock | face: CLASSIC, FULL (HH:MM:SS), CUT-OUT, FILL, ORBIT, INFO, DETAIL (HH:MM:SS, ISO week, day, outside temp, sunrise + sunset) | colour theme | brightness |
| Weather | view: now, 12 hours, forecast | refresh | brightness |
| Indoor | view: now, 12 h graph | next view | brightness |
| Timer | set minutes (running: +/- 1 min) | start / pause / resume | stop |
| Stopwatch | lap (running) / reset (stopped) | start / stop | reset |
| Music | style: bars, mirror, waterfall | palette | brightness |
| Metro | - | refresh | brightness |
| Stocks | next / previous symbol | refresh | brightness |
| Air | - | refresh | brightness |
| Countdown | - | - | brightness |
| Life | speed | new random start | brightness |
| Auto | skip page | next page | brightness |

- **Timer**: MM:SS (H:MM:SS above an hour) with a progress bar of the time left (green -> yellow -> red, blinks the last 10 s). Ends with a sticky "TIME UP" alert and the buzzer alarm; any knob touch silences it.
- **Stopwatch**: MM:SS.t (H:MM:SS after an hour), a dot sweeping once per second, lap number; a lap shows its split in blue for 2.5 s.
- **Metro**: next 3 departures from the BKK FUTAR API (needs a free key from https://opendata.bkk.hu). Default stop `BKK_F01878` = M3 Pöttyös utca, platform towards Újpest-Központ, and only headsigns containing "jpest" are shown (ASSUMPTION: stop ID from the BudapestMetroDisplay project's M3 list, github.com/denes44/BudapestMetroDisplay; check on first run: the screen shows the headsign). Minutes in big digits, green dot = real-time prediction. Refresh every 30 s. Any other stop works: stop IDs are on go.bkk.hu.
- **Stocks**: Finnhub quote API (free key from https://finnhub.io, 60 calls/min). Symbols under Settings > Stocks (default AAPL, MSFT, NVDA, SPY). Price, change %, and a sparkline of the clock's own samples (every 10 min) with the previous close dotted. Quotes every 5 min. Free tier covers US stocks; others may return nothing (CANDIDATE: verify for Budapest symbols like OTP).
- **Air**: open-meteo air quality, European AQI (EEA bands good .. extremely poor) + PM2.5, every 30 min, no key.
- **Countdown**: days to a yearly date (Settings > Countdown, default XMAS 12-24); HH:MM:SS on the last day, "TODAY!" on the day.
- **Life**: Conway's Game of Life on a 48x16 torus, restarts when it dies out or loops.

Other controls: knob 1 **press** = movie mode on/off, knob 1 **hold** = night mode on/off. Knob 2 **hold** = brightness (then turn; press to leave), except timer/stopwatch as above. Knob 2 press dismisses alerts first.
In movie/night mode the first touch only "peeks": the app shows for 15 s at the dim mode brightness, then the calm clock returns. Auto movie mode does not start while the Music app is on.
App, face, theme and views are remembered after a restart.

## Buzzer (optional, v0.3)
Passive piezo SFN-1207PA5.0 switched by a BC337-40 from GPIO14 (schematic rev K, optional, CANDIDATE until Tamás confirms). Sounds: timer alarm (repeats up to 1 min), start/stop/lap beeps, optional knob clicks. Settings > Sound: on/off, volume (duty cycle), knob clicks. Without the part fitted nothing changes.

## Modes (automatic unless forced from knob or web page)
- **Away**: nobody seen for 10 min (radar) -> off. Missed alerts replay when you come back.
- **Active**: the chosen app. Auto brightness from the light sensor.
- **Movie**: room darker than 5 lx for 1 min while someone is there -> big clock only, warm, very dim, nothing moves. Back to active above 15 lx for 20 s.
- **Night**: 23:00-6:30 -> clock only, dim red.
- **Alerts**: active = scroll twice on a lit background, then a small dot top-right; movie/night = only the slow dot.
- A forced mode ends after 6 h or when the room empties.

## LAN control panel (http://matrixclock.local)
Live copy of the display, app buttons, the knob-2 controls (left / press / right) plus direct face/theme/view buttons, mode buttons, brightness, timer presets, messages with colour, all settings in groups (Wi-Fi, look, brightness and power, automatic modes, carousel, sensor, panel layout), firmware upload with progress bar, restart and factory reset.
No login on the LAN (CANDIDATE). An optional **update password** (Settings > Wi-Fi & place) protects firmware upload and Arduino OTA (user "admin").

## Over-the-air updates
- From the page: Arduino IDE *Sketch > Export Compiled Binary*, then upload `matrix_clock.ino.bin` in the "Firmware update" card.
- From Arduino IDE directly: Tools > Port > network port `matrixclock`.
- Or the bare form at http://matrixclock.local/update.

## Event animations (v0.2.1)
Short (1.5–3 s) animations over the current screen, picked at random (`images/event_animations.png` shows each one as 8 moments):
- **Someone arrives** (radar, away → active): digital rain, sparkle, ripple from the centre, or a rainbow wipe.
- **Light switched on** (lux jumps about 4x within a few seconds): sunrise, sparkle or ripple.
- **Light switched off** (lux drops about 4x): old-TV switch-off, or a sleepy "zzz" fade.
They only play in active mode: never in movie or night mode, never while the display is off. Light events have a 20 s cooldown. Turn them off under Settings > Look ("Event animations"); the "Animations" card on the web page plays each one for preview.

## Web API (LAN)
- `POST /api/notify?text=Washer%20done&color=00ff00&sticky=1`
- `POST /api/app?i=0..5`, `/api/ctl?turn=1` or `?press=1` (= knob 2), `/api/view?face=2&theme=4` (also wView, iView, mStyle, mPal)
- `POST /api/mode?m=auto|active|movie|night|off`, `/api/timer?min=10` or `?action=pause|stop`, `/api/dismiss`, `/api/bright?offset=2`, `/api/restart`
- `POST /api/anim?s=0..6` plays an event animation
- `POST /api/sw?action=start|lap|reset` stopwatch
- `GET /api/state`, `/api/frame`, `/api/settings`

## Weather
open-meteo.com, no API key (non-commercial use), every 15 min. "Rain soon" alert when the next 2 hours have >= 60 % chance.

## Files
`config.h` pins and hardware switches · `settings.*` stored settings · `display.*` panel mapping, brightness, current cap · `gfx.*` fonts, icons, colour helpers · `faces.*` every screen (clock faces, weather, indoor, timer, music) · `audio.*` FFT spectrum · `sensors.*` radar, BH1750, SHT40, mic · `knobs.*` encoders · `weather.*` open-meteo task · `anim.*` event animations · `faces_more.cpp` stopwatch, metro, stocks, air, countdown, life · `online.*` BKK / Finnhub / air quality task · `buzzer.*` piezo sounds · `app.*` modes, apps, knobs, alerts, timer · `web.*` control panel + API · `main.cpp` Wi-Fi, NTP, OTA.
`../preview_sim/` renders the screens on a PC (g++) for checking layouts without hardware.

## Assumptions to check on hardware
- Panel colour order GRB and pixel order (test pattern).
- LD2410C default 256000 baud; presence from its UART data only.
- Self-heating: set "Indoor temp correction" after comparing with a thermometer.
- Light sensor may see the clock's own glow: tune movie lux thresholds.
- Mic: music visualizer + loudness (optional "sound counts as presence"). FFT gain and band tilt are guesses; tune with real music.
- FFT cost per frame not measured (the S3 has an FPU, so it should be small).
- Light on/off thresholds (4x jump) are guesses: tune once the BH1750 sits in the house.

## Browser simulator
`web_simulator/` compiles the real app code to WebAssembly; live at https://jutasit.github.io/Matrix-clock/simulator/. Rebuild with `web_simulator/build.sh` after firmware changes. Metro, stocks and air quality use demo data there.
