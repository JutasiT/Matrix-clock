# T04 Enclosure design (OPEN, v4 CAD done)

## v4 (current, D24-D26)
- CAD: /mnt/project-files/cad/v4/ (model.py, export.py, step/, stl/, assembly_drawing_v4.pdf/png, images/, scripts). Zip: cad/matrix_clock_v4_cad.zip.
- Shell P01-P03 black: top+sides+bottom, back open, R12/R9 rounded front-view corners, 1 mm lip outline around the white face. Bolted ribs + CA glue.
- Front P04-P06 white: 0.8 mm smooth skin (print face down), 10 mm grid (1.6 walls) inside, 22 mm strip on top with LD2410C rails in P05. Glued edge to edge; seams on panel edges.
- Top (P02): mic pinholes x=220, light window plug P12 x=300 (faces up); knob holes in P01/P03 at x=60/432, orange caps P13.
- Kept: mains box in P03 (inlet now centred z=26), SHT40 pocket in P01, ESP32-C3 clip on backplate 7/2, back covers with posts.
- 492 x 120 x 190 mm, 211 with knobs.

## v3 (superseded)

## v3 (current, D22)
- CAD: /mnt/project-files/cad/v3/ (model.py, export.py, step/, stl/, assembly_drawing_v3.pdf/png, images/, render + drawing scripts). Zip: cad/matrix_clock_v3_cad.zip. Old v2 roof version: model kept as v2 drawing/renders only.
- Body unchanged from v2 (3 segments, display stack, mains box right, SHT40 pocket left). Top cap 30 mm (P04-P06, orange), 45 deg chamfer 20 mm on the front top edge.
- Knobs at x=60 / x=432 on top; mic pinholes at x=220; LD2410C bracket behind chamfer at x~246; BH1750 behind white plug P13 at x=300 in the chamfer.
- ESP32-C3 SuperMini (D23): clip cradle on back of middle backplate at x 230..253, z 120..138, USB-C faces left. First flash: cover off, PSU OFF.

## History

- Canvas: https://claude.ai/artifact/7iY6cME2FAYAjNMjACjADv (board "v2: render + assembly drawing" on top; v1 boards superseded).
- CAD: /mnt/project-files/cad/v2/ - model.py (CadQuery, parametric), step/ (per part + ASSEMBLY), stl/, assembly_drawing_v2.pdf/.png, images/render_*.jpg. Zip: cad/matrix_clock_v2_cad.zip. Render/drawing scripts alongside (render.py, post.py, drawing_views.py, sheet.py).
- Rebuild: pip install cadquery; python export.py (needs model.py next to it). Renders need libosmesa6.

## v2 (D18-D20)
- 492 x 120 body, roof 508 x 136, 270 mm tall incl. chimney. Front = display + 6 mm bezel only.
- 3 body + 3 roof segments (max 174x136x172, fit K1C 220 bed), bolted through inner ribs.
- Display stack from front: 1 mm lip, grid 10 mm + 0.6 mm diffuser skin (white, one part), panel, 3 mm backplate; back-cover posts press it forward.
- Roof: EC11 holes on ridge (x=60 and x=432), 3x3 mic pinholes, chimney hole, LD2410C bracket behind front slope.
- Mains: closed box inside right body segment (PETG), lid on 4 inserts, IEC inlet in right end wall (wall thinned to 2 mm).
- Hardware: 28 M3 inserts, 16 M3x8, 12 M3x10, 12 M3x12 + nuts, 1 grommet (sent to BOM thread).

- T/H sensor (D21): pocket in P01, left end wall, y 74..117, z 12..44, 16 mm deep, for SHT40-M (-B4), 5 vent slots, wire hole; seal the hole with glue.

## v5 (2026-12-20)
- Back-cover posts removed (would wobble when printed). Backplates: 2x M3x16 at top into shell screw blocks + nuts in hex pockets; bottom rib on the shell (mains box wall in the right piece). Covers are 3 mm lids. Clash check clean.
- Drawing: cad/v5/assembly_drawing_v5.pdf (p1 overview, p2 back view, p3 middle section, p4 top + ends, p5 backplate mounting). STEP/STL in cad/v5, zip cad/matrix_clock_v5_cad.zip.

## v5.2 (2026-12-20)
- Pixel Shifter fence + foam tape; ESP32-S3-Zero holder on rails (back pads free, long edges open); PSU 2x M3x6 button head from below, slotted (A09). See D29.

## v6 (2026-12-20)
- Open-frame backplates, bottom vents, PSU on pads + lid ribs, mains box vents (floor in, back wall out, lid closed). STEP assembly named/coloured + GLB. Drawing 6 pages (p6 bottom + cooling). D30-D32, A10.

## v7 (2026-12-20)
- Support-free shells (print on the back), open PSU + ties, optional terminal cover, inlet panel at the back, covers on the back edge, radar holder from Hi-Link STEP. Picture assembly guide (guide.py). D33e-D35e, A11.

## v7.1 (2026-12-20)
- Buzzer rails + sound holes in the left end wall (D36e).

## Open
- Verify A05 dims with real parts; X09 PSU-inlet clearance; X10 chimney colour.
- Test prints: diffuser coupon (O02), radar through roof slope (A04).
- O05 height vs TV gap.

## v7.2 (2026-12-20)
- Assembly order fix only (D37e): slide front + LED panel + backplate sideways into each shell piece before joining. Guide now 17 pages. STEP/STL unchanged.

## v7.3 (2026-12-20)
- No glue at shell joints or front seams (D38e); panels serviceable by unbolting a joint. Open: check front seams stay tight on the first print.

## v8 (2026-12-20) - CURRENT
- Display units go in from the front, locked from the back/below (D39e). Files in cad/v8 + cad/matrix_clock_v8_cad.zip. Open: test-fit one unit; check the front stays flat at the bottom edge.

## v8.1 (2026-12-20)
- Wire paths fixed (D40e). OPEN: EC11 anti-rotation tab hole once the encoder is measured.
