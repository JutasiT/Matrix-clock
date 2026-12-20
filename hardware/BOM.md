# Bill of materials (BOM)

Current build: 3x 16x16 WS2812B panels (48x16 px), Waveshare ESP32-S3-Zero, built-in Mean Well LRS-50-5 supply.
Tags match schematic MC-EL-001 rev F ([schematic/](schematic/)). Prices are gross (incl. 27 % Hungarian VAT), checked 2026-12-20; nothing bought yet.
Full working list with sources, alternatives and Hungarian import notes: [docs/ai-context/tasks/T02_parts_shopping_list.md](../docs/ai-context/tasks/T02_parts_shopping_list.md).

Status: **DECIDED** = chosen, **CANDIDATE** = proposed, not final, **OPEN** = not chosen or not priced yet.

## Electronics

| Tag | Part | Shop / code | Qty | Price | Status |
|---|---|---|---|---|---|
| -P1..-P3 | 16x16 WS2812B flexible LED matrix (~160x160 mm, 10 mm pitch) | TavIR T39971 | 3 | 17,850 Ft | CANDIDATE |
| -K1 | Waveshare ESP32-S3-Zero (ESP32-S3FH4R2, 4 MB flash, 2 MB PSRAM, USB-C) | Hestore 100.469.07 | 1 | 3,062 Ft | DECIDED S3 / CANDIDATE board |
| -K2 | Adafruit Pixel Shifter #6066 (74HCT2G34 level shifter board) | DigiKey HU | 1 | 1,929 Ft + shipping | CANDIDATE (fallback SN74AHCT125N, Hestore 100.429.91) |
| -T1 | Mean Well LRS-50-5, 5 V 10 A supply (inside the house) | Hestore 100.373.64 | 1 | 6,151 Ft | DECIDED |
| -X1 | IEC C14 inlet with switch + fuse holder AC-01 | Hestore | 1 | 950 Ft | CANDIDATE |
| -F1 | Mains fuse for -X1 (time-lag, rating OPEN: check LRS-50-5 datasheet) | - | 1 + spare | - | OPEN |
| -F2 | 5 V fuse + holder (rating follows ~8 A firmware cap) | - | 1 | - | OPEN |
| -W1 | IEC C13 mains cord | - | 1 | - | OPEN |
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
| M3 heat-set insert M3-INSERT-6 (4.6 mm OD x 6 mm) | Hestore 100.423.96 | 16 | 1,881 Ft | back covers + mains lid |
| M3x8 socket cap screw (HBKNY) | Hestore 100.351.71 | 16 | 1,116 Ft | back covers + mains lid |
| M3x12 socket cap screw (HBKNY) | Hestore 100.351.41 | 8 | 579 Ft | shell joint ribs |
| M3x16 socket cap screw (HBKNY) | Hestore 100.351.42 | 6 | 390 Ft | backplates |
| M3 hex nut, galvanized (HTL) | Hestore 100.231.19 | 14 | 781 Ft | ribs + backplates |
| M3x6 button-head screw (DBKNY) | Hestore 100.361.37 | 2 | 130 Ft | PSU to mains box floor |
| Double-sided foam tape ~1 mm | - | 1 | - | Pixel Shifter mount |
| Cable grommet 10 mm | - | 1 | - | 5 V wires out of mains box |
| CA superglue for PETG | - | 1 | - | shell + front seams |
| PETG filament: black (shell), white (front), orange (knob caps) | owned | - | - | printed parts |
| Wire, earth lug, connectors | - | - | - | OPEN |

**Total: about 43,480 Ft + shipping** (TavIR + Hestore + DigiKey). Add 2-4 spare screws and nuts.
