"""Matrix clock v5 (v4 + backplates screwed to the shell, no cover posts) - parametric CadQuery model (Tamás, 2026-12-20).
- Front: ONE white face (smooth outside, 0.8 mm skin) with the LED grid on the inside and a 22 mm strip
  on top that hides the LD2410C radar. Printed as 3 pieces (K1C bed 220 mm) that meet on grid walls; glue.
- Shell: top + sides + bottom in one black part per segment (back open), 3 segments glued + bolted.
- Light sensor faces up through a white window plug in the top; knobs (orange caps) and mic on the top.
Rounded corners: R12 outside / R9 inside on the four front-view corners.
Coordinates (mm): X width (left->right from the front), Y depth (front y=0 -> back), Z up."""
import math
import cadquery as cq
V = cq.Vector

# ---------------- parameters ----------------
PITCH = 10.0          # ASSUMPTION LED pitch (panel ~160 mm)
PANEL = 160.0
END = 4.0             # end wall
PL = 3.0              # top/bottom wall
LIP = 1.0             # shell lip in front of the white face (thin black outline)
W = 492.0
D = 120.0
MARGIN = 2.0          # white margin around the LED field (sides, bottom)
STRIP = 22.0          # radar strip above the LEDs
SKIN = 0.8            # ASSUMPTION diffuser skin (4 layers @0.2), smooth outside (print face down)
GRID_D = 10.0
GWALL = 1.6           # thicker walls = less bleed in white PETG (or colour-change to black after the skin)
PANEL_T = 2.0
BP_T = 3.0
Y_FACE = LIP                              # front of the white face
Y_PANEL = Y_FACE + SKIN + GRID_D          # 11.8
Y_BP = Y_PANEL + PANEL_T                  # 13.8
Y_BP_END = Y_BP + BP_T                    # 16.8
X_IN0, X_IN1 = END, W - END               # 4 .. 488 inner width
Z_IN0 = PL                                # 3
Z_LED0 = Z_IN0 + MARGIN                   # 5
Z_LED1 = Z_LED0 + PANEL                   # 165
Z_IN1 = Z_LED1 + STRIP                    # 187
H = Z_IN1 + PL                            # 190
X_LED0 = X_IN0 + MARGIN                   # 6
JOINTS = [X_LED0 + PANEL, X_LED0 + 2 * PANEL]       # 166, 326 (on LED panel edges)
SEGX = [(0.0, JOINTS[0]), (JOINTS[0], JOINTS[1]), (JOINTS[1], W)]
COVER_T = 3.0
Y_COVER = D - COVER_T
M3_CLEAR = 1.7
INSERT_D, INSERT_DEPTH = 4.0, 9.0   # M3 heat-set insert hole (Tamás's own inserts, size unknown): ASSUMPTION, change here only
M3_INSERT = INSERT_D / 2
IEC_W, IEC_H = 47.5, 27.5                 # ASSUMPTION AC-01 cutout
IEC_Z = 26.0                              # kept clear of the rounded bottom corner
PSU = (99.0, 82.0, 30.0)                  # LRS-50-5 case 99x82x30 (Mean Well datasheet)
PSU_X0, PSU_Y0, PSU_PAD = 342.0, 28.0, 2.5
# v6: no screws through the bottom. PSU stands on 4 corner pads (2.5 mm, air under it) inside 4 corner fences; the lid presses it down with 2 ribs.
SHIFT = (25.5, 15.0, 10.2)                # Adafruit Pixel Shifter #6066 (adafruit.com/product/6066)
SHIFT_X0, SHIFT_Z0 = 262.0, 121.0
S3 = (229.0, 120.0)                       # ESP32-S3-Zero lower-left (USB end) on backplate 2
COMP_X0, COMP_Z1, LID_T = 330.0, 44.0, 2.5
KNOB_X = (60.0, W - 60.0)
MIC_X, LIGHT_X, RADAR_X = 220.0, 300.0, 246.0

def box(x0, x1, y0, y1, z0, z1):
    return cq.Solid.makeBox(x1 - x0, y1 - y0, z1 - z0, V(x0, y0, z0))
def cyl(r, h, p, d):
    return cq.Solid.makeCylinder(r, h, V(*p), V(*d))
def comp(s):
    return cq.Compound.makeCompound(s)

R_OUT = 12.0          # rounded corners seen from the front (edges parallel to Y)
R_IN = 6.0             # inner corner radius: clears the square LED panel corners
def rbox(x0, x1, y0, y1, z0, z1, r):
    """box with its 4 edges parallel to Y rounded (front silhouette = rounded rectangle)"""
    return (cq.Workplane("XY").box(x1 - x0, y1 - y0, z1 - z0, centered=False).translate((x0, y0, z0))
            .edges("|Y").fillet(r).val())
ENV = rbox(0, W, 0, D, 0, H, R_OUT)
def inner_env(y0, y1, grow=0.0):
    return rbox(X_IN0 - grow, X_IN1 + grow, y0, y1, Z_IN0 - grow, Z_IN1 + grow, R_IN + grow)

# ---------------- shell segments (top + sides + bottom, back open) ----------------
def shell(i):
    x0, x1 = SEGX[i]
    seg = box(x0, x1, -1, D + 1, -1, H + 1)
    s = ENV.intersect(seg)
    s = s.cut(inner_env(LIP, D + 1))                       # hollow, back open
    s = s.cut(inner_env(-1, LIP + 0.01, grow=-LIP))        # front opening inside the 1 mm lip
    cuts = []
    # joint ribs: bolt M3 + nut through both ribs AND glue the seam (alignment + strength)
    for jx in JOINTS:
        side = (jx - 4, jx) if jx == x1 else ((jx, jx + 4) if jx == x0 else None)
        if side:
            a, b = side
            for z0, z1, zc in ((H - PL - 12, H - PL, H - PL - 6), (PL, PL + 12, PL + 6)):
                s = s.fuse(box(a, b, 30, 100, z0, z1))
                for y in (45, 85):
                    cuts.append(cyl(M3_CLEAR, 10, (a - 3, y, zc), (1, 0, 0)))
    def block(cx, z0, z1, zc):
        nonlocal s
        s = s.fuse(box(cx - 6, cx + 6, Y_COVER - 10, Y_COVER, z0, z1))
        cuts.append(cyl(INSERT_D / 2, INSERT_DEPTH, (cx, Y_COVER + 0.5, zc), (0, -1, 0)))
    for cx in (x0 + 30, x1 - 30):
        block(cx, H - PL - 10, H - PL, H - PL - 5)
        if i < 2:
            block(cx, PL, PL + 10, PL + 5)
    # backplate mounting: 2 blocks under the top wall (screw from the back) + rib on the bottom wall
    for sx in bp_screw_x(i):
        s = s.fuse(box(sx - 6, sx + 6, Y_BP_END, Y_BP_END + 10, BP_SCREW_Z - 6, H - PL))
        cuts.append(cyl(M3_CLEAR, 14, (sx, Y_BP_END - 1, BP_SCREW_Z), (0, 1, 0)))
    if i < 2:
        s = s.fuse(box(x0 + (END if i == 0 else 0), x1, Y_BP_END + 0.1, Y_BP_END + 3, PL, PL + 6))
    # top features
    zt = H
    if i in (0, 2):
        cuts.append(cyl(7.5 / 2, 10, (KNOB_X[0 if i == 0 else 1], 60, zt - 5), (0, 0, 1)))   # EC11 bushing
    if i == 1:
        for dx in (-2.5, 0, 2.5):
            for dy in (-2.5, 0, 2.5):
                cuts.append(cyl(0.6, 10, (MIC_X + dx, 60 + dy, zt - 5), (0, 0, 1)))          # mic pinholes
        s = s.fuse(box(MIC_X - 8, MIC_X + 8, 52, 68, zt - PL - 3, zt - PL).cut(box(MIC_X - 6, MIC_X + 6, 54, 66, zt - PL - 4, zt)))
        cuts.append(cyl(4, 10, (LIGHT_X, 60, zt - 5), (0, 0, 1)))                             # light window hole
    if i == 0:   # SHT40 pocket, left end wall, sealed from the interior, closed by the back cover
        s = s.fuse(box(END, END + 18, 72, Y_COVER, 10, 46))
        cuts.append(box(END - 0.1, END + 16, 74, Y_COVER + 0.1, 14, 44))
        for k in range(5):
            yy = 77 + k * 6
            cuts.append(box(-1, END + 0.1, yy, yy + 2.5, 15, 41))
        cuts.append(cyl(2.5, 4, (END + 15, 100, 40), (1, 0, 0)))
    if i == 2:   # closed mains compartment (PETG, 4 walls) + IEC inlet in the right end wall
        s = s.fuse(box(326, 334, Y_COVER - 10, Y_COVER, PL, 60))
        cuts.append(cyl(INSERT_D / 2, INSERT_DEPTH, (330, Y_COVER + 0.5, 55), (0, -1, 0)))
        s = s.fuse(box(W - END - 10, W - END, Y_COVER - 10, Y_COVER, 50, 60))
        cuts.append(cyl(INSERT_D / 2, INSERT_DEPTH, (W - END - 5, Y_COVER + 0.5, 55), (0, -1, 0)))
        s = s.fuse(box(COMP_X0, COMP_X0 + 2.5, Y_BP_END + 0.4, Y_COVER, PL, COMP_Z1))
        s = s.fuse(box(COMP_X0, W - END, Y_BP_END + 0.1, Y_BP_END + 2.6, PL, COMP_Z1))   # also the backplate rib here
        s = s.fuse(box(326, W - END, Y_COVER, D, 0, COMP_Z1))
        s = s.fuse(box(474, W - END, Y_BP_END + 0.4, Y_COVER, COMP_Z1 - 2.5, COMP_Z1))
        for cx, cy in ((337, 24), (470, 24), (337, 113), (470, 113)):
            s = s.fuse(cyl(4, COMP_Z1 - PL, (cx, cy, PL), (0, 0, 1)))
            cuts.append(cyl(INSERT_D / 2, INSERT_DEPTH, (cx, cy, COMP_Z1 + 0.5), (0, 0, -1)))
        cuts.append(box(W - END - 0.1, W - 2.0, 60 - 34, 60 + 34, 9, 43))
        cuts.append(box(W - 3, W + 1, 60 - IEC_W / 2, 60 + IEC_W / 2, IEC_Z - IEC_H / 2, IEC_Z + IEC_H / 2))
        # PSU corner fences (L-shaped, 5 mm high, 0.5 mm clearance)
        g = 0.5
        for cx, sx_ in ((PSU_X0 - g, -1), (PSU_X0 + PSU[0] + g, 1)):
            for cy, sy_ in ((PSU_Y0 - g, -1), (PSU_Y0 + PSU[1] + g, 1)):
                xa, xb = sorted((cx, cx + sx_ * 1.6)); ya, yb = sorted((cy, cy + sy_ * 1.6))
                s = s.fuse(box(min(xa, cx - sx_ * 12) if sx_ > 0 else xa, max(xb, cx - sx_ * 12) if sx_ < 0 else xb, ya, yb, PL - 0.1, PL + 8))
                s = s.fuse(box(xa, xb, min(ya, cy - sy_ * 12) if sy_ > 0 else ya, max(yb, cy - sy_ * 12) if sy_ < 0 else yb, PL - 0.1, PL + 8))
                s = s.fuse(box(*sorted((cx, cx - sx_ * 8.5)), *sorted((cy, cy - sy_ * 8.5)), PL - 0.1, PL + PSU_PAD))   # pad
    s = s.cut(comp(cuts))
    s = s.intersect(ENV.intersect(seg))
    # v6 bottom vents: cool air in from below (stand the clock on >= 3 mm adhesive feet); warm air out of the back-cover slots
    vents = []
    if i < 2:
        xa, xb = (x0 + 30, x1 - 15) if i == 0 else (x0 + 15, x1 - 15)
        x = xa
        while x + 3 <= xb:
            for ya, yb in ((26, 52), (60, 86)):
                vents.append(box(x, x + 3, ya, yb, -1, PL + 0.5))
            x += 8
    else:   # mains box: 2 mm finger-safe slots. Cool air in low (floor beside and under the PSU edge), out high (back wall + lid)
        x = PSU_X0 + PSU[0] + 4
        while x + 2 <= W - END - 22:
            vents.append(box(x, x + 2, 30, 90, -1, PL + 0.5))
            x += 6
        x = PSU_X0 - 10
        while x + 2 <= PSU_X0 - 2:
            vents.append(box(x, x + 2, 30, 90, -1, PL + 0.5)); x += 6
        x = PSU_X0 + 12
        while x + 2 <= PSU_X0 + PSU[0] - 12:   # under the PSU, between the pads
            vents.append(box(x, x + 2, PSU_Y0 + 12, PSU_Y0 + PSU[1] - 12, -1, PL + 0.5)); x += 6
        x = PSU_X0 + 5
        while x + 2 <= PSU_X0 + PSU[0] - 5:   # back wall of the mains box, near its top: warm air out
            vents.append(box(x, x + 2, Y_COVER - 1, D + 1, COMP_Z1 - 12, COMP_Z1 - 3)); x += 6
    for v in vents:
        s = s.cut(v)
    return s

# ---------------- white front pieces: skin + grid + radar strip ----------------
def front(i):
    x0 = X_IN0 if i == 0 else SEGX[i][0]
    x1 = X_IN1 if i == 2 else SEGX[i][1]
    xl0 = X_LED0 + i * PANEL
    s = box(x0, x1, Y_FACE, Y_PANEL, Z_IN0, Z_IN1)
    g = GWALL / 2
    pockets = []
    for cx in range(16):
        for cz in range(16):
            pockets.append(box(xl0 + cx * PITCH + g, xl0 + (cx + 1) * PITCH - g, Y_FACE + SKIN, Y_PANEL + 1,
                               Z_LED0 + cz * PITCH + g, Z_LED0 + (cz + 1) * PITCH - g))
    # strip above the LEDs: hollow behind the skin, wall to the LED field = top grid wall
    sx0 = x0 + (GWALL if i == 0 else g)
    sx1 = x1 - (GWALL if i == 2 else g)
    pockets.append(box(sx0, sx1, Y_FACE + SKIN, Y_PANEL + 1, Z_LED1 + g, Z_IN1 - GWALL))
    s = s.cut(comp(pockets))
    if i == 1:   # radar cradle: two side rails hold the LD2410C (~22 x 16 mm, ASSUMPTION) against the skin
        for rx in (RADAR_X - 12.6, RADAR_X + 11.4):
            s = s.fuse(box(rx, rx + 1.2, Y_FACE + SKIN, Y_FACE + SKIN + 6, Z_LED1 + 2, Z_IN1 - 3))
    return s.intersect(inner_env(0, D, grow=-0.2))         # rounded to fit the shell (0.2 mm gap)

BP_Z0, BP_Z1 = Z_IN0 + 0.3, Z_IN1 - 0.5          # backplate runs from the bottom wall up behind the radar strip
BP_SCREW_Z = 181.0
def bp_screw_x(i):
    c = X_LED0 + i * PANEL + PANEL / 2
    return (c - 50, c + 50)

def backplate(i):
    """3 mm plate. Held by the shell only: 2 screws at the top into M3 nuts on its front face,
    bottom edge sits in front of a rib on the shell bottom wall. No posts any more."""
    x0 = X_LED0 + i * PANEL
    s = box(x0 + 0.25, x0 + PANEL - 0.25, Y_BP, Y_BP_END, BP_Z0, BP_Z1)
    cuts = [box(x0 + PANEL / 2 - 15, x0 + PANEL / 2 + 15, Y_BP - 1, Y_BP_END + 1, Z_LED1 + 3, Z_LED1 + 15)]   # cable slot in the strip zone
    for sx in bp_screw_x(i):
        cuts.append(cyl(M3_CLEAR, 5, (sx, Y_BP - 1, BP_SCREW_Z), (0, 1, 0)))
        hexp = cq.Workplane("XZ", origin=(sx, Y_BP + 1.3, BP_SCREW_Z)).polygon(6, 6.4).extrude(1.4).val()   # M3 nut pocket, 1.3 deep
        cuts.append(hexp)
    # open frame: big windows so the back of the LED panels can shed heat (Tamás, v6)
    xm = x0 + PANEL / 2
    zb0, zb1 = (114.0, 146.0) if i == 1 else (Z_LED0 + 74.0, Z_LED0 + 86.0)   # horizontal bar (wide band on plate 2 for ESP + shifter)
    s = s.cut(comp(cuts))
    for xa, xb in ((x0 + 10, xm - 6), (xm + 6, x0 + PANEL - 10)):
        for za, zb in ((Z_LED0 + 8, zb0), (zb1, Z_LED1 - 8)):
            s = s.cut(box(xa, xb, Y_BP - 1, Y_BP_END + 1, za, zb))
    if i == 1:   # Waveshare ESP32-S3-Zero holder (ASSUMPTION 23.5 x 18, PCB 1.2): USB-C end to the left (-x)
        # board stands 2.5 mm off the plate on two end rails (pads on its back stay free),
        # long edges fully open for the 15 castellated-pin wires; held by a lip at the far end + 2 corner hooks at the USB end
        bx0, bz0, bl, bw, y0 = S3[0], S3[1], 23.5, 18.0, Y_BP_END
        so, t = 2.5, 1.2
        for xa, xb in ((bx0 + 0.2, bx0 + 2.2), (bx0 + bl - 2.2, bx0 + bl - 0.2)):
            s = s.fuse(box(xa, xb, y0 - 0.1, y0 + so, bz0 + 1.5, bz0 + bw - 1.5))                 # rails
        s = s.fuse(box(bx0 + bl + 0.3, bx0 + bl + 1.9, y0 - 0.1, y0 + so + t + 1.0, bz0 + 3, bz0 + bw - 3))   # far-end wall
        s = s.fuse(box(bx0 + bl - 1.2, bx0 + bl + 1.9, y0 + so + t + 0.2, y0 + so + t + 1.0, bz0 + 3, bz0 + bw - 3))   # lip
        for za, zb in ((bz0 - 0.1, bz0 + 2.5), (bz0 + bw - 2.5, bz0 + bw + 0.1)):
            s = s.fuse(box(bx0 - 1.9, bx0 - 0.3, y0 - 0.1, y0 + so + t + 1.0, za, zb))              # corner hook post
            s = s.fuse(box(bx0 - 1.9, bx0 + 0.9, y0 + so + t + 0.2, y0 + so + t + 1.0, za, zb))      # hook lip
        # Pixel Shifter: 2 mm locating fence (top and bottom edges, ends open for the terminal-block wires); fix with foam tape
        fx0, fz0, fl, fw = SHIFT_X0 - 0.3, SHIFT_Z0 - 0.3, SHIFT[0] + 0.6, SHIFT[1] + 0.6
        for z0, z1 in ((fz0 - 1.6, fz0), (fz0 + fw, fz0 + fw + 1.6)):
            s = s.fuse(box(fx0 + 4, fx0 + fl - 4, y0 - 0.1, y0 + 2.0, z0, z1))
    return s.intersect(inner_env(0, D, grow=-0.3))

def cover(i):
    x0, x1 = SEGX[i]
    a = x0 + (END if i == 0 else 0) + 0.3
    b = x1 - (END if i == 2 else 0) - 0.3
    z0 = PL + 0.3 if i < 2 else COMP_Z1 + 0.3
    s = box(a, b, Y_COVER, D, z0, H - PL - 0.3)
    cuts = []
    holes = [(x0 + 30, H - PL - 5), (x1 - 30, H - PL - 5)]
    holes += [(x0 + 30, PL + 5), (x1 - 30, PL + 5)] if i < 2 else [(330, 55), (W - END - 5, 55)]
    for hx, hz in holes:
        cuts.append(cyl(M3_CLEAR, 10, (hx, D + 1, hz), (0, -1, 0)))
    for row in (150, 160):
        x = a + 20
        while x + 24 < b - 20:
            cuts.append(box(x, x + 24, Y_COVER - 1, D + 1, row, row + 4))
            x += 32
    s = s.cut(comp(cuts))
    return s.intersect(inner_env(0, D + 1, grow=-0.3).fuse(box(0, W, 0, Y_COVER, 0, H)))

def lid():
    s = box(334, 474, Y_BP_END + 0.4, Y_COVER, COMP_Z1, COMP_Z1 + LID_T)
    cuts = [cyl(M3_CLEAR, 5, (cx, cy, COMP_Z1 - 1), (0, 0, 1)) for cx, cy in ((337, 24), (470, 24), (337, 113), (470, 113))]
    cuts.append(cyl(5, 5, (455, 100, COMP_Z1 - 1), (0, 0, 1)))
    s = s.cut(comp(cuts))
    for rx in (PSU_X0 + 15, PSU_X0 + PSU[0] - 17):   # hold-down ribs: stop 0.3 mm above the PSU, add 1 mm foam if loose
        s = s.fuse(box(rx, rx + 2, PSU_Y0 + 10, PSU_Y0 + PSU[1] - 10, PL + PSU_PAD + PSU[2] + 0.3, COMP_Z1 + 0.1))
    # lid stays closed: the wall to the 5 V side has no openings (only the grommet for the 5 V pair)
    return s

def light_window():
    """white plug in the top: 0.8 mm diffuser face flush with the top, 12 mm flange glued underneath"""
    plug = cyl(3.9, PL, (LIGHT_X, 60, H - PL), (0, 0, 1))
    flange = cyl(6, 1.2, (LIGHT_X, 60, H - PL - 1.2), (0, 0, 1))
    return plug.fuse(flange).cut(cyl(3.0, PL + 1.2 - 0.8, (LIGHT_X, 60, H - PL - 1.2), (0, 0, 1)))

def knob(kx):
    z0 = H + 3
    s = cyl(15, 18, (kx, 60, z0), (0, 0, 1))
    cuts = [cyl(1.2, 16, (kx + 15.3 * math.cos(2 * math.pi * k / 18), 60 + 15.3 * math.sin(2 * math.pi * k / 18), z0 - 1), (0, 0, 1)) for k in range(18)]
    cuts.append(cyl(3.1, 13, (kx, 60, z0 - 1), (0, 0, 1)).cut(box(kx + 1.5, kx + 4, 56, 64, z0 - 2, z0 + 13)))
    return s.cut(comp(cuts))

def bought():
    p = {}
    for i in range(3):
        x0 = X_LED0 + i * PANEL
        p[f"LED panel {i+1}"] = box(x0, x0 + PANEL, Y_PANEL, Y_BP, Z_LED0, Z_LED1)
    p["PSU LRS-50-5"] = box(PSU_X0, PSU_X0 + PSU[0], PSU_Y0, PSU_Y0 + PSU[1], PL + PSU_PAD, PL + PSU_PAD + PSU[2])
    p["IEC inlet"] = box(W - 32, W + 2, 60 - IEC_W / 2, 60 + IEC_W / 2, IEC_Z - IEC_H / 2, IEC_Z + IEC_H / 2)
    p["ESP32-S3-Zero"] = box(S3[0], S3[0] + 23.5, Y_BP_END + 2.5, Y_BP_END + 3.7, S3[1], S3[1] + 18).fuse(
        box(S3[0] + 3, S3[0] + 20.5, Y_BP_END + 3.7, Y_BP_END + 6.9, S3[1] + 3, S3[1] + 15))   # PCB 1.2 + parts 3.2 (ASSUMPTION)
    p["Shifter board"] = box(SHIFT_X0, SHIFT_X0 + SHIFT[0], Y_BP_END + 1.0, Y_BP_END + 1.0 + SHIFT[2], SHIFT_Z0, SHIFT_Z0 + SHIFT[1])   # Pixel Shifter on 1 mm foam tape
    p["LD2410C"] = box(RADAR_X - 11, RADAR_X + 11, Y_FACE + SKIN, Y_FACE + SKIN + 2, Z_LED1 + 3, Z_LED1 + 19)
    p["INMP441"] = box(MIC_X - 6, MIC_X + 6, 54, 66, H - PL - 2, H - PL - 1)
    p["BH1750"] = box(LIGHT_X - 7, LIGHT_X + 7, 51, 69, H - PL - 4.5, H - PL - 2.9)
    p["Encoder L"] = box(KNOB_X[0] - 13, KNOB_X[0] + 13, 50, 70, H - 27, H - PL)
    p["Encoder R"] = box(KNOB_X[1] - 13, KNOB_X[1] + 13, 50, 70, H - 27, H - PL)
    p["SHT40-M"] = box(END + 1, END + 3, 80, 100, 18, 38)
    return p

def printed():
    p = {}
    names = ["left", "middle", "right"]
    for i in range(3):
        p[f"P0{i+1}_shell_{names[i]}"] = shell(i)
    for i in range(3):
        p[f"P0{i+4}_front_{names[i]}"] = front(i)
    for i in range(3):
        p[f"P07_backplate_{i+1}"] = backplate(i)
    for i in range(3):
        p[f"P{8+i:02d}_backcover_{names[i]}"] = cover(i)
    p["P11_mains_lid"] = lid()
    p["P12_light_window"] = light_window()
    p["P13_knob_left"] = knob(KNOB_X[0])
    p["P13_knob_right"] = knob(KNOB_X[1])
    return p
