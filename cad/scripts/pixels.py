def mix(a,b,t):
    return tuple(a[i]+(b[i]-a[i])*t for i in range(3))
F4={'2':['0110','1001','0001','0010','0100','1000','1111'],'1':['0010','0110','0010','0010','0010','0010','0111'],
    '3':['1110','0001','0001','0110','0001','0001','1110'],'7':['1111','0001','0010','0010','0100','0100','0100']}
def time_pixels():
    g={}
    teal=(0.25,0.84,0.79); amber=(1.0,0.70,0.28)
    col=lambda x: mix(teal,amber,x/47)
    def draw(ch,x,y,s):
        for ry,r in enumerate(F4[ch]):
            for rx,c in enumerate(r):
                if c=='1':
                    for a in range(s):
                        for b in range(s):
                            X,Y=x+rx*s+a,y+ry*s+b; g[(X,Y)]=col(X)
    draw('2',3,1,2); draw('1',13,1,2); draw('3',27,1,2); draw('7',37,1,2)
    for y in (4,5,10,11):
        for x in (23,24): g[(x,y)]=col(x)
    for x in range(29): g[(x,15)]=(0.11,0.28,0.27)
    return g  # (x, row-from-top) -> rgb
