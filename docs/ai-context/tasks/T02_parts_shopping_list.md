# T02 Parts shopping list with Hungarian costs (OPEN, nothing bought)

Spreadsheet tracker: /mnt/project-files/bom/Matrix_clock_BOM.xlsx (keep in sync with this file; keep its structure, dropdowns and the Updates column).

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
| 12 | Piezo buzzer: see CURRENT BOM (rev K) | - | - | - | - | - | moved | - |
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
| OPTIONAL, LATER (not bought now): level shifter board Adafruit Pixel Shifter #6066 (74HCT2G34), DigiKey HU, 1,518.71 Ft net / 1,929 Ft gross. Fit only if the panels flicker without it | 0 (1 later) | 0 Ft now | DECIDED (Tamás 2026-12-20): build without shifter, keep space + wiring (schematic rev H: -X2 bypass link). Fallback later: SN74AHCT125N, Hestore 100.429.91, 638 Ft |
| Bypass link -X2: short wire link or 2-pin header + jumper (GPIO1 -> -R1) | 1 | owned | CANDIDATE |
| Mean Well LRS-50-5, mounted inside the house | 1 | 6,151 Ft | DECIDED (integrated) |
| IEC C14 inlet with switch + 5x20 fuse holder, AC-01, Hestore prod_10041697, 748 Ft net (3-pin, earthed: PSU is Class I) | 1 | 950 Ft | DECIDED (earth kept, see D28) |
| 1000 uF / 10 V cap | 1 | 156 Ft | CANDIDATE (skip if Tamás has >=1000 uF >=6.3 V in stock) |
| LD2410C | 1 | 2,527 Ft | DECIDED |
| GY-302 BH1750 | 1 | 809 Ft | DECIDED |
| INMP441-M | 1 | 2,473 Ft | DECIDED |
| EC11B-RTM encoder module | 2 | 1,580 Ft | DECIDED |
| Temp + humidity: SHT40-M module (Sensirion SHT40, I2C 0x44), Hestore 100.480.37, 884 net | 1 | 1,123 Ft | DECIDED (Tamás asked); module choice CANDIDATE. Location: sealed slotted pocket low at back of left end wall (house CAD). Plus short 4-wire cable (not priced) |
| Mains fuse 5x20 T1A time-lag glass, Hestore 100.237.09, 88.49 Ft net (1 + 1 spare) | 2 | 225 Ft | CANDIDATE (rating reasoning in schematic sheet 1 note 1) |
| Mains cord Schuko (CEE 7/7) to IEC C13, 3x1 mm2, 3 m, AK-PC-06C, Hestore 100.515.81, 2,809 Ft net (1 m 3x0.5 mm2 U-2005 is 1,863 Ft net if a short cord fits) | 1 | 3,567 Ft | CANDIDATE (length depends on socket distance) |
| Knob caps for EC11 shafts | - | - | CLOSED: knobs printed (house v2, P14) |
| M3 heat-set inserts (Tamás's own, size OPEN) | 23 | owned | DECIDED: owned. CAD v8: 11 back covers, 6 fronts, 6 backplate feet |
| Alternatives (not chosen): Allegro M2-M5 1500 pcs socket cap kit (8/12/16/20 mm, nuts, washers, keys), offer 19077292053, 5,650 Ft + 790 Ft shipping from PL = 6,440 Ft, ~8 days; AliExpress NINDEJIN 1060 pcs kit 4000039275203, 7,511 Ft incl. VAT, free shipping, Jan 04-12 | 0 | 0 Ft | Alternative |
| CAD v8 screws, all Hestore: M3x8 HBKNY 100.351.71 (21.00 net) x17 (11 covers + 6 backplate-to-front) = 453 Ft; M3x10 HBKNY 100.351.40 x10 (need 6; 10+ price 21.43 net is cheaper than 6 at 55.33) = 272 Ft; M3x12 HBKNY 100.351.41 (56.96 net) x2 (AC-01 flange) = 145 Ft; M3x16 HBKNY 100.351.42 (51.19 net) x6 = 390 Ft; M3 HTL nut 100.231.19 (10.14 net) x8 (2 flange + 6 backplate) = 103 Ft. Shell joint bolts removed (shells glued) | 17/10/2/6/8 | 1,363 Ft | CANDIDATE |
| ~~M3x6 DBKNY, Hestore 100.361.37~~ (PSU screws) | 0 | 0 Ft | REMOVED 2026-12-20: CAD v6 holds the PSU with corner pads, fences and lid ribs, no floor screws |
| Double-sided foam tape ~1 mm, ~30 x 20 mm (Pixel Shifter mount, CAD v5.1) | 1 | not priced | CANDIDATE |
| ~~Cable grommet 10 mm~~ | 0 | 0 Ft | REMOVED: CAD v7 open PSU |
| Cable tie, max 4.8 mm wide, >=150 mm (holds PSU, CAD v7) | 2 | not priced | CANDIDATE |
| CA superglue suitable for PETG (shell joints + front seams, CAD v8) | 1 | not priced | CANDIDATE |
| PETG filament (black, white, orange, red) | - | owned | DECIDED (Tamás's stock) |
| Buzzer (approved by Tamás 2026-12-20): -B5 passive piezo SFN-1207PA5.0 (80 dB @ 5 V, 12.5 mm, 4 kHz), Hestore 100.423.84, 156 Ft net + -Q2 BC337-40 NPN, Hestore 100.207.96, 45.44 Ft net; -R3/-R4 1 kOhm owned. GPIO14 (firmware PIN_BUZZER 14) | 1+1 | 256 Ft | DECIDED |
| 330 ohm (-R1) | 1 | owned | DECIDED (Tamás has small R/C) |
| 5 V fuse, wire, earth lug, connectors | - | not priced | OPEN |

Schematic tags (MC-EL-001 rev K): -W1 cord, -X1 AC-01 inlet (-F1 mains fuse, -Q1 switch), -T1 LRS-50-5, -F2 5 V fuse, -C1 1000 uF, -K1 ESP32-S3-Zero, -K2 Adafruit Pixel Shifter (optional, not fitted), -X2 bypass link, -R1 330 ohm, -P1..-P3 matrices, -B1 LD2410C, -B2 GY-302, -B3 INMP441, -S1/-S2 EC11B-RTM, -B4 SHT40-M, -B5/-Q2/-R3/-R4 optional buzzer.

Total: about 47,270 Ft + shipping (before 2026-12-20 screw kit change: inserts -1,881 owned; Hestore loose M3 screws/nuts -~1,576 at cart prices; kit +7,511 Ft => about 51,300 Ft; Pixel Shifter dropped -1,929 Ft => about 49,400 Ft; M3x6 dropped -130 Ft => about 49,270 Ft; kit replaced by Hestore loose screws -5,935 => about 42,050 Ft; CAD v7 hardware +37 => about 42,086 Ft; buzzer +256 => about 42,341 Ft; CAD v8 screws -250 => about 42,091 Ft (xlsx) + shipping, no DigiKey order, CANDIDATE) (TavIR + Hestore + DigiKey). Changes 2026-12-20: SHT40-M +1,123; SN74AHCT125N -638; Pixel Shifter +1,929; fasteners +4,747; ESP32-S3-Zero +3,062; PSU screws +130; mains cord +3,567; fuses +225. Hestore screw prices assumed per piece (ASSUMPTION; check cart). Consider 2-4 spare screws/nuts.
Carts filled 2026-12-20 (Claude desktop built-in browser, nothing ordered, not logged in): TavIR 3x T39971 = 17,850 Ft gross (+ shipping 1,200-1,500 Ft). Hestore 12 lines = 22,754 Ft gross, all in stock (+ shipping); inserts owned, loose M3 screws/nuts removed, 2x M3x6 DBKNY kept. AliExpress (guest cart): NINDEJIN Socket 1060pcs kit 7,510.62 Ft incl. VAT, free shipping, delivery Jan 04-12. Pixel Shifter not needed for now (optional, later), so no DigiKey order. All carts complete: 48,115 Ft + TavIR/Hestore shipping. TODO Tamás (browser disconnected, Claude could not edit carts): in Hestore remove 2x M3x6 DBKNY (100.361.37) and add (CAD v8 counts) 17x M3x8 HBKNY (100.351.71), 10x M3x10 HBKNY (100.351.40, 6 needed, 10 is cheaper), 2x M3x12 HBKNY (100.351.41), 6x M3x16 HBKNY (100.351.42), 8x M3 HTL (100.231.19); cable ties (2, <=4.8 mm wide, >=150 mm) not chosen yet; add 1x SFN-1207PA5.0 piezo (100.423.84) + 1x BC337-40 (100.207.96) for the buzzer; remove NINDEJIN kit from AliExpress cart (cheapest option chosen).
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
