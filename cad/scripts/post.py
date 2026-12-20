import numpy as np, sys
from PIL import Image, ImageFilter
v=sys.argv[1]; out=sys.argv[2]
a=np.load(f"/tmp/raw_{v}.npy").astype(np.float32)/255
im=Image.fromarray((a*255).astype(np.uint8)).resize((a.shape[1]//2,a.shape[0]//2),Image.LANCZOS)
a=np.asarray(im).astype(np.float32)/255
# bloom from saturated, bright pixels (the LEDs)
m=np.load(f"/tmp/mask_{v}.npy")
mask=np.asarray(Image.fromarray(m).resize((a.shape[1],a.shape[0]),Image.LANCZOS)).astype(np.float32)/255
small=Image.fromarray((mask*255).astype(np.uint8)).resize((a.shape[1]//4,a.shape[0]//4),Image.BILINEAR)
b1=np.asarray(small.filter(ImageFilter.GaussianBlur(4)).resize((a.shape[1],a.shape[0]),Image.BILINEAR)).astype(np.float32)/255
b2=np.asarray(small.filter(ImageFilter.GaussianBlur(14)).resize((a.shape[1],a.shape[0]),Image.BILINEAR)).astype(np.float32)/255
a=a*(1-0.25*np.clip(mask.max(axis=2,keepdims=True)*1.5,0,1))+b1*0.45+b2*0.55
# vignette + gentle tone curve + grain
h,w,_=a.shape; yy,xx=np.mgrid[0:h,0:w]
r=np.sqrt(((xx-w/2)/(w/2))**2+((yy-h/2)/(h/2))**2)
a*= (1-0.35*np.clip(r-0.4,0,1)**1.5)[...,None]
a=1-np.exp(-a*1.25)
a=a/ (1-np.exp(-1.25))
a+=np.random.default_rng(1).normal(0,0.012,a.shape)
Image.fromarray((np.clip(a,0,1)*255).astype(np.uint8)).save(out, quality=92)
