import model, cadquery as cq, itertools, numpy as np, sys
p=model.printed(); bt=model.bought()
def clash(a,b,n=10):
    A=a.BoundingBox(); B=b.BoundingBox()
    x0,x1=max(A.xmin,B.xmin),min(A.xmax,B.xmax); y0,y1=max(A.ymin,B.ymin),min(A.ymax,B.ymax); z0,z1=max(A.zmin,B.zmin),min(A.zmax,B.zmax)
    if x1-x0<0.05 or y1-y0<0.05 or z1-z0<0.05: return 0
    c=0
    cen=lambda lo,hi:[lo+(hi-lo)*(k+0.5)/n for k in range(n)]
    for x in cen(x0,x1):
        for y in cen(y0,y1):
            for z in cen(z0,z1):
                V=cq.Vector(x,y,z)
                if a.isInside(V,-1e-3) and b.isInside(V,-1e-3): c+=1
    return c
ks=list(p)
for a,b in itertools.combinations(ks,2):
    c=clash(p[a],p[b])
    if c: print('CLASH',a,b,c)
for a in ks:
    for b in bt:
        c=clash(p[a],bt[b])
        if c: print('CLASH',a,b,c)
print('done')
