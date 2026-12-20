# 02 Cross-check findings

| ID | Date | Finding | Sources | Status |
|----|------|---------|---------|--------|
| X01 | 2026-12-20 | TavIR T39971 says ~16x16 cm in text but spec table lists 30x8x1 cm (probably package size) | shop.tavir.hu product page | OPEN - confirm before buying |
| X02 | 2026-12-20 | EU EUR 2 handling fee start date: 1 Jul 2026 in one passage vs 1 Nov 2026 elsewhere | KPMG taxalert 2026-10-30 | OPEN - posta.hu says 1 Nov 2026 |
| X03 | 2026-12-20 | posta.hu says handling fee/duty don't add to VAT base for IOSS, but lists handling fee among IOSS charges; unclear if customer pays | posta.hu customs FAQ | OPEN |
| X04 | 2026-12-20 | Panel current: TavIR example 60 mA/LED, TinyTronics 36 mA/LED, BTF 0.3 W/pixel | product pages | Info - firmware cap makes it moot |
| X05 | 2026-12-20 | Two task files both used ID T02 (wiring + parts list) | Wiring renumbered to T03 | CLOSED |
| X06 | 2026-12-20 | Wiring diagram had IR receiver and buzzer; BOM did not | Added as unpriced OPEN rows 11-12 in BOM | CLOSED |
| X07 | 2026-12-20 | LRS-50-5 is a 230 V open-frame unit inside the house | Diagram flags closed mains compartment; external 5 V brick still CANDIDATE | OPEN |
| X08 | 2026-12-20 | T02 still has the old table row 9 with EC11 qty 1 and the GPIO note 'encoder 3 = ~11'; newer table says qty 2 and diagram says 14 GPIOs | Old rows superseded by T02 update (2) table; clean up when BOM is next edited | OPEN |
| X09 | 2026-12-20 | Mains box: only ~15 mm between PSU and the inlet body (assumed 30 mm deep) in CAD v2 | Check with real AC-01 + LRS-50-5 before printing the right body | OPEN |
| X10 | 2026-12-20 | Chimney window printed in red PETG may attenuate light for the BH1750 | Print chimney in white if readings are too low | OPEN |
| X09 | 2026-12-20 | SuperMini manual says "pin 20 as TX, 21 as RX"; Espressif datasheet has GPIO20=U0RXD, GPIO21=U0TXD. Schematic uses GPIO20 as radar RX (UART can be remapped anyway) | Hestore manual vs Espressif ESP32-C3 datasheet | Info |
| X10 | 2026-12-20 | SuperMini manual: USB and external 5 V supply must not be used at the same time | Hestore manual | OPEN: flash with -T1 off, then OTA |
| X11 | 2026-12-20 | Schematic rev C used CLK/DT/SW for knobs; Tamás: module pins are S1/S2 (+KEY). Fixed in rev D; GPIOs unchanged. Note: pin names S1/S2 also look like device tags -S1/-S2 | Tamás vs schematic rev C | CLOSED |
| X12 | 2026-12-20 | GY-302 power pin is VIN (Hestore), schematic had VCC | Hestore page | CLOSED rev D |
| X13 | 2026-12-20 | 01 has duplicate IDs D24-D27 and A08 (enclosure thread and firmware thread both used them). New enclosure decisions continue at D28; refer to duplicates by row text | 01 file | OPEN (renumber later) |
| X13 | 2026-12-20 | CAD v5 page says LRS-50-5 is "screwed to the mains box floor", but the model has no PSU fixing holes and BOM has no PSU screws | cad/v5 pages.py vs model.py | CLOSED: CAD v5.1 slots + 2x M3x6 in BOM |
| X14 | 2026-12-20 | T02 first (historical) table still lists ESP32 D1 mini, SN74AHCT125N, IR receiver and buzzer; the CURRENT BOM table supersedes them | tasks/T02 | OPEN: mark the first table as superseded |
| X14 | 2026-12-20 | Enclosure decisions from 2026-12-20 later rows use suffix "e" (D33e-D35e) because D33/D34 are already used by the BOM/schematic thread; see X13 | 01 file | OPEN (renumber later) |
