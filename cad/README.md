# Enclosure CAD (v6)

Parametric CadQuery model of the clock housing. Outer size about **492 x 120 x 190 mm** (211 mm high with the knobs).
Designed for a Creality K1C (220 x 220 mm bed) in PETG: the long parts are split in three at the LED panel seams, then bolted and superglued.

![Front render](renders/render_front.jpg)
![Top render](renders/render_top.jpg)

## Look
- Black rounded shell (top, sides and bottom in one part per segment, open back).
- One smooth white front: 0.8 mm skin outside, square-pixel grid on the inside, a 22 mm strip on top hides the radar.
- Orange knob caps on top, light sensor looks up through a white window plug, mic pinholes on top.

## Printed parts

| Part | Qty | Colour | Notes |
|---|---|---|---|
| P01 / P02 / P03 shell left / middle / right | 1 each | black | P01 has the SHT40 pocket (left end wall), P03 holds the closed mains box and the IEC inlet |
| P04 / P05 / P06 front left / middle / right | 1 each | white | skin + inner grid; pieces meet on grid walls, glue |
| P07 backplate 1 / 2 / 3 | 1 each | any | open frames that carry the LED panels; backplate 2 holds the ESP32-S3-Zero (and the optional Pixel Shifter) |
| P08 / P09 / P10 back cover left / middle / right | 1 each | black | 3 mm lids on M3 inserts |
| P11 mains lid | 1 | black | closes the 230 V compartment; its ribs hold the PSU down |
| P12 light window | 1 | white | plug above the BH1750 |
| P13 knob left / right | 1 each | orange | push onto EC11 shafts |

Files: [stl/](stl/) for slicing, [step/](step/) for editing (one file per part plus `ASSEMBLY_matrix_clock_v6.step`, named, grouped and coloured, with the bought parts), and [ASSEMBLY_matrix_clock_v6.glb](ASSEMBLY_matrix_clock_v6.glb) for a quick 3D look (GitHub shows it in the browser).

## What changed in v6
- Open-frame backplates (less material, better airflow).
- Vent slots in the bottom; no screw holes in the bottom.
- PSU sits on corner pads and fences, held down by ribs on the mains lid (no floor screws).
- Vented mains box: air in through the floor, out through the back wall; the lid towards the 5 V side stays closed.
- Heat-set insert hole size set by one parameter in `model.py` (match it to your inserts).

## Drawings
[drawings/assembly_drawing_v6.pdf](drawings/assembly_drawing_v6.pdf), 6 pages: overview, back view, middle section, top + ends, backplate mounting (where each component mounts), bottom + cooling.

![Drawing page 1](drawings/assembly_drawing_v6_p1.png)

## Regenerating
`pip install cadquery`, then in `scripts/`: `python export.py` (STEP/STL), `sheet.py` + `pages.py` (drawing pages), `clash.py` (interference check).
The scripts still have absolute output paths (`/mnt/project-files/cad/v6`) from the design environment: change `out` / `STL` at the top of each script to your checkout.

## Before printing
- Dimensions of the bought parts are taken from datasheets and shop pages: measure the real parts first (panels, LD2410C, PSU, S3-Zero).
- Print a small grid + diffuser test coupon to check the pixel look.
- Older design rounds (v2 house with roof, v3, v4, v5) are not included; their history is in [docs/ai-context/tasks/T04_house_mockup.md](../docs/ai-context/tasks/T04_house_mockup.md).
