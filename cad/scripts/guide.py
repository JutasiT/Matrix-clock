"""Picture-first, step-by-step assembly guide (IKEA/LEGO style) rendered from the v8 model."""
import vtk, numpy as np, os, glob, math
from PIL import Image, ImageDraw, ImageFont, ImageFilter
from vtk.util.numpy_support import vtk_to_numpy
import model as M
STL = "/mnt/project-files/cad/v8/stl"; BOUGHT = "/tmp/bought"; OUT = "/mnt/project-files/cad/v8/guide"
os.makedirs(OUT, exist_ok=True)
F = "/usr/share/fonts/truetype/dejavu/"
font = lambda s, b=False: ImageFont.truetype(F + ("DejaVuSans-Bold.ttf" if b else "DejaVuSans.ttf"), s)
PW, PH = 2480, 1754          # A4 landscape at 150 dpi
ACC = (233, 120, 30)         # orange accent (the knob colour)
_KEEP = []

def path(n):
    for d in (STL, BOUGHT):
        f = f"{d}/{n}.stl"
        if os.path.exists(f): return f
    raise FileNotFoundError(n)

def poly(fn):
    r = vtk.vtkSTLReader(); r.SetFileName(fn); r.Update()
    n = vtk.vtkPolyDataNormals(); n.SetInputData(r.GetOutput()); n.SetFeatureAngle(35); n.Update(); return n.GetOutput()
_PC = {}
def cpoly(n):
    if n not in _PC: _PC[n] = poly(path(n))
    return _PC[n]

def centre(n):
    b = cpoly(n).GetBounds(); return ((b[0] + b[1]) / 2, (b[2] + b[3]) / 2, (b[4] + b[5]) / 2)

def render(new, old=(), off=None, view=(0.55, 1.0, 0.65), fp=None, W=1900, H=1250, scale=None, ghost=(), hl_col=(1, 1, 1)):
    """new: parts added in this step (white, bold lines); old: already fitted (light grey, thin lines)."""
    off = off or {}
    ren = vtk.vtkRenderer(); rw = vtk.vtkRenderWindow(); rw.SetOffScreenRendering(1); rw.AddRenderer(ren); rw.SetSize(W, H)
    ren.SetBackground(1, 1, 1)
    allb = []
    for group, fill, ecol, ew in ((old, (0.90, 0.90, 0.90), (0.55, 0.55, 0.55), 1.0), (new, hl_col, (0, 0, 0), 2.2), (ghost, (1, 1, 1), (0.6, 0.6, 0.6), 1.0)):
        for n in group:
            pd = cpoly(n); d = off.get(n, (0, 0, 0))
            m = vtk.vtkPolyDataMapper(); m.SetInputData(pd)
            a = vtk.vtkActor(); a.SetMapper(m); a.SetPosition(*d)
            p = a.GetProperty(); p.SetColor(*fill); p.SetAmbient(0.55); p.SetDiffuse(0.5); p.SetSpecular(0)
            if group is ghost: p.SetOpacity(0.25)
            ren.AddActor(a)
            fe = vtk.vtkFeatureEdges(); fe.SetInputData(pd); fe.BoundaryEdgesOn(); fe.FeatureEdgesOn(); fe.SetFeatureAngle(35)
            fe.ManifoldEdgesOff(); fe.NonManifoldEdgesOff(); fe.ColoringOff()
            em = vtk.vtkPolyDataMapper(); em.SetInputConnection(fe.GetOutputPort())
            em.SetResolveCoincidentTopologyToPolygonOffset()
            ea = vtk.vtkActor(); ea.SetMapper(em); ea.SetPosition(*d)
            ea.GetProperty().SetColor(*ecol); ea.GetProperty().SetLineWidth(ew); ea.GetProperty().LightingOff()
            ren.AddActor(ea)
            b = pd.GetBounds(); allb.append((b[0] + d[0], b[1] + d[0], b[2] + d[1], b[3] + d[1], b[4] + d[2], b[5] + d[2]))
    bb = [min(b[0] for b in allb), max(b[1] for b in allb), min(b[2] for b in allb), max(b[3] for b in allb), min(b[4] for b in allb), max(b[5] for b in allb)]
    c = ren.GetActiveCamera(); c.ParallelProjectionOn()
    f = fp or ((bb[0] + bb[1]) / 2, (bb[2] + bb[3]) / 2, (bb[4] + bb[5]) / 2)
    v = np.array(view, float); v /= np.linalg.norm(v)
    c.SetFocalPoint(*f); c.SetPosition(*(np.array(f) + v * 2000)); c.SetViewUp(0, 0, 1)
    ren.ResetCamera(); c.SetFocalPoint(*f); c.SetPosition(*(np.array(f) + v * 2000))
    if scale: c.SetParallelScale(scale)
    ren.ResetCameraClippingRange()
    rw.Render(); _KEEP.append((rw, ren))
    w2i = vtk.vtkWindowToImageFilter(); w2i.SetInput(rw); w2i.SetInputBufferTypeToRGB(); w2i.ReadFrontBufferOff(); w2i.Update()
    img = vtk_to_numpy(w2i.GetOutput().GetPointData().GetScalars()).reshape(H, W, 3)[::-1].copy()
    co = vtk.vtkCoordinate(); co.SetCoordinateSystemToWorld()
    def P(x, y, z):
        co.SetValue(x, y, z); px, py = co.GetComputedDisplayValue(ren); return (px, H - py)
    return Image.fromarray(img), P

def crop(im, pad=20):
    a = np.asarray(im); ys, xs = np.where(a.min(axis=2) < 248)
    x0, y0 = max(0, xs.min() - pad), max(0, ys.min() - pad)
    return im.crop((x0, y0, min(im.width, xs.max() + pad), min(im.height, ys.max() + pad))), (x0, y0)

def place(sh, im, P, box):
    (bx, by, bw, bh) = box
    c, (cx0, cy0) = crop(im)
    sc = min(bw / c.width, bh / c.height, 1.6)
    c = c.resize((max(1, int(c.width * sc)), max(1, int(c.height * sc))), Image.LANCZOS)
    X0 = bx + (bw - c.width) // 2; Y0 = by + (bh - c.height) // 2
    sh.paste(c, (X0, Y0))
    return lambda x, y, z: ((P(x, y, z)[0] - cx0) * sc + X0, (P(x, y, z)[1] - cy0) * sc + Y0)

def arrow(d, a, b, col=(0, 0, 0), w=5, head=26, dash=False):
    ax, ay = a; bx, by = b; L = math.hypot(bx - ax, by - ay)
    if L < 1: return
    ux, uy = (bx - ax) / L, (by - ay) / L
    ex, ey = bx - ux * head * 0.8, by - uy * head * 0.8
    if dash:
        n = int(L // 24)
        for k in range(n):
            t0, t1 = k * 24 / L, min((k * 24 + 14) / L, (L - head) / L)
            if t0 < t1: d.line([ax + (bx - ax) * t0, ay + (by - ay) * t0, ax + (bx - ax) * t1, ay + (by - ay) * t1], fill=col, width=w)
    else:
        d.line([ax, ay, ex, ey], fill=col, width=w)
    px, py = -uy, ux
    d.polygon([(bx, by), (bx - ux * head + px * head * 0.45, by - uy * head + py * head * 0.45), (bx - ux * head - px * head * 0.45, by - uy * head - py * head * 0.45)], fill=col)

def move_arrows(d, Q, parts, off, frac=(0.85, 0.15)):
    """Arrow from the shifted part towards its place."""
    for n in parts:
        if n not in off: continue
        c = centre(n); o = off[n]
        s = Q(c[0] + o[0] * frac[0], c[1] + o[1] * frac[0], c[2] + o[2] * frac[0])
        e = Q(c[0] + o[0] * frac[1], c[1] + o[1] * frac[1], c[2] + o[2] * frac[1])
        arrow(d, s, e, col=ACC, w=6, head=30, dash=True)

# ---------------- hardware glyphs for the parts box ----------------
def g_screw(d, x, y, L, label):
    s = 3.2                              # px per mm
    d.rectangle([x, y - 8, x + 14, y + 8], outline="black", width=3)            # socket head
    d.line([x + 4, y, x + 10, y], fill="black", width=3)
    d.rectangle([x + 14, y - 5, x + 14 + L * s, y + 5], outline="black", width=3)
    for k in range(int(L * s / 7)):
        xx = x + 18 + k * 7; d.line([xx, y - 5, xx + 4, y + 5], fill="black", width=1)
    d.text((x + 24 + L * s, y), label, font=font(30, True), fill="black", anchor="lm")
def g_nut(d, x, y, label):
    pts = [(x + 14 + 14 * math.cos(math.radians(60 * k + 30)), y + 14 * math.sin(math.radians(60 * k + 30))) for k in range(6)]
    d.polygon(pts, outline="black", width=3); d.ellipse([x + 8, y - 6, x + 20, y + 6], outline="black", width=3)
    d.text((x + 40, y), label, font=font(30, True), fill="black", anchor="lm")
def g_insert(d, x, y, label):
    d.rectangle([x, y - 9, x + 24, y + 9], outline="black", width=3)
    for k in range(5): d.line([x + 3 + k * 5, y - 9, x + 6 + k * 5, y + 9], fill="black", width=1)
    d.text((x + 40, y), label, font=font(30, True), fill="black", anchor="lm")
def g_glue(d, x, y, label):
    d.rounded_rectangle([x, y - 12, x + 40, y + 12], 6, outline="black", width=3); d.polygon([(x + 40, y - 6), (x + 58, y), (x + 40, y + 6)], outline="black", width=3)
    d.ellipse([x + 62, y + 4, x + 70, y + 14], fill="black")
    d.text((x + 84, y), label, font=font(30, True), fill="black", anchor="lm")
def g_text(d, x, y, label):
    d.text((x, y), label, font=font(30, True), fill="black", anchor="lm")
def g_tool(d, x, y, label):   # soldering iron
    d.line([x, y + 8, x + 40, y - 4], fill="black", width=8); d.line([x + 40, y - 4, x + 62, y - 10], fill="black", width=3)
    d.text((x + 80, y), label, font=font(30, True), fill="black", anchor="lm")
def g_foot(d, x, y, label):
    d.ellipse([x, y - 12, x + 24, y + 12], outline="black", width=3); d.ellipse([x + 7, y - 5, x + 17, y + 5], fill=(200, 200, 200))
    d.text((x + 40, y), label, font=font(30, True), fill="black", anchor="lm")

def thumb(n, size=150):
    im, _ = render([n], W=500, H=420, view=(0.6, 1.0, 0.7))
    c, _ = crop(im, 6); c.thumbnail((size, size), Image.LANCZOS); return c

def parts_box(sh, d, items, x=60, y=150):
    """items: list of ('part', stl_name, qty) or ('hw', glyph_fn, args)"""
    rows = []
    for it in items:
        rows.append(it)
    h = 40 + sum(185 if r[0] == 'part' else 62 for r in rows)
    w = 470
    d.rounded_rectangle([x, y, x + w, y + h], 24, outline="black", width=4, fill=(250, 250, 250))
    yy = y + 30
    for r in rows:
        if r[0] == 'part':
            t = thumb(r[1]); sh.paste(t, (x + 30 + (150 - t.width) // 2, yy + (150 - t.height) // 2))
            d.text((x + 210, yy + 75), f"{r[2]}x", font=font(44, True), fill="black", anchor="lm")
            if len(r) > 3: d.text((x + 290, yy + 75), r[3], font=font(24), fill=(70, 70, 70), anchor="lm")
            yy += 185
        else:
            r[1](d, x + 30, yy + 25, *r[2]); yy += 62
    return y + h

def page(num, total):
    sh = Image.new("RGB", (PW, PH), "white"); d = ImageDraw.Draw(sh)
    if num is not None:
        d.text((60, 40), str(num), font=font(110, True), fill="black")
        d.text((PW - 60, PH - 40), f"Matrix clock v8 · {num}/{total}", font=font(24), fill=(90, 90, 90), anchor="rb")
    return sh, d

def warn(d, x, y, s=90, text=None):
    d.polygon([(x, y + s), (x + s / 2, y), (x + s, y + s)], fill=(255, 214, 0), outline="black")
    d.line([(x, y + s), (x + s / 2, y), (x + s, y + s), (x, y + s)], fill="black", width=5)
    # lightning bolt
    bx, by = x + s / 2, y + s * 0.3
    d.polygon([(bx + 2, by), (bx - 12, by + s * 0.33), (bx - 1, by + s * 0.33), (bx - 6, by + s * 0.62), (bx + 12, by + s * 0.24), (bx + 1, by + s * 0.24)], fill="black")
    if text: d.text((x + s + 24, y + s / 2), text, font=font(34, True), fill="black", anchor="lm")

def no_sign(d, x, y, s=90):
    d.ellipse([x, y, x + s, y + s], outline=(200, 0, 0), width=10); d.line([x + s * 0.2, y + s * 0.2, x + s * 0.8, y + s * 0.8], fill=(200, 0, 0), width=10)

def ok_tick(d, x, y, s=70):
    d.line([x, y + s * 0.55, x + s * 0.35, y + s * 0.9, x + s, y + s * 0.1], fill=(0, 150, 60), width=12)

# ---------------- names ----------------
SH = ["P01_shell_left", "P02_shell_middle", "P03_shell_right"]
FR = ["P04_front_left", "P05_front_middle", "P06_front_right"]
BP = ["P07_backplate_1", "P07_backplate_2", "P07_backplate_3"]
BC = ["P08_backcover_left", "P09_backcover_middle", "P10_backcover_right"]
LED = ["LED_panel_1", "LED_panel_2", "LED_panel_3"]
KN = ["P13_knob_left", "P13_knob_right"]
ENC = [os.path.basename(f)[:-4] for f in sorted(glob.glob(BOUGHT + "/Encoder*.stl"))]
BACK = (0.45, 1.0, 0.55); BACKL = (-0.45, 1.0, 0.55); FRONT = (0.5, -1.0, 0.45)
STEPS = []
def step(fn): STEPS.append(fn); return fn

# 1 inserts
@step
def s_inserts(sh, d, n, t):
    pts = []
    for i in range(3):
        for cx, top, bottom in M.cover_screws(i):
            if top: pts.append((cx, M.D, M.H - M.PL - 5))
            if bottom: pts.append((cx, M.D, M.PL + 5))
    im, P = render([], SH, view=BACK)
    Q = place(sh, im, P, (600, 150, 1820, 1450))
    for p in pts:
        a = Q(*p); d.ellipse([a[0] - 13, a[1] - 13, a[0] + 13, a[1] + 13], outline=ACC, width=6)
    parts_box(sh, d, [('hw', g_insert, (f"{len(pts)}x",)), ('hw', g_tool, ("230 °C",))])

def s_shell(sh, d, n, t):
    off = {SH[0]: (-60, 0, 0), SH[2]: (60, 0, 0)}
    im, P = render(SH, view=BACK, off=off)
    Q = place(sh, im, P, (600, 150, 1820, 1450))
    move_arrows(d, Q, SH, off, (1.0, 0.2))
    parts_box(sh, d, [('part', SH[0], 1, "1"), ('part', SH[1], 1, "2"), ('part', SH[2], 1, "3"),
                      ('hw', g_glue, ("CA on the joint ribs",))])

def s_front(sh, d, n, t):
    off = {FR[0]: (-50, 0, 0), FR[2]: (50, 0, 0)}
    im, P = render(FR, view=BACK, off=off)
    Q = place(sh, im, P, (600, 150, 1820, 1450))
    move_arrows(d, Q, FR, off, (1.0, 0.2))
    parts_box(sh, d, [('part', FR[0], 1, "4"), ('part', FR[1], 1, "5"), ('part', FR[2], 1, "6"), ('hw', g_glue, ("CA",))])

def s_radar(sh, d, n, t):
    off = {"LD2410C": (0, 45, 0)}
    im, P = render(["LD2410C"], [FR[1]], view=(0.35, 1.0, 0.5), off=off, fp=(M.RADAR_X, 10, M.RADAR_Z), scale=45)
    Q = place(sh, im, P, (600, 150, 1820, 1450))
    move_arrows(d, Q, ["LD2410C"], off, (0.9, 0.1))
    parts_box(sh, d, [('part', "LD2410C", 1, "radar")])
    d.text((640, 1580), "antenna side to the front · pins down · click", font=font(34), fill="black")

def s_front_in(sh, d, n, t):
    off = {f: (0, 170, 0) for f in FR + ["LD2410C"]}
    im, P = render(FR + ["LD2410C"], SH, view=BACK, off=off)
    Q = place(sh, im, P, (600, 150, 1820, 1450))
    move_arrows(d, Q, FR[1:2], off, (0.9, 0.1))

def s_leds(sh, d, n, t):
    off = {p: (0, 110, 0) for p in LED}
    im, P = render(LED, SH + FR, view=BACK, off=off)
    Q = place(sh, im, P, (600, 150, 1820, 1450))
    move_arrows(d, Q, LED, off, (0.9, 0.15))
    parts_box(sh, d, [('part', LED[0], 3, "16x16 LED"), ('hw', g_text, ("DIN ⟶ left, seen from the back",))])

def s_backplates(sh, d, n, t):
    off = {p: (0, 110, 0) for p in BP}
    im, P = render(BP, SH + FR + LED, view=BACK, off=off)
    Q = place(sh, im, P, (600, 150, 1820, 1450))
    move_arrows(d, Q, BP, off, (0.9, 0.15))
    for i in range(3):
        for sx in M.bp_screw_x(i):
            a = Q(sx, M.Y_BP_END + 60, M.BP_SCREW_Z); b = Q(sx, M.Y_BP_END + 12, M.BP_SCREW_Z)
            arrow(d, a, b, w=4, head=20)
    parts_box(sh, d, [('part', BP[0], 3, "7"), ('hw', g_nut, ("6x M3 (glue in)",)), ('hw', g_screw, (16, "6x M3x16"))])

@step
def s_electronics(sh, d, n, t):
    new = ["ESP32-S3-Zero", "Shifter_board"]
    off = {"ESP32-S3-Zero": (0, 40, 0), "Shifter_board": (0, 40, 0)}
    im, P = render(new, [BP[1]], view=BACK, off=off, fp=(258, 20, 129), scale=55)
    Q = place(sh, im, P, (600, 150, 1820, 1450))
    move_arrows(d, Q, new, off, (0.9, 0.1))
    parts_box(sh, d, [('part', "ESP32-S3-Zero", 1, "USB-C ⟵"), ('part', "Shifter_board", 1, "optional"), ('hw', g_text, ("foam tape",))])

@step
def s_top(sh, d, n, t):
    new = ENC + ["INMP441", "BH1750", "P12_light_window"]
    off = {e: (0, 0, -45) for e in ENC}; off.update({"INMP441": (0, 0, -35), "BH1750": (0, 0, -35), "P12_light_window": (0, 0, -20)})
    im, P = render(new, SH, view=(0.35, 1.0, -0.55), off=off)
    Q = place(sh, im, P, (600, 150, 1820, 1450))
    move_arrows(d, Q, new, off, (0.95, 0.1))
    parts_box(sh, d, [('part', ENC[0], 2, "nut on top"), ('part', "INMP441", 1, "port up"), ('part', "BH1750", 1, "glue"),
                      ('part', "P12_light_window", 1, "12")])
    d.text((640, 1590), "seen from inside, below", font=font(30), fill=(80, 80, 80))

@step
def s_sht(sh, d, n, t):
    new = ["SHT40-M", "Buzzer_SFN-1207"]
    off = {"SHT40-M": (0, 50, 0), "Buzzer_SFN-1207": (0, 50, 0)}
    im, P = render(new, [SH[0]], view=BACK, off=off, fp=(14, 80, 90), scale=95)
    Q = place(sh, im, P, (600, 150, 1820, 1450))
    move_arrows(d, Q, new, off, (0.9, 0.1))
    parts_box(sh, d, [('part', "SHT40-M", 1, "temp/hum"), ('part', "Buzzer_SFN-1207", 1, "buzzer"), ('hw', g_glue, ("solder wires first, then slide in · hot glue",))])

@step
def s_mains(sh, d, n, t):
    new = ["PSU_LRS-50-5", "IEC_inlet"]
    off = {"PSU_LRS-50-5": (0, 0, 70), "IEC_inlet": (0, 70, 0)}
    im, P = render(new, [SH[2]], view=BACK, off=off, fp=(410, 70, 30), scale=95)
    Q = place(sh, im, P, (600, 150, 1820, 1450))
    move_arrows(d, Q, new, off, (0.9, 0.1))
    for hx in (M.IEC_XC - M.IEC_SCREW / 2, M.IEC_XC + M.IEC_SCREW / 2):
        arrow(d, Q(hx, M.D + 55, M.IEC_Z), Q(hx, M.D + 8, M.IEC_Z), w=4, head=20)
    for tx in M.TIE_X:
        pa = Q(tx, M.PSU_Y0 - 4, 70); pb = Q(tx, M.PSU_Y0 + M.PSU[1] + 4, 70)
        d.line([pa, pb], fill=ACC, width=5)
    parts_box(sh, d, [('part', "PSU_LRS-50-5", 1, "LRS-50-5"), ('part', "IEC_inlet", 1, "AC-01"),
                      ('hw', g_screw, (12, "2x M3x12")), ('hw', g_nut, ("2x M3",)), ('hw', g_text, ("2x cable tie",))])
    warn(d, 640, 1540, 90, "230 V: unplugged!")

def wiring_page(sh, d, mains):
    # simple picture-wiring with blocks; pin-level details are in schematic MC-EL-001 rev H
    def blk(x, y, w, h, t, sub="", fill=(255, 255, 255)):
        d.rounded_rectangle([x, y, x + w, y + h], 16, outline="black", width=4, fill=fill)
        d.text((x + w / 2, y + h / 2 - (14 if sub else 0)), t, font=font(34, True), fill="black", anchor="mm")
        if sub: d.text((x + w / 2, y + h / 2 + 26), sub, font=font(24), fill=(60, 60, 60), anchor="mm")
    def wire(pts, col, w=8, lab=None):
        d.line(pts, fill=col, width=w, joint="curve")
        if lab: d.text((pts[0][0] + 12, pts[0][1] - 30), lab, font=font(26, True), fill=col)
    if mains:
        d.rounded_rectangle([560, 170, 2400, 1530], 30, outline=(200, 0, 0), width=8)
        warn(d, 600, 200, 110); d.text((740, 255), "230 V: UNPLUGGED while wiring. Insulated 4.8 mm receptacles. Earth (PE) connected.", font=font(34, True), fill="black", anchor="lm")
        blk(700, 520, 520, 520, "AC-01 inlet", "C14 · switch · fuse T1A")
        blk(1700, 520, 560, 520, "LRS-50-5", "L · N · FG (earth)")
        BR, BL, GY = (139, 69, 19), (30, 80, 200), (60, 160, 60)
        wire([(1220, 640), (1700, 640)], BR, lab="L  (brown)")
        wire([(1220, 780), (1700, 780)], BL, lab="N  (blue)")
        wire([(1220, 920), (1700, 920)], GY, lab="PE  (green-yellow)")
        for k in range(10): d.line([1220 + k * 48, 932, 1244 + k * 48, 932], fill=(230, 200, 0), width=8)
        d.text((700, 1120), "Switch and fuse are inside the inlet: wire L and N from the inlet's switched terminals.", font=font(30), fill="black")
        d.text((700, 1170), "Check every crimp. Optional: clip the red cover (11) over the terminals.", font=font(30), fill="black")
        d.text((700, 1230), "Pin details: schematic MC-EL-001 rev H, sheet 1.", font=font(26), fill=(80, 80, 80))
    else:
        R, K, Y = (210, 30, 30), (20, 20, 20), (230, 150, 0)
        blk(560, 300, 360, 260, "LRS-50-5", "+V   −V")
        blk(1060, 300, 220, 260, "F2", "5 V fuse")
        blk(1400, 300, 220, 260, "C1", "1000 µF")
        for k, x in enumerate((1760, 1980, 2200)): blk(x - 90, 260, 180, 340, f"P{k+1}", "panel")
        wire([(920, 380), (1060, 380)], R, lab="+5 V"); wire([(1280, 380), (1400, 380)], R); wire([(1620, 380), (1670, 380)], R)
        wire([(1620, 380), (1640, 380), (1640, 220), (2200, 220), (2200, 260)], R); wire([(1980, 220), (1980, 260)], R)
        wire([(920, 500), (1400, 500)], K, lab="0 V"); wire([(1620, 500), (1670, 500)], K)
        wire([(1640, 500), (1640, 650), (2200, 650), (2200, 600)], K); wire([(1980, 650), (1980, 600)], K)
        blk(560, 900, 420, 300, "ESP32-S3-Zero", "5V · GND · GPIO")
        blk(1100, 900, 220, 300, "X2", "link")
        blk(1420, 900, 220, 300, "R1", "330 Ω")
        wire([(980, 960), (1100, 960)], Y, lab="GPIO1"); wire([(1320, 960), (1420, 960)], Y)
        wire([(1640, 960), (1760, 960), (1760, 600)], Y, lab="DIN")
        arrow(d, (1850, 620), (1890, 620), col=Y, w=6, head=22); arrow(d, (2070, 620), (2110, 620), col=Y, w=6, head=22)
        wire([(760, 560), (760, 900)], R, w=6)
        d.text((560, 1270), "Sensors and knobs: radar (5 V, UART), light + temp/hum (I²C), mic (I²S), 2 knobs — GPIO list in schematic sheet 2–3.", font=font(30), fill="black")
        d.text((560, 1320), "Later Pixel Shifter: remove X2 first.", font=font(30), fill="black")

@step
def s_wire_mains(sh, d, n, t): wiring_page(sh, d, True)
@step
def s_wire_5v(sh, d, n, t): wiring_page(sh, d, False)

@step
def s_lid(sh, d, n, t):
    tc = "P11_terminal_cover_optional"
    off = {tc: (0, 0, 50)}
    im, P = render([tc], [SH[2], "PSU_LRS-50-5", "IEC_inlet"], view=BACK, off=off, fp=(410, 70, 35), scale=95)
    Q = place(sh, im, P, (600, 150, 1820, 1450))
    move_arrows(d, Q, [tc], off, (0.9, 0.1))
    parts_box(sh, d, [('part', tc, 1, "optional")])
    warn(d, 640, 1540, 90, "back covers on before power-up")

@step
def s_covers(sh, d, n, t):
    off = {c: (0, 90, 0) for c in BC}
    old = SH + BP + ["IEC_inlet", "PSU_LRS-50-5"]
    im, P = render(BC, old, view=BACK, off=off)
    Q = place(sh, im, P, (600, 150, 1820, 1450))
    move_arrows(d, Q, BC, off, (0.9, 0.15))
    parts_box(sh, d, [('part', BC[0], 3, "8 9 10"), ('hw', g_screw, (8, "11x M3x8"))])

@step
def s_knobs(sh, d, n, t):
    off = {k: (0, 0, 45) for k in KN}
    im, P = render(KN, SH + BC, view=FRONT, off=off)
    Q = place(sh, im, P, (600, 150, 1820, 1450))
    move_arrows(d, Q, KN, off, (0.9, 0.15))
    parts_box(sh, d, [('part', KN[0], 2, "13")])

@step
def s_feet(sh, d, n, t):
    im, P = render([], SH, view=(0.35, 0.7, -1.0))
    Q = place(sh, im, P, (600, 150, 1820, 1450))
    for x, y in ((25, 15), (25, 105), (M.W - 25, 15), (M.W - 25, 105)):
        a = Q(x, y, 0); d.ellipse([a[0] - 20, a[1] - 14, a[0] + 20, a[1] + 14], outline=ACC, width=7)
    parts_box(sh, d, [('hw', g_foot, ("4x  ≥ 3 mm",))])
    no_sign(d, 650, 1530, 80); d.text((760, 1570), "not on the slots", font=font(34, True), fill="black", anchor="lm")

@step
def s_flash(sh, d, n, t):
    im, P = render(["ESP32-S3-Zero"], [BP[1]], view=BACK, fp=(250, 20, 129), scale=55)
    Q = place(sh, im, P, (900, 200, 1300, 1000))
    a = Q(M.S3[0] - 40, 22, 129); b = Q(M.S3[0] - 2, 22, 129); arrow(d, a, b, w=8, head=34)
    d.text((a[0] - 30, a[1] - 40), "USB-C", font=font(40, True), fill="black", anchor="rm")
    # mains plug crossed out
    no_sign(d, 200, 520, 160); d.text((280, 720), "230 V", font=font(40, True), fill="black", anchor="mm")
    d.text((PW / 2, 1350), "First upload over USB: mains cord UNPLUGGED.  Never USB and 230 V at the same time.", font=font(40, True), fill=(180, 0, 0), anchor="mm")
    d.text((PW / 2, 1420), "Later updates go over Wi-Fi (OTA): back covers stay on.", font=font(34), fill="black", anchor="mm")

def cover(sh, d):
    d.text((80, 70), "Matrix clock", font=font(110, True), fill="black")
    d.text((84, 210), "assembly guide · v8", font=font(48), fill=(70, 70, 70))
    allp = SH + FR + KN + ["P12_light_window"]
    im, P = render(allp, view=FRONT)
    place(sh, im, P, (300, 330, 1880, 900))
    warn(d, 120, 1300, 120)
    for k, t in enumerate(["230 V inside at the PSU and inlet. Wire mains only if you are qualified to.",
                           "Earth (PE) must be connected: the LRS-50-5 is a Class I supply.",
                           "Power on only with all back covers fitted. Unplug before opening. First USB upload unplugged.",
                           "Concept drawings: measure your real parts first (sizes marked ASSUMPTION in the drawing)."]):
        d.text((290, 1310 + k * 56), t, font=font(34, k < 2), fill="black")
    d.text((PW - 60, PH - 40), "tools: soldering iron (inserts), 2.5 mm hex key, pliers, crimp tool, CA glue", font=font(26), fill=(90, 90, 90), anchor="rb")

def s_unit(sh, d, n, t):
    """front (with radar) + LED panel + backplate -> one display unit, 2x M3x8 from the back"""
    off = {LED[1]: (0, 45, 0), BP[1]: (0, 90, 0)}
    im, P = render([LED[1], BP[1]], [FR[1], "LD2410C"], view=BACK, off=off)
    Q = place(sh, im, P, (600, 150, 1820, 1450))
    for ux in M.unit_screw_x(1):
        arrow(d, Q(ux, M.Y_BP_END + 150, M.UNIT_SCREW_Z), Q(ux, M.Y_BP_END + 95, M.UNIT_SCREW_Z), w=5, head=22)
    move_arrows(d, Q, [LED[1], BP[1]], off, (0.9, 0.15))
    parts_box(sh, d, [('part', LED[0], 1, "LED"), ('part', BP[0], 1, "7"), ('hw', g_insert, ("2x in the front (top strip)",)),
                      ('hw', g_insert, ("2x in the feet (from below)",)), ('hw', g_nut, ("2x M3 (glue in, top)",)), ('hw', g_screw, (8, "2x M3x8"))])
    d.text((640, 1580), "x3  ·  LED: DIN on the left, seen from the back", font=font(32, True), fill="black")

def s_unit_in(sh, d, n, t):
    off = {p: (0, -150, 0) for p in (FR[1], LED[1], BP[1], "LD2410C")}
    im, P = render([FR[1], LED[1], BP[1], "LD2410C"], SH + FR[::2] + LED[::2] + BP[::2], view=FRONT, off=off)
    Q = place(sh, im, P, (600, 150, 1820, 1450))
    move_arrows(d, Q, [FR[1]], off, (0.95, 0.2))
    d.text((640, 1580), "x3  ·  push in from the FRONT until it stops", font=font(32, True), fill="black")

def s_lock(sh, d, n, t):
    im, P = render([], SH + BP, view=(0.25, 1.0, 0.08))
    Q = place(sh, im, P, (600, 140, 1220, 760))
    for i in range(3):
        for sx in M.bp_screw_x(i):
            arrow(d, Q(sx, M.Y_BP_END + 90, M.BP_SCREW_Z), Q(sx, M.Y_BP_END + 12, M.BP_SCREW_Z), w=5, head=22)
    im2, P2 = render([], SH, view=(0.3, 0.45, -1.0))
    Q2 = place(sh, im2, P2, (600, 920, 1220, 620))
    for i in range(3):
        for fx in M.foot_x(i):
            arrow(d, Q2(fx, M.FOOT_YC, -45), Q2(fx, M.FOOT_YC, -2), col=ACC, w=5, head=22)
    parts_box(sh, d, [('hw', g_screw, (16, "6x M3x16 (top, from the back)")), ('hw', g_screw, (10, "6x M3x10 (bottom, from below)"))])
    d.text((640, 1580), "snug, don't crush the LED panels", font=font(30), fill="black")

STEPS[:] = [s_inserts, s_shell, s_radar, s_unit, s_unit_in, s_lock] + [f for f in STEPS if f.__name__ not in ("s_inserts", "s_shell", "s_radar", "s_slide", "s_join", "s_bpscrews", "s_unit", "s_unit_in", "s_lock")]

if __name__ == "__main__":
    pages = []
    sh, d = page(None, 0); cover(sh, d); pages.append(sh)
    total = len(STEPS)
    for k, fn in enumerate(STEPS, 1):
        sh, d = page(k, total); fn(sh, d, k, total); pages.append(sh); print("step", k, fn.__name__)
    for k, p in enumerate(pages): p.save(f"{OUT}/guide_{k:02d}.png")
    pages[0].save(f"{OUT}/../matrix_clock_v8_assembly_guide.pdf", save_all=True, append_images=pages[1:], resolution=150)
    print("pages", len(pages))
