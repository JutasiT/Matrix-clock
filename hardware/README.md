# Hardware

| File | What |
|---|---|
| [BOM.md](BOM.md) | Parts list with schematic tags, shops and prices |
| [BOM.xlsx](BOM.xlsx) | Same BOM as a spreadsheet tracker (generator in [bom-src/](bom-src/)) |
| [schematic/schematic_MC-EL-001_revK.pdf](schematic/schematic_MC-EL-001_revK.pdf) | Build schematic MC-EL-001 rev K, 4 sheets (PDF) |
| [schematic/schematic_sheet1.png](schematic/schematic_sheet1.png) ... `sheet4.png` | Same sheets as images |
| [schematic/schematic.html](schematic/schematic.html) | Interactive source page (open in a browser) |
| [schematic/schematic_generator.py](schematic/schematic_generator.py) | Python script that generates `schematic.html` |
| [wiring-concept/wiring_concept.html](wiring-concept/wiring_concept.html) | Early concept sketch, **superseded** by the schematic, kept for history |

## Schematic sheets (rev K)
1. Power supply 230 V AC / 5 V DC: earthed IEC inlet with T1A fuse and switch, 3 m Schuko cord, LRS-50-5, 5 V fuse, bulk capacitor, power injection to each panel.
2. Controller and LED data chain: ESP32-S3-Zero GPIO1 -> bypass link -X2 (or the optional Pixel Shifter -K2) -> 330 Ω -> panel 1 -> 2 -> 3.
3. Sensors and control knobs: LD2410C, BH1750, INMP441, SHT40, two EC11 knobs, optional buzzer.
4. Device list and GPIO map.

![Sheet 1](schematic/schematic_sheet1.png)
![Sheet 2](schematic/schematic_sheet2.png)
![Sheet 3](schematic/schematic_sheet3.png)
![Sheet 4](schematic/schematic_sheet4.png)

## GPIO map (Waveshare ESP32-S3-Zero)

| GPIO | Signal | Goes to |
|---|---|---|
| 1 | LED data | -X2 bypass link (optional Pixel Shifter) -> 330 Ω -> panel 1 DIN |
| 2 / 3 | I2C SDA / SCL | BH1750 (0x23) + SHT40 (0x44) |
| 44 / 43 | UART RX / TX | LD2410C TX / RX |
| 7 | Radar OUT | LD2410C OUT |
| 4 / 5 / 6 | I2S SCK / WS / SD | INMP441 (L/R to GND) |
| 8 / 9 / 10 | Knob 1 S1 / S2 / KEY | EC11 module, left |
| 11 / 12 / 13 | Knob 2 S1 / S2 / KEY | EC11 module, right |
| 14 | Buzzer (optional) | BC337 NPN base -> passive piezo |

Spare pads: GPIO15-18, 38-42. Knob modules are powered from 3V3. The firmware's `config.h` must match this table.

## Regenerating the schematic
`python3 schematic_generator.py` writes `schematic.html` (the output path is set at the bottom of the script; change it to your checkout). The PDF/PNGs were printed from that page with headless Chromium.

Status: CANDIDATE, **not released for build**. Fuse ratings and module pinouts must be confirmed on the real parts first.
