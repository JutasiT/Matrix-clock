# 01 Decisions and assumptions

| ID | Date | Statement | Status | Source |
|----|------|-----------|--------|--------|
| D01 | 2026-12-20 | Panels arranged side by side | DECIDED | Tamás |
| D02 | 2026-12-20 | 3 panels (48x16); 4 (64x16) as alternative | CANDIDATE | discussion |
| D03 | 2026-12-20 | Presence sensing with 24 GHz mmWave (LD2410 family) rather than PIR, because it detects people sitting still | CANDIDATE | DFRobot SEN0557 wiki |
| D04 | 2026-12-20 | Ambient light sensor for auto brightness | CANDIDATE | discussion |
| D05 | 2026-12-20 | I2S MEMS mic (e.g. INMP441 as used by WLED audio reactive) optional | CANDIDATE | kno.wled.ge |
| D06 | 2026-12-20 | Mode system: Away / Ambient(movie) / Active / Night / Alert | CANDIDATE | discussion |
| A01 | 2026-12-20 | "ESP32 mini" = D1-mini-format ESP32 board | ASSUMPTION | - |
| O01 | 2026-12-20 | Home Assistant? -> No, standalone (see D07) | CLOSED | Tamás |
| D07 | 2026-12-20 | No Home Assistant: standalone firmware, own web UI on phone, weather from an internet API | DECIDED | Tamás |
| D08 | 2026-12-20 | Placement: under the TV | DECIDED | Tamás |
| D09 | 2026-12-20 | Crisp square pixels: printed grid (baffles) + thin 3D printed diffuser in front of LEDs | DECIDED | Tamás |
| D10 | 2026-12-20 | Movie mode auto trigger without HA: presence + dark room (light sensor), and/or TV on-network check, and/or IR receiver for TV remote | CANDIDATE | discussion |
| A02 | 2026-12-20 | Candidate panel: AliExpress item 1005007218748810 (Tamás link); specs (pitch, size, LED type) not verified yet | ASSUMPTION | Tamás |
| D11 | 2026-12-20 | Power injection to every panel from one 5 V supply; ESP32 fed from same rail; level shifter + series resistor on data | CANDIDATE | Adafruit Uberguide |
| O02 | 2026-12-20 | Diffuser thickness/material and grid depth: needs test coupon once panel pitch known | OPEN | - |
| D12 | 2026-12-20 | Use Tamás's own ESP32 (model OPEN); remove from shopping list | DECIDED | Tamás |
| D13 | 2026-12-20 | BSS138-type bidirectional shifter not used for LED data; 74AHCT125 instead | CANDIDATE | WLED forum |
| O04 | 2026-12-20 | Exact model of Tamás's ESP32 -> ESP32-C3 SuperMini (Hestore 100.480.18); own level shifter still unknown but not used | CLOSED (ESP32) | Tamás |
| D14 | 2026-12-20 | Add-ons: LD2410C presence, BH1750 light, INMP441 mic, 2 rotary knobs; no IR, no buzzer | DECIDED | Tamás |
| D15 | 2026-12-20 | PSU integrated in the house (LRS-50-5 + fused IEC inlet) | DECIDED | Tamás |
| D16 | 2026-12-20 | Keep SN74AHCT125N on the order; own shifter not used for LED data | DECIDED | Tamás |
| D18 | 2026-12-20 | Schematic MC-EL-001 rev A: IEC 81346-2 tags, sheet/zone cross-refs, wire numbers 1xx/2xx/3xx per sheet | CANDIDATE | Tamás request |
| D19 | 2026-12-20 | GPIO map (classic ESP32) as on schematic sheet 4; knobs powered from 3V3 not 5V | CANDIDATE | schematic |
| A05 | 2026-12-20 | Pin names checked rev D: LD2410C (datasheet: 1 UART_Tx, 2 UART_Rx, 3 OUT, 4 GND, 5 VCC 5-12 V, IO 3.3 V, 256000 baud), GY-302 (VIN, GND, SCL, SDA, ADDR; 3-5 V; 0x23), INMP441 chip (SCK, SD, WS, L/R, VDD 1.62-3.63 V), EC11 module S1/S2/KEY + power (Tamás; Hestore page has no pinout, A/B phases only). Still unverified: SHT40-M and INMP441-M module silkscreen, EC11 power pin label | PARTLY VERIFIED | Hestore pages + datasheets |
| D20 | 2026-12-20 | Add temp + humidity sensor: SHT40-M (Sensirion SHT40, typ. +/-0.2 C, +/-1.8 %RH per datasheet), on shared I2C bus (GPIO21/22), 3V3 | DECIDED sensor / CANDIDATE module | Tamás + Sensirion SHT4x datasheet v7.3 |
| D21 | 2026-12-20 | SHT40 location: sealed, slotted pocket low at the back of the left end wall, away from LRS-50-5 (aligned with house CAD; replaces side-pod idea) | CANDIDATE | heat from PSU/LEDs rises and would bias readings |
| A06 | 2026-12-20 | Some residual warming will remain; firmware gets a temperature offset calibrated against a reference thermometer | ASSUMPTION | - |
| D22 | 2026-12-20 | GPIO map for ESP32-C3 SuperMini (all 13 exposed GPIOs used): 2 LED data (+10k pull-up -R2), 8 SDA, 9 SCL, 20 radar TX->RX, 21 I2S SCK, 0 WS, 1 SD, 3/4/5 knob 1, 6/7/10 knob 2. Radar RX and OUT not connected | CANDIDATE | schematic rev C, Espressif ESP32-C3 datasheet (strapping 2/8/9) |
| A07 | 2026-12-20 | LD2410C streams reports on TX without commands, so RX can stay open; settings via USB-serial adapter if ever needed | ASSUMPTION | - |
| O06 | 2026-12-20 | Keep C3 (no spare pins, single core) or buy a bigger ESP32 for headroom | OPEN (asked Tamás) | - |
| D23 | 2026-12-20 | Level shifter = ready-made Adafruit Pixel Shifter #6066 (74HCT2G34; V from 3V3, D5 5 V out); SN74AHCT125N + -C2 dropped (fallback only). TXS0108E/BSS138 auto-direction boards not used for LED data | CANDIDATE | Tamás request; Adafruit guide |
| D24 | 2026-12-20 | Small resistors/capacitors owned by Tamás (-R1, -R2); metric fasteners bought at Hestore (socket cap, galvanized nuts, M3-INSERT-6) | DECIDED | Tamás |
| A08 | 2026-12-20 | Pixel Shifter size ~25.5 x 15 mm (Botland spec, conflicting table on same page); check before CAD mount | ASSUMPTION | botland.store |
| D25 | 2026-12-20 | Controller = ESP32-S3 (Tamás). Board: Waveshare ESP32-S3-Zero (Hestore 100.469.07), chosen over S3 SuperMini because SuperMini has only 13 GPIOs | DECIDED S3 / CANDIDATE board | Tamás; Waveshare docs; DeepBlueEmbedded pinout |
| D26 | 2026-12-20 | S3-Zero GPIO map: 1 LED data, 2 SDA, 3 SCL, 44 RX<-radar Tx, 43 TX->radar Rx, 7 radar OUT, 4 SCK, 5 WS, 6 SD, 8/9/10 knob 1 S1/S2/KEY, 11/12/13 knob 2. Spares: pads 14-18, 38-42. -R2 removed. Supersedes D22 | CANDIDATE | schematic rev F |
| D27 | 2026-12-20 | Level shifter stays (WS2812B needs data high >= ~0.7 x VDD; 3.3 V is marginal at 5 V supply) | DECIDED | coordinator/Tamás chat |
| D28 | 2026-12-20 | Keep protective earth: LRS-50-5 is a Class I component (Mean Well enclosed-type manual: "The ground(FG) must be connected to earth ground"; datasheet I/P-FG 2 kVAC = basic insulation), so the clock is Class I per IEC 61140 cl. 7.2. Two-pole C7/C8 (Class II, cl. 7.3) would need a Class II-rated PSU; IRM-60-5 has no FG pin but its datasheet does not state Class II and Hestore does not stock it | DECIDED (Tamás OK to keep earth) | Mean Well manual + LRS-50 datasheet, IEC 61140 ToC |
| D29 | 2026-12-20 | Mains: AC-01 C14 inlet (switch + 5x20 fuse), T1A fuse, Schuko-C13 3x1 mm2 3 m cord | CANDIDATE | Hestore |
| D30 | 2026-12-20 | PSU cooling: mains box needs finger-safe vents (intake low, exhaust high), PSU vents kept free (Mean Well manual); firmware current cap keeps PSU below rating; derating curve values not readable from datasheet text (OPEN) | CANDIDATE | Mean Well manual |
| D17 | 2026-12-20 | House mockup v1: low long house, display = front wall, knobs + radar + mic in front plinth, BH1750 in chimney facing the room, mains compartment back-bottom (see T04) | CANDIDATE | mockup thread |
| A04 | 2026-12-20 | LD2410C works behind ~1.5 mm PETG without a hole; to be tested | ASSUMPTION | - |
| O05 | 2026-12-20 | (v2: now ~270 mm) Does the total height fit under the TV without covering screen / IR receiver? | OPEN | - |
| D18 | 2026-12-20 | House v2: front = display only; 2 knobs on the roof ridge; no external USB (OTA updates); v1 layout (D17) dropped | DECIDED | Tamás |
| D19 | 2026-12-20 | Printer Creality K1C (220x220x250), all parts PETG; colours from stock: black body, orange roof, white grid+diffuser, red chimney + mains lid, black knobs | DECIDED (printer, PETG) / CANDIDATE (colours) | Tamás |
| D20 | 2026-12-20 | House split into 3 body + 3 roof segments at panel joints, bolted via inner ribs (M3); radar behind front roof slope, mic pinholes + chimney on ridge; mains box built into right body segment with IEC inlet in right end wall | CANDIDATE | CAD v2 |
| A05 | 2026-12-20 | CAD dims to verify on real parts: LRS-50-5 99x82x30, IEC cutout 47.5x27.5 + 2 mm wall, EC11 6 mm D-shaft + M7 bushing, M3 insert hole 4.0 mm, panel 160 mm / 10 mm pitch | ASSUMPTION | - |
| D21 | 2026-12-20 | Temp/humidity sensor in a sealed pocket low at the back of the left end wall (P01), 5 vent slots to room air, back cover closes it, wire hole into house; far from PSU (right) and LEDs (front) | CANDIDATE | CAD v2 |
| A06 | 2026-12-20 | T/H pocket (cavity 43 x 32 x 16 mm) fits the SHT40-M (-B4) with header + plug; module size not verified (Hestore page not reachable from here) | ASSUMPTION | - |
| D22 | 2026-12-20 | No house roof (Tamás). v3: flat top cap 30 mm in 3 segments with 45 deg front chamfer; knobs + mic on top; BH1750 behind white window plug and LD2410C behind the chamfer (both face the room); chimney dropped | DECIDED (no roof) / CANDIDATE (cap design) | Tamás |
| O06 | 2026-12-20 | Tamás's ESP32 = Hestore prod_10048018 = ESP32-C3 SuperMini (per concept thread, schematic rev C) | CLOSED | concept thread |
| D23 | 2026-12-20 | ESP32-C3 SuperMini in a clip cradle on the back of the middle backplate (P08_2), USB-C facing left, open end; first flash with back cover off and PSU OFF (never USB + 5 V rail together) | CANDIDATE | CAD v3 |
| A07 | 2026-12-20 | SuperMini size 22.52 x 18 mm (published), cradle pocket 22.9 x 18.4; measure before printing | ASSUMPTION | - |
| D24 | 2026-12-20 | Firmware: custom Arduino code (not AWTRIX/WLED/PixelIt fork), ideas borrowed from them; see firmware/README.md | CANDIDATE | firmware thread |
| D25 | 2026-12-20 | Weather from open-meteo.com (no API key, non-commercial), every 15 min | CANDIDATE | open-meteo docs |
| A08 | 2026-12-20 | Firmware defaults: 5 A current cap, movie <5 lx / >15 lx, night 23:00-06:30, away 10 min, GRB panels | ASSUMPTION | - |
| O07 | 2026-12-20 | Display language (EN vs HU without accents), mic use, extra info pages (name days?) | OPEN | - |
| D24 | 2026-12-20 | v4: no bevel/top cap; one white front face (0.8 mm smooth skin + grid inside + 22 mm radar strip on top); black shell = top+sides+bottom, back open; R12 rounded front-view corners; knobs with orange caps on top; light sensor faces up through white plug; supersedes D22 cap design | DECIDED (Tamás) / CANDIDATE (dims) | Tamás |
| D25 | 2026-12-20 | Shell and front can't print in one piece on the K1C (492 mm vs 220 bed): 3 pieces each, seams at LED panel edges (on a grid wall), shell bolted at ribs + CA glued, front pieces glued edge to edge | DECIDED (Tamás OK with glue) | Tamás |
| D26 | 2026-12-20 | Radar NOT behind the LED panels (copper planes/LEDs block 24 GHz); behind the white strip above the LEDs instead | CANDIDATE | engineering judgment |
| A08 | 2026-12-20 | White grid walls (1.6 mm) leak some light between pixels; option: colour change to black after the 0.8 mm skin (one piece, two colours) | ASSUMPTION | - |
| D26 | 2026-12-20 | Knob 1 selects app (clock/weather/indoor/timer/music/auto), knob 2 is the app-specific control; clock faces show seconds; lit backgrounds and cut-out digits allowed; LAN control page + OTA | DECIDED | Tamás |
| D27 | 2026-12-20 | Mic used for a music visualizer app (FFT) | DECIDED (Tamás) | partly answers O07 |
| D28 | 2026-12-20 | v5: back-cover columns removed. Each backplate is held by 2x M3x16 at the top (through shell screw blocks into M3 nuts glued in hex pockets on the backplate front face) and a shell rib at the bottom; back covers are plain 3 mm lids | DECIDED (Tamás asked) / CANDIDATE (dims) | Tamás, cad/v5/assembly_drawing_v5.pdf p5 |
| D29 | 2026-12-20 | CAD v5.2: Pixel Shifter (25.5x15x10.2, adafruit.com/product/6066) on foam tape in a 2 mm fence on backplate 2; ESP32-S3-Zero holder (2.5 mm end rails, far-end lip + 2 corner hooks, long edges open for wires, USB-C to -x); LRS-50-5 on 2 pads with 2x M3x6 ISO 7380 from below in slotted holes (2 mm counterbore) | CANDIDATE | schematic rev E/F thread |
| A09 | 2026-12-20 | LRS-50-5 bottom hole positions not verified (datasheet drawing unreadable here; "2-M3 L=3" max depth); slots +-6 mm. S3-Zero PCB 1.2 mm thick, top parts 3.2 mm high and 3 mm from the edges. 4.0 mm hole fits M3-INSERT-6 (4.6 OD): test print | ASSUMPTION | - |
| D30 | 2026-12-20 | Firmware ported to Waveshare ESP32-S3-Zero, pins = schematic rev F (config.h `#if CONFIG_IDF_TARGET_ESP32S3`); C3 map kept as fallback. Build: esp32s3, min_spiffs, CDC on boot, PSRAM enabled (66% app space) | DECIDED (board, Tamás) / CANDIDATE (build options) | firmware/README.md |
| D31 | 2026-12-20 | Event animations, random pick: arrival (rain/sparkle/ripple/wipe), light on (sunrise/sparkle/ripple), light off (tv-off/sleepy). Active mode only, never in movie/night/off; setting to disable; web preview | DECIDED (Tamás asked) / CANDIDATE (styles) | firmware/event_animations.png |
| A10 | 2026-12-20 | Light on/off detection = lux changes about 4x vs a ~5 s baseline, 20 s cooldown; tune on hardware | ASSUMPTION | anim/app.cpp |
| D35 | 2026-12-20 | Buzzer added (Tamás approved 19:00): passive piezo SFN-1207PA5.0 (Hestore 100.423.84, 80 dB @ 5 V per Hestore listing) on +5V, low-side BC337-40 from GPIO14 via 1 kOhm, 1 kOhm bleed across piezo, no flyback diode (piezo). Supersedes D14 drop | DECIDED (Tamás) | schematic rev K sheet 3 |
| D34 | 2026-12-20 | Level shifter -K2 not fitted at first build; GPIO1 -> -X2 bypass link -> -R1 330 ohm -> -P1 DIN. Mount and wire route kept so -K2 can be added later (remove -X2 first). Supersedes D27 for the first build. Risk: 3.3 V data is below WS2812B VIH 0.7xVDD = 3.5 V on paper | DECIDED (Tamás) | schematic rev H |
| D33 | 2026-12-20 | Fasteners: Tamás's own M3 heat-set inserts (size OPEN); M3 screws/nuts loose from Hestore (cheapest, Tamás 2026-12-20 16:00; kits on Allegro/AliExpress cost 6,440/7,511 Ft); 2x M3x6 for PSU from Hestore | CANDIDATE (kit) / DECIDED (inserts owned, kit wanted - Tamás) | T02 |
| D32 | 2026-12-20 | Project published on GitHub (JutasiT/Matrix-clock). License: MIT for firmware + scripts, CC BY-SA 4.0 for CAD, schematic, BOM and docs. Repo layout: firmware/, hardware/ (BOM.md, schematic/), cad/ (v5 only), docs/ai-context/ | DECIDED | Tamás |
| D30 | 2026-12-20 | CAD v6: backplates are open frames (10 mm rim + 1 vertical + 1 horizontal bar, ~60 % open) so LED panels can cool; bottom vent slots (3 mm) under segments 1-2, back-cover slots stay as exhaust; no screw/leg holes in the bottom, Tamás uses self-adhesive feet (>= 3 mm) | DECIDED (Tamás) | Tamás |
| D31 | 2026-12-20 | Mains box v6: LRS-50-5 on 4 corner pads (2.5 mm) in L fences, held by 2 lid ribs (no PSU screws, the 2x M3x6 are no longer needed); 2 mm slots in floor under/beside PSU (in) and high in back wall (out); lid to the 5 V side closed (only grommet); earth kept (LRS-50-5 is Class I, AC-01 C14 stays) | CANDIDATE | Mean Well enclosed-type manual via schematic thread |
| D32 | 2026-12-20 | Assembly exported as named, grouped, coloured STEP + GLB (cad/v6) | DECIDED | Tamás asked |
| A10 | 2026-12-20 | Insert hole INSERT_D/INSERT_DEPTH = 4.0/9.0 (one parameter in model.py) until Tamás measures his own inserts | ASSUMPTION | - |
| D32 | 2026-12-20 | Browser simulator = real firmware app code (app/faces/anim/gfx/audio) compiled to WebAssembly with Emscripten; hardware replaced by page controls (knobs, presence, lux, T/H, music, weather, time). Lives in firmware/web_simulator, live at https://jutasit.github.io/Matrix-clock/simulator/ | DECIDED (Tamás asked) / CANDIDATE (design) | firmware/web_simulator/README.md |
| D33e | 2026-12-20 | CAD v6.1: IEC inlet moved to the back and screwed through its flange (AC-01 is "panelre, csavarható", cutout 47.5x26.8, Hestore); radar holder sized from Hi-Link HLK-LD2410C.step (PCB 22x16x1.0, antenna 2.3 mm behind skin, header at bottom edge) | DECIDED (Tamás) | Tamás, Hestore page, Hi-Link STEP |
| D34e | 2026-12-20 | CAD v7: shells print lying on their back with no supports (blocks/ribs reach the bed, 45 deg gussets, slots long in y; checked by overhang.py). Closed mains box + lid dropped: PSU open on pads between end rails, 2 cable ties; optional clip-on terminal cover P11. Inlet in a 3 mm panel of shell 3 at the back. Back covers sit on the back edge (depth 123 mm). Power on only with covers fitted | DECIDED (Tamás) | Tamás |
| D35e | 2026-12-20 | Picture-only step-by-step assembly guide (19 pages) generated from the model: cad/v7/matrix_clock_v7_assembly_guide.pdf (guide.py) | DECIDED | Tamás asked |
| A11 | 2026-12-20 | BKK stop BKK_F01878 = M3 Pöttyös utca towards Újpest-központ: VERIFIED against BKK GTFS (go.bkk.hu public-gtfs, feed 2026-12-19): F01878 trip headsign "Újpest-központ", F01879 "Kőbánya-Kispest". Headsign filter "jpest" kept as safety net | DECIDED (verified) | go.bkk.hu GTFS |
| D33 | 2026-12-20 | Firmware v0.3: timer MM:SS + progress bar; new apps stopwatch, metro (BKK FUTAR, next 3), stocks (Finnhub), air (open-meteo EAQI), countdown, Game of Life; app visibility mask; buzzer sounds | DECIDED (Tamás asked: timer seconds/bar, stopwatch, stocks, M3) / CANDIDATE (air, countdown, life, layouts) | firmware/README.md |
| A11 | 2026-12-20 | BKK stop BKK_F01878 = M3 Pöttyös utca towards Újpest-Központ (from github.com/denes44/BudapestMetroDisplay M3 list, 2nd direction); headsign filter "jpest" as a safety net. go.bkk.hu blocked here, not verified | ASSUMPTION | firmware README |
| A12 | 2026-12-20 | Stooq quotes now need a key (apis.io, early 2026), so stocks use Finnhub /api/v1/quote (free key). Not live-tested (blocked host) | ASSUMPTION | apis.io/apis/stooq/stooq-q-api |
| D36e | 2026-12-20 | CAD v7.1: piezo SFN-1207PA5.0 (Hestore: d 12.5, h 7, pins 5 mm) slides between 2 rails on the inside of the left end wall (y 60, z 150), glued; 5 sound holes d 1.8 through the end wall; BC337 + 2x 1k in heat-shrink near the ESP | DECIDED (Tamás approved buzzer) | schematic rev K |
