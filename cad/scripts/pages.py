"""Extra assembly-drawing pages: where every component is mounted."""
import vtk, numpy as np, glob, os, json
from PIL import Image, ImageDraw, ImageFont
from vtk.util.numpy_support import vtk_to_numpy
import model as M
STL = "/mnt/project-files/cad/v8/stl"; BOUGHT = "/tmp/bought"
F = "/usr/share/fonts/truetype/dejavu/"
font = lambda s, b=False: ImageFont.truetype(F + ("DejaVuSans-Bold.ttf" if b else "DejaVuSans.ttf"), s)
PCOL = {'shell': (0.55, 0.55, 0.58), 'front': (0.96, 0.96, 0.94), 'backplate': (0.36, 0.36, 0.40), 'backcover': (0.4, 0.4, 0.43),
        'terminal': (0.85, 0.3, 0.25), 'light': (1, 1, 1), 'knob': (0.95, 0.5, 0.15)}
BCOL = {'LED_panel': (0.15, 0.45, 0.25), 'PSU': (0.75, 0.75, 0.78), 'IEC': (0.15, 0.15, 0.15), 'ESP32': (0.15, 0.35, 0.85), 'Shifter': (0.1, 0.6, 0.55),
        'LD2410C': (0.85, 0.2, 0.6), 'INMP441': (0.55, 0.3, 0.85), 'BH1750': (0.95, 0.75, 0.1), 'Encoder': (0.2, 0.2, 0.25), 'SHT40': (0.0, 0.7, 0.9)}

def poly(fn):
    r = vtk.vtkSTLReader(); r.SetFileName(fn); r.Update()
    n = vtk.vtkPolyDataNormals(); n.SetInputData(r.GetOutput()); n.SetFeatureAngle(35); n.Update(); return n.GetOutput()

_KEEP=[]

def sect2d(xcut, names, bnames, s=8.0, yz=(-3, 123, -3, 193), edge=(20, 20, 20), crop=None):
    """True 2D section at x = xcut, seen from +x (front y=0 on the left). Returns image and P(x,y,z)->px."""
    import cadquery as cq
    y0, y1, z0, z1 = yz
    Wp, Hp = int((y1 - y0) * s), int((z1 - z0) * s)
    im = Image.new("RGB", (Wp, Hp), "white"); dd = ImageDraw.Draw(im)
    tp = lambda y, z: ((y - y0) * s, (z1 - z) * s)
    half = M.box(-10, xcut, -10, 200, -10, 250)
    pr = M.printed(); bt = M.bought()
    order = [(n, v) for n, v in pr.items()] + [(k.replace(' ', '_'), b) for k, b in bt.items()]
    for n, v in order:
        if not any(k in n for k in names + bnames): continue
        col = next((c for k, c in (PCOL | BCOL).items() if k in n), (0.5, 0.5, 0.5))
        if 'shell' in n: col = (0.22, 0.22, 0.24)
        fill = tuple(int(255 * c) for c in col)
        try: r = v.intersect(half)
        except Exception as e: print('skip', n, e); continue
        for f in r.Faces():
            bb = f.BoundingBox()
            if bb.xlen > 0.01 or abs(bb.xmin - xcut) > 0.02: continue
            vs, tr = f.tessellate(0.02)
            for t in tr:
                dd.polygon([tp(vs[i].y, vs[i].z) for i in t], fill=fill)
            for e in f.Edges():
                pts = [tp(p.y, p.z) for p in e.positions([k / 24 for k in range(25)])]
                dd.line(pts, fill=edge, width=2)
    if crop:
        cy0, cy1, cz0, cz1 = crop
        a, b = tp(cy0, cz1), tp(cy1, cz0)
        im = im.crop((int(a[0]), int(a[1]), int(b[0]), int(b[1])))
        return im, (lambda x, y, z: (tp(y, z)[0] - int(a[0]), tp(y, z)[1] - int(a[1])))
    return im, (lambda x, y, z: tp(y, z))
def section_files(tag, xcut, names, bnames):
    import cadquery as cq
    out = f'/tmp/sec_{tag}'; os.makedirs(out, exist_ok=True)
    for f in glob.glob(out + '/*.stl'): os.remove(f)
    half = M.box(-10, xcut, -10, 200, -10, 250)
    pr = M.printed(); bt = M.bought()
    for n, v in list(pr.items()) + [(k.replace(' ', '_'), b) for k, b in bt.items()]:
        if not any(k in n for k in names + bnames): continue
        try:
            r = v.intersect(half)
            if r.Volume() > 0.01: cq.exporters.export(cq.Workplane().add(r), f'{out}/{n}.stl', tolerance=0.05)
        except Exception as e: print('skip', n, e)
    return sorted(glob.glob(out + '/*.stl'))

def scene(include, exclude=(), bought=True, bfilter=None, files=None, opacity=None, clip=None, W=1700, H=1150, cam=None, edges=True):
    ren = vtk.vtkRenderer(); rw = vtk.vtkRenderWindow(); rw.SetOffScreenRendering(1); rw.AddRenderer(ren); rw.SetSize(W, H)
    ren.SetBackground(1, 1, 1)
    if files is None:
      files = [f for f in sorted(glob.glob(STL + "/*.stl")) if any(k in f for k in include) and not any(k in f for k in exclude)]
      if bought: files += [f for f in sorted(glob.glob(BOUGHT + "/*.stl")) if (bfilter is None or any(k in f for k in bfilter))]
    for f in files:
        n = os.path.basename(f)
        col = next((c for k, c in (PCOL | BCOL).items() if k in n), (0.5, 0.5, 0.5))
        pd = poly(f)
        m = vtk.vtkPolyDataMapper(); m.SetInputData(pd)
        if clip is not None:
            pl = vtk.vtkPlane(); pl.SetOrigin(*clip[0]); pl.SetNormal(*clip[1]); m.AddClippingPlane(pl)
        a = vtk.vtkActor(); a.SetMapper(m); p = a.GetProperty(); p.SetColor(*col); p.SetAmbient(0.35); p.SetDiffuse(0.7)
        if opacity and any(k in n for k in opacity): p.SetOpacity(opacity[next(k for k in opacity if k in n)])
        ren.AddActor(a)
        if edges:
            fe = vtk.vtkFeatureEdges(); fe.SetInputData(pd); fe.BoundaryEdgesOn(); fe.FeatureEdgesOn(); fe.SetFeatureAngle(40); fe.ManifoldEdgesOff(); fe.NonManifoldEdgesOff(); fe.ColoringOff()
            em = vtk.vtkPolyDataMapper(); em.SetInputConnection(fe.GetOutputPort())
            if clip is not None: em.AddClippingPlane(pl)
            ea = vtk.vtkActor(); ea.SetMapper(em); ea.GetProperty().SetColor(0.1, 0.1, 0.1); ea.GetProperty().LightingOff(); ren.AddActor(ea)
    c = ren.GetActiveCamera(); c.ParallelProjectionOn()
    fp, pos, up, zoom = cam
    c.SetFocalPoint(*fp); c.SetPosition(*pos); c.SetViewUp(*up); ren.ResetCamera(); c.Zoom(zoom)
    rw.Render(); _KEEP.append((rw, ren))
    w2i = vtk.vtkWindowToImageFilter(); w2i.SetInput(rw); w2i.SetInputBufferTypeToRGB(); w2i.ReadFrontBufferOff(); w2i.Update()
    img = vtk_to_numpy(w2i.GetOutput().GetPointData().GetScalars()).reshape(H, W, 3)[::-1].copy()
    co = vtk.vtkCoordinate(); co.SetCoordinateSystemToWorld()
    def P(x, y, z):
        co.SetValue(x, y, z); px, py = co.GetComputedDisplayValue(ren); return (px, H - py)
    return Image.fromarray(img), P

def callouts(sheet, d, img_xy, P, items, left_x, right_x, top=150, bottom=1250, fs=22):
    """items: (label, (x,y,z)). Labels go to the left or right column, sorted by height, no overlaps."""
    ox, oy = img_xy
    pts = [(lab, P(*xyz)) for lab, xyz in items]
    cx = np.mean([p[0] for _, p in pts])
    L = sorted([(l, p) for l, p in pts if p[0] < cx], key=lambda t: t[1][1])
    R = sorted([(l, p) for l, p in pts if p[0] >= cx], key=lambda t: t[1][1])
    for side, col_x, anchor in ((L, left_x, "rm"), (R, right_x, "lm")):
        y_prev = top - 60
        for lab, (px, py) in side:
            ty = max(py + oy, y_prev + 30 + 26 * len(lab.split(chr(10)))); ty = min(ty, bottom); y_prev = ty
            sx, sy = px + ox, py + oy
            d.line([sx, sy, col_x + (12 if anchor == "rm" else -12), ty], fill="black", width=2)
            d.ellipse([sx - 5, sy - 5, sx + 5, sy + 5], fill="black")
            lines = lab.split("\n")
            for k, ln in enumerate(lines):
                d.text((col_x, ty + (k - (len(lines) - 1) / 2) * (fs + 4)), ln, font=font(fs, k == 0), fill="black", anchor=anchor)

def page(title, sub):
    sh = Image.new("RGB", (2800, 1980), "white"); d = ImageDraw.Draw(sh)
    d.rectangle([20, 20, 2780, 1960], outline="black", width=4)
    d.text((50, 40), title, font=font(36, True), fill="black")
    d.text((50, 92), sub, font=font(24), fill=(60, 60, 60))
    d.text((2760, 1930), "Matrix clock v8 - assembly drawing - 2026-12-20 - concept, measure real parts first", font=font(20), fill="black", anchor="rb")
    return sh, d

def crop_white(im, pad=10):
    a = np.asarray(im); ys, xs = np.where(a.min(axis=2) < 250)
    return im.crop((max(0, xs.min() - pad), max(0, ys.min() - pad), min(im.width, xs.max() + pad), min(im.height, ys.max() + pad))), (max(0, xs.min() - pad), max(0, ys.min() - pad))

def place(sh, im, P, box_xy, box_wh):
    c, (cx0, cy0) = crop_white(im)
    sc = min(box_wh[0] / c.width, box_wh[1] / c.height)
    c = c.resize((int(c.width * sc), int(c.height * sc)), Image.LANCZOS)
    X0 = box_xy[0] + (box_wh[0] - c.width) // 2; Y0 = box_xy[1] + (box_wh[1] - c.height) // 2
    sh.paste(c, (X0, Y0))
    return (lambda x, y, z: ((P(x, y, z)[0] - cx0) * sc + X0, (P(x, y, z)[1] - cy0) * sc + Y0)), c, X0, Y0

pages = []
B, Hh, W = M.Y_BP_END, M.H, M.W
# ---- page 2: from the back, covers off ----
sh, d = page("2  WHERE EVERYTHING MOUNTS - seen from the back, back covers removed",
             "Seen from behind, so the clock's LEFT end is on the RIGHT here. Shell grey, backplates dark, bought parts in colour. 230 V only at the PSU (right end) and the inlet.")
im, P = scene(["shell", "front", "backplate", "knob", "light"], cam=((246, 60, 95), (246, 3000, 95), (0, 0, 1), 1.9), W=2400, H=1200)
P2, c, X0, Y0 = place(sh, im, P, (620, 300), (1560, 1500))
items = [("ESP32-S3-Zero on 2 rails,\nend lip + corner hooks, USB-C faces left,\nlong edges free for wires", (241, B + 4, 129)),
         ("Adafruit Pixel Shifter (25.5x15)\nfoam tape inside a 2 mm fence,\nnext to the ESP32", (275, B + 11, 128)),
         ("LD2410C radar\nin the white strip, in front of\nbackplate 2 (hidden here)", (246, 8, 176)),
         ("INMP441 mic\nglued in ring under top pinholes", (220, 60, 183)),
         ("BH1750 light sensor\nglued under the top window plug", (300, 60, 183)),
         ("Encoder L (pages)\nnut on top wall, cap on top", (60, 60, 175)),
         ("Encoder R (brightness)\nnut on top wall, cap on top", (432, 60, 175)),
         ("SHT40-M\nslides into the sealed vent pocket\nin the left end wall", (6, 90, 28)),
         ("Piezo buzzer (12.5 mm)\nslides between rails, sound holes\nin the left end wall", (8, 60, 150)),
         ("LRS-50-5 PSU, open, on 2.5 mm pads\nbetween end rails, 2 cable ties", (381, 69, 20)),
         ("IEC inlet (fuse + switch) in the BACK\nwall, 2x M3x12 + nuts through its flange", (463, 110, 24)),
         ("Backplate screws\n2 per plate, M3x16 into nut\non the plate's front face", (136, B + 10, 181))]
callouts(sh, d, (0, 0), P2, items, X0 - 40, X0 + c.width + 40, top=200, bottom=1880)
pages.append(sh)
# ---- page 3: section through the middle ----
sh, d = page("3  SECTION THROUGH THE MIDDLE (cut at x = 246, front on the left)",
             "Layer stack from the front: 0.8 mm white skin, 10 mm grid, LED panel, 3 mm backplate = one display unit, pushed in from the FRONT and locked from the back.")
im, P = sect2d(246.0, ["shell_middle", "front_middle", "backplate_2", "backcover_middle"], ["LED_panel_2", "LD2410C", "ESP32", "Shifter", "INMP441", "BH1750"])
P3, c, X0, Y0 = place(sh, im, P, (900, 170), (1000, 1720))
items = [("White front skin 0.8 mm\nsmooth outside, print face down", (246, 1.4, 90)),
         ("Grid 10 mm deep\none square cell per LED", (246, 7, 60)),
         ("LED panel (flexible)", (246, 12.8, 120)),
         ("Backplate 3 mm", (246, 15.3, 30)),
         ("LD2410C radar\nbehind the white strip", (246, 2.8, 176)),
         ("Backplate screw block\nM3x16 from the back", (246, 21, 181)),
         ("Bottom rib keeps the\nbackplate from moving back", (246, 18, 6)),
         ("ESP32 + shifter on the\nback of backplate 2", (246, B + 2, 129)),
         ("Mic pinholes / light window\nin the 3 mm top wall", (246, 60, 188.5)),
         ("Back cover 3 mm\n4 screws into inserts", (246, 121.5, 100))]
callouts(sh, d, (0, 0), P3, items, X0 - 40, X0 + c.width + 40, top=230, bottom=1850)
pages.append(sh)
# ---- page 4: top view + end details ----
sh, d = page("4  TOP VIEW AND THE TWO ENDS", "Top: knob, mic and light positions. Left: temperature/humidity pocket. Right: open PSU and the inlet panel (230 V).")
im, P = scene(["shell", "knob", "light"], bought=False, cam=((246, 60, 95), (246, 60, 3000), (0, 1, 0), 1.9), W=2400, H=900)
PT0, c, X0, Y0 = place(sh, im, P, (300, 300), (2200, 520))
PT = lambda x, y, z: (PT0(x, y, z)[0] - X0, PT0(x, y, z)[1] - Y0)
def dimh(a, b, yy, txt):
    pa, pb = PT(*a), PT(*b); y = Y0 + yy
    d.line([X0 + pa[0], y, X0 + pb[0], y], fill="black", width=2)
    for p in (pa, pb): d.line([X0 + p[0], Y0 + p[1], X0 + p[0], y + 8], fill=(120, 120, 120), width=1)
    d.text(((2 * X0 + pa[0] + pb[0]) / 2, y - 6), txt, font=font(22), fill="black", anchor="mb")
dimh((0, 60, Hh), (60, 60, Hh), -20, "60")
dimh((0, 60, Hh), (220, 60, Hh), -60, "220 mic")
dimh((0, 60, Hh), (300, 60, Hh), -100, "300 light")
dimh((W - 60, 60, Hh), (W, 60, Hh), -20, "60")
d.text((X0, Y0 + c.height + 20), "Top view, front edge at the bottom. All features on the centre line, 60 mm from the front.", font=font(22), fill="black")
im, P = scene(["shell_left"], bought=True, bfilter=["SHT40"], clip=((0, 0, 30), (0, 0, -1)), cam=((60, 60, 30), (60, 60, 3000), (0, 1, 0), 1.6), W=1200, H=1000)
_, c, _, _ = place(sh, im, P, (120, 920), (1000, 680))
d.text((120, 860), "LEFT END, cut at z = 30 (from above)", font=font(26, True), fill="black")
d.text((120, 1615), "SHT40-M slides into a pocket sealed from the warm inside,\nwires already soldered: they run in a slot open to the back.\n5 slots to room air in the end wall. Back cover closes it.\nSeal the wire slot with a dab of hot glue.", font=font(22), fill="black")
im, P = scene(["shell_right"], bought=True, bfilter=["PSU", "IEC"], clip=((0, 0, 38), (0, 0, -1)), cam=((410, 60, 30), (410, 60, 3000), (0, 1, 0), 1.6), W=1200, H=1000)
_, c, _, _ = place(sh, im, P, (1300, 920), (1300, 680))
d.text((1300, 860), "RIGHT END, PSU area cut at z = 38 (from above)", font=font(26, True), fill="black")
d.text((1300, 1615), "LRS-50-5 open (v7): 4 pads (air underneath), end rails, 2 cable ties through\nthe anchors beside it. Floor slots under it, back-cover slots above.\nIEC inlet in a 3 mm panel of the right shell at the back, 2x M3x12 + nuts\nthrough its flange. OPTIONAL red cover (11) clips over the 230 V terminals.\nASSUMPTION: terminal end of the PSU faces the inlet; measure first.", font=font(22), fill="black")
pages.append(sh)
# ---- page 5: display unit mounting detail ----
sh, d = page("5  DISPLAY UNIT: IN FROM THE FRONT, LOCKED FROM THE BACK",
             "White front + LED panel + backplate are screwed into one unit. It slides in through the open front until the backplate touches the shell blocks, then 4 screws lock it. No screws visible from the front.")
sx = M.bp_screw_x(1)[0]
im, P = sect2d(sx, ["shell_middle", "front_middle", "backplate_2"], ["LED_panel_2"], s=22, crop=(-2, 34, 148, 192))
PD, c, X0, Y0 = place(sh, im, P, (420, 230), (800, 900))
items = [("Shell top wall", (sx, 30, 188.5)), ("Screw block on the shell\nM3x16 from the back (top lock)", (sx, 22, 178)),
         ("M3 nut, glued into the\nbackplate's front face", (sx, 14.5, 178)),
         ("White strip (radar zone)", (sx, 5, 176)), ("Backplate 3 mm", (sx, 15.3, 155)), ("LED panel", (sx, 12.8, 160)), ("Grid + skin", (sx, 6, 165)),
         ("Open front, no lip:\nunit goes in here", (sx, 0.5, 186))]
callouts(sh, d, (0, 0), PD, items, X0 - 30, X0 + c.width + 30, top=250, bottom=1100, fs=20)
ux = M.unit_screw_x(1)[0]
im, P = sect2d(ux, ["front_middle", "backplate_2"], ["LED_panel_2"], s=22, crop=(-2, 34, 158, 192))
PD2, c2, X2, Y2 = place(sh, im, P, (420, 1130), (800, 380))
callouts(sh, d, (0, 0), PD2, [("Boss + M3 insert in the white front", (ux, 7, 176)), ("M3x8 from the back:\nbackplate to front", (ux, 15.3, 176))], X2 - 30, X2 + c2.width + 30, top=1150, bottom=1500, fs=20)
fx = M.foot_x(1)[0]
im, P = sect2d(fx, ["shell_middle", "front_middle", "backplate_2"], ["LED_panel_2"], s=22, crop=(-2, 34, -2, 24))
PD3, c3, X3, Y3 = place(sh, im, P, (420, 1540), (800, 360))
callouts(sh, d, (0, 0), PD3, [("Foot on the backplate,\nM3 insert from below", (fx, 22, 10)), ("M3x10 from UNDER the shell\n(bottom lock)", (fx, 22, 1.5)), ("Shell bottom wall", (fx, 40, 1.5))], X3 - 30, X3 + c3.width + 30, top=1540, bottom=1880, fs=20)
d.text((1900, 300), "Order", font=font(28, True), fill="black")
steps = ["1  Glue the shells 1-2-3 together (CA on the ribs).", "2  Inserts: 2 in the top strip of each white front,", "    2 in the feet of each backplate. Nuts into the", "    hex pockets at the top of each backplate.",
         "3  Radar into the middle front. LED panel behind", "    the front, backplate on top: 2x M3x8 = one unit.", "4  Push the unit in from the FRONT until the", "    backplate touches the shell blocks.",
         "5  Top: 2x M3x16 from the back. Bottom: 2x M3x10", "    from under the shell. Snug, don't crush the panel.", "",
         "To take a panel out:", "Back cover off, unplug the panel, remove the 4 screws,", "push the unit out through the front.", "",
         "Checked in CAD: nothing in any shell touches a unit", "on its way in or out."]
for k, t in enumerate(steps): d.text((1900, 360 + k * 38), t, font=font(23, t.startswith("To take")), fill="black")
pages.append(sh)
# ---- page 6: bottom and cooling ----
sh, d = page("6  BOTTOM AND COOLING", "Cool air comes in through the bottom slots, passes the open backplate frames and the LED panels, and leaves through the slots high in the back covers.")
im, P = scene(["shell", "backcover"], bought=False, cam=((246, 60, 95), (246, 60, -3000), (0, 1, 0), 1.9), W=2400, H=900)
PB0, c, X0, Y0 = place(sh, im, P, (300, 230), (2200, 560))
d.text((X0, Y0 - 40), "BOTTOM VIEW (seen from below: the PSU end, right end from the front, is on the LEFT here)", font=font(24, True), fill="black")
d.text((X0, Y0 + c.height + 20), "6 holes for the M3x10 that lock the display units (2 per unit). Stick on 4 self-adhesive feet, at least 3 mm high, near the corners, off the slots and screw heads.\nSlots run under the PSU too.", font=font(22), fill="black")
im, P = scene(["backplate"], bought=True, bfilter=["LED_panel", "ESP32", "Shifter"], cam=((246, 60, 95), (246, 3000, 95), (0, 0, 1), 1.9), W=2400, H=900)
PF, c, X0, Y0 = place(sh, im, P, (300, 1000), (2200, 700))
d.text((X0, Y0 - 40), "BACKPLATES ARE OPEN FRAMES (seen from the back): about 60 % of each LED panel's back is open to the air", font=font(24, True), fill="black")
d.text((X0, Y0 + c.height + 20), "Frame 10 mm round the edge, one vertical and one horizontal bar keep the panel flat against the grid. Plate 2 has a wider bar for the ESP32-S3-Zero and the Pixel Shifter.", font=font(22), fill="black")
pages.append(sh)
for k, p in enumerate(pages): p.save(f"/tmp/page{k+2}.png")
print("pages", len(pages))
