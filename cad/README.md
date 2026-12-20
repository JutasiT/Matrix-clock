# Enclosure CAD (v8.1)

Parametric CadQuery model of the clock housing. Outer size about **492 x 123 x 190 mm** (211 mm high with the knobs).
Designed for a Creality K1C (220 x 220 mm bed) in PETG: the shell is split in three at the LED panel seams and glued at the joint ribs. Each LED panel sits in its own **display unit** (white front + LED panel + backplate) that goes in from the front and is locked from the back, so a panel can be taken out without opening the shell.

![Front render](renders/render_front.jpg)
![Top render](renders/render_top.jpg)

## Assembly guide
[guide/matrix_clock_v8_assembly_guide.pdf](guide/matrix_clock_v8_assembly_guide.pdf): 18 picture pages, step by step (parts and hardware shown in a box on each step). Page images: [guide/](guide/).

## Look
- Black rounded shell (top, sides and bottom in one part per segment, open back).
- One smooth white front: 0.8 mm skin outside, square-pixel grid on the inside, a 22 mm strip on top hides the radar.
- Orange knob caps on top, light sensor looks up through a white window plug, mic pinholes on top.

## Printed parts

| Part | Qty | Colour | Notes |
|---|---|---|---|
| P01 / P02 / P03 shell left / middle / right | 1 each | black | print lying on the back, no supports. P01 has the SHT40 pocket and the buzzer holder, P03 holds the PSU and the IEC inlet panel |
| P04 / P05 / P06 front left / middle / right | 1 each | white | skin + inner grid; with the LED panel and backplate it forms one display unit (2x M3x8 into inserts in the top strip) |
| P07 backplate 1 / 2 / 3 | 1 each | any | open frames that carry the LED panels; locked by 2x M3x16 at the top and 2x M3x10 from below into the feet; backplate 2 holds the ESP32-S3-Zero (and the optional Pixel Shifter) |
| P08 / P09 / P10 back cover left / middle / right | 1 each | black | sit on the back edge of the shell, M3 inserts |
| P11 terminal cover (optional) | 1 | black | optional clip-on cover over the PSU's 230 V terminals (strongly recommended) |
| P12 light window | 1 | white | plug above the BH1750 |
| P13 knob left / right | 1 each | orange | push onto EC11 shafts |

Files: [stl/](stl/) for slicing, [step/](step/) for editing (one file per part; the full named and coloured assembly is zipped, `ASSEMBLY_matrix_clock_v8.step.zip`, 70 MB unpacked), and [ASSEMBLY_matrix_clock_v8.glb](ASSEMBLY_matrix_clock_v8.glb) for a quick 3D look.

## What changed in v8 / v8.1
- v8.1: SHT40 wire hole is now a slot; radar cable slot in the backplates moved lower.
- Display units (white front + LED panel + backplate) go in from the FRONT until the backplate meets the shell blocks, then are locked from the back (2x M3x16, top) and from below (2x M3x10 into the backplate feet). No screws visible at the front. The shell has no front lip any more (1 mm recess instead).
- Shells glued at the joint ribs (no bolts there). Service: back cover off, unplug, 4 screws, unit out the front.

## Earlier v7 changes (still in v8)
- v7.1: buzzer holder on the left shell (P01).
- Shells print lying on their back with no supports.
- No closed mains box any more: the PSU sits open on pads in the right shell, held by 2 cable ties; an optional clip-on cover (P11) goes over its 230 V terminals.
- IEC inlet screwed into a 3 mm panel at the back of the right shell (2x M3x12 + nuts).
- Back covers sit on the back edge, so the depth is 123 mm.
- Radar holder sized from Hi-Link's 3D model of the LD2410C.

## Drawings
[drawings/assembly_drawing_v8.pdf](drawings/assembly_drawing_v8.pdf), 6 pages: exploded view, where everything mounts, middle section, top and ends, display unit (in from the front), bottom and cooling.

![Drawing page 1](drawings/assembly_drawing_v8_p1.png)

## Regenerating
`pip install cadquery`, then in `scripts/`: `python export.py` (STEP/STL/GLB), `sheet.py` + `pages.py` (drawing pages), `guide.py` (assembly guide), `clash.py` (interference check), `overhang.py` (print-orientation check).
The scripts still have absolute output paths (`/mnt/project-files/cad/v8`) from the design environment: change them at the top of each script to your checkout.

## Before printing
- Dimensions of the bought parts come from datasheets, shop pages and maker 3D models: measure the real parts first (panels, PSU, S3-Zero).
- Print a small grid + diffuser test coupon to check the pixel look.
- Older design rounds (v2-v7) are not in this folder (v7 is in the git history before this change); their history is in [docs/ai-context/tasks/T04_house_mockup.md](../docs/ai-context/tasks/T04_house_mockup.md).
