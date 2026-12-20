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
Y_COVER = D - COVER_T   # (v6 inset covers; v7 covers sit on the back edge at y = D .. D + COVER_T)
M3_CLEAR = 1.7
INSERT_D, INSERT_DEPTH = 4.0, 9.0   # M3 heat-set insert hole (Tamás's own inserts, size unknown): ASSUMPTION, change here only
M3_INSERT = INSERT_D / 2
IEC_W, IEC_H = 47.5, 26.8                 # AC-01 panel cutout (Hestore 100.416.97 page: 47.5 x 26.8, screw mounting)
IEC_Z = 24.0                              # inlet centre height, in the BACK wall of the mains box (v6.1)
IEC_DEPTH = 33.0                          # body behind the panel: ASSUMPTION (Hestore gives 58.6 x 49.3 x 37.2 overall)
IEC_FLANGE = (58.6, 31.0, 3.5)            # flange w x h x t outside the wall: ASSUMPTION (w from Hestore)
IEC_SCREW = 50.0                          # flange screw spacing, 2x M3x12 + nuts: ASSUMPTION, measure the part
PSU = (99.0, 82.0, 30.0)                  # LRS-50-5 case 99x82x30 (Mean Well datasheet)
PSU_X0, PSU_Y0, PSU_PAD = 332.0, 28.0, 2.5
TIE_X = (PSU_X0 + 25.0, PSU_X0 + 74.0)   # 2 cable ties over the PSU (v7, open PSU)
# v6: no screws through the bottom. PSU stands on 4 corner pads (2.5 mm, air under it) inside 4 corner fences; the lid presses it down with 2 ribs.
IEC_XC = 461.0                            # inlet centre; flange stays inside the rounded outline
IEC_PX0, IEC_PZ1 = 430.5, 44.0            # inlet panel (part of the right shell) x start, top
BUZ_D, BUZ_H, BUZ_Y, BUZ_Z = 12.5, 7.0, 60.0, 150.0   # SFN-1207PA5.0 piezo (Hestore: d 12.5, h 7, pins 5 mm) in the left end wall
SHIFT = (25.5, 15.0, 10.2)                # Adafruit Pixel Shifter #6066 (adafruit.com/product/6066)
SHIFT_X0, SHIFT_Z0 = 262.0, 121.0
S3 = (229.0, 120.0)                       # ESP32-S3-Zero lower-left (USB end) on backplate 2
COMP_X0, COMP_Z1, LID_T = 330.0, 44.0, 2.5
LID_POSTS = ((338.0, 21.0, 4.0), (470.0, 21.0, 4.0), (338.0, 115.0, 3.5))   # lid inserts (v6.1: back-right post removed for the inlet)
KNOB_X = (60.0, W - 60.0)
MIC_X, LIGHT_X, RADAR_X = 220.0, 300.0, 246.0
RADAR_GAP, RADAR_Z = 2.3, Z_LED1 + 11.0   # LD2410C: antenna 2.3 mm behind the skin, board centre height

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
def gusset_y(x0, x1, y0, z0, z1, toward):
    """45 deg wedge so a face pointing +y (= down when the shell prints lying on its back) needs no support.
    Triangle in y-z: from (y0, z0..z1) out to y0 + |z1-z0| at the wall side 'toward' (z0 or z1)."""
    h = abs(z1 - z0); zw = toward
    pts = [(y0, z0), (y0, z1), (y0 + h, zw)]
    w = cq.Workplane("YZ", origin=(x0, 0, 0)).polyline(pts).close().extrude(x1 - x0).val()
    return w

def shell(i):
    """Printed lying on its BACK face (y = D on the bed, front lip up). Everything inside either reaches the
    bed or has a 45 deg underside, so no supports are needed (v7, Tamás)."""
    x0, x1 = SEGX[i]
    seg = box(x0, x1, -1, D + 1, -1, H + 1)
    s = ENV.intersect(seg)
    s = s.cut(inner_env(-1, D + 1))                        # hollow, front AND back open (v8: display units go in from the front)
    cuts = []
    # joint ribs: stand on the bed, glue faces + alignment. Shells are GLUED (v8): the display units come out
    # through the front, so the shells never need to come apart.
    for jx in JOINTS:
        side = (jx - 4, jx) if jx == x1 else ((jx, jx + 4) if jx == x0 else None)
        if side:
            a, b = side
            for z0, z1 in ((H - PL - 12, H - PL), (PL, PL + 12)):
                s = s.fuse(box(a, b, 30, D, z0, z1))
    # back-cover insert blocks: stand on the bed (y = D), cover screws go in from the back
    def block(cx, z0, z1, zc):
        nonlocal s
        s = s.fuse(box(cx - 6, cx + 6, D - 9, D, z0, z1))
        cuts.append(cyl(INSERT_D / 2, INSERT_DEPTH, (cx, D + 0.5, zc), (0, -1, 0)))
    for cx, top, bottom in cover_screws(i):
        if top: block(cx, H - PL - 10, H - PL, H - PL - 5)
        if bottom: block(cx, PL, PL + 10, PL + 5)
    # backplate mounting: 2 blocks under the top wall (+45 deg gusset) + bottom rib (+gusset)
    for sx in bp_screw_x(i):
        s = s.fuse(box(sx - 6, sx + 6, Y_BP_END, Y_BP_END + 10, BP_SCREW_Z - 6, H - PL + 0.1))
        s = s.fuse(gusset_y(sx - 6, sx + 6, Y_BP_END + 10 - 0.01, BP_SCREW_Z - 6, H - PL + 0.1, H - PL + 0.1))
        cuts.append(cyl(M3_CLEAR, 14, (sx, Y_BP_END - 1, BP_SCREW_Z), (0, 1, 0)))
    for fx in foot_x(i):     # v8: 2 screws from underneath into the backplate feet (M3x10, inserts in the feet)
        cuts.append(cyl(M3_CLEAR, 10, (fx, FOOT_YC, -1), (0, 0, 1)))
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
    if i == 0:   # SHT40 pocket in the left end wall: walls down to the bed, closed by the back cover
        s = s.fuse(box(END, END + 18, 72, D, 10, 46))
        cuts.append(box(END - 0.1, END + 16, 74, D + 0.1, 14, 44))
        for k in range(5):                       # slots long in y: only 2.5 mm bridges when printed on the back
            zz = 16 + k * 5.5
            cuts.append(box(-1, END + 0.1, 77, 103, zz, zz + 2.5))

        # buzzer: slides in from the back between two rails (walls along y: print upright), 45 deg front stop, glue
        r = BUZ_D / 2 + 0.3
        for za, zb in ((BUZ_Z - r - 1.6, BUZ_Z - r), (BUZ_Z + r, BUZ_Z + r + 1.6)):
            s = s.fuse(box(END - 0.1, END + BUZ_H + 1, BUZ_Y - r, BUZ_Y + r + 6, za, zb))
        stop = cq.Workplane("XY", origin=(0, 0, BUZ_Z - r)).polyline(
            [(END - 0.1, BUZ_Y - r - 1.6), (END - 0.1, BUZ_Y - r), (END + 2.5, BUZ_Y - r), (END + 2.5 + 0.01, BUZ_Y - r - 1.6)]).close().extrude(2 * r).val()
        s = s.fuse(stop)
        for dy, dz in ((0, 0), (3, 0), (-3, 0), (0, 3), (0, -3)):
            cuts.append(cyl(0.9, END + 2, (-1, BUZ_Y + dy, BUZ_Z + dz), (1, 0, 0)))   # sound holes
    if i == 2:   # open PSU (v7): pads, two end rails, two cable-tie anchors; inlet panel at the back
        g = 0.5
        for cx in (PSU_X0 + 4.25, PSU_X0 + PSU[0] - 4.25):
            for cy in (PSU_Y0 + 4.25, PSU_Y0 + PSU[1] - 4.25):
                s = s.fuse(box(cx - 4.25, cx + 4.25, cy - 4.25, cy + 4.25, PL - 0.1, PL + PSU_PAD))   # pads
        for xa in (PSU_X0 - g - 1.6, PSU_X0 + PSU[0] + g):        # end rails (walls along y: print upright)
            for ya, yb in ((PSU_Y0 + 6, PSU_Y0 + 26), (PSU_Y0 + PSU[1] - 26, PSU_Y0 + PSU[1] - 6)):
                s = s.fuse(box(xa, xa + 1.6, ya, yb, PL - 0.1, PL + 8))
        for tx in TIE_X:                                           # tie anchors: tunnel along y beside the PSU
            for ty in (PSU_Y0 - 7.5, PSU_Y0 + PSU[1] + 1.5):
                s = s.fuse(box(tx - 4, tx + 4, ty, ty + 6, PL - 0.1, PL + 5))
                cuts.append(box(tx - 3, tx + 3, ty - 1, ty + 7, PL - 0.2, PL + 2.2))
        # inlet panel: 3 mm plate lying on the bed, joined to the bottom and end walls
        s = s.fuse(box(IEC_PX0, W - END + 0.1, D - 3, D, PL - 0.1, IEC_PZ1))
    s = s.cut(comp(cuts))
    if i == 0:   # v8: SHT40 wire slot open to the back (separate cut: it touches the pocket cut)
        s = s.cut(box(END + 16.05, END + 18.2, 94, D + 0.1, 37.5, 42.5))
    if i == 2:   # inlet cutout + 2 flange screws (M3x12 from outside, nut inside; right nut sits in a pocket in the end wall)
        s = s.cut(box(IEC_XC - IEC_W / 2, IEC_XC + IEC_W / 2, D - 4, D + 1, IEC_Z - IEC_H / 2, IEC_Z + IEC_H / 2))
        for hx in (IEC_XC - IEC_SCREW / 2, IEC_XC + IEC_SCREW / 2):
            s = s.cut(cyl(M3_CLEAR, 10, (hx, D + 1, IEC_Z), (0, -1, 0)))
        s = s.cut(cq.Workplane("XZ", origin=(IEC_XC + IEC_SCREW / 2, D - 3 + 0.01, IEC_Z)).polygon(6, 6.4).extrude(2.6).val())
    s = s.intersect(ENV.intersect(seg))
    # bottom vents (3 mm wide, long in y: 3 mm bridges when printed on the back). Stand on >= 3 mm feet.
    xa, xb = (x0 + 30, x1 - 15) if i == 0 else ((x0 + 15, x1 - 15) if i == 1 else (x0 + 15, W - END - 15))
    x = xa
    while x + 3 <= xb:
        for ya, yb in ((26, 52), (60, 86)):
            s = s.cut(box(x, x + 3, ya, yb, -1, PL + 0.5))
        x += 8
    return s

def cover_screws(i):
    """(x, top, bottom) back-cover screw positions per segment"""
    x0, x1 = SEGX[i]
    if i < 2: return [(x0 + 30, True, True), (x1 - 30, True, True)]
    return [(x0 + 30, True, True), (x1 - 30, True, False)]   # bottom-right is the inlet panel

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
    if i == 1:   # radar holder, sized from Hi-Link's HLK-LD2410C.step: PCB 22 x 16 x 1.0, antenna side to the front.
        # Front ledges keep the antenna RADAR_GAP behind the skin (header solder tails stick out 2.0 mm on that side);
        # back snap lips hold the board; press it in from the back. Header row at the bottom edge, its plug goes back through the backplate slot.
        bx0, bx1 = RADAR_X - 11, RADAR_X + 11
        yf = Y_FACE + SKIN + RADAR_GAP; yb = yf + 1.0
        for sgn, edge in ((-1, bx0), (1, bx1)):
            o0, o1 = sorted((edge + sgn * 0.3, edge + sgn * 1.9))          # rail outside the board edge
            i0, i1 = sorted((edge + sgn * 0.3, edge - sgn * 0.45))         # 0.45 mm under the board edge (SMD parts start ~0.55 in)
            l0, l1 = sorted((edge + sgn * 0.3, edge - sgn * 0.5))          # 0.8 mm snap lip
            s = s.fuse(box(o0, o1, Y_FACE + SKIN, yb + 1.0, RADAR_Z - 7, RADAR_Z + 7))
            s = s.fuse(box(i0, i1, Y_FACE + SKIN, yf, RADAR_Z - 7, RADAR_Z + 7))      # front ledge
            s = s.fuse(box(l0, l1, yb + 0.1, yb + 1.0, RADAR_Z + 2, RADAR_Z + 7))     # snap lip, placed clear of back-side parts
    # v8: 2 bosses in the strip, M3 inserts from the back; the backplate screws onto them (display unit)
    for ux in unit_screw_x(i):
        s = s.fuse(cyl(4.0, Y_BP - (Y_FACE + SKIN) - 0.05, (ux, Y_FACE + SKIN - 0.01, UNIT_SCREW_Z), (0, 1, 0)))
        s = s.cut(cyl(INSERT_D / 2, 7.0, (ux, Y_BP + 0.1, UNIT_SCREW_Z), (0, -1, 0)))
    return s.intersect(inner_env(0, D, grow=-0.2))         # rounded to fit the shell (0.2 mm gap)

BP_Z0, BP_Z1 = Z_IN0 + 0.3, Z_IN1 - 0.5          # backplate runs from the bottom wall up behind the radar strip
BP_SCREW_Z = 181.0
FOOT_H, FOOT_YC = 12.0, Y_BP_END + 5.0      # v8 backplate feet (bottom lock) and their screw line
UNIT_SCREW_Z = Z_LED1 + 11.0                # v8 backplate -> white front screws, in the radar strip
def foot_x(i):
    c = X_LED0 + i * PANEL + PANEL / 2
    return (c - 38, c + 38)
def unit_screw_x(i):
    c = X_LED0 + i * PANEL + PANEL / 2
    return (c - 27, c + 27)
def bp_screw_x(i):
    c = X_LED0 + i * PANEL + PANEL / 2
    return (c - 50, c + 50)

def backplate(i):
    """3 mm plate. Held by the shell only: 2 screws at the top into M3 nuts on its front face,
    bottom edge sits in front of a rib on the shell bottom wall. No posts any more."""
    x0 = X_LED0 + i * PANEL
    s = box(x0 + 0.25, x0 + PANEL - 0.25, Y_BP, Y_BP_END, BP_Z0, BP_Z1)
    cuts = [box(x0 + PANEL / 2 - 15, x0 + PANEL / 2 + 15, Y_BP - 1, Y_BP_END + 1, Z_LED1 + 1, Z_LED1 + 15)]   # cable slot in the strip zone (v8: lowered so the radar header wires go straight back)
    for sx in bp_screw_x(i):
        cuts.append(cyl(M3_CLEAR, 5, (sx, Y_BP - 1, BP_SCREW_Z), (0, 1, 0)))
        hexp = cq.Workplane("XZ", origin=(sx, Y_BP + 1.3, BP_SCREW_Z)).polygon(6, 6.4).extrude(1.4).val()   # M3 nut pocket, 1.3 deep
        cuts.append(hexp)
    for ux in unit_screw_x(i):      # v8: M3x8 from the back into the inserts of the white front
        cuts.append(cyl(M3_CLEAR, 6, (ux, Y_BP - 1, UNIT_SCREW_Z), (0, 1, 0)))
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
    for fx in foot_x(i):   # v8: feet behind the bottom edge, screwed from under the shell (insert from below)
        s = s.fuse(box(fx - 6, fx + 6, Y_BP_END - 0.1, Y_BP_END + 10, BP_Z0, BP_Z0 + FOOT_H))
        s = s.cut(cyl(INSERT_D / 2, INSERT_DEPTH, (fx, FOOT_YC, BP_Z0 - 0.1), (0, 0, 1)))
    return s.intersect(inner_env(0, D, grow=-0.3))

def cover(i):
    """v7: 3 mm plate ON the back edge of the shell (y = D .. D + 3), same rounded outline, printed flat."""
    x0, x1 = SEGX[i]
    a = x0 + (0.15 if i > 0 else 0); b = x1 - (0.15 if i < 2 else 0)
    s = rbox(0, W, D, D + COVER_T, 0, H, R_OUT).intersect(box(a, b, D - 1, D + COVER_T + 1, -1, H + 1))
    for cx, top, bottom in cover_screws(i):
        for ok, zc in ((top, H - PL - 5), (bottom, PL + 5)):
            if ok: s = s.cut(cyl(M3_CLEAR, 10, (cx, D + 5, zc), (0, -1, 0)))
    for row in (150, 160):
        x = a + 20
        while x + 24 < b - 20:
            s = s.cut(box(x, x + 24, D - 1, D + COVER_T + 1, row, row + 4)); x += 32
    if i == 2:   # leave the inlet panel and flange free
        s = s.cut(box(IEC_PX0 - 0.3, W + 1, D - 1, D + COVER_T + 1, -1, IEC_PZ1 + 0.3))
    return s

def terminal_cover():
    """OPTIONAL clip-on hood over the PSU's 230 V terminal end. ASSUMPTION: terminals at the +x end; measure first."""
    x1 = PSU_X0 + PSU[0]; zt = PL + PSU_PAD + PSU[2]
    out = box(x1 - 24, x1 + 5, PSU_Y0 - 2, PSU_Y0 + PSU[1] + 2, zt - 14, zt + 2)
    inn = box(x1 - 25, x1 + 3, PSU_Y0 - 0.2, PSU_Y0 + PSU[1] + 0.2, zt - 15, zt + 0.2)
    s = out.cut(inn)
    s = s.cut(box(x1 + 2, x1 + 6, PSU_Y0 + 8, PSU_Y0 + PSU[1] - 8, zt - 15, zt - 4))   # wire exit
    for yy in (PSU_Y0 - 0.2, PSU_Y0 + PSU[1] - 0.4):        # 0.6 mm clip ribs that snap over the case top edge
        s = s.fuse(box(x1 - 24, x1 - 2, yy, yy + 0.6, zt - 14, zt - 13.4))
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
    fw, fh, ft = IEC_FLANGE
    p["IEC inlet"] = box(IEC_XC - IEC_W / 2 + 0.2, IEC_XC + IEC_W / 2 - 0.2, D - IEC_DEPTH, D, IEC_Z - IEC_H / 2 + 0.2, IEC_Z + IEC_H / 2 - 0.2).fuse(
        box(IEC_XC - fw / 2, IEC_XC + fw / 2, D, D + ft, IEC_Z - fh / 2, IEC_Z + fh / 2))
    p["ESP32-S3-Zero"] = box(S3[0], S3[0] + 23.5, Y_BP_END + 2.5, Y_BP_END + 3.7, S3[1], S3[1] + 18).fuse(
        box(S3[0] + 3, S3[0] + 20.5, Y_BP_END + 3.7, Y_BP_END + 6.9, S3[1] + 3, S3[1] + 15))   # PCB 1.2 + parts 3.2 (ASSUMPTION)
    p["Shifter board"] = box(SHIFT_X0, SHIFT_X0 + SHIFT[0], Y_BP_END + 1.0, Y_BP_END + 1.0 + SHIFT[2], SHIFT_Z0, SHIFT_Z0 + SHIFT[1])   # Pixel Shifter on 1 mm foam tape
    yf = Y_FACE + SKIN + RADAR_GAP   # simplified from HLK-LD2410C.step (real model goes into the assembly export)
    p["Buzzer SFN-1207"] = cyl(BUZ_D / 2, BUZ_H, (END + 0.1, BUZ_Y, BUZ_Z), (1, 0, 0))
    p["LD2410C"] = box(RADAR_X - 11, RADAR_X + 11, yf, yf + 1.0, RADAR_Z - 8, RADAR_Z + 8).fuse(
        box(RADAR_X - 6.4, RADAR_X + 6.4, yf - 2.0, yf + 9.5, RADAR_Z - 7.8, RADAR_Z - 5.3)).fuse(   # 5-pin header + tails
        box(RADAR_X - 9, RADAR_X + 9, yf + 1.0, yf + 2.6, RADAR_Z - 4.5, RADAR_Z + 7.5))             # parts on the back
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
    p["P11_terminal_cover_optional"] = terminal_cover()
    p["P12_light_window"] = light_window()
    p["P13_knob_left"] = knob(KNOB_X[0])
    p["P13_knob_right"] = knob(KNOB_X[1])
    return p
