# T05 Firmware (OPEN, v0.2 written, not run on hardware)

- Code: /mnt/project-files/firmware/matrix_clock (Arduino sketch), README: firmware/README.md, screen preview: firmware/screens_preview.png, PC renderer: firmware/preview_sim.
- DECIDED-by-Claude (CANDIDATE until Tamás agrees): custom firmware, not a fork. AWTRIX 3 is discontinued and 32x8/MQTT-centred; PixelIt/WLED don't do our modes/pages; others are fixed-layout. See README table.
- Stack (CANDIDATE): Arduino-ESP32 core 3.3.x, FastLED 3.10, ArduinoJson 7, ld2410 (ncmreynolds), BH1750 (claws); own drivers for SHT40/SHT3x/AHT20 and EC11 knobs; open-meteo weather (no key).
- Board: ESP32-C3 SuperMini, pins = schematic rev C/D (all 13 GPIOs). Needs partition "Minimal SPIFFS" (app is 1.43 MB = 72 %).
- Compile check 2026-12-20: clean, no warnings in project files, ESP32-C3 + classic ESP32.
- Features v0.1: big clock, weather, forecast, indoor T/H, date, timer pages; away/active/movie/night modes (radar + lux + night window); alerts (scroll in active, dot in movie/night); rain-soon alert; phone page with live preview + settings + test pattern; HTTP notify API; OTA (/update, Arduino OTA); Wi-Fi setup AP.

## Defaults (ASSUMPTION, tune on hardware)
- Current cap 5000 mA (hard max 8000). Movie below 5 lx (1 min), leave above 15 lx (20 s). Night 23:00-06:30. Away after 10 min.
- Panel order/orientation unknown: fix with test pattern + web layout options. Colour order GRB.

## Open
- Language: EN default, HU without accents available (3x5 font has no accents). Ask Tamás.
- What should the mic do? (now: loudness only, optional presence helper)
- Hungarian name days, calendar, other info pages? Ask Tamás.
- First run on hardware.

## v0.2 (2026-12-20, after Tamás's feedback)
- DECIDED (Tamás): knob 1 = choose app (clock, weather, indoor, timer, music visualizer, auto carousel); knob 2 = app-specific control (timer: turn = set, press = start; clock: turn = face). Clock face with seconds. Use more pixels (lit backgrounds, dark/cut-out digits). Indoor screen without the "old-school" house. LAN control page + OTA.
- CANDIDATE (Claude): 6 clock faces (classic, full HH:MM:SS, cut-out, fill, orbit, info) x 5 themes; knob 2 hold = brightness; movie/night "peek" 15 s; auto movie suppressed in Music app; optional update password.
- Compile check: ESP32-C3, 74 % flash, no warnings in project files. Screens: firmware/screens_preview_v0.2.png.
- ASSUMPTION: FFT gain/tilt values; C3 soft-float FFT fast enough (not measured).
- Still OPEN: language (EN/HU), name days or other info, default app (now Clock).
- 2026-12-20: Tamás asked for a detailed screen -> clock face 7 DETAIL: HH:MM:SS, ISO week (checked against strftime %V for 2000-2099), weekday + day, outside temp, sunrise/sunset (open-meteo daily). Preview: firmware/screen_detail_face.png.

## v0.2.1 (2026-12-20)
- DECIDED (Tamás): board is now the ESP32-S3 -> Waveshare ESP32-S3-Zero, schematic rev F pins in config.h (D30). Compiles clean, 66% app space; C3 still compiles.
- DECIDED (Tamás asked) / CANDIDATE (styles): event animations on arrival and light on/off, random, active mode only (D31, A10). Preview: firmware/event_animations.png; web "Animations" card; POST /api/anim?s=0..6.
- Level shifter question answered: keep it (WS2812B VIH 0.7xVDD = 3.5 V at 5 V vs 3.3 V from the S3; Worldsemi WS2812B datasheet).

- 2026-12-20: Radar code checked against Hi-Link LD2410C protocol V1.07 (datasheets/08_Radar_LD2410C): 256000 8N1, header F4F3F2F1 / tail F8F7F6F5, 0xAA..0x55 0x00, data type 0x01/0x02 and byte offsets all match the ld2410 library. Presence now uses target state 1-3 only (states 4-6 are noise-calibration states).

- 2026-12-20: Browser simulator (D32) in firmware/web_simulator: site/ = index.html + firmware.js + firmware.wasm; rebuild with build.sh (Emscripten, emsdk cloned from GitHub, works here). Re-run build.sh after every firmware change and re-publish site/. Tested in headless Chrome, no page errors.

## v0.3.0 (2026-12-20)
- Tamás asked: timer with seconds + progress bar, stopwatch, buzzer?, stock market app, next 3 M3 departures Pöttyös utca -> Újpest, other ideas. Done (D33, A11, A12): timer redesign, stopwatch, metro, stocks, air quality, countdown, Game of Life, app visibility mask, buzzer sounds (GPIO14, part added by schematic thread as optional rev K).
- Compiles: S3 68 %, C3 76 %. Simulator rebuilt (demo data for online apps, Web Audio buzzer). Preview: firmware/new_apps_preview.png.
- OPEN: Tamás to register free BKK + Finnhub keys and enter them on the web page; first live test of go.bkk.hu / finnhub.io / air-quality-api.open-meteo.com on the clock.

- 2026-12-20: Stop BKK_F01878 verified against BKK GTFS (headsign Újpest-központ). A11 now DECIDED.

- 2026-12-20: Buzzer approved by Tamás (schematic thread); firmware comments set to DECIDED.
