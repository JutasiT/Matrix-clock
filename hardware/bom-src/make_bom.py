from openpyxl import Workbook
from openpyxl.styles import Font, PatternFill, Alignment, Border, Side
from openpyxl.worksheet.datavalidation import DataValidation
from openpyxl.comments import Comment
F='Arial'
wb=Workbook(); ws=wb.active; ws.title='BOM'
H=['#','Tag','Part','Shop','Part code','Qty','Unit net (Ft)','Unit gross (Ft)','Line gross (Ft)','Buy status','Decision','Link','Notes','Updates (Tamás)']
ws['A1']='Matrix clock - Bill of materials'; ws['A1'].font=Font(name=F,size=14,bold=True)
ws['A2']='Schematic MC-EL-001 rev K · prices checked 2026-12-20 · Hungarian VAT'; ws['A2'].font=Font(name=F,size=10,italic=True)
ws['L2']='VAT rate'; ws['M2']=0.27; ws['M2'].number_format='0%'; ws['M2'].font=Font(name=F,color='0000FF'); ws['L2'].font=Font(name=F,bold=True)
ws['M2'].comment=Comment('Hungarian VAT 27%. Hestore lists net prices; gross = net x (1+VAT).','Claude')
HR=4
for i,h in enumerate(H,1):
    c=ws.cell(HR,i,h); c.font=Font(name=F,bold=True,color='FFFFFF'); c.fill=PatternFill('solid',fgColor='1F3864'); c.alignment=Alignment(wrap_text=True,vertical='center')
HS='https://www.hestore.hu/'
rows=[
('-P1..-P3','16x16 WS2812B flexible LED matrix','TavIR','T39971',3,None,5950,'To buy','CANDIDATE','https://shop.tavir.hu/termek/kijelzo-led/led-kijelzo-matrix-7-szegmens/neopixel-hajlekony-led-matrix-16x16-rgb-led-ws2812b/','~10 mm pitch'),
('-K1','Waveshare ESP32-S3-Zero controller','Hestore','100.469.07',1,2411,None,'To buy','DECIDED','', 'S3 chosen by Tamás; board CANDIDATE'),
('-T1','Mean Well LRS-50-5, 5 V 10 A supply','Hestore','100.373.64',1,4843,None,'To buy','DECIDED','','Class I: earth must be connected'),
('-X1, -Q1','AC-01 IEC C14 inlet, switch + 5x20 fuse holder','Hestore','prod_10041697',1,748,None,'To buy','DECIDED',HS+'prod_10041697.html','3-pin, earthed'),
('-F1','Mains fuse 5x20 T1A time-lag (1 + 1 spare)','Hestore','100.237.09',2,88.49,None,'To buy','CANDIDATE','','Check on first power-up (45 A inrush)'),
('-W1','Mains cord Schuko to C13, 3x1 mm², 3 m (AK-PC-06C)','Hestore','100.515.81',1,2809,None,'To buy','CANDIDATE','','1 m U-2005 cord 1,863 Ft net if a short one fits'),
('-C1','1000 µF / 10 V low-ESR capacitor','Hestore','100.284.94',1,123,None,'To buy','CANDIDATE','','Skip if you have ≥1000 µF ≥6.3 V'),
('-B1','Hi-Link LD2410C mmWave presence sensor','Hestore','prod_10046482',1,1990,None,'To buy','DECIDED',HS+'prod_10046482.html',''),
('-B2','GY-302 (BH1750) light sensor','Hestore','100.479.98',1,637,None,'To buy','DECIDED','',''),
('-B3','INMP441-M I2S microphone','Hestore','100.431.82',1,None,2473,'To buy','DECIDED','','-S variant (pins soldered) 100.528.07, 2,814 Ft'),
('-S1, -S2','EC11B-RTM rotary encoder module','Hestore','100.489.80',2,622,None,'To buy','DECIDED','',''),
('-B4','SHT40-M temperature + humidity module','Hestore','100.480.37',1,884,None,'To buy','DECIDED','','Pocket in left end wall'),
('','M3x8 socket cap screw "M 3 x 8 HBKNY" (11 back covers + 6 backplate-to-front, CAD v8)','Hestore','100.351.71',17,21.00,None,'To buy','CANDIDATE','','Cheapest option (added to Hestore order, no extra shipping). Cart price 2026-12-20'),
('','M3x12 socket cap screw "M 3 x 12 HBKNY" (AC-01 flange only, CAD v8)','Hestore','100.351.41',2,56.96,None,'To buy','CANDIDATE','',''),
('','M3x10 socket cap screw "M 3 x 10 HBKNY" (display unit bottom lock, CAD v8)','Hestore','100.351.40',10,21.43,None,'To buy','CANDIDATE','','Need 6; 10 is cheaper than 6 (10+ price 21.43 vs 1+ 55.33 net, Hestore 2026-12-20)'),
('','M3x16 socket cap screw "M 3 x 16 HBKNY" (backplates)','Hestore','100.351.42',6,51.19,None,'To buy','CANDIDATE','',''),
('','M3 hex nut "M 3 HTL" galvanized','Hestore','100.231.19',8,10.14,None,'To buy','CANDIDATE','','Consider 2-4 spares of each'),
('','Alt.: screw kit M2-M5 1500 pcs, socket cap 8/12/16/20 mm, nuts, washers, keys','Allegro (ships from PL)','offer 19077292053',1,None,6440,'Alternative','CANDIDATE','https://allegro.hu/termek/1500-darabos-imbuszcsavar-keszlet-m2-m3-m4-m5-alatetekkel-es-imbuszkulcsokkal-ee0e0235-8c5e-412d-b4b7-c9ea0bbf731c','Not chosen: 5,650 Ft + 790 Ft shipping, ~8 days. Set to To buy if you want a kit'),
('','Alt.: NINDEJIN 1060 pcs M2-M5 socket cap kit','AliExpress','4000039275203',1,None,7510.62,'Alternative','CANDIDATE','https://www.aliexpress.com/item/4000039275203.html','Not chosen: incl. VAT, free shipping, Jan 04-12'),
('-K2','Adafruit Pixel Shifter #6066 level shifter','DigiKey HU','Adafruit 6066',1,1518.71,None,'Optional - later','DECIDED','https://www.digikey.hu/en/products/detail/adafruit-industries-llc/6066/25660597','Fit only if panels flicker; remove -X2 first'),
('-B5','Passive piezo buzzer SFN-1207PA5.0, 80 dB @ 5 V, 12.5 mm, 4 kHz','Hestore','100.423.84',1,156,None,'To buy','DECIDED','','Approved by Tamás 2026-12-20; GPIO14 via -Q2 (timer alarm, stopwatch, knob clicks)'),
('-Q2','NPN transistor BC337-40, TO-92','Hestore','100.207.96',1,45.44,None,'To buy','DECIDED','','Buzzer driver'),
('-R3, -R4','1 kΩ resistors (base + piezo bleed)','-','',2,None,None,'Owned','DECIDED','','From your small-parts stock'),
('-X2','Data bypass link (wire or 2-pin jumper)','-','',1,None,None,'Owned','CANDIDATE','',''),
('-R1','330 Ω resistor','-','',1,None,None,'Owned','DECIDED','',''),
('','M3 heat-set inserts (11 covers, 6 fronts, 6 backplate feet)','-','',23,None,None,'Owned','DECIDED','','Size OPEN: tell me OD x length'),
('','PETG filament (black, white, orange, red)','-','',1,None,None,'Owned','DECIDED','',''),
('-F2','5 V fuse + holder','not chosen','',1,None,None,'Not priced','OPEN','','Rating OPEN'),
('','Wires, earth lug, connectors','not chosen','',1,None,None,'Not priced','OPEN','',''),
('','Double-sided foam tape ~1 mm (shifter mount)','not chosen','',1,None,None,'Not priced','CANDIDATE','',''),
('','Cable tie, max 4.8 mm wide, ≥150 mm (holds PSU)','not chosen','',2,None,None,'Not priced','CANDIDATE','','CAD v7'),
('','Cable grommet 10 mm','not chosen','',1,None,None,'Removed','DECIDED','','Not needed in CAD v7 (open PSU)'),
('','CA superglue for PETG (shell joints + front seams, CAD v8)','not chosen','',1,None,None,'Not priced','CANDIDATE','',''),
('','M3x6 DBKNY (PSU screws)','Hestore','100.361.37',2,51.37,None,'Removed','DECIDED','','CAD v6 holds PSU without screws'),
]
thin=Side(style='thin',color='BFBFBF')
r=HR
for n,row in enumerate(rows,1):
    r=HR+n
    tag,part,shop,code,qty,net,gross,st,dec,link,notes=row
    vals=[n,tag,part,shop,code,qty,net,None,None,st,dec,link or None,notes or None,None]
    for i,v in enumerate(vals,1):
        c=ws.cell(r,i,v); c.font=Font(name=F,size=10); c.border=Border(bottom=thin); c.alignment=Alignment(vertical='top',wrap_text=i in (3,13,14))
    ws.cell(r,6).font=Font(name=F,size=10,color='0000FF'); ws.cell(r,7).font=Font(name=F,size=10,color='0000FF')
    if net is not None: ws.cell(r,8,f'=G{r}*(1+$M$2)')
    elif gross is not None: ws.cell(r,8,gross); ws.cell(r,8).font=Font(name=F,size=10,color='0000FF')
    ws.cell(r,9,f'=IF(H{r}="","",F{r}*H{r})')
    for col in (7,8,9): ws.cell(r,col).number_format='#,##0" Ft";-#,##0" Ft";"-"'
    if link: ws.cell(r,12).hyperlink=link; ws.cell(r,12).font=Font(name=F,size=10,color='0563C1',underline='single')
    ws.cell(r,14).fill=PatternFill('solid',fgColor='FFF2CC')
last=r
dv1=DataValidation(type='list',formula1='"To buy,Owned,Optional - later,Not priced,Removed,Ordered,Received,Alternative"',allow_blank=True)
dv2=DataValidation(type='list',formula1='"DECIDED,CANDIDATE,ASSUMPTION,OPEN"',allow_blank=True)
ws.add_data_validation(dv1); ws.add_data_validation(dv2)
dv1.add(f'J{HR+1}:J{last+20}'); dv2.add(f'K{HR+1}:K{last+20}')
t=last+2
def lab(rr,text,formula):
    ws.cell(rr,8,text).font=Font(name=F,bold=True,size=10); c=ws.cell(rr,9,formula); c.font=Font(name=F,bold=True,size=10); c.number_format='#,##0" Ft"'
lab(t,'To buy total',f'=SUMIFS(I{HR+1}:I{last},J{HR+1}:J{last},"To buy")+SUMIFS(I{HR+1}:I{last},J{HR+1}:J{last},"Ordered")+SUMIFS(I{HR+1}:I{last},J{HR+1}:J{last},"Received")')
lab(t+1,'Optional later',f'=SUMIFS(I{HR+1}:I{last},J{HR+1}:J{last},"Optional - later")')
ws.cell(t+2,8,'Plus shipping (TavIR, Hestore); no extra shipping for loose screws').font=Font(name=F,italic=True,size=9)
widths=[4,10,46,12,15,6,12,13,13,15,13,22,40,30]
for i,w in enumerate(widths,1): ws.column_dimensions[chr(64+i)].width=w
ws.freeze_panes=f'C{HR+1}'; ws.auto_filter.ref=f'A{HR}:N{last}'
lg=wb.create_sheet('Legend')
L=[('How to use',''),('Updates (Tamás)','Yellow column: your notes. Claude keeps it when updating the file.'),('Buy status','Dropdown: To buy, Owned, Optional - later, Not priced, Removed, Ordered, Received, Alternative (not chosen). Totals count To buy + Ordered + Received.'),('Decision','Dropdown: DECIDED / CANDIDATE / ASSUMPTION / OPEN.'),('Blue numbers','Inputs (price from shop page 2026-12-20, qty). Black = formulas.'),('Unit gross','Hestore lists net; gross = net x (1 + VAT rate in M2). TavIR / AliExpress prices are already gross.'),('Tags','IEC 81346-2 tags from schematic MC-EL-001 rev K: https://claude.ai/artifact/V4rzEFXm3hBkBjvKofwYk2'),('Source of truth','Kept in sync with ai-context/tasks/T02_parts_shopping_list.md.')]
for i,(a,b) in enumerate(L,1):
    lg.cell(i,1,a).font=Font(name=F,bold=True); lg.cell(i,2,b).font=Font(name=F)
lg.column_dimensions['A'].width=18; lg.column_dimensions['B'].width=110
wb.save('/mnt/project-files/bom/Matrix_clock_BOM.xlsx')
