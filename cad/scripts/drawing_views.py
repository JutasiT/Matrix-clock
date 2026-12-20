import vtk, numpy as np, glob, os, sys, json
import model
from vtk.util.numpy_support import vtk_to_numpy
STL="/mnt/project-files/cad/v8/stl"
def stl(name, off):
    r=vtk.vtkSTLReader(); r.SetFileName(name); r.Update()
    t=vtk.vtkTransform(); t.Translate(*off); tf=vtk.vtkTransformPolyDataFilter(); tf.SetInputData(r.GetOutput()); tf.SetTransform(t); tf.Update()
    n=vtk.vtkPolyDataNormals(); n.SetInputData(tf.GetOutput()); n.SetFeatureAngle(35); n.Update(); return n.GetOutput()
COL={'shell':(0.40,0.40,0.43),'front':(0.95,0.95,0.93),'backplate':(0.30,0.30,0.33),'backcover':(0.33,0.33,0.36),'terminal_cover':(0.80,0.25,0.20),'light':(0.97,0.97,0.95),'knob':(0.95,0.45,0.15)}
def offsets(exploded):
    o={}
    for f in glob.glob(STL+"/*.stl"):
        n=os.path.basename(f)[:-4]; dx=dy=dz=0
        if exploded:
            seg = 0 if ('left' in n or n.endswith('_1')) else (2 if ('right' in n or n.endswith('_3')) else 1)
            dx=(-90,0,90)[seg]
            if 'front' in n: dy=-170
            if 'backplate' in n: dy=250
            if 'backcover' in n: dy=400
            if 'terminal_cover' in n: dx=60; dy=0; dz=120
            if 'light' in n: dz=90
            if 'knob' in n: dz=110
        o[n]=(dx,dy,dz)
    return o
def render(kind, W=1700, H=1150):
    ren=vtk.vtkRenderer(); rw=vtk.vtkRenderWindow(); rw.SetOffScreenRendering(1); rw.AddRenderer(ren); rw.SetSize(W,H)
    ren.SetBackground(1,1,1)
    ex = kind=="exploded"
    offs=offsets(ex); centers={}
    if kind=='detail': offs={k:v for k,v in offs.items() if 'front_middle' in k}
    for n,off in offs.items():
        pd=stl(f"{STL}/{n}.stl",off)
        key=[k for k in COL if k in n][0]
        m=vtk.vtkPolyDataMapper(); m.SetInputData(pd); a=vtk.vtkActor(); a.SetMapper(m)
        p=a.GetProperty(); p.SetColor(*COL[key]); p.SetAmbient(0.35); p.SetDiffuse(0.7); p.SetSpecular(0.1)
        ren.AddActor(a)
        fe=vtk.vtkFeatureEdges(); fe.SetInputData(pd); fe.BoundaryEdgesOn(); fe.FeatureEdgesOn(); fe.SetFeatureAngle(40); fe.ManifoldEdgesOff(); fe.NonManifoldEdgesOff(); fe.ColoringOff()
        em=vtk.vtkPolyDataMapper(); em.SetInputConnection(fe.GetOutputPort()); ea=vtk.vtkActor(); ea.SetMapper(em); ea.GetProperty().SetColor(0.1,0.1,0.1); ea.GetProperty().SetLineWidth(1.2)
        ea.GetProperty().LightingOff(); ren.AddActor(ea)
        b=pd.GetBounds(); centers[n]=((b[0]+b[1])/2,(b[2]+b[3])/2,(b[4]+b[5])/2, b)
    # bought LED panels (dark) in the exploded view
    if ex:
        for i in range(3):
            x0=model.SEGX[i][0]+(model.END if i==0 else 0)+(-90,0,90)[i]
            x0=model.X_LED0+i*160+(-90,0,90)[i]
            c=vtk.vtkCubeSource(); c.SetBounds(x0,x0+160,model.Y_PANEL+170,model.Y_BP+170,model.Z_LED0,model.Z_LED1); c.Update()
            m=vtk.vtkPolyDataMapper(); m.SetInputData(c.GetOutput()); a=vtk.vtkActor(); a.SetMapper(m); a.GetProperty().SetColor(0.12,0.3,0.18); ren.AddActor(a)
            centers[f"LED panel {i+1}"]=(x0+80,model.Y_PANEL+171,85,None)
    cam=ren.GetActiveCamera()
    if kind=="exploded":
        cam.SetFocalPoint(246,200,110); cam.SetPosition(246-1300,200-1700,110+1100); cam.SetViewUp(0,0,1); cam.ParallelProjectionOn()
        ren.ResetCamera(); cam.Zoom(1.25)
    elif kind=="front":
        cam.ParallelProjectionOn(); cam.SetFocalPoint(246,60,135); cam.SetPosition(246,-2000,135); cam.SetViewUp(0,0,1); ren.ResetCamera(); cam.Zoom(1.1)
    elif kind=="side":
        cam.ParallelProjectionOn(); cam.SetFocalPoint(246,60,135); cam.SetPosition(2500,60,135); cam.SetViewUp(0,0,1); ren.ResetCamera(); cam.Zoom(1.1)
    elif kind=="detail":
        cam.ParallelProjectionOn(); cam.SetFocalPoint(246,6,96); cam.SetPosition(246+700,6+1500,96+600); cam.SetViewUp(0,0,1); ren.ResetCamera(); cam.Zoom(1.15)
    elif kind=="left":
        cam.ParallelProjectionOn(); cam.SetFocalPoint(246,60,135); cam.SetPosition(-2500,60,135); cam.SetViewUp(0,0,1); ren.ResetCamera(); cam.Zoom(1.1)
    elif kind=="top":
        cam.ParallelProjectionOn(); cam.SetFocalPoint(246,60,135); cam.SetPosition(246,60,2500); cam.SetViewUp(0,1,0); ren.ResetCamera(); cam.Zoom(1.1)
    lights=[((1,-1,2),0.8),((-1,1,1),0.4)]
    ren.RemoveAllLights()
    for d,i in ((( -0.6,1.5,1.2),0.7),((1.5,0.5,0.8),0.45),((0,-1,0.2),0.3)):
        L=vtk.vtkLight(); L.SetLightTypeToCameraLight() if False else None; L.SetPosition(246+d[0]*1000,60+d[1]*1000,135+d[2]*1000); L.SetFocalPoint(246,60,135); L.SetIntensity(i); ren.AddLight(L)
    rw.Render()
    w2i=vtk.vtkWindowToImageFilter(); w2i.SetInput(rw); w2i.SetInputBufferTypeToRGB(); w2i.ReadFrontBufferOff(); w2i.Update()
    img=vtk_to_numpy(w2i.GetOutput().GetPointData().GetScalars()).reshape(H,W,3)[::-1].copy()
    # projections
    co=vtk.vtkCoordinate(); co.SetCoordinateSystemToWorld()
    proj={}
    for n,(x,y,z,b) in centers.items():
        co.SetValue(x,y,z); px,py=co.GetComputedDisplayValue(ren); proj[n]=(px,H-py)
    def P(x,y,z):
        co.SetValue(x,y,z); px,py=co.GetComputedDisplayValue(ren); return (px,H-py)
    extra={}
    if kind=="front":
        extra={'xl':P(0,0,0),'xr':P(model.W,0,0),'zt':P(246,0,model.H+21),'zb':P(246,0,0),'rl':P(0,0,0),'rr':P(model.W,0,0)}
    if kind=="side":
        extra={'yf':P(model.W,0,0),'yb':P(model.W,120,0),'zt':P(model.W,60,model.H+21),'zb':P(model.W,60,0),'zr':P(model.W,60,model.H)}
    np.save(f"/tmp/dv_{kind}.npy",img); json.dump({'proj':proj,'extra':extra},open(f"/tmp/dv_{kind}.json","w"))
for k in sys.argv[1:]: render(k, *( (700,560) if k=='detail' else ()))
print("ok")
