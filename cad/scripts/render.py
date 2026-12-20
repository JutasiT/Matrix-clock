import vtk, numpy as np, sys, glob, os
from pixels import time_pixels
STL="/mnt/project-files/cad/v8/stl"
W,Hh=1800,1100; SS=2
ren=vtk.vtkRenderer(); rw=vtk.vtkRenderWindow(); rw.SetOffScreenRendering(1); rw.AddRenderer(ren); rw.SetSize(W*SS,Hh*SS)
def actor_from_poly(poly,color,amb=0.15,dif=0.8,spec=0.25,specp=20):
    m=vtk.vtkPolyDataMapper(); m.SetInputData(poly); a=vtk.vtkActor(); a.SetMapper(m)
    p=a.GetProperty(); p.SetColor(*color); p.SetAmbient(amb); p.SetDiffuse(dif); p.SetSpecular(spec); p.SetSpecularPower(specp)
    p.SetInterpolationToPhong(); ren.AddActor(a); return a
def stl(name):
    r=vtk.vtkSTLReader(); r.SetFileName(name); r.Update()
    n=vtk.vtkPolyDataNormals(); n.SetInputData(r.GetOutput()); n.SetFeatureAngle(35); n.SplittingOn(); n.Update(); return n.GetOutput()
def boxpoly(x0,x1,y0,y1,z0,z1):
    c=vtk.vtkCubeSource(); c.SetBounds(x0,x1,y0,y1,z0,z1); c.Update(); return c.GetOutput()
BLACK=(0.045,0.045,0.05); ORANGE=(0.95,0.36,0.06); WHITE=(0.88,0.88,0.86); RED=(0.70,0.06,0.07)
col={'shell':BLACK,'front':(0.50,0.50,0.49),'backplate':BLACK,'backcover':BLACK,'mains':RED,'terminal':RED,'light':WHITE,'knob':ORANGE}
for f in sorted(glob.glob(STL+"/*.stl")):
    key=[k for k in col if k in os.path.basename(f)][0]
    spec=0.35 if key in ('knob',) else 0.2
    actor_from_poly(stl(f),col[key],spec=spec)
# ---- display: lit diffuser cells ----
pix=time_pixels()
pts=vtk.vtkPoints(); polys=vtk.vtkCellArray(); colors=vtk.vtkUnsignedCharArray(); colors.SetNumberOfComponents(3)
def quad(x0,x1,z0,z1,y,c):
    i=pts.GetNumberOfPoints()
    for (x,z) in ((x0,z0),(x1,z0),(x1,z1),(x0,z1)): pts.InsertNextPoint(x,y,z)
    polys.InsertNextCell(4,[i,i+1,i+2,i+3]); colors.InsertNextTuple3(*[int(max(0,min(255,v*255))) for v in c])
X0=6.0; Z0=5.0
for cx in range(48):
    for row in range(16):
        x=X0+cx*10; z=Z0+(15-row)*10
        c=pix.get((cx,row))
        if c: quad(x+0.8,x+9.2,z+0.8,z+9.2,0.97,tuple(min(1,v*1.0) for v in c))
pd=vtk.vtkPolyData(); pd.SetPoints(pts); pd.SetPolys(polys); pd.GetCellData().SetScalars(colors)
m=vtk.vtkPolyDataMapper(); m.SetInputData(pd); m.SetScalarModeToUseCellData(); a=vtk.vtkActor(); a.SetMapper(m)
a.GetProperty().SetAmbient(1.0); a.GetProperty().SetDiffuse(0.0); a.GetProperty().LightingOff(); ren.AddActor(a)
# ---- room: oak TV stand (textured), wall, wall-mounted TV ----
import numpy as _np
from vtk.util.numpy_support import numpy_to_vtk as _n2v
def tex_plane(x0,x1,y0,y1,z,img,rep=(1,1),amb=0.25,spec=0.15,opacity=1.0):
    ps=vtk.vtkPlaneSource(); ps.SetOrigin(x0,y0,z); ps.SetPoint1(x1,y0,z); ps.SetPoint2(x0,y1,z); ps.Update()
    tc=ps.GetOutput().GetPointData().GetTCoords()
    for k in range(tc.GetNumberOfTuples()):
        u,v=tc.GetTuple2(k); tc.SetTuple2(k,u*rep[0],v*rep[1])
    h,w,c=img.shape; vi=vtk.vtkImageData(); vi.SetDimensions(w,h,1)
    arr=_n2v(img[::-1].reshape(-1,c).copy(),deep=True,array_type=vtk.VTK_UNSIGNED_CHAR); arr.SetNumberOfComponents(c); vi.GetPointData().SetScalars(arr)
    t=vtk.vtkTexture(); t.SetInputData(vi); t.InterpolateOn(); t.RepeatOn()
    m=vtk.vtkPolyDataMapper(); m.SetInputData(ps.GetOutput()); a=vtk.vtkActor(); a.SetMapper(m); a.SetTexture(t)
    p=a.GetProperty(); p.SetAmbient(amb); p.SetDiffuse(0.85); p.SetSpecular(spec); p.SetSpecularPower(30); p.SetOpacity(opacity); ren.AddActor(a); return a
rng=_np.random.default_rng(3)
wx=_np.linspace(0,1,2048)[None,:]; wy=_np.linspace(0,1,512)[:,None]
from PIL import Image as _I, ImageFilter as _F
n=rng.normal(0,1,(512,64)); n=_np.asarray(_I.fromarray(((n-n.min())/(n.max()-n.min())*255).astype(_np.uint8)).resize((2048,512),_I.BICUBIC)).astype(float)/255
streak=rng.normal(0,1,(512,1))*0.5
grain=0.86+0.10*(n-0.5)*2+0.05*streak+rng.normal(0,0.02,(512,2048))
base=_np.array([118,82,52])[None,None,:]
wood=_np.clip(base*grain[...,None],0,255).astype(_np.uint8)
tex_plane(-700,1200,-300,300,0,wood.transpose(1,0,2).copy(),rep=(1,1))
actor_from_poly(boxpoly(-700,1200,-300,300,-40,-0.2),(0.30,0.20,0.12),amb=0.2,spec=0.05)
# soft contact shadow under the clock
sh=_np.zeros((256,256,4),_np.uint8); yy,xx=_np.mgrid[0:256,0:256]
d=_np.maximum(_np.abs(xx-128)/128,_np.abs(yy-128)/128)
sh[...,3]=(_np.clip((1-d)/0.25,0,1)**1.5*200).astype(_np.uint8)
tex_plane(-25,517,-20,145,0.3,sh,amb=1,spec=0)
actor_from_poly(boxpoly(-1500,2000,330,350,-400,1600),(0.52,0.50,0.47),amb=0.35,spec=0.0)
actor_from_poly(boxpoly(-330,830,300,330,330,980),(0.015,0.015,0.02),spec=0.6,specp=80)   # TV on the wall
actor_from_poly(boxpoly(-322,822,299,300.5,338,972),(0.03,0.035,0.045),spec=0.9,specp=120)  # glass
ren.SetBackground(0.08,0.08,0.09)
# lights: warm key from upper left, cool fill, dim ambient = evening room
for pos,c,i in (((-700,-600,1000),(1.0,0.86,0.70),0.65),((1200,-500,350),(0.70,0.78,1.0),0.25),((246,-900,150),(1,1,1),0.18)):
    L=vtk.vtkLight(); L.SetPosition(*pos); L.SetFocalPoint(246,60,100); L.SetColor(*c); L.SetIntensity(i); L.SetPositional(False); ren.AddLight(L)
G=vtk.vtkLight(); G.SetPositional(True); G.SetPosition(246,-25,90); G.SetFocalPoint(246,-300,-20); G.SetConeAngle(80); G.SetColor(0.75,0.85,0.75); G.SetIntensity(0.55); G.SetAttenuationValues(1,0.002,0.00002); ren.AddLight(G)
cam=ren.GetActiveCamera()
view=sys.argv[1] if len(sys.argv)>1 else "front"
if view=="front":
    cam.SetPosition(-260,-900,330); cam.SetFocalPoint(255,60,135); cam.SetViewAngle(29)
else:
    cam.SetPosition(820,-560,620); cam.SetFocalPoint(250,60,150); cam.SetViewAngle(30)
cam.SetViewUp(0,0,1)
ren.ResetCameraClippingRange()
rw.Render()
def grab():
    w2i=vtk.vtkWindowToImageFilter(); w2i.SetInput(rw); w2i.SetInputBufferTypeToRGB(); w2i.ReadFrontBufferOff(); w2i.Update()
    from vtk.util.numpy_support import vtk_to_numpy
    return vtk_to_numpy(w2i.GetOutput().GetPointData().GetScalars()).reshape(Hh*SS,W*SS,3)[::-1].copy()
img0=grab()
acts=ren.GetActors(); acts.InitTraversal()
for k in range(acts.GetNumberOfItems()):
    ac=acts.GetNextActor()
    if ac is not a:
        ac.GetProperty().SetColor(0,0,0); ac.GetProperty().SetAmbient(0); ac.GetProperty().SetDiffuse(0); ac.GetProperty().SetSpecular(0); ac.SetTexture(None)
ren.SetBackground(0,0,0)
for k in range(colors.GetNumberOfTuples()):
    c=colors.GetTuple3(k)
    if max(c)-min(c)<10 and max(c)<60: colors.SetTuple3(k,0,0,0)
colors.Modified(); rw.Render(); np.save(f"/tmp/mask_{view}.npy",grab())
np.save(f"/tmp/raw_{view}.npy",img0); print("done")
raise SystemExit
w2i=vtk.vtkWindowToImageFilter(); w2i.SetInput(rw); w2i.SetInputBufferTypeToRGB(); w2i.ReadFrontBufferOff(); w2i.Update()
from vtk.util.numpy_support import vtk_to_numpy
img=vtk_to_numpy(w2i.GetOutput().GetPointData().GetScalars()).reshape(Hh*SS,W*SS,3)[::-1]
np.save(f"/tmp/raw_{view}.npy",img); print(img.shape, img.mean())
