"""Printability check for the shells printed lying on their back (bed at y = D, build direction -y).
Lists down-facing faces (normal +y within 45 deg) that are not on the bed."""
import model as M, sys
def check(name, s, bed_y):
    bad = []
    for f in s.Faces():
        try:
            n = f.normalAt()
        except Exception:
            continue
        if n.y > 0.75:
            bb = f.BoundingBox()
            if abs(bb.ymax - bed_y) < 0.05 and abs(bb.ymin - bed_y) < 0.05: continue
            span = min(bb.xlen, bb.zlen) if bb.xlen > 0.01 and bb.zlen > 0.01 else max(bb.xlen, bb.zlen)
            area = f.Area()
            if area > 4:
                bad.append((round(area, 1), round(bb.xmin, 1), round(bb.xmax, 1), round(bb.ymin, 1), round(bb.zmin, 1), round(bb.zmax, 1), round(span, 1)))
    bad.sort(key=lambda t: -t[0])
    print(name, len(bad))
    for b in bad[:25]: print("  area %s  x %s..%s  y %s  z %s..%s  min-span %s" % b)
for i in range(3): check(f"shell{i}", M.shell(i), M.D)
