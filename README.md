# Matrix clock

A home clock built from three 16x16 WS2812B LED matrices (48x16 pixels) and an ESP32-S3, inside a 3D printed housing. It shows the time, weather, indoor climate and more, with crisp square pixels behind a printed grid and diffuser. It stands under the TV and knows when to stay calm (movie mode) and when to be noticed.

**Project site:** https://jutasit.github.io/Matrix-clock/ (3D model viewer, schematic, BOM, drawings, firmware, datasheets) and a **[firmware simulator](https://jutasit.github.io/Matrix-clock/simulator/)** that runs the real firmware in your browser.

![Render of the clock under a TV](cad/renders/render_front.jpg)

> **Status: work in progress.** The firmware compiles but has not run on hardware yet, the schematic is not released for build, and no parts are bought. Treat everything here as a design to check, not a proven kit.

## Features
- **48x16 RGB display** with square pixels: 10 mm pitch, printed inner grid, one smooth white front.
- **Clock faces**: classic, full HH:MM:SS, cut-out (lit background, dark digits), fill, orbit (seconds comet), info, detail (time, ISO week, date, outside temp, sunrise/sunset). Five colour themes.
- **Weather** from [open-meteo.com](https://open-meteo.com) (no API key): now, next 12 hours, forecast, "rain soon" alert.
- **Indoor climate** (SHT40): temperature + humidity with a 12 h graph.
- **More apps**: timer with progress bar, stopwatch, music visualizer (FFT of the microphone), Budapest metro departures (BKK), stock quotes (Finnhub), air quality, countdown, Game of Life. Metro and stocks need your own free API key, entered on the clock's web page.
- **Optional buzzer** for the timer alarm and beeps.
- **Two knobs on top**: knob 1 picks the app, knob 2 controls it (press, hold and turn shortcuts for movie, night and brightness).
- **Smart modes**: away (radar sees nobody: display off), movie (dark room: dim, still clock), night (dim red), auto brightness from the light sensor.
- **Event animations** when someone arrives or the light switches on/off.
- **LAN control panel** at `http://matrixclock.local`: live preview, apps, settings, messages, test pattern, firmware upload.
- **HTTP API** for notifications and control, **OTA updates** over Wi-Fi.
- Standalone: no Home Assistant or cloud account needed.

![Screens rendered from the real firmware code](firmware/images/screens_preview_v0.2.png)

## Repository layout

| Folder | Contents |
|---|---|
| [firmware/](firmware/) | Arduino firmware (`matrix_clock/`), PC screen renderer (`preview_sim/`), preview images, [firmware README](firmware/README.md) |
| [hardware/](hardware/) | [BOM](hardware/BOM.md) + [spreadsheet](hardware/BOM.xlsx), schematic MC-EL-001 rev K (PDF, PNG, HTML, generator), old wiring concept |
| [cad/](cad/) | Enclosure v7: STL, STEP, 3D view (GLB), 6-page assembly drawing, 19-page picture assembly guide, renders, CadQuery scripts |
| [site/](site/) | Project website (GitHub Pages), built by `.github/workflows/pages.yml` on every push to main |
| [docs/datasheets/](docs/datasheets/README.md) | Index of datasheets and documentation for every part, with download links |
| [docs/ai-context/](docs/ai-context/) | Project notes: decisions, assumptions, cross-check findings, changelog, session log, task files |

## Hardware summary

| Part | Model |
|---|---|
| LED matrix | 3x 16x16 WS2812B flexible panel, 10 mm pitch |
| Controller | Waveshare ESP32-S3-Zero |
| Level shifter | none at first (bypass link); Adafruit Pixel Shifter can be added if the panels flicker |
| Power | Mean Well LRS-50-5 (5 V 10 A) in the right end of the housing, earthed IEC C14 inlet with switch + T1A fuse |
| Presence | Hi-Link LD2410C 24 GHz mmWave radar (behind the white strip above the LEDs) |
| Light | GY-302 / BH1750 (looks up through a window in the top) |
| Temp / humidity | SHT40 module (sealed pocket in the left end wall, away from the PSU) |
| Microphone | INMP441 I2S |
| Controls | 2x EC11 rotary encoder with push button |
| Sound (optional) | passive piezo buzzer + BC337 NPN |

Estimated cost in Hungary: about **42,090 Ft** plus shipping (exact figure in the BOM spreadsheet). Full list with shops and part codes: [hardware/BOM.md](hardware/BOM.md).

## Wiring
One 5 V supply feeds all three panels (each gets its own power wires) and the ESP32. GPIO1 drives the LED data through a 330 Ω resistor into panel 1 (a bypass link -X2 sits where the optional Pixel Shifter level shifter can be fitted later); panels are chained left to right. A 1000 µF capacitor sits at the panel power distribution point.

| GPIO | Signal | GPIO | Signal |
|---|---|---|---|
| 1 | LED data | 4 / 5 / 6 | Mic SCK / WS / SD |
| 2 / 3 | I2C SDA / SCL | 8 / 9 / 10 | Knob 1 A / B / press |
| 44 / 43 | Radar UART RX / TX | 11 / 12 / 13 | Knob 2 A / B / press |
| 7 | Radar OUT | 14 | Buzzer (optional) |

Full schematic (4 sheets): [hardware/schematic/schematic_MC-EL-001_revK.pdf](hardware/schematic/schematic_MC-EL-001_revK.pdf).

![Schematic sheet 2: controller and LED data chain](hardware/schematic/schematic_sheet2.png)

## ⚠️ Mains safety
This design has a **230 V mains supply inside a plastic housing**. Mains wiring can kill and can start fires.
- Only build the mains part if you are competent to do so; otherwise use an external, certified 5 V supply instead.
- The IEC inlet (fused and switched, earthed) is screwed into a panel in the back of the right shell; earth (PE) goes to the supply's FG terminal. Fit the clip-on terminal cover (P11) over the supply's 230 V terminals, keep 230 V wires short and tied down away from the 5 V side, and only open the back covers with the cord unplugged.
- The supply is a Class I device: keep the 3-pin inlet and connect earth. Mains fuse: 5x20 mm T1A time-lag (CANDIDATE, from the LRS-50 datasheet: 0.56 A input, 45 A cold inrush). The 5 V fuse rating is still OPEN.
- **Never plug USB into the ESP32-S3-Zero while the 5 V supply is on.** Its 5 V pad is USB VBUS without a diode and would back-feed your computer. Flash once with the supply off, then update over Wi-Fi.
- Keep the firmware current cap (default 5 A, hard limit 8 A) below the supply rating.

## Build and flash

### Print
See [cad/README.md](cad/README.md) and the picture [assembly guide](cad/guide/matrix_clock_v7_assembly_guide.pdf). PETG on a 220 mm bed printer (made for a Creality K1C): shell in black, front in white, knob caps in orange. Measure your real parts against the CAD first.

### Compile
Arduino IDE 2 or arduino-cli with **esp32 by Espressif 3.3.x**.

1. Board **ESP32S3 Dev Module**, *USB CDC On Boot: Enabled*, *PSRAM: QSPI PSRAM*, *Partition Scheme: Minimal SPIFFS (1.9MB APP with OTA)*.
2. Libraries: **FastLED** 3.10, **ArduinoJson** 7.x, **ld2410** (ncmreynolds), **BH1750** (claws).
3. Open `firmware/matrix_clock/matrix_clock.ino` and upload.

```sh
arduino-cli compile --fqbn "esp32:esp32:esp32s3:PartitionScheme=min_spiffs,CDCOnBoot=cdc,PSRAM=enabled" firmware/matrix_clock
```

Hardware options (panel count, colour order, which sensors are fitted) are in [`firmware/matrix_clock/config.h`](firmware/matrix_clock/config.h). No Wi-Fi password or key is stored in the code.

### First flash
With the 5 V supply **off**, hold BOOT while plugging in USB (empty board), then upload.

### First start
1. With no Wi-Fi saved the clock opens the access point **MatrixClock-Setup**. Join it, open `http://192.168.4.1`, enter your Wi-Fi, save. It restarts.
2. Open `http://matrixclock.local` (or its IP) on your LAN.
3. Settings > Panel layout > **Test pattern**: fix panel order and orientation until panels read 1-2-3 left to right.
4. Set your location (latitude/longitude) and time zone for weather and sunrise/sunset.

### OTA updates
- Arduino IDE: Tools > Port > network port `matrixclock`.
- Or *Sketch > Export Compiled Binary* and upload the `.bin` on the control panel's "Firmware update" card (or `http://matrixclock.local/update`).
- Optional update password under Settings > Wi-Fi & place.

### Preview screens on a PC
```sh
cd firmware/preview_sim && g++ -std=gnu++17 -Istub -I../matrix_clock sim.cpp -o sim && ./sim
```

More detail (apps, knob controls, modes, web API): [firmware/README.md](firmware/README.md).

## Project notes
The design was developed with Claude; every decision, assumption and open question is logged in [docs/ai-context/](docs/ai-context/README.md) (statements are marked DECIDED / CANDIDATE / ASSUMPTION / OPEN). Start with its README. Paths there like `/mnt/project-files/...` refer to the design workspace: in this repo `firmware/` is the same, `diagrams/` is `hardware/schematic/`, and `cad/v7/` is `cad/`.

## License
- Firmware and scripts: [MIT](LICENSE-MIT)
- Hardware design and documentation (CAD, schematic, BOM, docs): [CC BY-SA 4.0](LICENSE-CC-BY-SA-4.0.md)

See [LICENSE](LICENSE) for which files fall under which license.
