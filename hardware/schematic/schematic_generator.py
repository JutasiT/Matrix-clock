import html
W,H=1680,1188
IX0,IY0,IX1,IY1=40,40,1640,1148
COLW=(IX1-IX0)/8; ROWH=(IY1-IY0)/6
def zone(x,y): return f"{'ABCDEF'[int((y-IY0)//ROWH)]}{int((x-IX0)//COLW)+1}"
def zr(s,x,y): return f"/{s}.{zone(x,y)}"
E=html.escape
class Sh:
    def __init__(s,no,title): s.no=no;s.title=title;s.o=[]
    def a(s,t): s.o.append(t)
    def L(s,*pts,c='w',dash=False):
        p=' '.join(f'{x},{y}' for x,y in zip(pts[::2],pts[1::2]))
        s.a(f'<polyline class="{c}{" dsh" if dash else ""}" points="{p}"/>')
    def T(s,x,y,t,sz=15,an='start',b=False,rot=None,cls=''):
        tr=f' transform="rotate({rot} {x} {y})"' if rot else ''
        s.a(f'<text x="{x}" y="{y}" font-size="{sz}" text-anchor="{an}"{" font-weight=\"700\"" if b else ""}{tr} class="{cls}">{E(t)}</text>')
    def dot(s,x,y): s.a(f'<circle cx="{x}" cy="{y}" r="5" class="fd"/>')
    def term(s,x,y): s.a(f'<circle cx="{x}" cy="{y}" r="6" class="tm"/>')
    def box(s,x,y,w,h,tag,lines,dash=False):
        s.a(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" class="bx{" dsh" if dash else ""}"/>')
        s.T(x,y-10,tag,19,b=True,cls='tag')
        for i,l in enumerate(lines): s.T(x+w/2,y+h/2-(len(lines)-1)*11+i*22,l,15,'middle',cls='sub' if i else '')
    def wn(s,x,y,n,rot=None): s.T(x,y,n,13,'middle',rot=rot,cls='wn')
    def gnd(s,x,y):
        s.L(x,y,x,y+14); s.L(x-14,y+14,x+14,y+14); s.L(x-9,y+20,x+9,y+20); s.L(x-4,y+26,x+4,y+26)
    def flag(s,x,y,label,ref,right=True):
        w=max(len(label),len(ref))*8.5+20
        if right:
            s.a(f'<polygon class="fl" points="{x},{y} {x+12},{y-16} {x+w},{y-16} {x+w},{y+16} {x+12},{y+16}"/>')
            s.T(x+16,y-2,label,13,b=True); s.T(x+16,y+12,ref,11,cls='sub')
        else:
            s.a(f'<polygon class="fl" points="{x},{y} {x-12},{y-16} {x-w},{y-16} {x-w},{y+16} {x-12},{y+16}"/>')
            s.T(x-w+6,y-2,label,13,b=True); s.T(x-w+6,y+12,ref,11,cls='sub')
    def vflag(s,x,y,label,ref):
        s.T(x+4,y+6,f'{label}  {ref}',13,rot=90)
    def fuse(s,x,y,tag,val,vert=False):
        if vert:
            s.a(f'<rect x="{x-9}" y="{y-22}" width="18" height="44" class="bx"/>'); s.L(x,y-22,x,y+22)
            s.T(x+16,y-4,tag,15,b=True,cls='tag'); s.T(x+16,y+14,val,12,cls='sub')
        else:
            s.a(f'<rect x="{x-22}" y="{y-9}" width="44" height="18" class="bx"/>'); s.L(x-22,y,x+22,y)
            s.T(x,y-16,tag,15,'middle',b=True,cls='tag'); s.T(x,y+28,val,12,'middle',cls='sub')
    def res(s,x,y,tag,val):
        s.a(f'<rect x="{x-24}" y="{y-9}" width="48" height="18" class="bx"/>')
        s.T(x,y-16,tag,15,'middle',b=True,cls='tag'); s.T(x,y+28,val,12,'middle',cls='sub')
    def cap(s,x,y1,y2,tag,val,pol=False):
        m=(y1+y2)/2
        s.L(x,y1,x,m-5); s.L(x-16,m-5,x+16,m-5); s.L(x-16,m+5,x+16,m+5); s.L(x,m+5,x,y2)
        if pol: s.T(x-26,m-8,'+',15)
        s.T(x+24,m-2,tag,15,b=True,cls='tag'); s.T(x+24,m+15,val,12,cls='sub')
    def frame(s,total):
        o=[]
        o.append(f'<rect x="20" y="20" width="{W-40}" height="{H-40}" class="fr2"/>')
        o.append(f'<rect x="{IX0}" y="{IY0}" width="{IX1-IX0}" height="{IY1-IY0}" class="fr"/>')
        for i in range(8):
            cx=IX0+COLW*(i+.5)
            for yy in (33,H-26): o.append(f'<text x="{cx}" y="{yy}" font-size="13" text-anchor="middle">{i+1}</text>')
            if i: 
                xx=IX0+COLW*i
                o.append(f'<line x1="{xx}" y1="20" x2="{xx}" y2="{IY0}" class="w"/><line x1="{xx}" y1="{IY1}" x2="{xx}" y2="{H-20}" class="w"/>')
        for j in range(6):
            cy=IY0+ROWH*(j+.5)
            for xx in (30,W-30): o.append(f'<text x="{xx}" y="{cy+5}" font-size="13" text-anchor="middle">{"ABCDEF"[j]}</text>')
            if j:
                yy=IY0+ROWH*j
                o.append(f'<line x1="20" y1="{yy}" x2="{IX0}" y2="{yy}" class="w"/><line x1="{IX1}" y1="{yy}" x2="{W-20}" y2="{yy}" class="w"/>')
        # title block
        x0,y0,x1,y1=1000,1010,IX1,IY1
        o.append(f'<rect x="{x0}" y="{y0}" width="{x1-x0}" height="{y1-y0}" class="tb"/>')
        cells=[(x0,y0,250,46,'Project','Matrix clock'),(x0+250,y0,390,46,'Sheet title',s.title),
               (x0,y0+46,250,46,'Drawing no.','MC-EL-001'),(x0+250,y0+46,130,46,'Sheet',f'{s.no} / {total}'),(x0+380,y0+46,90,46,'Rev','K'),(x0+470,y0+46,170,46,'Date','2026-12-20'),
               (x0,y0+92,250,46,'Drawn / checked','Claude / not checked'),(x0+250,y0+92,390,46,'Status','CANDIDATE, not released for build')]
        for x,y,w,h,k,v in cells:
            o.append(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" class="tc"/>')
            o.append(f'<text x="{x+8}" y="{y+15}" font-size="11" class="sub">{E(k)}</text><text x="{x+8}" y="{y+37}" font-size="17" font-weight="700">{E(v)}</text>')
        o.append(f'<text x="{x0+8}" y="{y0-10}" font-size="12" class="sub">Tags per IEC 81346-2 letter codes · symbols IEC 60617 style · zones: sheet.row+column</text>')
        return ''.join(o)
    def svg(s,total,aria):
        return (f'<figure class="sheet" id="sheet-{s.no}"><svg viewBox="0 0 {W} {H}" role="img" aria-label="{E(aria)}">'
                + s.frame(total) + ''.join(s.o) + '</svg></figure>')

TOT=4
# ---------- coordinates shared ----------
S1_5V=(1500,320); S1_0V=(1500,460)
S2_5V=(280,140); S2_0V=(280,200)
S3_5V=(290,110); S3_33=(290,150); S3_0V=(290,200)
K1X=480; gp={} # gpio -> y on sheet2
# ---------- SHEET 1 ----------
s1=Sh(1,'Power supply 230 V AC / 5 V DC')
s1.a('<rect x="80" y="110" width="720" height="560" class="zone"/>')
s1.T(92,135,'230 V: open PSU at right end, optional terminal cover; power on only with back covers on',13,cls='warn')
# incoming cord
for y,n in ((300,'L'),(360,'N'),(420,'PE')):
    s1.L(100,y,190,y); s1.T(100,y-8,n,14,b=True)
s1.T(100,540,'-W1  IEC C13 mains cord',14,b=True); s1.T(100,560,'Schuko to C13, 3x1 mm², 3 m (AK-PC-06C)',12,cls='sub')
s1.box(170,220,290,250,'-X1',[],dash=True)
s1.T(178,460,'AC-01 IEC C14 inlet, switch + fuse holder',12,cls='sub')
for y in (300,360,420): s1.term(190,y)
s1.fuse(260,300,'-F1','5x20 T1A (CANDIDATE)')
s1.L(196,300,238,300); s1.L(282,300,330,300)
# switch -Q1 two pole (verify)
for y in (300,360):
    s1.L(330,y,345,y); s1.L(345,y,385,y-18); s1.L(390,y,440,y); s1.term(440,y)
s1.L(196,360,330,360)
s1.L(365,288,365,350,c='w',dash=True)
s1.T(352,262,'-Q1',15,b=True,cls='tag'); s1.T(352,278,'mains switch (poles: verify)',11,cls='sub')
s1.L(196,420,440,420); s1.term(440,420)
# to T1
s1.L(446,300,560,300); s1.wn(505,292,'101')
s1.L(446,360,560,360); s1.wn(505,352,'102')
s1.L(446,420,560,420); s1.wn(505,412,'103 PE')
s1.box(560,250,200,300,'-T1',['LRS-50-5','Mean Well','5 V DC / 10 A'])
for y,t in ((300,'AC/L'),(360,'AC/N'),(420,'FG ⏚')): s1.T(568,y+5,t,12)
s1.T(752,325,'+V',12,'end'); s1.T(752,465,'-V',12,'end')
# PE symbol
s1.L(520,420,520,450); s1.dot(520,420); s1.gnd(520,450); s1.T(540,480,'PE',12,cls='sub')
# DC out
s1.L(760,320,818,320); s1.wn(785,312,'104')
s1.fuse(840,320,'-F2','5 V fuse, rating OPEN')
s1.L(862,320,S1_5V[0],320); s1.T(900,310,'+5V',14,b=True,cls='p5')
s1.L(760,460,S1_0V[0],460); s1.T(900,452,'0V',14,b=True)
s1.a('<polyline class="pw" points="862,320 1500,320"/>')
s1.dot(960,320); s1.dot(960,460); s1.cap(960,320,460,'','',pol=True); s1.T(950,410,'-C1',15,'end',b=True); s1.T(950,428,'1000 µF 10 V',12,'end',cls='sub')
# panels power
px=[1020,1180,1340]
for i,x in enumerate(px):
    s1.box(x,620,150,140,f'-P{i+1}',['WS2812B 16×16','power input'])
    a,b=x+40,x+110
    s1.L(a,320,a,620,c='pw'); s1.dot(a,320); s1.L(b,460,b,620); s1.dot(b,460)
    s1.T(a,640,'+5V',11,'middle'); s1.T(b,640,'GND',11,'middle')
    s1.wn(a-12,560,f'{110+2*i}',rot=-90); s1.wn(b-12,560,f'{111+2*i}',rot=-90)
# xrefs
s1.flag(S1_5V[0],320,'+5V',f'→ {zr(2,*S2_5V)}  {zr(3,*S3_5V)}')
s1.flag(S1_0V[0],460,'0V',f'→ {zr(2,*S2_0V)}  {zr(3,*S3_0V)}')
s1.T(1000,800,'Panel data in/out: see sheet 2',13,cls='sub')
notes1=['Notes',
'1. -F1 5x20 mm T1A time-lag (CANDIDATE): LRS-50 input 0.56 A typ. at 230 V, inrush 45 A cold (datasheet).',
'2. -F2 rating follows the firmware current cap (about 8 A, CANDIDATE). Rating and fuse holder OPEN.',
'3. Class I device (IEC 61140 cl. 7.2): Mean Well says FG must be earthed. PE from -X1 to -T1 FG; keep the 3-pin C14 inlet.',
'4. Each panel gets its own +5V / GND pair from the distribution point (power injection).',
'5. -C1 sits at the panel power distribution point. Wire sizes OPEN (follow -F2).',
'6. -T1 pin order: check the terminal print on the unit before wiring.']
for i,t in enumerate(notes1): s1.T(80,860+i*22,t,14 if i else 15,b=(i==0))

# ---------- SHEET 2 ----------
s2=Sh(2,'Controller and LED data chain')
s2.L(280,140,1580,140,c='pw'); s2.L(280,200,1580,200)
s2.flag(280,140,'+5V',f'from {zr(1,*S1_5V)}',right=False); s2.flag(280,200,'0V',f'from {zr(1,*S1_0V)}',right=False)
s2.box(160,320,320,600,'-K1',['ESP32-S3-Zero','(Waveshare)'])
# power pins top
s2.L(300,140,300,320,c='pw'); s2.dot(300,140); s2.T(300,340,'5V',12,'middle'); s2.wn(288,260,'201',rot=-90)
s2.L(360,200,360,320); s2.dot(360,200); s2.T(360,340,'GND',12,'middle'); s2.wn(348,260,'202',rot=-90)
s2.L(440,320,440,260); s2.T(440,340,'3V3',12,'middle'); s2.flag(440,260,'3V3',f'→ {zr(3,*S3_33)}')
LEDG=1
pins=[(1,'LED DATA','-X2 → -R1',None),(2,'I2C SDA','-B2, -B4','B2s'),(3,'I2C SCL','-B2, -B4','B2c'),
      (44,'UART RX','-B1 Tx','B1t'),(43,'UART TX','-B1 Rx','B1r'),(7,'RADAR OUT','-B1','B1o'),
      (4,'I2S SCK','-B3','B3k'),(5,'I2S WS','-B3','B3w'),(6,'I2S SD','-B3','B3d'),
      (8,'KNOB1 S1 (A)','-S1','S1c'),(9,'KNOB1 S2 (B)','-S1','S1d'),(10,'KNOB1 KEY','-S1','S1s'),
      (11,'KNOB2 S1 (A)','-S2','S2c'),(12,'KNOB2 S2 (B)','-S2','S2d'),(13,'KNOB2 KEY','-S2','S2s')]
S3POS={}
PWRL={'-B1':'5 VCC','-B2':'VIN','-B3':'VDD','-S1':'VCC','-S2':'VCC','-B4':'VCC'}
# sheet3 device layout
dev3=[('-B1',['LD2410C','24 GHz radar'],'5V',[('1 Tx','B1t'),('2 Rx','B1r'),('3 OUT','B1o')],None),
      ('-B2',['GY-302','BH1750 light'],'3V3',[('SDA','B2s'),('SCL','B2c')],'ADDR'),
      ('-B3',['INMP441','I2S microphone'],'3V3',[('SCK','B3k'),('WS','B3w'),('SD','B3d')],'L/R'),
      ('-S1',['EC11B-RTM','knob 1'],'3V3',[('S1','S1c'),('S2','S1d'),('KEY','S1s')],None),
      ('-S2',['EC11B-RTM','knob 2'],'3V3',[('S1','S2c'),('S2','S2d'),('KEY','S2s')],None),
      ('-B4',['SHT40-M','temp + humidity'],'3V3',[('SDA','B4s'),('SCL','B4c')],None)]
bx0=[320,535,750,965,1180,1395]
for (tag,_,_,sigs,_),x in zip(dev3,bx0):
    for j,(n,k) in enumerate(sigs): S3POS[k]=(x+25+j*55,520)
for i,(g,sig,to,key) in enumerate(pins):
    y=420 if g==LEDG else 500+(i-1)*29
    gp[g]=y
    s2.T(472,y+5,f'GPIO{g}',12,'end')
    if g!=LEDG:
        s2.L(480,y,560,y); s2.wn(520,y-5,f'{203+i}')
        s2.flag(560,y,f'{sig} → {to}',zr(3,*S3POS[key]) if key else '')
s2.T(176,905,'USB: internal, for flashing only',12,cls='sub')
# K2 ready-made shifter board
s2.box(760,360,200,260,'-K2',[],dash=True); s2.T(860,510,'OPTIONAL, not fitted',14,'middle',b=True); s2.T(860,530,'Adafruit Pixel Shifter',15,'middle'); s2.T(860,552,'#6066 (74HCT2G34)',15,'middle',cls='sub')
# bypass link -X2 (fitted while -K2 is not fitted)
s2.dot(745,420); s2.L(745,420,745,730,840,730); s2.a('<circle cx="850" cy="730" r="6" class="bx"/><circle cx="890" cy="730" r="6" class="bx"/>'); s2.L(844,724,896,724)
s2.L(900,730,1020,730,1020,420); s2.dot(1020,420); s2.wn(795,722,'224'); s2.wn(960,722,'225')
s2.T(870,755,'-X2 bypass link (fitted)',13,'middle',b=True)
s2.L(480,420,760,420); s2.wn(620,412,'203'); s2.T(768,425,'DAT',12)
s2.L(820,360,820,310); s2.L(820,310,850,310); s2.flag(850,310,'3V3',zr(2,440,260)); s2.T(820,378,'V',12,'middle')
s2.L(900,360,900,200); s2.dot(900,200); s2.T(900,378,'G',12,'middle')
s2.T(768,445,'CLK → G',12)
s2.T(952,425,'D5',12,'end'); s2.T(952,445,'!D5  n.c.',12,'end'); s2.T(952,465,'C5  n.c.',12,'end')
s2.T(1040,650,'-K2: V = logic supply 3V3; board makes its own 5 V for D5 (Adafruit guide).',12,cls='sub')
s2.T(1040,668,'Unused CLK tied to G. Wires to DAT and D5 only when -K2 is fitted.',12,cls='sub')
# R1 + panels
s2.L(960,420,1046,420); s2.wn(1003,412,'220'); s2.res(1070,420,'-R1','330 Ω'); s2.L(1094,420,1140,420); s2.wn(1117,412,'221')
for i,x in enumerate((1140,1290,1440)):
    s2.box(x,360,120,200,f'-P{i+1}',['16×16',f'panel {i+1}'])
    s2.T(x+6,425,'DIN',11); s2.T(x+114,425,'DOUT',11,'end')
s2.L(1260,420,1290,420); s2.wn(1275,412,'222'); s2.L(1410,420,1440,420); s2.wn(1425,412,'223')
s2.T(1500,590,'-P3 DOUT: not connected',12,'middle',cls='sub')
s2.T(1140,600,f'Panel power: {zr(1,1000,620)}, {zr(1,1170,620)}, {zr(1,1340,620)}',12,cls='sub')
notes2=['Notes',
'1. -K1 Waveshare ESP32-S3-Zero: all 15 edge pins used (GPIO1–13, 43, 44).',
'    GPIO14: optional buzzer (/3). Spare: pads GPIO15, 16; back pads GPIO17, 18, 38–42 (GPIO45 strapping: keep low).',
'2. Not used: GPIO0 (BOOT), 19/20 (USB), 21 (onboard RGB LED), 26–37 (flash/PSRAM).',
'3. 5V pad = USB VBUS, no diode: never plug USB in while -T1 is on (back-feeds the PC).',
'    Flash with -T1 switched off, then update over Wi-Fi (OTA).',
'4. GPIO43 (U0TXD) has a 499 Ω series resistor on the board; it also prints the boot log.',
'5. -R1 next to -P1 DIN. Data and GND run together to -P1.',
'6. All S3 pins are 3.3 V only. Pinout: Waveshare docs + DeepBlueEmbedded pinout page.',
'7. -K2 optional: build with -X2 fitted. To add -K2 later, remove -X2 first (else D5 shorts GPIO1).']
for i,t in enumerate(notes2): s2.T(80,990-len(notes2)*22+i*22+30 if False else 860+i*22,t,14 if i else 15,b=(i==0)) if False else None
for i,t in enumerate(notes2): s2.T(880,780+i*22,t,13 if i else 15,b=(i==0))

# ---------- SHEET 3 ----------
s3=Sh(3,'Sensors and control knobs')
s3.L(290,110,1600,110,c='pw'); s3.L(290,150,1600,150,c='p3'); s3.L(290,200,1600,200)
s3.flag(290,110,'+5V',f'from {zr(1,*S1_5V)}',right=False)
s3.flag(290,150,'3V3',f'from -K1 {zr(2,400,260)}',right=False)
s3.flag(290,200,'0V',f'from {zr(1,*S1_0V)}',right=False)
wn=301
for (tag,lines,pw,sigs,tie),x in zip(dev3,bx0):
    s3.box(x,300,185,220,tag,lines)
    pa,ga=x+45,x+140
    ry=110 if pw=='5V' else 150
    s3.L(pa,ry,pa,300,c='pw' if pw=='5V' else 'p3'); s3.dot(pa,ry); s3.T(pa,318,PWRL[tag],12,'middle')
    s3.wn(pa-12,250,str(wn),rot=-90); wn+=1
    s3.L(ga,200,ga,300); s3.dot(ga,200); s3.T(ga,318,'4 GND' if tag=='-B1' else 'GND',12,'middle'); s3.wn(ga-12,250,str(wn),rot=-90); wn+=1
    for j,(n,k) in enumerate(sigs):
        sx=x+25+j*55; s3.T(sx,512,n,12,'middle'); s3.L(sx,520,sx,590); s3.wn(sx-10,560,str(wn),rot=-90); wn+=1
        g=[p for p in pins if p[3]==k or (k[:2]=='B4' and p[3]=='B2'+k[2])][0]
        s3.vflag(sx,600,f'→ -K1 GPIO{g[0]}',zr(2,560,gp[g[0]]))
    if tie:
        tx=x+160; s3.T(tx,512,tie,12,'middle'); s3.L(tx,520,tx,550); s3.gnd(tx,550)
s3.T(100,360-0,'',1)
loc=[('-B4','sealed slotted pocket, low at back of left end wall, away from -T1'),('-B1','behind 0.8 mm white front skin, 22 mm strip above LED field (not behind panels: copper blocks 24 GHz)'),('-B2','faces up through white window plug in the top'),('-B3','front plinth, pinholes'),('-S1','top of house'),('-S2','top of house')]
notes3=['Notes',
'1. Pin names checked against docs (rev D): LD2410C datasheet table 1, GY-302 Hestore page, INMP441 datasheet,',
'    EC11 module S1/S2/KEY per Tamás. SHT40-M and INMP441-M module silkscreen still to confirm on the parts.',
'2. -S1/-S2 module supply goes to 3V3, never 5V, even if marked 5V: its pull-ups would put 5 V on ESP32 pins.',
'3. -B1 LD2410C: VCC 5 V, IO 3.3 V, UART 256000 baud (Hi-Link datasheet). All 3 signal pins wired again (rev F).',
'4. -B2 ADDR to 0V gives I2C address 0x23 (BH1750 datasheet). -B3 L/R to 0V selects the left channel.',
'5. -B4 SHT40 (I2C 0x44, Sensirion datasheet) shares the I2C bus with -B2. Sits in a pocket sealed from the warm inside air.',
'6. Locations (house v4 enclosure, CANDIDATE):',]+[f'      {a}: {b}' for a,b in loc]
for i,t in enumerate(notes3): s3.T(80,800+i*22,t,13 if i else 15,b=(i==0))
# optional buzzer -B5 (rev K, pending Tamas OK)
s3.a('<rect x="1010" y="745" width="625" height="235" class="bx dsh"/>')
s3.T(1022,767,'OPTIONAL buzzer (CANDIDATE, pending OK): passive piezo, PWM tones',13,b=True)
s3.flag(1100,800,'+5V',f'from {zr(1,*S1_5V)}',right=False); s3.L(1100,800,1330,800,1330,815,c='pw'); s3.dot(1270,800); s3.wn(1160,792,'330')
s3.a('<rect x="1310" y="815" width="40" height="50" class="bx"/>'); s3.T(1330,846,'P',14,'middle',b=True)
s3.T(1362,836,'-B5',15,b=True,cls='tag'); s3.T(1362,854,'SFN-1207PA5.0',12,cls='sub')
s3.L(1270,800,1270,815,c='pw'); s3.a('<rect x="1261" y="815" width="18" height="50" class="bx"/>'); s3.L(1270,865,1270,880)
s3.T(1252,836,'-R4',15,'end',b=True,cls='tag'); s3.T(1252,854,'1 kΩ (bleed)',12,'end',cls='sub')
s3.L(1330,865,1330,895); s3.L(1270,880,1330,880); s3.dot(1330,880); s3.wn(1345,885,'331')
s3.L(1315,895,1315,935); s3.L(1315,905,1330,895); s3.L(1315,925,1330,935,1330,950)
s3.a('<polygon points="1330,935 1320,933 1326,926" class="fd"/>'); s3.gnd(1330,950)
s3.T(1345,915,'-Q2',15,b=True,cls='tag'); s3.T(1345,933,'BC337-40 NPN',12,cls='sub')
s3.L(1264,915,1315,915); s3.res(1240,915,'-R3','1 kΩ'); s3.L(1120,915,1216,915); s3.wn(1170,907,'332'); s3.wn(1290,907,'333')
s3.flag(1120,915,'GPIO14','← -K1 pad',right=False)
s3.T(1460,880,'No diode needed: piezo,',12,cls='sub'); s3.T(1460,898,'not magnetic. -R4 discharges',12,cls='sub'); s3.T(1460,916,'the piezo between pulses.',12,cls='sub')


# ---------- SHEET 4 ----------
s4=Sh(4,'Device list and GPIO map')
devs=[('-W1','Mains cord','Schuko–C13 3x1 mm² 3 m','AK-PC-06C','behind house','1'),
('-X1','Mains inlet','AC-01 C14 inlet, switch + fuse holder','AC-01','back panel, right shell','1'),
('-F1','Mains fuse','5x20 T1A glass','5x20 T 1A','in -X1','1'),
('-Q1','Mains switch','part of AC-01','AC-01','in -X1','1'),
('-T1','AC/DC power supply','Mean Well LRS-50-5, 5 V 10 A','LRS-50-5','right end, pads + 2 cable ties','1'),
('-F2','5 V fuse','rating + holder OPEN','5 V fuse row','5 V side','1'),
('-C1','Bulk capacitor','1000 µF 10 V low-ESR','1000 µF','5 V distribution','1'),
('-K1','Controller','Waveshare ESP32-S3-Zero','S3-Zero','middle backplate','2'),
('-K2','Level shifter (OPTIONAL, later)','Adafruit Pixel Shifter #6066','not bought','middle backplate, mount kept','2'),
('-X2','Data bypass link','wire link / 2-pin jumper','owned','next to -K2 mount','2'),
('-R1','Data series resistor','330 Ω','330 Ω row','at -P1 DIN','2'),
('-P1..-P3','LED panels','WS2812B 16×16 (TavIR T39971)','matrix ×3','front wall','1, 2'),
('-B1','Presence radar','Hi-Link LD2410C','LD2410C','front strip above LEDs','3'),
('-B2','Light sensor','GY-302 (BH1750)','GY-302','top window plug','3'),
('-B3','Microphone','INMP441 module','INMP441-M','front plinth','3'),
('-S1, -S2','Rotary knobs','EC11B-RTM module ×2','EC11B-RTM ×2','top of house','3'),
('-B4','Temp + humidity','SHT40-M module (Sensirion SHT40)','SHT40-M','left end wall pocket','3'),
('-B5, -Q2','Buzzer (OPTIONAL)','SFN-1207PA5.0 piezo + BC337-40','buzzer rows','OPEN (CAD)','3')]
cols=[('Tag',80),('Function',250),('Part',460),('BOM line',830),('Location',1010),('Sheet',1230)]
y=110; s4.T(80,y-20,'Device list',20,b=True)
for n,x in cols: s4.T(x,y,n,14,b=True)
s4.L(80,y+8,1300,y+8)
for r in devs:
    y+=30
    for (n,x),v in zip(cols,r): s4.T(x,y,v,14,b=(n=='Tag'))
    s4.L(80,y+10,1300,y+10,c='thin')
gy=y+80; s4.T(80,gy-20,'GPIO map (ESP32-S3-Zero edge pins; GPIO14 buzzer; spares 15–18, 38–42)',20,b=True)
gc=[('GPIO',80),('Signal',170),('Connects to',400),('Wire',560)]
half=(len(pins)+1)//2
for k,off in ((0,0),(1,720)):
    for n,x in gc: s4.T(x+off,gy,n,14,b=True)
    s4.L(80+off,gy+8,700+off,gy+8)
    for i,(g,sig,to,key) in enumerate(pins[k*half:(k+1)*half]):
        yy=gy+30*(i+1); idx=pins.index((g,sig,to,key))
        for (n,x),v in zip(gc,(str(g),sig,to,f'{203+idx}' if g!=LEDG else '203')): s4.T(x+off,yy,v,14)
        s4.L(80+off,yy+10,700+off,yy+10,c='thin')
oy=gy+30*(half+1)+50
opn=['Open items before release',
'      Confirm S3-Zero pad labels on the board itself',
'      Confirm -F1 T1A against inrush on first power-up; -F2 5 V fuse rating, wire sizes',
'      -Q1 switch: one or two poles (AC-01 datasheet)',
'      Check module pin names on the received -B1, -B2, -B3, -B4, -S1, -S2']
for i,t in enumerate(opn): s4.T(80,oy+i*24,t,15 if i==0 else 14,b=(i==0))

sheets=[s1,s2,s3,s4]
arias=['Sheet 1: mains inlet with fuse and switch feeds the LRS-50-5 supply; 5 V output through a fuse and bulk capacitor to the three LED panels.',
'Sheet 2: ESP32-S3 GPIO1 drives the LED data through the -X2 bypass link (optional Pixel Shifter level shifter board can be fitted later), then a 330 ohm resistor into panel 1, chained to panels 2 and 3; other GPIOs go to sheet 3.',
'Sheet 3: LD2410C radar on 5 V and UART, BH1750 and SHT40 on I2C, INMP441 on I2S and two EC11 knobs on 3.3 V, each wired to ESP32 GPIOs.',
'Sheet 4: device list with tags, parts and locations, plus the GPIO map.']
body=''.join(s.svg(TOT,a) for s,a in zip(sheets,arias))
nav=''.join(f'<a href="#sheet-{s.no}">{s.no}. {E(s.title)}</a>' for s in sheets)
page=f'''<!DOCTYPE html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Matrix clock schematic</title>
<meta name="claude:search" content="Finished electrical schematic for a DIY LED matrix clock, drawn as four bordered drawing sheets with zone grid, title block, IEC 81346 device tags and wire numbers: mains inlet and 5 V supply, ESP32 controller with level shifter and LED data chain, sensors and rotary knobs, and a device list with GPIO map.">
<link href="https://fonts.googleapis.com/css2?family=IBM+Plex+Sans+Condensed:wght@400;700&display=swap" rel="stylesheet">
<style>
:root{{color-scheme:light dark;--bg:light-dark(#e9ecf0,#14171c);--ink:light-dark(#10131a,#e7eaf0)}}
:root[data-theme=light]{{color-scheme:light}}:root[data-theme=dark]{{color-scheme:dark}}
*{{box-sizing:border-box;min-width:0}}
body{{margin:0;background:var(--bg);color:var(--ink);font:16px/1.5 "IBM Plex Sans Condensed",system-ui,sans-serif;overflow-x:clip}}
main{{max-width:1400px;margin:0 auto;padding:24px 16px 48px}}
h1{{font-size:clamp(32px,5vw,44px);line-height:1.05;margin:0 0 6px}}
p{{max-width:75ch;margin:0 0 14px}}
nav{{display:flex;flex-wrap:wrap;gap:8px 16px;margin:0 0 18px}}nav a{{color:inherit}}
figure{{margin:0 0 28px;background:#fff;box-shadow:0 1px 4px #0003}}
svg{{display:block;width:100%;height:auto;color:#111;font-family:"IBM Plex Sans Condensed",Arial,sans-serif}}
svg text{{fill:#111}} svg .sub{{fill:#4a4f58}} svg .wn{{fill:#0b4f8a}} svg .warn{{fill:#b00020;font-weight:700}} svg .p5{{fill:#c1121f}}
.w,.pw,.p3,.thin{{fill:none;stroke:#111;stroke-width:2}} .pw{{stroke:#c1121f;stroke-width:2.5}} .p3{{stroke:#d97706;stroke-width:2.5}} .thin{{stroke:#ccd;stroke-width:1}}
.dsh{{stroke-dasharray:8 6}}
.bx{{fill:#fff;stroke:#111;stroke-width:2}} .bx.dsh{{fill:none}}
.fd{{fill:#111}} .tm{{fill:#fff;stroke:#111;stroke-width:2}}
.fl{{fill:#f2f4f7;stroke:#111;stroke-width:1.5}}
.zone{{fill:#fff4f4;stroke:#b00020;stroke-width:2;stroke-dasharray:10 6}}
.fr{{fill:none;stroke:#111;stroke-width:2.5}} .fr2{{fill:none;stroke:#111;stroke-width:1}} .tb{{fill:#fff;stroke:#111;stroke-width:2.5}} .tc{{fill:none;stroke:#111;stroke-width:1}}
.key{{display:flex;flex-wrap:wrap;gap:6px 18px;font-size:14px;margin:0 0 16px}}.key i{{display:inline-block;width:26px;height:4px;vertical-align:middle;margin-right:6px}}
</style></head><body><main>
<h1>Matrix clock schematic</h1>
<p>Rev K, 2026-12-20: optional passive piezo buzzer -B5 on GPIO14 via NPN -Q2 (sheet 3), pending Tamás OK. Rev J: mains side per CAD v7 (open PSU, optional terminal cover, AC-01 in printed back panel); earth unchanged. Rev H: level shifter -K2 optional (not fitted), -X2 bypass link added; space and wiring kept for fitting -K2 later. Rev G: mains cord and -F1 chosen, Class I earthing confirmed. Rev F: -K1 is now an ESP32-S3-Zero, GPIOs remapped, radar fully wired, -R2 removed. Rev E: -K2 is now a ready-made Adafruit Pixel Shifter board, -C2 removed. Rev D, locations per house v4 (pin names checked against component docs: knob S1/S2/KEY, radar pin numbers, VIN/VDD; GPIOs unchanged since rev C). Four sheets, matching the current parts list. Status is CANDIDATE: the fuse ratings and the module pinouts must be confirmed before building.</p>
<div class="key"><span><i style="background:#c1121f"></i>+5 V</span><span><i style="background:#d97706"></i>3V3</span><span><i style="background:#111"></i>0 V, signals, mains</span><span><i style="background:#0b4f8a"></i>wire numbers</span><span>Flags point to the sheet and zone where the wire continues, for example /2.C3.</span></div>
<nav>{nav}</nav>
{body}
<p style="font-size:14px">Sources: <a href="https://www.meanwellaustralia.com.au/sites/default/files/2025-05/MEAN%20WELL%20LRS-50%20DATA%20SHEET.pdf">Mean Well LRS-50 datasheet</a> · <a href="https://learn.adafruit.com/adafruit-pixel-shifter">Adafruit Pixel Shifter guide</a> · <a href="https://learn.adafruit.com/adafruit-neopixel-uberguide/powering-neopixels">Adafruit NeoPixel Überguide</a> · <a href="https://wiki.dfrobot.com/sen0557/">DFRobot LD2410 wiki</a> · <a href="https://sensirion.com/media/documents/33FD6951/6A7C10A0/HT_DS_Datasheet_SHT4x_V7.3.pdf">Sensirion SHT4x datasheet</a> · <a href="https://cdn.standards.iteh.ai/samples/50858/1c3148c6446e46a8b8a670e0ec9160c1/IEC-81346-2-2009.pdf">IEC 81346-2 preview</a></p>
</main></body></html>'''
open('/mnt/project-files/diagrams/schematic.html','w').write(page)
print('ok', len(page))
