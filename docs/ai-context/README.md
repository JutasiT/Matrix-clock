# Matrix clock: start here

Home clock built from 16x16 WS2812B-type LED matrices + an ESP32 mini, inside a 3D printed house.

Wiring diagram: https://claude.ai/artifact/PgGZeEjCxwu8HCXjc6kNt8 (keep in sync with BOM in tasks/T02).

Status page: https://claude.ai/artifact/LFL3xZwE3tGmPVDevyXVC5 (source status/index.html). It reads the BOM xlsx, config.h, cad/, this README's task table and 05 live; edit status/status.json for PR state, cart notes and open questions.

## Reading order
1. 00_PROJECT_CONTEXT.md - goal, key facts, ground rules
2. 01_DECISIONS_AND_ASSUMPTIONS.md
3. 02_CROSS_CHECK_FINDINGS.md
4. 03_CHANGELOG.md
5. 04_REFERENCE_PROJECTS.md
6. 05_SESSION_LOG.md
7. tasks/

## Standing rule
Keep the circuit diagram (now the schematic artifact "Matrix clock schematic", slug e349eb4f-d001-4445-a0a7-3eeeb65cbfab, generator diagrams/schematic_generator.py; the older concept sketch is artifact "Matrix clock wiring", slug b7a4a601-9967-4756-94b4-f2f9e224c2f1, is the source of truth; diagrams/wiring.html is an older local copy, re-read the artifact before editing) and the BOM (tasks/T02_parts_shopping_list.md) up to date whenever a change touches them (Tamás, 2026-12-20).

## GitHub
Repo: https://github.com/JutasiT/Matrix-clock (PR #1 merged, PR #2 = v6/rev H/BOM xlsx/datasheets/site). Project site: https://jutasit.github.io/Matrix-clock/ (site/ + .github/workflows/pages.yml). When files here change, copy them to the repo too (firmware/ = firmware/, diagrams/ -> hardware/schematic/, cad/v5/ -> cad/, ai-context/ -> docs/ai-context/, BOM -> also hardware/BOM.md).

## Local copy
Tamás's PC folder: C:\Cloud\My files\Work\Random\Matrix-clock (same layout as the GitHub repo; synced 2026-12-20, CAD v6, schematic rev H).

Component datasheets: /mnt/project-files/datasheets/ (README.md index; PC docs\datasheets).

## Open tasks
| ID | Task | Status |
|----|------|--------|
| T01 | [Concept: panels, parts, addons, look, functions, modes](tasks/T01_concept.md) | OPEN (in discussion) |
| - | [BOM spreadsheet](../bom/Matrix_clock_BOM.xlsx) | tracker, synced with T02 |
| T03 | [Wiring diagram and schematic](tasks/T03_wiring_diagram.md) | OPEN (schematic rev K) |
| T04 | [Enclosure design + CAD](tasks/T04_house_mockup.md) - https://claude.ai/artifact/7iY6cME2FAYAjNMjACjADv | OPEN (v8 CAD + drawing + picture assembly guide in cad/v8; awaiting feedback) |
| T05 | [Firmware](tasks/T05_firmware.md) - firmware/README.md | OPEN (v0.3.0 compiles for ESP32-S3-Zero, not run on hardware; needs BKK + Finnhub keys) |
| T02 | [Parts shopping list with Hungarian costs](tasks/T02_parts_shopping_list.md) | OPEN (list ready, nothing bought) |
