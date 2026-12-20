import numpy as np, json
from PIL import Image, ImageDraw, ImageFont
F="/usr/share/fonts/truetype/dejavu/"
f=lambda s,b=False: ImageFont.truetype(F+("DejaVuSans-Bold.ttf" if b else "DejaVuSans.ttf"),s)
SW,SH=2800,1980
sh=Image.new("RGB",(SW,SH),"white"); d=ImageDraw.Draw(sh)
d.rectangle([20,20,SW-20,SH-20],outline="black",width=4)
# exploded view
ex=Image.fromarray(np.load("/tmp/dv_exploded.npy")); J=json.load(open("/tmp/dv_exploded.json"))
OX,OY=40,90; sh.paste(ex,(OX,OY))
d.text((50,40),"EXPLODED VIEW (front left, above) - front pieces from the front, the rest from the back",font=f(30,True),fill="black")
num={'shell_left':'1','shell_middle':'2','shell_right':'3','front_left':'4','front_middle':'5','front_right':'6','backplate':'7','backcover_left':'8','backcover_middle':'9','backcover_right':'10','terminal_cover':'11','light_window':'12','knob':'13','LED panel':'B1'}
cx,cy=850,575
placed=[]
for n,(px,py) in J['proj'].items():
    k=[v for kk,v in num.items() if kk in n][0]
    x,y=px+OX,py+OY
    vx,vy=x-(cx+OX),y-(cy+OY); L=max(1,(vx*vx+vy*vy)**.5)
    bx,by=x+vx/L*95,max(130,y+vy/L*95-30)
    for (qx,qy) in placed:
        if abs(qx-bx)<65 and abs(qy-by)<65: bx-=80
    placed.append((bx,by))
    d.line([x,y,bx,by],fill="black",width=2); d.ellipse([x-5,y-5,x+5,y+5],fill="black")
    r=28 if len(k)<3 else 30
    d.ellipse([bx-r,by-r,bx+r,by+r],fill="white",outline="black",width=3)
    d.text((bx,by),k,font=f(26,True),fill="black",anchor="mm")
# ortho views with dimensions
def ortho(kind,x0,y0,scale,title,dims):
    im=Image.fromarray(np.load(f"/tmp/dv_{kind}.npy")); J=json.load(open(f"/tmp/dv_{kind}.json"))
    w,h=im.size; # crop to content
    a=np.asarray(im); ys,xs=np.where(a.min(axis=2)<250); bx0,bx1,by0,by1=xs.min()-10,xs.max()+10,ys.min()-10,ys.max()+10
    c=im.crop((bx0,by0,bx1,by1)); c=c.resize((int(c.width*scale),int(c.height*scale)),Image.LANCZOS)
    sh.paste(c,(x0,y0)); d.text((x0,y0-45),title,font=f(26,True),fill="black")
    T=lambda p:((p[0]-bx0)*scale+x0,(p[1]-by0)*scale+y0)
    E=J['extra']
    for (a_,b_,txt,horiz,off) in dims(E):
        p1,p2=T(a_),T(b_)
        if horiz:
            yy=max(p1[1],p2[1])+off; d.line([p1[0],yy,p2[0],yy],fill="black",width=2)
            for p in (p1,p2): d.line([p[0],p[1]+5,p[0],yy+10],fill="black",width=1)
            d.text(((p1[0]+p2[0])/2,yy+6),txt,font=f(22),fill="black",anchor="ma")
        else:
            xx=x0+c.width+off; d.line([xx,p1[1],xx,p2[1]],fill="black",width=2)
            for p in (p1,p2): d.line([p[0]+5,p[1],xx+10,p[1]],fill="black",width=1)
            d.text((xx+10,(p1[1]+p2[1])/2),txt,font=f(22),fill="black",anchor="lm")
ortho("front",60,1370,0.62,"FRONT (one white face)",lambda E:[(E['xl'],E['xr'],"492",True,40),(E['zb'],E['zt'],"211",False,25)])
ortho("side",1000,1370,0.62,"RIGHT (cover on the back edge)",lambda E:[(E['yf'],E['yb'],"123",True,40),(E['zb'],E['zt'],"211",False,25)])
det=Image.fromarray(np.load("/tmp/dv_detail.npy")); a_=np.asarray(det); ys,xs=np.where(a_.min(axis=2)<250)
det=det.crop((xs.min()-8,ys.min()-8,xs.max()+8,ys.max()+8)); det.thumbnail((360,420))
sh.paste(det,(1380,1400)); d.text((1380,1355),"DETAIL: (5) from behind",font=f(26,True),fill="black")
d.text((1380,1400+det.height+8),"grid inside, radar rails on top",font=f(20),fill="black")
# parts table
TX=1780; TY=60
d.text((TX,TY),"PRINTED PARTS - PETG, all fit the K1C (220x220x250)",font=f(26,True),fill="black")
rows=[("No","Part","Qty","Colour","Max size mm","Print"),
("1","Shell left + SHT40 pocket","1","black","166x120x190","back down"),
("2","Shell middle (mic, light)","1","black","160x120x190","back down"),
("3","Shell right + PSU + inlet panel","1","black","166x120x190","back down"),
("4","Front left (skin+grid)","1","white","162x11x184","face down"),
("5","Front middle + radar strip","1","white","160x11x184","face down"),
("6","Front right","1","white","162x11x184","face down"),
("7","Backplate (no. 2: ESP32 holder)","3","black","160x7x184","flat"),
("8","Back cover left","1","black","166x3x190","flat"),
("9","Back cover middle","1","black","160x3x190","flat"),
("10","Back cover right","1","black","166x3x190","flat"),
("11","Terminal cover (OPTIONAL)","1","red","38x86x16","open side down"),
("12","Light window plug","1","white","12x12x4","flange down"),
("13","Knob cap (EC11 D-shaft)","2","orange","30x30x18","top down")]
cw=[60,330,55,100,190,250]; y=TY+50
for ri,r in enumerate(rows):
    x=TX
    if ri==0: d.rectangle([TX,y-4,TX+sum(cw),y+34],fill=(230,230,230))
    for ci,c in enumerate(r):
        d.text((x+6,y),c,font=f(21,ri==0),fill="black"); x+=cw[ci]
    y+=40; d.line([TX,y-4,TX+sum(cw),y-4],fill=(180,180,180),width=1)
y+=20
d.text((TX,y),"BOUGHT PARTS (see BOM, T02)",font=f(26,True),fill="black"); y+=42
bought=["B1  3x 16x16 WS2812B panel - between front (4-6) and backplate (7)",
"B2  Mean Well LRS-50-5 - open on pads in (3), 2 cable ties",
"B3  AC-01 inlet (C14, switch, fuse) - back wall of (3), 2x M3x12",
"B4  ESP32-S3-Zero - holder on backplate 7/2, USB-C faces left",
"B5  2x EC11 encoder - nut on the top of (1) and (3), cap (13) on it",
"B6  LD2410C radar - rails in the top strip of (5), behind 0.8 mm skin",
"B7  INMP441 mic - glued in the ring under the pinholes of (2), port up",
"B8  GY-302 BH1750 - glued under window plug (12) in the top of (2)",
"B9  SHT40-M - vented pocket in (1), slides in from the back",
"B10 Pixel Shifter #6066 - foam tape in the fence next to B4 (optional)",
"B11 Piezo SFN-1207 - rails in (1), left end wall; BC337 + 2x 1k in heat-shrink"]
for b in bought: d.text((TX,y),b,font=f(20),fill="black"); y+=32
y+=16
d.text((TX,y),"HARDWARE",font=f(26,True),fill="black"); y+=42
for b in ["11x M3 heat-set insert (own), hole 4.0 x 9 ASSUMPTION (back covers)","11x M3x8 screw (back covers)","Superglue/CA for nuts in (7), radar, buzzer. Not at the joints",
          "10x M3x12 screw + 10x M3 nut (8 shell joint ribs, 2 IEC inlet flange)","6x M3x16 screw + 6x M3 nut (backplates to shell, page 5)","2x cable tie, max 4.8 mm wide (PSU hold-down)"]:
    d.text((TX,y),b,font=f(20),fill="black"); y+=32
y+=16
d.text((TX,y),"ASSEMBLY ORDER",font=f(26,True),fill="black"); y+=42
for b in ["1  Inserts in shells 1-3. Radar clicks into front (5). M3 nuts glued into (7).",
"2  Per shell piece, BEFORE joining: slide front, LED panel (B1), backplate (7)",
"    in sideways from the open joint side (left/right piece: from the inner side).",
"3  Bolt shells 1-2-3 at the ribs. NO glue at the joints (shells or fronts).",
"4  Backplates: 2x M3x16 each. PSU on pads in (3), 2 ties; inlet in back panel.",
"5  Encoders + caps, mic, light sensor, SHT40, buzzer. Wire to the ESP32.",
"6  Covers 8-10 screw onto the back edge.",
"   Service: covers off, unplug, unbolt joint, slide the stack out sideways.",
"!  First USB flash: PSU OFF. Never USB and the 5 V rail at the same time."]:
    d.text((TX,y),b,font=f(20),fill="black"); y+=32
# title block
d.rectangle([1780,SH-250,SW-40,SH-40],outline="black",width=3)
d.text((1800,SH-235),"Matrix clock - v7 assembly, page 1 of 6",font=f(34,True),fill="black")
d.text((1800,SH-185),"Units mm. Model: cad/v7/model.py (CadQuery), STEP + STL in cad/v7.",font=f(20),fill="black")
d.text((1800,SH-155),"ASSUMPTIONS: 10 mm LED pitch, LRS-50-5 99x82x30, IEC cutout 47.5x26.8 (flange holes 50?),",font=f(20),fill="black")
d.text((1800,SH-127),"EC11 6 mm D-shaft, insert hole 4.0, ESP32-S3-Zero 23.5x18. Measure first.",font=f(20),fill="black")
d.text((1800,SH-95),"Rounded corners R12. White front: colour-change to black after 0.8 mm = crisper.",font=f(20),fill="black")
d.text((1800,SH-65),"Rev v7.3 - 2026-12-20 - concept drawing, not checked against real parts",font=f(20),fill="black")
sh.save("/mnt/project-files/cad/v7/assembly_drawing_v7_p1.png")
sh.resize((1400,990)).save("/tmp/prev.png")
