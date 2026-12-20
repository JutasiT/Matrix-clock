# 00 Project context

## Goal
A good-looking home clock: shows time, weather and other useful info. LED matrix panels + ESP32 mini + 3D printed house enclosure + own software.

## Key facts
- DECIDED: panels side by side (user, 2026-12-20).
- CANDIDATE: 3x 16x16 = 48x16 px (768 LEDs). 4 panels (64x16, 1024 LEDs) still being weighed.
- CANDIDATE: LED type WS2812B-class addressable ("NeoPixel"); exact product not chosen.
- ASSUMPTION: "ESP32 mini" = a small ESP32 dev board (D1-mini form factor). Exact board not chosen.
- Power facts (source: Adafruit NeoPixel Uberguide, "Powering NeoPixels"): up to 60 mA per pixel at full white; 20 mA/pixel average rule of thumb; 500-1000 uF >=6.3 V cap across supply; 300-500 ohm resistor in data line.
  - 3 panels: 46 A theoretical full white, ~15.4 A rule of thumb. 4 panels: ~61 A / ~20.5 A.
  - A clock lights few pixels at low brightness, so firmware current limiting + smaller PSU is the plan (CANDIDATE).

- DECIDED: standalone, no Home Assistant; stands under the TV; crisp square pixels via printed grid + thin printed diffuser.

- DECIDED (Tamás, 2026-12-20): no Home Assistant; clock stands under the TV; wants crisp square pixels with a thin 3D printed grid + diffuser.
- CANDIDATE: buy parts in Hungary (TavIR matrix + Hestore), ~34,800 Ft + shipping. See tasks/T02.
- Import rules (non-EU): VAT 27%, IOSS <=150 EUR, EUR 3 duty/item line from 2026-07-01, EUR 2 handling fee from 2026-11-01. See T02.

- CANDIDATE: enclosure v8 (T04): 492 x 123 x 190 mm (211 with knobs), black rounded shell (3 pieces glued), 3 display units (white front + LED panel + backplate) pushed in from the front and locked from the back, orange knob caps; holders for ESP32-S3-Zero and Pixel Shifter; open-frame backplates + bottom vents; shells print on their back without supports, open PSU, inlet screwed at the back, depth 123 mm; CAD, 6-page drawing and 17-step picture guide in cad/v8. Height vs TV gap OPEN (O05).
- DECIDED: printer Creality K1C (220x220x250 bed), PETG (black, white, red, blue, orange in stock).

## Standards / sources to follow
- Adafruit NeoPixel Uberguide: https://learn.adafruit.com/adafruit-neopixel-uberguide/powering-neopixels

## Ground rules
- DECIDED (Tamás 2026-12-20): always keep circuit diagram and BOM up to date when relevant.
- Mark every statement DECIDED / CANDIDATE / ASSUMPTION / OPEN.
- Never invent part numbers or ratings; cite sources.
- No firmware or CAD until the concept is agreed.

- Standing rule (Tamás, 2026-12-20): keep the circuit diagram (https://claude.ai/artifact/PgGZeEjCxwu8HCXjc6kNt8) and the BOM (tasks/T02) up to date whenever something relevant changes.

## Update protocol
Before ending a chat that changed something: dated entry in 05 and 03; decisions to 01; inconsistencies to 02; key facts here; reference insights to 04; update task files and README index.
