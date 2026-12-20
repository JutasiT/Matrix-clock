# 03 Changelog

## 2026-12-20 (22)
- GitHub PR 5 extended with CAD v8 (repo cad/ = current version only, v7 in git history; assembly STEP zipped; 18-page guide; site updated). Repo BOM.md mechanical table recounted for v8 from the guide (inserts 23, M3x8 17, M3x10 6 new, M3x12 2, M3x16 6, nuts 8); BOM.xlsx/T02 still at v7 counts (X: needs update).

## 2026-12-20 (26)
- CAD v8 hardware in BOM md + xlsx: 23 inserts (owned), 17x M3x8, 10x M3x10 (need 6, 10 cheaper), 2x M3x12, 6x M3x16, 8 nuts; shell joint bolts gone (glued). No electrical change.

## 2026-12-20 (21)
- GitHub PR 5: CAD v7.1 (buzzer holder on P01), buzzer DECIDED in firmware config/README, schematic rev K (approved) re-rendered, BOM total ~42,340 Ft.

## 2026-12-20 (25)
- Schematic rev K device list: -B5 location = left end wall, upper front (CAD v7.1: 5x 1.8 mm holes, rails, glued). Export refreshed.

## 2026-12-20 (24)
- Buzzer approved by Tamás: schematic rev K label DECIDED, export_revK refreshed, BOM md + xlsx buzzer rows To buy (to-buy ~42,341 Ft + shipping). D35 DECIDED.

## 2026-12-20 (20)
- GitHub PR 4: firmware v0.3.0 (new apps, optional buzzer), rebuilt web simulator, schematic rev K (optional buzzer -B5 on GPIO14), BOM.xlsx/BOM.md with optional buzzer rows, README/site updated.

## 2026-12-20 (23)
- Schematic rev K: optional buzzer -B5/-Q2/-R3/-R4 on GPIO14 (sheet 3), GPIO map + device list. Export diagrams/export_revK/. BOM md + xlsx: buzzer rows optional-later (+256 Ft if approved). D35.

## 2026-12-20 (22)
- Exported schematic rev J: diagrams/export_revJ/ (A3 PDF, 4 pages + sheet1-4 PNG 1368x968).

## 2026-12-20 (19)
- GitHub PR 3 extended: cad/ now v7 (assembly STEP zipped, 70 MB raw; GLB 12 MB; 19-page picture assembly guide), schematic rev J exports, BOM.xlsx + BOM.md with v7 hardware counts (loose Hestore screws, total ~42,090 Ft), README mains-safety text updated for open PSU + terminal cover, site gets Assembly guide page.

## 2026-12-20 (21)
- CAD v7 hardware: 11 inserts, 11x M3x8, 10x M3x12, 6x M3x16, 16 nuts, 2 cable ties, grommet removed. BOM md + xlsx (to buy ~42,086 Ft + shipping). Schematic rev J: mains note = open PSU at right end, optional terminal cover, power on only with back covers fitted; earth unchanged.

## 2026-12-20 (18)
- GitHub PR 3: firmware/web_simulator (source + built site), published at https://jutasit.github.io/Matrix-clock/simulator/ and linked from the project site; firmware sensors.cpp radar presence fix synced.

## 2026-12-20 (17)
- GitHub PR 2 also adds: hardware/BOM.xlsx (+ generator), docs/datasheets/README.md (links only), GitHub Pages project site (site/, .github/workflows/pages.yml) at https://jutasit.github.io/Matrix-clock/ with 3D viewer (model-viewer 4.4.0, vendored), schematic, BOM, drawings, firmware, datasheets.

## 2026-12-20 (20)
- Screws: compared Hestore loose (1,576 Ft, no extra shipping), Allegro kit (6,440 Ft incl. shipping), AliExpress kit (7,511 Ft). Back to Hestore loose (cheapest). BOM md + xlsx updated; to-buy ~42,049 Ft + shipping. D33 updated.

## 2026-12-20 (21) - radar docs
- Tamás downloaded Hi-Link's LD2410C Drive folder. Indexed: serial protocol V1.07, datasheet V1.00, 3D STEP. Copied to datasheets/08_Radar_LD2410C/HiLink_download/. Firmware thread told.

## 2026-12-20 (20) - datasheets
- New folder datasheets/ (14 part folders, 21 PDFs, README index with sources). Copied to the PC as docs/datasheets. GitHub: index only (PDFs are the makers' copyright). Missing: LD2410C serial protocol (Google Drive only), Alps EC11 datasheet, AC-01/fuse datasheets (page prints instead), Nexperia 74HCT2G34.
- Environment: allowed maker/shop hosts (Waveshare, Espressif, Sensirion, Mean Well, TI, Adafruit CDN, Hi-Link, TDK, Worldsemi, Alps, Rohm, Mouser, Hestore, TavIR), approved by Tamás.

## 2026-12-20 (19)
- New tracker bom/Matrix_clock_BOM.xlsx (generator /home/user/gen/make_bom.py, not persistent; rebuild by editing the xlsx itself, keeping its columns, dropdowns and Updates column). To-buy total 47,983 Ft + shipping; optional later 1,929 Ft.

## 2026-12-20 (16)
- GitHub repo synced (PR 2): cad/ now v6 (STEP/STL/GLB, 6-page drawing, scripts), schematic rev H exports, hardware/BOM.md rewritten from T02 (no level shifter, -X2 bypass, T1A fuse, cord, screw kit, ~49,300 Ft), READMEs updated, ai-context copied.

## 2026-12-20 (19) - local PC copy
- Synced the project to Tamás's PC folder C:\Cloud\My files\Work\Random\Matrix-clock (was empty), in the GitHub repo layout: docs/ai-context, hardware/ (BOM.md = T02, schematic rev H HTML + generator + new PDF/4 PNG export, wiring-concept), firmware/ (v0.2.1, images/), cad/ (v6 STEP/STL/GLB, drawings, renders, scripts), cad/archive/ (v3-v5 zips, v2 drawing). Generated files kept in /mnt/project-files/pc-sync/ and diagrams/export_revH/.
- Added to the PC copy (after a reconnect): hardware/Matrix_clock_BOM.xlsx + hardware/bom-src/make_bom.py; refreshed BOM.md, schematic files and ai-context.

## 2026-12-20 (18)
- BOM: 2x M3x6 PSU screws removed (CAD v6 clamps the PSU, no floor screws). Total ~49,270 Ft + shipping.

## 2026-12-20 (17)
- Level shifter optional (Tamás): schematic rev H, -K2 dashed/not fitted, -X2 bypass link GPIO1 -> -R1, mount and wiring space kept. BOM: Pixel Shifter moved to optional-later row; DigiKey order not needed; total ~49,400 Ft + shipping. D34.

## 2026-12-20 (16)
- BOM: M3 inserts owned (removed). Loose Hestore M3x8/12/16 + nuts replaced by NINDEJIN 1060 pcs M2-M5 socket cap kit (AliExpress 4000039275203, 7,511 Ft incl. VAT). M3x6 PSU screws stay Hestore. Total ~51,300 Ft + shipping. D33.

## 2026-12-20 (15)
- Earth kept (Class I PSU). BOM: AC-01 confirmed, T1A fuses, Schuko-C13 cord; total ~47,270 Ft. Schematic rev G. D28-D30. Enclosure thread told about PSU venting.

## 2026-12-20 (15)
- Published the project to GitHub https://github.com/JutasiT/Matrix-clock (PR #1, branch claude/project-thread-lkg4je): README, firmware v0.2.1, hardware/ (BOM.md, schematic rev F as PDF + 4 PNG + HTML + generator, superseded wiring concept), cad/ (v5.2 STL/STEP/drawing/renders/scripts), docs/ai-context copy, MIT + CC BY-SA 4.0 licenses, .gitignore. D32.

## 2026-12-20 (14)
- BOM: 2x M3x6 DBKNY for PSU (CAD v5.1), foam tape for Pixel Shifter. Total ~43,480 Ft. X13 closed.

## 2026-12-20 (13)
- Switched to ESP32-S3: Waveshare ESP32-S3-Zero added to BOM (+3,062 Ft, total ~43,350 Ft). Schematic rev F (remap, radar fully wired, -R2 removed). D25-D27.

## 2026-12-20 (12)
- BOM: fasteners priced at Hestore (+4,747 Ft), R1/R2 owned, -C2 removed, level shifter -> Adafruit Pixel Shifter (DigiKey 1,929 Ft). Total ~40,290 Ft + shipping. Schematic rev E. D23, D24, A08, X13.

## 2026-12-20 (11)
- CAD v4 (cad/v4, zip cad/matrix_clock_v4_cad.zip): white one-face front, black rounded shell, orange knob caps, radar strip, light sensor up. Drawing v4 + renders, canvas updated. Wiring diagram labels for radar + light sensor. Hardware change sent to BOM thread, placement notes to concept thread. D24-D26, A08.

## 2026-12-20 (11)
- Schematic rev D placement notes per house v4: -B1 front strip above LEDs behind 0.8 mm skin, -B2 top window plug, -K1 middle backplate, -B4 left end wall pocket. No connection changes.

## 2026-12-20 (10)
- Schematic rev D: pin names per docs (knob S1/S2/KEY, LD2410C pin numbers, GY-302 VIN, INMP441 VDD). GPIO map unchanged. A05 updated, X11, X12.

## 2026-12-20 (10)
- CAD v3: ESP32-C3 SuperMini clip cradle on middle backplate; drawing B4 + flash warning; zip re-made. D23, A07, O06 closed.

## 2026-12-20 (9)
- CAD v3 (no roof): cad/v3 (STEP/STL, assembly_drawing_v3.pdf, renders), zip cad/matrix_clock_v3_cad.zip; v2 STEP/STL + v2 zip removed (v2 drawing/renders kept in cad/v2). Canvas top board now v3. Wiring diagram: light sensor label "behind top-front window". D22, O06.

## 2026-12-20 (9)
- ESP32 = ESP32-C3 SuperMini. Schematic rev C: GPIO remap (13/13 used), -R2 10k pull-up, radar TX only. BOM: ESP32 row, -R2 row. D22, A07, O06, O04 closed, X09, X10.

## 2026-12-20 (8)
- T/H pocket deepened to 16 mm (cavity 43x32x16) for SHT40-M (-B4) with header; drawing B9 renamed; CAD re-exported. A06 updated.

## 2026-12-20 (8)
- -B4 SHT40 location aligned with house CAD (sealed slotted pocket, low back of left end wall): schematic sheets 3-4, BOM row, D21.

## 2026-12-20 (7)
- CAD v2: vented temp/humidity pocket in left body (P01); STEP/STL, zip, drawing (left side view, B9) and renders re-exported. D21, A06.

## 2026-12-20 (7)
- Added -B4 SHT40-M temp/humidity sensor: BOM row (1,123 Ft, total ~34,250 Ft), schematic rev B (sheet 3, device list, GPIO21/22 shared). D20, D21, A06.

## 2026-12-20 (6)
- House v2 CAD (T04): CadQuery model, STEP + STL for 14 printed part types in cad/v2 (zip: cad/matrix_clock_v2_cad.zip), assembly drawing PDF/PNG, two realistic renders; mockup canvas got a v2 board. Added D18-D20, A05, X09-X10, O05 updated. Asked BOM owner thread to add fasteners/inserts/grommet; wiring unchanged.

## 2026-12-20 (6)
- Finished schematic MC-EL-001 rev A (artifact "Matrix clock schematic"). BOM: added 100 nF -C2 row and schematic tag map. T03 updated. D18, D19, A05.

## 2026-12-20 (5)
- New house mockup artifact (T04): front view, side section + back, example screens. Added D17, A04, O05, X08. No parts or wiring changed (BOM + diagram already had 2 knobs and fused IEC inlet).

## 2026-12-20 (4)
- Standing rule: keep diagram + BOM in sync. Renumbered wiring task T02 -> T03. Diagram labels updated to BOM parts; BOM got IR receiver + buzzer rows. Cross-check X05-X07. Diagram labels: LD2410C, GY-302 (BH1750), INMP441, EC11, 1000 uF 10 V.

## 2026-12-20 (3)
- Added concept wiring diagram: diagrams/wiring.html (artifact "Matrix clock wiring"). New task T02.

## 2026-12-20 (2)
- Recorded D07-D10, A02, O02: no HA, under TV, crisp grid + printed diffuser, movie-mode triggers.

## 2026-12-20
- Created ai-context folder with README, 00-05 and tasks/T01_concept.md.
- Added tasks/T02_parts_shopping_list.md (prices, import rules). Updated 00, 01 (D07-D11, A02-A03, O02-O03, O01 closed), 02 (X01-X04), 05, README, T01.
- T02: Tamás owns ESP32 + level shifter; ESP32 removed, total ~31,390 Ft. Added D12, D13, O04.
- Wiring diagram artifact updated: owned ESP32, 74AHCT125 (no BSS138), LRS-50-5 supply size. Standing rule on diagram + BOM added to 00.
- BOM (T02) + wiring diagram: 2 knobs, mic, integrated PSU with IEC inlet; IR/buzzer dropped. Total ~33,130 Ft. D14, D15.
- SN74AHCT125N kept on order (D16). BOM + diagram status updated.

## 2026-12-20 (5)
- T02 current BOM: added OPEN rows for mains fuse, IEC C13 cord, knob caps (from house mockup thread). Encoders already qty 2, AC-01 inlet already listed. Cart filling blocked: no browser connected.

## 2026-12-20 (6)
- T02: house v2 hardware rows added (28 M3 inserts, M3x8/10/12 screws 16/12/12, 12 M3 nuts, 10 mm grommet); knob caps closed (printed); PETG owned. Source: cad/v2/assembly_drawing_v2.png.

## 2026-12-20 (7) - firmware
- New firmware v0.1 in firmware/ (README, sketch, screen preview, PC renderer). New task T05. D24, D25, A08, O07. Reference projects added to 04.
- Pins follow schematic rev C/D (ESP32-C3 SuperMini). No parts or connections changed, so BOM and diagram untouched.

## 2026-12-20 (7)
- T02 hardware per house v4 (cad/v4/assembly_drawing_v4.pdf): 16 inserts, 16 M3x8, M3x10 dropped, 8 M3x12 + 8 nuts, CA glue for PETG added. Parts and wiring unchanged.

## 2026-12-20 (8) - firmware v0.2
- Apps on knob 1, app control on knob 2, 6 clock faces with seconds, sky/lit backgrounds, new indoor screen, timer app, music visualizer, full LAN control panel with OTA upload. D26, D27. T05, firmware/README.md, screens_preview_v0.2.png updated. No parts/connections changed.

## 2026-12-20 (9) - enclosure v5
- Back-cover columns removed; backplates screwed to the shell (D28). Multi-page assembly drawing (5 pages: overview, where everything mounts, middle section, top + ends, backplate mounting). CAD in cad/v5, zip cad/matrix_clock_v5_cad.zip. T02: +6 M3x16, nuts 8 -> 14. Wiring unchanged. Canvas board updated. X13 (duplicate IDs) logged.

## 2026-12-20 (9) - firmware DETAIL face
- New clock face DETAIL (time, week number, day, temp, sunrise/sunset) at Tamás's request. Weather fetch adds sunrise/sunset. T05, firmware README updated.

## 2026-12-20 (10) - enclosure v5.2
- Shifter fence, ESP32-S3-Zero holder (replaces C3 cradle), PSU pads + slotted floor holes (2x M3x6 ISO 7380, added to T02 by the BOM thread). Insert holes kept 4.0 mm for M3-INSERT-6. D29, A09. cad/v5 and zip regenerated; canvas updated. Wiring unchanged by CAD.

## 2026-12-20 (11) - firmware v0.2.1
- Ported to ESP32-S3-Zero (rev F pins), event animations (arrival, light on/off), web animation preview + setting. D30, D31, A10. T05, firmware README, event_animations.png. No parts/connections changed.

## 2026-12-20 (8)
- Carts filled: TavIR 3 panels 17,850 Ft; Hestore 17 lines 25,505 Ft gross (incl. rev G mains parts). DigiKey blocked by bot check. T02 fastener prices corrected from cart (inserts, M3x8, nuts; total ~45,280 Ft + shipping).
- Inserts owned by Tamás: removed from Hestore cart (now 24,329 Ft gross) and marked owned in T02. Screw kit swap pending.
- Hestore cart: loose M3x8/x12/x16 + nuts removed (22,754 Ft gross). AliExpress NINDEJIN Socket 1060pcs kit added to guest cart (7,511 Ft). T02 cart note updated.
- Pixel Shifter dropped for now: no DigiKey cart. Carts complete at 48,115 Ft + shipping.

## 2026-12-20 (11) - enclosure v6
- Open-frame backplates, bottom vents, no bottom screw holes, PSU on pads with lid clamp and finger-safe vents (D30, D31). Coloured/grouped assembly STEP + GLB (D32). Insert hole one parameter (A10). 6-page drawing. CAD in cad/v6, zip cad/matrix_clock_v6_cad.zip. BOM: 2x M3x6 for PSU no longer needed (told schematic/BOM thread). Wiring unchanged.
- CAD v6: M3x6 PSU screws dropped; still in Hestore cart (browser disconnected), Tamás to remove.

## 2026-12-20
- Added "Project status" artifact (slug 9bddc9b4-e398-4a5d-b0bd-8ee591138e02); source in /mnt/project-files/status/. Update it when carts, BOM, schematic, CAD or firmware versions change.
- Back to loose Hestore M3 screws/nuts, AliExpress kit dropped (Tamás: cheapest). Cart edits left to Tamás (browser disconnected).
- Project status page now live: reads BOM xlsx, config.h, cad/, README, session log and status/status.json on open. Source status/index.html. Threads: update status/status.json when PR state, open questions or cart notes change.

## 2026-12-20 (12) - radar parsing check
- LD2410C parsing checked against protocol V1.07, matches; presence limited to target states 1-3. T05.
- Status page: 3D viewer, drawing/schematic viewers, file Save buttons, datasheets list, GitHub Pages banner (status.json site_url).

## 2026-12-20 (13) - browser simulator
- Real firmware compiled to WebAssembly; web page with virtual knobs and sensor controls (firmware/web_simulator). D32, T05. Site files handed to the GitHub thread.

## 2026-12-20 (12) - enclosure v6.1 / v7 + assembly guide
- v6.1: inlet at the back (screwed), radar holder from Hi-Link STEP. v7: support-free shells, open PSU with ties, optional terminal cover, inlet panel, covers on the back edge (D33e-D35e, A11). 19-page picture assembly guide. CAD in cad/v7, zip cad/matrix_clock_v7_cad.zip. Hardware change sent to the BOM/schematic thread; status.json updated.
- CAD v7 screw counts noted in pending Hestore cart edits (11/10/6 + 16 nuts).

## 2026-12-20 (14) - firmware v0.3.0
- Timer MM:SS + progress bar, stopwatch, metro/stocks/air/countdown/life apps, buzzer support (GPIO14, schematic rev K optional part), app mask, web settings for keys. D33, A11, A12. T05, firmware README, simulator rebuilt.
- Buzzer parts (SFN-1207PA5.0, BC337-40) added to pending Hestore cart edits.

## 2026-12-20 (13) - enclosure v7.1
- Buzzer holder + sound holes in shell 1 (D36e). Drawing, guide step 10, zip regenerated. No other changes.

## 2026-12-20 (14) - enclosure v7.2 (assembly order only)
- Front stack now slides in sideways per shell piece before joining (D37e). Guide reworked (17 pages: steps 3 slide-in, 4 join, 5 backplate screws), drawing p1 + p5 order text, zip regenerated. No part geometry change.

## 2026-12-20 (15) - enclosure v7.3 (no glue at joints)
- Shells and fronts no longer glued at the joints so LED panels can be removed (D38e). Guide step 4, drawing p1 + p5 text, zip. STEP/STL unchanged.
- Status page: Hestore 'Download cart file' button (cart import TXT generated from BOM).

## 2026-12-20 (16) - enclosure v8 (display units from the front)
- D39e. New cad/v8: shell lip removed, front bosses + inserts, backplate feet + 2 clearance holes, floor holes for M3x10, shell joint bolts removed (glued), old bottom rib removed. Hardware: 23 inserts, 17x M3x8, 6x M3x10, 2x M3x12 + 2 nuts (IEC), 6x M3x16 + 6 nuts. Guide 17 steps (new 4 unit, 5 push in, 6 lock), drawing page 5 redone, renders. Overhang count same as v7, clash clean.
- CAD v8 screw counts in pending Hestore cart edits (17/10/2/6 + 8 nuts).

## 2026-12-20 (17) - enclosure v8.1 wire paths
- D40e: SHT40 wire slot, lower radar cable slot in the backplates. Drawing p4 text, guide step SHT text, zip.
