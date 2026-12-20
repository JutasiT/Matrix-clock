"""Exports every printed part (STEP + STL) and a structured, coloured assembly (STEP + GLB)."""
import os, cadquery as cq, model
out = "/mnt/project-files/cad/v8"
os.makedirs(out + "/step", exist_ok=True); os.makedirs(out + "/stl", exist_ok=True)
PETG = {"black": (0.12, 0.12, 0.13), "white": (0.95, 0.95, 0.93), "orange": (0.98, 0.45, 0.08), "red": (0.80, 0.12, 0.10)}
def petg(name):
    if "front" in name or "light_window" in name: return "white"
    if "knob" in name: return "orange"
    if "terminal_cover" in name: return "red"
    return "black"
BOUGHT_COL = {"LED panel": (0.10, 0.35, 0.18), "PSU": (0.72, 0.72, 0.75), "IEC": (0.10, 0.10, 0.10), "ESP32": (0.15, 0.30, 0.80),
              "Shifter": (0.05, 0.10, 0.45), "LD2410C": (0.10, 0.45, 0.25), "INMP441": (0.45, 0.15, 0.55), "BH1750": (0.20, 0.25, 0.65),
              "Encoder": (0.55, 0.55, 0.58), "SHT40": (0.10, 0.55, 0.85), "Buzzer": (0.15, 0.15, 0.15)}
GROUPS = [("shell", "1_shell"), ("front", "2_front"), ("backplate", "3_backplates"), ("backcover", "4_back_covers"),
          ("terminal_cover", "5_small_parts"), ("light_window", "5_small_parts"), ("knob", "5_small_parts")]
top = cq.Assembly(name="matrix_clock_v8")
printed = cq.Assembly(name="printed_PETG"); subs = {}
for k, v in model.printed().items():
    cq.exporters.export(cq.Workplane().add(v), f"{out}/step/{k}.step")
    cq.exporters.export(cq.Workplane().add(v), f"{out}/stl/{k}.stl", tolerance=0.05, angularTolerance=0.2)
    g = next(gn for key, gn in GROUPS if key in k)
    subs.setdefault(g, cq.Assembly(name=g)).add(v, name=f"{k}_{petg(k)}", color=cq.Color(*PETG[petg(k)]))
for g in sorted(subs): printed.add(subs[g], name=g)
def ld2410c_real():
    """Hi-Link HLK-LD2410C.step (datasheets/08_Radar_LD2410C), placed like the simplified model:
    antenna (+z in the file) to the front, 5-pin header at the bottom edge."""
    src = "/mnt/project-files/datasheets/08_Radar_LD2410C/HiLink_download/HLK-LD2410C-3D_step.zip"
    import zipfile, tempfile
    if not os.path.exists(src): return None
    d = tempfile.mkdtemp(); zipfile.ZipFile(src).extractall(d)
    shp = cq.importers.importStep(os.path.join(d, "HLK-LD2410C.step")).val()
    from OCP.gp import gp_Trsf
    t = gp_Trsf(); yf = model.Y_FACE + model.SKIN + model.RADAR_GAP
    # (x, y, z) -> (RADAR_X - (x - 162.54), yf - z, RADAR_Z - (y - 36.165)); rotation with det +1
    t.SetValues(-1, 0, 0, model.RADAR_X + 162.54, 0, 0, -1, yf, 0, -1, 0, model.RADAR_Z + 36.165)
    return shp.transformShape(cq.Matrix(t)) if hasattr(shp, "transformShape") else shp.moved(cq.Location(t))
bought = cq.Assembly(name="bought_parts")
real_radar = ld2410c_real()
for k, v in model.bought().items():
    if k == "LD2410C" and real_radar is not None: v = real_radar
    col = next((c for key, c in BOUGHT_COL.items() if key in k), (0.5, 0.5, 0.5))
    bought.add(v, name=k.replace(" ", "_").replace("+", "and"), color=cq.Color(*col))
top.add(printed, name="printed_PETG"); top.add(bought, name="bought_parts")
top.save(f"{out}/step/ASSEMBLY_matrix_clock_v8.step")
top.save(f"{out}/ASSEMBLY_matrix_clock_v8.glb")
print("ok")
