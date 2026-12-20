# Bill of materials (BOM)

Current build: 3x 16x16 WS2812B panels (48x16 px), Waveshare ESP32-S3-Zero, built-in Mean Well LRS-50-5 supply.
Tags match schematic MC-EL-001 rev K ([schematic/](schematic/)). Prices are gross (incl. 27 % Hungarian VAT), checked 2026-12-20; nothing bought yet.
Spreadsheet tracker with dropdowns: [BOM.xlsx](BOM.xlsx) (generator: [bom-src/make_bom.py](bom-src/make_bom.py)). Full working list with sources, alternatives and Hungarian import notes: [docs/ai-context/tasks/T02_parts_shopping_list.md](../docs/ai-context/tasks/T02_parts_shopping_list.md).

Status: **DECIDED** = chosen, **CANDIDATE** = proposed, not final, **OPEN** = not chosen or not priced yet.

## Electronics

| Tag | Part | Shop / code | Qty | Price | Status |
|---|---|---|---|---|---|
| -P1..-P3 | 16x16 WS2812B flexible LED matrix (~160x160 mm, 10 mm pitch) | TavIR T39971 | 3 | 17,850 Ft | CANDIDATE |
| -K1 | Waveshare ESP32-S3-Zero (ESP32-S3FH4R2, 4 MB flash, 2 MB PSRAM, USB-C) | Hestore 100.469.07 | 1 | 3,062 Ft | DECIDED S3 / CANDIDATE board |
| -X2 | Bypass link (wire or 2-pin header + jumper, GPIO1 -> -R1) | owned | 1 | - | CANDIDATE |
| -K2 | *Optional, later:* Adafruit Pixel Shifter #6066 (74HCT2G34 level shifter), only if the panels flicker without it | DigiKey HU | 0 (1 later) | 1,929 Ft if bought | DECIDED: build without it, space and wiring kept |
| -T1 | Mean Well LRS-50-5, 5 V 10 A supply (inside the house) | Hestore 100.373.64 | 1 | 6,151 Ft | DECIDED |
| -X1 | IEC C14 inlet with switch + 5x20 fuse holder AC-01 (3-pin, earthed) | Hestore prod_10041697 | 1 | 950 Ft | DECIDED |
| -F1 | Mains fuse 5x20 mm T1A time-lag, glass | Hestore 100.237.09 | 2 (1 spare) | 225 Ft | CANDIDATE |
| -F2 | 5 V fuse + holder (rating follows ~8 A firmware cap) | - | 1 | - | OPEN |
| -W1 | Mains cord Schuko to IEC C13, 3x1 mm², 3 m (AK-PC-06C) | Hestore 100.515.81 | 1 | 3,567 Ft | CANDIDATE (length depends on socket distance) |
| -C1 | 1000 µF / 10 V low-ESR electrolytic | Hestore 100.284.94 | 1 | 156 Ft | CANDIDATE |
| -R1 | 330 Ω resistor (LED data) | owned | 1 | - | DECIDED |
| -B1 | Hi-Link LD2410C 24 GHz mmWave presence radar | Hestore prod_10046482 | 1 | 2,527 Ft | DECIDED |
| -B2 | GY-302 (BH1750) ambient light sensor, I2C | Hestore 100.479.98 | 1 | 809 Ft | DECIDED |
| -B3 | INMP441-M I2S MEMS microphone | Hestore 100.431.82 | 1 | 2,473 Ft | DECIDED |
| -B5, -Q2, -R3, -R4 | Passive piezo buzzer SFN-1207PA5.0 + BC337-40 NPN + 2x 1 kΩ (owned), on GPIO14; holder on the left shell (P01) | Hestore 100.423.84 / 100.207.96 | 1 / 1 / 2 | 198 + 58 Ft | DECIDED (Tamás) |
| -B4 | SHT40-M temperature + humidity, I2C 0x44 | Hestore 100.480.37 | 1 | 1,123 Ft | DECIDED sensor / CANDIDATE module |
| -S1, -S2 | EC11B-RTM rotary encoder module with push button | Hestore 100.489.80 | 2 | 1,580 Ft | DECIDED |

## Mechanical hardware (enclosure v8)

Quantities counted from the v8 assembly guide (each of the 3 display units: 2x M3x8 into front inserts, 2x M3x16 + nuts at the top, 2x M3x10 into inserts in the backplate feet; shells glued at the joint ribs). **The spreadsheet [BOM.xlsx](BOM.xlsx) still has the v7 counts and no M3x10 row until it is updated.**

| Part | Shop / code | Qty (v8) | Use | Status |
|---|---|---|---|---|
| M3 heat-set inserts (M3 x 4.6 OD x 6 mm in the CAD) | owned | 23 | back covers (11), front top strips (6), backplate feet (6) | DECIDED |
| M3x8 socket cap screw (HBKNY) | Hestore 100.351.71 | 17 | back covers (11), backplate to front (6) | CANDIDATE |
| M3x10 socket cap screw | - | 6 | backplate feet, from below | CANDIDATE, not priced |
| M3x12 socket cap screw (HBKNY) | Hestore 100.351.41 | 2 | IEC inlet | CANDIDATE |
| M3x16 socket cap screw (HBKNY) | Hestore 100.351.42 | 6 | display units, top, from the back | CANDIDATE |
| M3 hex nut, galvanized (HTL) | Hestore 100.231.19 | 8 | display units top (6, glued in), IEC inlet (2) | CANDIDATE |
| Cable ties | - | 2 | hold the PSU on its pads | CANDIDATE |
| Self-adhesive feet, at least 3 mm high | - | 4 | bottom corners, off the vent slots | CANDIDATE |
| Alternative: M2-M5 socket cap screw kit (Allegro 1500 pcs, or NINDEJIN 1060 pcs on AliExpress 4000039275203) | - | 1 | instead of loose Hestore screws | not chosen |
| Double-sided foam tape ~1 mm | - | 1 | optional Pixel Shifter mount | CANDIDATE |
| CA glue | - | 1 | shell joint ribs (v8), M3 nuts in backplate pockets, sensor mounts, SHT40 pocket seal | CANDIDATE |
| PETG filament: black (shell), white (front), orange (knob caps) | owned | - | printed parts | DECIDED |
| 5 V fuse, wire, earth lug, connectors | - | - | - | OPEN |

Add 2-4 spare screws and nuts of each size. The PSU needs no screws: it sits on pads, held by 2 cable ties; the optional clip-on cover P11 goes over its 230 V terminals.

**Total: about 42,340 Ft + shipping** (sum of the "To buy" rows in [BOM.xlsx](BOM.xlsx), v7 screw counts; the v8 screw changes move it by less than 500 Ft). TavIR + Hestore; no DigiKey order while the level shifter is left out.
