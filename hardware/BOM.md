# Bill of materials (BOM)

Current build: 3x 16x16 WS2812B panels (48x16 px), Waveshare ESP32-S3-Zero, built-in Mean Well LRS-50-5 supply.
Tags match schematic MC-EL-001 rev H ([schematic/](schematic/)). Prices are gross (incl. 27 % Hungarian VAT), checked 2026-12-20; nothing bought yet.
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
| -B4 | SHT40-M temperature + humidity, I2C 0x44 | Hestore 100.480.37 | 1 | 1,123 Ft | DECIDED sensor / CANDIDATE module |
| -S1, -S2 | EC11B-RTM rotary encoder module with push button | Hestore 100.489.80 | 2 | 1,580 Ft | DECIDED |

## Mechanical hardware

| Part | Shop / code | Qty | Price | Use |
|---|---|---|---|---|
| M3 heat-set inserts (M3 x 4.6 OD x 6 mm in the CAD) | owned | 16 | - | back covers + mains lid; set the CAD insert hole to your inserts |
| Screw kit NINDEJIN "Socket 1060pcs" M2-M5 socket cap screws (12.9, black) | AliExpress 4000039275203 | 1 | 7,511 Ft | covers, lid, shell ribs (M3x12), backplates (M3x16) |
| Loose M3 screws + nuts (fallback if the kit is not ordered): M3x8 x16, M3x12 x8, M3x16 x6, M3 nut x14 | Hestore 100.351.71 / .41 / .42 / 100.231.19 | - | ~1,576 Ft | same |
| Double-sided foam tape ~1 mm | - | 1 | - | optional Pixel Shifter mount |
| Cable grommet 10 mm | - | 1 | - | 5 V wires out of mains box |
| CA superglue for PETG | - | 1 | - | shell + front seams |
| PETG filament: black (shell), white (front), orange (knob caps) | owned | - | - | printed parts |
| 5 V fuse, wire, earth lug, connectors | - | - | - | OPEN |

The PSU needs no screws in v6: it sits on pads and is held down by ribs on the mains lid.

**Total: about 49,300 Ft + shipping** (TavIR + Hestore + AliExpress screw kit; no DigiKey order while the level shifter is left out).
