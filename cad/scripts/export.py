import os, cadquery as cq, model
out = "/mnt/project-files/cad/v5"
os.makedirs(out + "/step", exist_ok=True); os.makedirs(out + "/stl", exist_ok=True)
p = model.printed()
asm = cq.Assembly(name="matrix_clock_v5")
for k, v in p.items():
    cq.exporters.export(cq.Workplane().add(v), f"{out}/step/{k}.step")
    cq.exporters.export(cq.Workplane().add(v), f"{out}/stl/{k}.stl", tolerance=0.05, angularTolerance=0.2)
    asm.add(v, name=k)
for k, v in model.bought().items():
    asm.add(v, name="BOUGHT_" + k.replace(" ", "_").replace("+", "and"), color=cq.Color(0.4, 0.4, 0.45))
asm.save(f"{out}/step/ASSEMBLY_matrix_clock_v5.step")
print("ok")
