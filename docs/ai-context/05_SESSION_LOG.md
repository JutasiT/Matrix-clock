# 05 Session log

## 2026-12-20 - Concept talk-through (thread "Shape the clock concept and features")
- Tamás: side by side, unsure about 4 panels; wants to discuss parts, addons (mic, light sensor), look, functions, control and calm vs attention modes before firmware/CAD.
- Proposed concept (see T01). Open questions sent: Home Assistant? where it stands? 3 vs 4 panels? look direction?

## 2026-12-20 - Concept follow-up
- Tamás: no Home Assistant; clock stands under the TV; wants crisp square pixels with thin printed diffuser; picked candidate panel (AliExpress 1005007218748810).
- Parts sourcing with Hungarian VAT/import costs moved to a separate thread.
- Proposed movie-mode triggers without HA and IR remote control idea.

## 2026-12-20 - Parts shopping list (thread "Find clock parts with Hungarian import costs")
- Tamás: no Home Assistant, under the TV, wants printed grid diffuser; sent AliExpress matrix link (8,988 Ft).
- Compared shops: TavIR 16x16 matrix 5,950 Ft gross beats AliExpress; rest from Hestore. Total ~34,800 Ft + shipping.
- Documented 2026 import rules (EUR 3 duty, EUR 2 fee, Posta fees). Nothing bought.

## 2026-12-20 - Wiring diagram
- Made concept connection diagram (3 panels, ESP32, 5 V PSU, cap, level shifter, resistor, power injection, optional add-ons). GPIOs, PSU size, fuse rating left OPEN.
- Later: Tamás already has an ESP32 and a level shifter (AliExpress links, pages not readable). Asked for model names; warned BSS138 shifters are too slow for WS2812B.

## 2026-12-20 - Diagram/BOM sync
- Tamás rule: always keep circuit diagram and BOM up to date. Synced both; fixed task ID clash.
- Tamás chose add-ons: presence, light, 2 knobs, mic, integrated PSU. BOM and diagram updated. Mockup is drawn in a separate thread.
- Tamás unsure about own shifter: keep SN74AHCT125N on the order.

## 2026-12-20 - Fill shop carts (thread "Fill shop carts with clock parts")
- Tamás asked to put BOM items in TavIR + Hestore carts. Blocked: Chrome extension and built-in browser not reachable; asked Tamás to open one. TavIR T39971 still 5,950 Ft, 19 in stock.
- Mockup thread flagged fuse, mains cord, knob caps missing: added as OPEN rows to T02.

## 2026-12-20 - House mockup (thread "Design the house clock mockup")
- Tamás asked for a mockup with presence sensor, light sensor, 2 rotary knobs, integrated PSU and mic.
- Made Design canvas https://claude.ai/artifact/7iY6cME2FAYAjNMjACjADv (T04). Checked BOM/diagram: already in sync (2x EC11, AC-01 inlet, fuse/cord/caps OPEN rows added by cart thread).
- Raised: total height ~305 mm vs gap under TV (O05); light window should face the room, not the TV.

## 2026-12-20 - Finished schematic
- Tamás asked for a finalized drawing with borders and device tags. Made 4-sheet schematic rev A (status CANDIDATE, not checked). Knobs on top, no external USB (house thread).

## 2026-12-20 - House v2 CAD (thread "Design the house clock mockup")
- Tamás: v1 not ideal; no external USB, front only display, knobs on top; wants assembly drawing + STEP/STL; then a realistic image; has K1C, PETG in black/white/red/blue/orange.
- Built CadQuery model (cad/v2/model.py), exported STEP/STL, assembly drawing, renders. Height now ~270 mm (was 305).
- Fasteners sent to BOM thread. Open: real-part dims (A05, X09), radar/diffuser test prints, TV clearance (O05).

## 2026-12-20 - Temp + humidity sensor
- Tamás asked for temp/humidity. Chose SHT40-M on I2C, placed in a vented side pod away from PSU/LED heat. Schematic rev B, BOM updated. House + firmware threads informed by coordinator.
- Tamás added a temp + humidity sensor (BOM/schematic by concept thread). CAD: sealed vented pocket in left end wall, model re-exported.
- Concept thread chose SHT40-M (-B4). Pocket deepened to fit header + plug; size check on real module still open.

## 2026-12-20 - ESP32 model
- Tamás has ESP32-C3 SuperMini. Remapped GPIOs (rev C). Asked whether to keep it (no spare pins) or buy a bigger ESP32.
- Tamás: no house roof. Made v3 with a flat top cap + front chamfer. Tamás gave ESP32 link (prod_10048018), not readable here: asked for name/size.
- ESP32 identified (by concept thread) as ESP32-C3 SuperMini; added clip cradle to CAD.

## 2026-12-20 - Pin name check
- Tamás flagged knob pins S1/S2. Checked all component docs; rev D. Hestore product photos blocked from this environment, so module silkscreens for SHT40-M, INMP441-M and EC11 power pin remain to confirm.

## 2026-12-20 - Firmware (thread "Build the clock firmware from proven examples")
- Tamás asked to start the software and check existing projects first. Compared AWTRIX 3/NG, PixelIt, WLED, mkgeiger, Resinchem: recommend custom firmware borrowing their ideas.
- Wrote v0.1 (firmware/), added indoor T/H page (SHT40) on Tamás's request, switched pins to ESP32-C3 SuperMini per schematic rev C. Compiles clean; not run on hardware. Asked: language, mic use, extra pages.

## 2026-12-20 - Placement sync with house v4
- House thread moved -B1, -B2, -K1. Schematic location notes and device list updated (rev D, no wiring change).
- Tamás: no bevel, radar behind screen or in a small top bezel, light sensor up, one white smooth front with inner grid, shell top/sides/bottom one piece, not orange, orange knob caps, rounded corners; OK to superglue bigger pieces. Made CAD v4.

## 2026-12-20 - Firmware v0.2 (same thread)
- Tamás: wants seconds on the clock, knob 1 = mode/app, knob 2 = app control, less old-school indoor screen, more pixels (lit backgrounds, dark digits), LAN website with more control, OTA.
- Built v0.2 accordingly; compiles for C3; previews rendered. Open: language, extra info pages, default app.

## 2026-12-20 - Enclosure v5 (enclosure thread)
- Tamás: columns on the back covers would be wobbly; mount backplates to the shell; wants more drawing pages showing where each component mounts.
- Done: v5 CAD + 5-page drawing; BOM hardware updated. Open: measure real parts (A05), O05 height vs TV.

## 2026-12-20 - Fasteners + ready-made level shifter
- Tamás: owns small R/C, no metric screws, wants a pre-assembled level shifter. Priced v5 fasteners at Hestore; chose Adafruit Pixel Shifter; schematic rev E; told CAD thread.
- Tamás asked for a detailed screen (h:m:s, day of month, week number, temp, sunrise, sunset): added as clock face 7 DETAIL.

## 2026-12-20 - ESP32-S3
- Tamás switched to S3. Picked Waveshare ESP32-S3-Zero (15 edge GPIOs + pads). Schematic rev F, BOM, firmware and CAD threads told.

## 2026-12-20 - Enclosure v5.2 (enclosure thread)
- Requests from the schematic thread (rev E/F): Pixel Shifter spot, insert size, PSU screws, ESP32-S3-Zero holder. Done; clash check clean.

## 2026-12-20 - CAD v5.2
- Enclosure thread: ESP32-S3-Zero holder done (CAD v5.2), C3 cradle removed. No schematic/BOM change needed.

## 2026-12-20 - Firmware v0.2.1 (firmware thread)
- S3 port done, random event animations added at Tamás's request, level-shifter question answered (keep it). Open: language, name days, power-on app.

## 2026-12-20 - GitHub repo (thread "Publish the clock project to GitHub")
- Tamás created https://github.com/JutasiT/Matrix-clock and asked to upload and fill out everything. Chose license: MIT code + CC BY-SA 4.0 hardware/docs.
- Done: repo layout firmware/ hardware/ cad/ docs/, full README with mains safety warning, PR #1 opened. Repo description/topics could not be set from here (proxy blocks settings writes): Tamás sets them by hand. Older CAD v2-v4 left out of the repo.

## 2026-12-20 - Mains cable / earthing / PSU cooling
- Tamás asked for 2-pole C7/C8 + fused inlet. Checked: LRS-50-5 is Class I, earth must stay (he agreed if needed). AC-01 already is a fused, switched inlet. Picked cord and T1A fuse. Asked enclosure thread for mains-box venting.

## 2026-12-20 - Carts filled (thread "Fill shop carts with clock parts")
- Via Claude desktop built-in browser. TavIR: 3x T39971 = 17,850 Ft. Hestore: 17 BOM rev G lines, 25,505 Ft gross, all in stock. Not logged in, no checkout.
- DigiKey (Adafruit Pixel Shifter #6066) blocked by Cloudflare bot check: Tamás adds it himself, or uses SN74AHCT125N from Hestore instead.

## 2026-12-20 - Screw kit (concept thread)
- Tamás owns M3 inserts, wants a metric screw kit for other projects. Checked Hestore (no fitting kit), Conrad 18013 (M3 only 6/12/20, 38,990 Ft), eMAG (captcha). Picked NINDEJIN 1060 pcs socket kit on AliExpress (M3 8/12/16/20 + nuts per product photo). Per-size counts unverified. Told cart + CAD threads; asked Tamás for insert size.
- Later: inserts owned (removed), loose screws swapped for AliExpress NINDEJIN kit (in guest cart). Carts: TavIR 17,850 / Hestore 22,754 / AliExpress 7,511 Ft; DigiKey still open.

## 2026-12-20 - Level shifter optional (concept thread)
- Tamás: leave the shifter out but keep space and wiring. Schematic rev H (-X2 bypass link, remove before fitting -K2). BOM row moved to optional-later. Told CAD thread (keep mount) and cart thread (no DigiKey).
- Pixel Shifter optional/later: carts complete (TavIR, Hestore, AliExpress), 48,115 Ft + shipping.

## 2026-12-20 - Enclosure v6 (enclosure thread)
- Tamás: backplate blocks LED cooling, random ports on bottom, wants bottom vents, adhesive feet, readable assembly STEP, proper PSU cooling with insulation kept. All done in v6. Open: measure inserts + AC-01 cutout, O05 height vs TV.
- CAD v6: PSU clamped without screws, M3x6 removed from BOM; cart thread told.

## 2026-12-20 - Local PC folder sync (thread "Sync project files to my PC folder")
- Tamás asked to sync files to his PC project folder with logical folders. Folder was empty (no git clone). Copied latest only: CAD v6 (coordinator confirmed v6 is current), schematic rev H, BOM T02, firmware v0.2.1, ai-context. Superseded CAD in cad/archive/. Nothing on the PC was overwritten or deleted.
- Re-sync: run the same mapping again (pc-sync/ holds the adapted READMEs). The GitHub repo still has rev F / v5.2; not updated in this thread.

## 2026-12-20 - GitHub sync after CAD v6 (GitHub thread)
- PR 1 merged by Tamás. CAD thread delivered v6; schematic was at rev H and BOM had changed since PR 1. Opened PR 2 with all of it. Big files (17 MB STEP, 3.5 MB GLB) kept in git, no LFS (under GitHub's 50 MB warning).

## 2026-12-20 - Project status page (thread "Build the Project status page")
- Tamás asked for a "Project status" artifact for his Custom view showing the built-in browser with the webshops. Not possible: artifacts can't embed the desktop built-in browser and the shops block framing. Built instead: artifact https://claude.ai/artifact/LFL3xZwE3tGmPVDevyXVC5 (slug 9bddc9b4-e398-4a5d-b0bd-8ee591138e02) with live pixel clock, 3 carts + product links, BOM/schematic rev H/CAD v6/firmware v0.2.1/GitHub state, open questions. Source: status/page.html + build.py.
- Made BOM xlsx (bom/Matrix_clock_BOM.xlsx) with tags, shop, code, qty, net/gross formulas, status + decision dropdowns, Updates column. Sent to GitHub and PC-sync threads.
- BOM xlsx (hardware/Matrix_clock_BOM.xlsx) + generator copied to the PC after the link was reconnected. Tamás may type in the xlsx Updates column locally: on later syncs check its mtime first and never overwrite his edits.
- Screw price check (Allegro, AliExpress, Hestore): Hestore loose cheapest; BOM md/xlsx switched back; cart thread told.
- Tamás asked why the status page doesn't update itself. Rebuilt it to read project files live (artifact "files" capability): carts + totals from bom/Matrix_clock_BOM.xlsx (rows with Buy status To buy/Ordered/Received, grouped by shop), firmware version from config.h, newest cad/vN + its drawing p1, task table from README, last 5 session-log entries, and status/status.json for what files can't tell (PR state, cart notes, PC sync, in-progress work, open questions). GitHub can't be read live (pages can't fetch other hosts). Snapshot built in: 42,049 Ft (TavIR 17,850 + Hestore 24,199), no AliExpress.

## 2026-12-20 - Datasheets (thread "Sync project files and datasheets to my PC")
- Tamás asked for a folder with the docs of every component. Done: /mnt/project-files/datasheets/ (README index). PC: docs\datasheets. GitHub thread asked to add the index only. OPEN: LD2410C serial protocol PDF must be fetched by hand from Hi-Link's Google Drive link.
- Later: LD2410C serial protocol V1.07 + datasheet + STEP now in datasheets/08_Radar_LD2410C/HiLink_download/ (Tamás got them from Hi-Link's Drive). Firmware thread told.

## 2026-12-20 - Radar protocol check (firmware thread)
- Checked LD2410C parsing vs Hi-Link protocol V1.07 at the datasheet thread's request: matches. Presence now ignores noise-calibration states.

## 2026-12-20 - Project website (GitHub thread)
- Tamás asked for one place to check BOM, schematic, 3D model etc., hosted on GitHub. Built a static GitHub Pages site in site/, deployed by an Actions workflow on push to main. Enabling Pages is blocked from the cloud proxy: Tamás sets Settings > Pages > Source = GitHub Actions. When repo files change, the site updates itself on the next push to main.
- Tamás asked for links to everything + a GitHub-hosted place. Status page now has: 3D viewer (model-viewer 4.3.1 loading newest cad/vN/*.glb), schematic sheet + drawing page viewers, Save buttons (files.download) and GitHub links for BOM, schematic PDF, CAD PDF/GLB/zip, firmware, notes, and every datasheet (listed live from datasheets/). Banner links the GitHub Pages site https://jutasit.github.io/Matrix-clock/ from status.json site_url (live after PR 2 merge + Pages source = GitHub Actions; GitHub thread builds it).
- 2026-12-20 16:25: Pages set to GitHub Actions by Tamás; build re-run, deploy succeeded: https://jutasit.github.io/Matrix-clock/ live.
- 2026-12-20 17:25: PR 2 merged, GitHub Pages site live; status.json updated.

## 2026-12-20 - Browser simulator (firmware thread)
- Tamás asked for a simulator on the project page with usable knobs. Built firmware/web_simulator (WebAssembly of the real code), tested headless, sent to the GitHub thread for Pages.

## 2026-12-20 - Firmware simulator on the site (GitHub thread)
- Firmware thread built a WebAssembly simulator; added to repo (firmware/web_simulator) and site (/simulator/) in PR 3.

## 2026-12-20 - Enclosure v7 + guide (enclosure thread)
- Tamás: inlet must be screwed and at the back; shells print on their back (no hanging columns/walls); sealed PSU not wanted (he assembles it himself); wants an IKEA/LEGO-style guide. All done. Open: measure AC-01 flange, PSU terminal end, inserts.
- CAD v7 sync: BOM hardware counts, schematic rev J mains note.

## 2026-12-20 - CAD v7 to GitHub (GitHub thread)
- CAD thread delivered v7; schematic now rev J; BOM xlsx switched back to loose Hestore screws (v7 counts). All added to PR 3 with the simulator.
- 2026-12-20 17:55: status page Links now come from status.json 'links' (simulator, guide v7, rev J PDF on the site). CAD v7 picked up live. Rev J export files are not in diagrams/ (only on GitHub), so in-page schematic sheets/PDF still show export_revH until a diagrams/export_revJ folder exists.
- Rev J export written to diagrams/export_revJ/ for the status page; PC sync + GitHub threads told.
- Firmware thread asked for buzzer: chose Hestore passive piezo + BC337 on GPIO14; rev K schematic + BOM. Awaiting Tamás OK.

## 2026-12-20 - Firmware v0.3.0 (firmware thread)
- New apps + timer/stopwatch per Tamás. Buzzer coordinated with schematic thread (rev K, optional). Keys needed: BKK, Finnhub.

## 2026-12-20 - Firmware v0.3.0 to GitHub (GitHub thread)
- Firmware thread asked to sync v0.3.0 + simulator; schematic rev K and BOM had also changed. Opened PR 4. No API keys in code (BKK/Finnhub keys entered on the device).
- Tamás approved the buzzer; cart, CAD and firmware threads told.

## 2026-12-20 - Buzzer in CAD (enclosure thread)
- Added the approved piezo to the left end wall; overhang + clash checks clean.
- Buzzer location from CAD v7.1 added to schematic device list.

## 2026-12-20 - Front insertion fix (enclosure thread)
- Tamás: front can't go in from the back. Verified a sideways route is clear in CAD; rewrote the guide and drawing assembly order. No STL change.

## 2026-12-20 - Serviceable panels (enclosure thread)
- Tamás wants to be able to take panels out: dropped all glue at the joints, documented the service route.
- 2026-12-20 21:08: Tamás asked for buttons that load parts into the shop carts. Found Hestore's cart import (basket.php, "Lista betöltése fájlból"): TXT lines "code<TAB>qty<TAB>name" CRLF (verified by export + import in a test guest session, all 17 current Hestore BOM lines imported). Status page now generates that file live from the BOM xlsx (downloads capability) + links the Hestore cart page. TavIR: button opens the product (add 3 by hand; shop not reachable from cloud to build an add-to-cart link). No AliExpress order.

## 2026-12-20 - v8 display units (enclosure thread)
- Tried wedge clips for bolted-free shell joints, dropped for Tamás's front-insert idea. Built v8, checked push-in path, printability, clashes. Sent to repo + BOM threads.
- CAD v8 hardware synced into BOM; cart thread told.

## 2026-12-20 - CAD v8 to GitHub (GitHub thread)
- Added v8 to PR 5 (kept repo layout: cad/ holds only the current version). Found that BOM.xlsx/T02 still have v7 screw counts and no M3x10: flagged to coordinator.

## 2026-12-20 - Wire room per module (enclosure thread)
- Checked wire exits and fixing for every module; fixed SHT40 and radar paths (D40e).
