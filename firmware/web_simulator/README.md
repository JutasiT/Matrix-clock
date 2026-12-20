# Matrix clock browser simulator

`site/` is a static web page (index.html + firmware.js + firmware.wasm, about 100 KB) that runs the **real firmware code** (app.cpp, faces.cpp, anim.cpp, gfx.cpp, audio.cpp from `../matrix_clock`) compiled to WebAssembly. Only the hardware is replaced (`wasm_main.cpp`): LEDs -> canvas, knobs -> page, sensors/weather/time -> sliders.

- Knobs: drag around or mouse-wheel to turn (20 detents per turn like the EC11), click = press, hold 0.7 s = long press. Keys A/D/S (left) and J/L/K (right).
- Room: presence (away after 3 s instead of 10 min), room light (log slider + lights on/off buttons), indoor temp/humidity.
- Synthetic music into the real FFT; outside weather; real or set time with 1-600x speed; mode buttons; animation preview; timer; messages; EN/HU.
- Brightness: "Show true brightness" dims like the LEDs would.

Host: any static web server (GitHub Pages works). Opening index.html from disk (file://) does not load the .wasm in most browsers.
Rebuild after firmware changes: `./build.sh` (needs Emscripten). Built with emsdk latest on 2026-12-20, firmware v0.2.1.
Status: CANDIDATE. Tested in headless Chrome (clock, indoor, music, timer, night via long press, away/arrival animation; no page errors).
