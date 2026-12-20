"""Exports every printed part (STEP + STL) and a structured, coloured assembly (STEP + GLB)."""
import os, cadquery as cq, model
out = "/mnt/project-files/cad/v6"
os.makedirs(out + "/step", exist_ok=True); os.makedirs(out + "/stl", exist_ok=True)
PETG = {"black": (0.12, 0.12, 0.13), "white": (0.95, 0.95, 0.93), "orange": (0.98, 0.45, 0.08), "red": (0.80, 0.12, 0.10)}
def petg(name):
    if "front" in name or "light_window" in name: return "white"
    if "knob" in name: return "orange"
    if "mains_lid" in name: return "red"
    return "black"
BOUGHT_COL = {"LED panel": (0.10, 0.35, 0.18), "PSU": (0.72, 0.72, 0.75), "IEC": (0.10, 0.10, 0.10), "ESP32": (0.15, 0.30, 0.80),
              "Shifter": (0.05, 0.10, 0.45), "LD2410C": (0.10, 0.45, 0.25), "INMP441": (0.45, 0.15, 0.55), "BH1750": (0.20, 0.25, 0.65),
              "Encoder": (0.55, 0.55, 0.58), "SHT40": (0.10, 0.55, 0.85)}
GROUPS = [("shell", "1_shell"), ("front", "2_front"), ("backplate", "3_backplates"), ("backcover", "4_back_covers"),
          ("mains_lid", "5_small_parts"), ("light_window", "5_small_parts"), ("knob", "5_small_parts")]
top = cq.Assembly(name="matrix_clock_v6")
printed = cq.Assembly(name="printed_PETG"); subs = {}
for k, v in model.printed().items():
    cq.exporters.export(cq.Workplane().add(v), f"{out}/step/{k}.step")
    cq.exporters.export(cq.Workplane().add(v), f"{out}/stl/{k}.stl", tolerance=0.05, angularTolerance=0.2)
    g = next(gn for key, gn in GROUPS if key in k)
    subs.setdefault(g, cq.Assembly(name=g)).add(v, name=f"{k}_{petg(k)}", color=cq.Color(*PETG[petg(k)]))
for g in sorted(subs): printed.add(subs[g], name=g)
bought = cq.Assembly(name="bought_parts")
for k, v in model.bought().items():
    col = next((c for key, c in BOUGHT_COL.items() if key in k), (0.5, 0.5, 0.5))
    bought.add(v, name=k.replace(" ", "_").replace("+", "and"), color=cq.Color(*col))
top.add(printed, name="printed_PETG"); top.add(bought, name="bought_parts")
top.save(f"{out}/step/ASSEMBLY_matrix_clock_v6.step")
top.save(f"{out}/ASSEMBLY_matrix_clock_v6.glb")
print("ok")
