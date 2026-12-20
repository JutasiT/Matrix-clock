# T02 Parts shopping list with Hungarian costs (OPEN, nothing bought)

Prices checked 2026-12-20. Gross = incl. 27% VAT. Hestore lists net prices; gross below = net x 1.27 (my calculation).
Exchange rate: 1 EUR = 365.70 HUF (ECB reference rate, 2026-12-18) - ASSUMPTION it holds roughly at purchase.

## Recommended route: buy in Hungary (CANDIDATE)
No customs, no import fees, and at today's prices the Hungarian matrix is cheaper than the AliExpress link.

| # | Part | Shop / product | Code | Price gross | Qty | Line | Source |
|---|------|----------------|------|-------------|-----|------|--------|
| 1 | 16x16 WS2812B matrix, flexible, ~16x16 cm (so ~10 mm pitch, my inference) | TavIR: NeoPixel hajlékony LED-mátrix | T39971 | 5,950 Ft (19 in stock) | 3 | 17,850 Ft | [tavir](https://shop.tavir.hu/termek/kijelzo-led/led-kijelzo-matrix-7-szegmens/neopixel-hajlekony-led-matrix-16x16-rgb-led-ws2812b/) |
| 2 | ESP32 D1 mini (ESP32-WROOM-32, CP2104, microUSB) | Hestore ESP32-D1-MINI | prod_10042950 | 3,407 Ft (2,683 net) | 1 | 3,407 Ft | [hestore](https://www.hestore.hu/prod_10042950.html) |
| 3 | mmWave presence, Hi-Link LD2410C, 5-12 V, 0.75-6 m | Hestore LD2410C | prod_10046482 | 2,527 Ft (1,990 net) | 1 | 2,527 Ft | [hestore](https://www.hestore.hu/prod_10046482.html) |
| 4 | Level shifter, TI SN74AHCT125N, DIP14 | Hestore | 100.429.91 | 638 Ft (502 net) | 1 | 638 Ft | hestore search "74AHCT125" |
| 5 | 5 V 10 A supply, Mean Well LRS-50-5 (mains, screw terminals) | Hestore | 100.373.64 | 6,151 Ft (4,843 net) | 1 | 6,151 Ft | hestore search "LRS-50-5" |
| 6 | 1000 uF / 10 V low-ESR electrolytic, 10x16 mm | Hestore | 100.284.94 | 156 Ft (123 net) | 1 | 156 Ft | hestore search "1000uF 10V" |
| 7 | Ambient light, GY-302 (BH1750) I2C | Hestore | 100.479.98 | 809 Ft (637 net) | 1 | 809 Ft | hestore search "BH1750" |
| 8 | I2S mic INMP441 (optional), -S = pins pre-soldered | Hestore INMP441-M / INMP441-M-S | 100.431.82 / 100.528.07 | 2,473 / 2,814 Ft | 1 | 2,473 Ft | hestore search "INMP441" |
| 9 | Rotary encoder with push button, module | Hestore EC11B-RTM | 100.489.80 | 790 Ft (622 net) | 1 | 790 Ft | hestore search "encoder" |
| 11 | IR receiver 38 kHz (optional, TV remote control of modes) | not chosen | - | not priced | 1 | OPEN | added to match wiring diagram |
| 12 | Piezo buzzer + small NPN transistor (optional, timers) | not chosen | - | not priced | 1 | OPEN | added to match wiring diagram |
| 10 | 330 ohm resistor, wire, connectors, fuse | any | - | not priced | - | OPEN | - |

Total parts 1-9: about 34,800 Ft (32,330 Ft without the mic), plus shipping from 2 shops (OPEN: check at checkout, not found on the sites).

Alternatives checked:
- LD2410C at Modulshop: 3,450 Ft gross ([modulshop](https://modulshop.hu/hlk-ld2410c-human-radar-jelenlet-erzekelo-modul-2988)).
- Hestore also has 74HCT125 (714 Ft net DIP) if AHCT is out of stock.

## Update 2026-12-20: parts Tamás already owns
- ESP32 board (AliExpress item 1005008234672660 or 1005006765742290, ~1,478 Ft) and a "logic level shifter". AliExpress pages not readable from here, so exact models are OPEN (asked Tamás for titles / chip markings).
- ESP32: any ESP32 / ESP32-S3 / ESP32-C3 board is fine for this build (CANDIDATE); check enough free GPIOs: matrix data 1, LD2410 UART 2, I2C light 2, I2S mic 3, encoder 3 = ~11.
- Level shifter: if it is the common BSS138 MOSFET bidirectional board, do NOT use it for WS2812B data (too slow for ~150 ns pulse timing; WLED community: https://wled.discourse.group/t/do-not-use-bss138-for-logic-level-shifting-too-slow/6054). Keep SN74AHCT125N (638 Ft). If it is a 74AHCT125/74HCT125 or TXS0108E board, it can be used.
- New total: drop ESP32 -> ~31,390 Ft (keep 74AHCT125). If shifter turns out usable too -> ~30,760 Ft. Plus shipping.

## Update 2026-12-20 (2): add-ons chosen by Tamás - CURRENT BOM
Chosen: presence sensor, light sensor, TWO rotary knobs, integrated PSU, mic. (IR receiver and buzzer not chosen.)

| Part | Qty | Gross | Status |
|------|-----|-------|--------|
| TavIR 16x16 matrix T39971 | 3 | 17,850 Ft | CANDIDATE |
| Controller: Waveshare ESP32-S3-Zero (ESP32-S3FH4R2, 4 MB flash, 2 MB PSRAM, 18 x 23.5 mm, USB-C), Hestore 100.469.07, 2,411 Ft net | 1 | 3,062 Ft | DECIDED S3 (Tamás 2026-12-20); board choice CANDIDATE. ESP32-C3 SuperMini owned, no longer used (spare) |
| Level shifter board: Adafruit Pixel Shifter #6066 (74HCT2G34, ready-made, terminal blocks; made for addressable LEDs). DigiKey HU, 1,518.71 Ft net | 1 | 1,929 Ft + DigiKey shipping (OPEN) | CANDIDATE (Tamás wants a ready board, 2026-12-20). Fallback: SN74AHCT125N IC, Hestore 100.429.91, 638 Ft (not ordered) |
| Mean Well LRS-50-5, mounted inside the house | 1 | 6,151 Ft | DECIDED (integrated) |
| IEC C14 inlet with switch + fuse holder, AC-01 (Hestore, 748 net) | 1 | 950 Ft | CANDIDATE; mains fuse rating OPEN (check LRS-50-5 datasheet) |
| 1000 uF / 10 V cap | 1 | 156 Ft | CANDIDATE (skip if Tamás has >=1000 uF >=6.3 V in stock) |
| LD2410C | 1 | 2,527 Ft | DECIDED |
| GY-302 BH1750 | 1 | 809 Ft | DECIDED |
| INMP441-M | 1 | 2,473 Ft | DECIDED |
| EC11B-RTM encoder module | 2 | 1,580 Ft | DECIDED |
| Temp + humidity: SHT40-M module (Sensirion SHT40, I2C 0x44), Hestore 100.480.37, 884 net | 1 | 1,123 Ft | DECIDED (Tamás asked); module choice CANDIDATE. Location: sealed slotted pocket low at back of left end wall (house CAD). Plus short 4-wire cable (not priced) |
| Mains fuse for AC-01 holder (rating OPEN, check LRS-50-5 datasheet) | 1 (+spare) | not priced | OPEN |
| IEC C13 mains cord (if no spare at home) | 1 | not priced | OPEN |
| Knob caps for EC11 shafts | - | - | CLOSED: knobs printed (house v2, P14) |
| M3 heat-set insert M3-INSERT-6 (M3 x 4.6 OD x 6 mm), Hestore 100.423.96, 92.58 Ft net/pc (12 back covers + 4 mains lid) | 16 | 1,881 Ft | CANDIDATE (CAD hole size to match 4.6 mm OD) |
| M3x8 socket cap screw "M 3 x 8 HBKNY", Hestore 100.351.71, 54.90 Ft net/pc (covers + lid) | 16 | 1,116 Ft | CANDIDATE |
| M3x12 socket cap screw "M 3 x 12 HBKNY", Hestore 100.351.41, 56.96 Ft net/pc (shell joint ribs) | 8 | 579 Ft | CANDIDATE |
| M3x16 socket cap screw "M 3 x 16 HBKNY", Hestore 100.351.42, 51.19 Ft net/pc (backplates) | 6 | 390 Ft | CANDIDATE |
| M3 hex nut "M 3 HTL" galvanized, Hestore 100.231.19, 43.95 Ft net/pc (8 ribs + 6 backplates) | 14 | 781 Ft | CANDIDATE |
| M3x6 button-head socket screw "M 3 x 6 DBKNY" (ISO 7380 per DBKNY series listing), Hestore 100.361.37, 51.37 Ft net/pc (LRS-50-5 to mains box floor, CAD v5.1) | 2 | 130 Ft | CANDIDATE |
| Double-sided foam tape ~1 mm, ~30 x 20 mm (Pixel Shifter mount, CAD v5.1) | 1 | not priced | CANDIDATE |
| Cable grommet 10 mm (5 V wires out of mains box) | 1 | not priced | CANDIDATE |
| CA superglue suitable for PETG (shell + front seams) | 1 | not priced | CANDIDATE |
| PETG filament (black, white, orange, red) | - | owned | DECIDED (Tamás's stock) |
| 330 ohm (-R1) | 1 | owned | DECIDED (Tamás has small R/C) |
| 5 V fuse, wire, earth lug, connectors | - | not priced | OPEN |

Schematic tags (MC-EL-001 rev F): -W1 cord, -X1 AC-01 inlet (-F1 mains fuse, -Q1 switch), -T1 LRS-50-5, -F2 5 V fuse, -C1 1000 uF, -K1 ESP32-S3-Zero, -K2 Adafruit Pixel Shifter, -R1 330 ohm, -P1..-P3 matrices, -B1 LD2410C, -B2 GY-302, -B3 INMP441, -S1/-S2 EC11B-RTM, -B4 SHT40-M.

Total: about 43,480 Ft + shipping (TavIR + Hestore + DigiKey). Changes 2026-12-20: SHT40-M +1,123; SN74AHCT125N -638; Pixel Shifter +1,929; fasteners +4,747; ESP32-S3-Zero +3,062; PSU screws +130. Hestore screw prices assumed per piece (ASSUMPTION; check cart). Consider 2-4 spare screws/nuts.
GPIOs used (ESP32-S3-Zero): all 15 edge pins; spares on pads GPIO14-18, 38-42. See schematic sheet 4.
Safety: integrated mains supply -> closed inner compartment for the 230 V side, earth to PSU, strain relief, no exposed terminals.

## Matrix price comparison (per panel)
| Shop | Price | x3 | Notes |
|------|-------|----|-------|
| TavIR (HU) | 5,950 Ft gross | 17,850 Ft | in stock, no import |
| AliExpress (Tamás's link, item 1005007218748810) | 8,988 Ft (shown in the link, was 16,645 Ft) | 26,965 Ft | Could not open the page from here; variant/rigid/flex and whether VAT is included are ASSUMPTION (EU prices on AliExpress normally include VAT via IOSS) |
| TinyTronics (NL, EU) | EUR 24.50 incl. NL VAT (~8,960 Ft) | ~26,880 Ft + shipping | 160x160 mm, 36 mA/LED spec; [link](https://www.tinytronics.nl/en/lighting/matrix/ws2812b-digitale-5050-rgb-led-matrix-16x16-flexible). Final VAT at checkout may differ (HU 27% for EU distance sales) |
| BTF-Lighting own store | USD 23.99 | - | non-EU, import rules apply |
| Botland (PL) | EUR 21.90 | - | business accounts with VAT ID only |
| Amazon.de | not readable from here (robots block) | - | listings exist: BTF-LIGHTING, TOPXCDZ 16x16 - check price yourself |

## Hungarian import rules (from outside the EU)
- Every non-EU parcel needs a customs declaration; there is no VAT-free threshold since 1 Jul 2021. VAT 27%. (NAV)
- Up to EUR 150 with an IOSS seller (AliExpress normally): VAT paid at checkout. (NAV)
- NEW from 1 Jul 2026: EUR 3 customs duty per item line (HS code) for parcels up to EUR 150. (DHL HU, Magyar Posta)
- NEW from 1 Nov 2026: EUR 2 EU handling fee per declaration line item, any value. KPMG notes the reg. text is inconsistent on the start date (1 Jul vs 1 Nov). For IOSS items the IOSS user pays it with the duty. (KPMG taxalert 2026-10-30, Reg. (EU) 2026/2152)
- Over EUR 150: customs duty at the tariff rate for the goods + 27% VAT. Duty rate for LED modules NOT checked (OPEN).
- Magyar Posta clearance fee (incl. VAT, from 1 Jul 2026): IOSS 0-150 EUR: 710 Ft online / 1,440 Ft cash. Non-IOSS: 800 / 1,010 / 1,340 / 2,070 / 3,380 Ft online for 0-10 / 10-22 / 22-50 / 50-100 / 100-150 EUR (cash higher). (posta.hu tariff PDF)
- Courier (DHL, GLS etc.) clearance fees: their own tariffs, not checked.

### Worked example: 3 panels from AliExpress, 26,965 Ft (~EUR 73.7)
- IOSS (likely): VAT already in price. Duty EUR 3 (~1,100 Ft) + fee EUR 2 (~730 Ft) are owed by the seller as IOSS user and are probably in the price or added at checkout (ASSUMPTION). If Posta delivers: +710 Ft. Expected total ~27,000-29,400 Ft.
- Non-IOSS (worst case, price shown without VAT): VAT 27% on (26,965 + 1,100 + 730) = ~7,770 Ft, + Posta 2,070 Ft => ~38,600 Ft.
- Either way above TavIR's 17,850 Ft.

## Notes
- LRS-50-5 is a mains (230 V) open-terminal supply: inside a printed house it needs a closed compartment, strain relief, earth and fuse. Safer alternative: external 5 V brick so no mains in the house (CANDIDATE, not priced; Hestore has Mean Well GST60 family but 5 V version not found).
- With 10 A supply, firmware current cap ~8 A (CANDIDATE, 80% of rating).
- 10 mm pitch suits the planned printed grid + thin diffuser.
