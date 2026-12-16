"""Generate the two-sided Mode 7 loom and the matching surface charts.
The native window follows the outline, so a different circumference is
possible on every row. Store the inverse of the *quantized* projection."""
from math import sin,cos,pi,sqrt,atan2,hypot,asin,exp
from random import Random
def clamp(a,b,c):return min(c,max(a,b))
def sheets(words):
    out=bytearray()
    for family in range(6):
        groups=[3,3,3,2,2,3][family]
        # Each twelve-entry bank spans the whole pressure range. The
        # second half may select a different time sample in the same bank.
        for physical in range(12*groups):
            pose=round(31*(physical%12+(physical//12-(groups-1)*.5)/groups)/11)
            pose=clamp(0,pose,31)
            if len(out)%32768+2560>32768:out+=bytes(32768-len(out)%32768)
            k=pose/31
            aa=[];hh=[];vv=[];windows=[];holes=[];north=[];south=[]
            for y in range(224):
                # A single skin can flow from a huge sphere through a pinched
                # neck to two disconnected charts, each with its own pivot.
                d=(y-111.5)/96
                side=1 if d>0 else -1
                q=min(1,abs(d));s=sqrt(1-q*q)
                arc=sin(pi*q)
                lobe=sqrt(arc)
                center=128
                t=2/pi*asin(q)
                r=92*s
                if family==0:
                    r=r*(1-k)+k*(12*s+63*lobe)
                    center+=k*side*33*arc
                    t=t*(1-k)+q*k
                elif family==1:
                    r=s*(91-24*k+13*sin(d*10-6*k))+20*arc
                    center+=32*sin(4*d+k*4)*k
                    t=t*.32+q*.68+sin(pi*2*q)*.06*cos(5*k)
                elif family==2:
                    r=(1-k)*r+k*(14*s+64*lobe)
                    center+=42*k*side*arc
                    t=t*(1-k)+k*q
                elif family==3:
                    r=s*(98-34*(1-k)*abs(sin(d*4.1+pi*k)))
                    center+=23*sin(d*4.1+pi*k)
                    t=q+.075*sin(q*3*pi)*cos(6*k)
                elif family==4:
                    r=s*(70+18*cos(d*13-6*k))+21*arc
                    center+=26*sin(8*d-6*k)
                    t=q+.032*sin(7*pi*q)*sin(6*k)
                else:
                    r=s*(32+57*(1-k))+k*36*lobe*(1+.61*cos(12*d))
                    center+=45*k*sin(6*d)
                    t=t*(1-k)+k*(q+.055*sin(5*pi*q))
                center=round(center)
                radius=clamp(8,round(r),min(center-2,253-center))
                a=round(8192/radius)
                aa.append(a)
                hh.append(320-center)
                lat=clamp(0,int(t*64),63)
                vv.append(256+(64+lat if side>0 else 63-lat)-y-1)
                visible=q<1 and not (family==2 and q<.128*k*k)
                windows.append((center-radius)|((center+radius)<<8) if visible else 255)
                hole=0
                if family in (3,4,5):
                    m={3:.64,4:.31,5:.51}[family]
                    h=q if family!=5 else abs(q-.47)*2
                    if h<m:
                        hole=int((radius-11)*sqrt(1-(h/m)**2)*(.19+.63*k))
                holes.append((center-hole)|((center+hole)<<8) if hole>0 else 255)
                if visible:(north if side<0 else south).append((lat,y,center,round(8192/a),max(0,hole)))
            desc=bytearray()
            for j,hem in enumerate([north,south]):
                for lat in [11,19,27,35,42,49,55,59]:
                    _,y,c,r,h=min(hem,key=lambda m:abs(m[0]-lat))
                    desc+=words(y,c,r-h,h)
            light=bytes(round(8+7*(1-min(1,abs((y-86)/125))**2)) for y in range(224))
            out+= (words(*aa)+words(*hh)+words(*vv)+words(*windows)+desc+words(*holes)).ljust(2560,b'\0')
    return out

def phases():
    slots=[];bank=[];at=0
    for groups in [3,3,3,2,2,3]:
        for j in range(32):
            p=round((groups*12-1)*j/31)
            bank.append(60+at+p%groups)
            slots.append(32768+2560*(p//groups))
        at+=groups
    return bank,slots

def surfaces(tile,board):
    # The atlas repeats in X, so a longitude can move through a full turn
    # without an extra transfer. Y=256 is outside the road and lens tracks.
    for j in range(16):
        for i in range(36,52):board[(32+j)*128+i]=j*8+(i%8)
    out=bytearray()
    for style in range(8):
        def body(x,y):
            u=x%64;v=y%128
            p=(u+0.5)*pi/32
            a=(v+.5)*pi/128
            w=abs(v-63.5)
            dx=abs(u-31.5)
            def alloy(i):
                return [204,205,206,207,208,209,210,211,212,213,214,215,216,217,218,219,220,221,222,223][i]
            # Encoded in the chapter palette so changing the skin of one
            # hemisphere need not disturb the other or the sprite colors.
            if style==0:
                # A layered skyline mirrored across the equator. The far
                # spires are unlit. Copper bus bars power each bank of windows.
                z=int(w)
                if z<4:return alloy([9,11,6,0][z])
                q=u%16
                h=abs(q-7.5)
                roof=[42,30,49,36][u//16]
                if z>roof:
                    if h<1 and z<roof+10:return alloy(7 if z>=roof+8 else 5)
                    if h<3 and z<roof+4:return alloy(6 if h>2 else 3)
                    return alloy(2 if z<roof+5+((u//3)*7)%12 else 1 if z<59 else 0)
                if roof-z<3:return alloy([7,5,0][roof-z])
                if h>6:return alloy(0)
                if h>5:return alloy(6 if q<7 else 4)
                if z<10:return alloy(5 if h>2 else 12)
                if z%9==0:return alloy(4)
                if h<1 and z%9 in (1,2,3,4,5,6):return alloy(10 if z%9<6 else 11)
                if h in (2.5,3.5) and z%9 in (2,3,5,6):return alloy(9)
                return alloy(17 if q<8 else 16)
            if style==1:
                # Articulated furnace teeth and riveted iron plates.
                q=u%16
                z=v%32
                if 55<v<73:
                    d=hypot(dx*1.45,w)
                    if d<9:return alloy([11,15,14,13,0,0,7,6,4][int(d)])
                    return alloy(14 if (u+int(w))%9<2 else 12 if w<6 else 4)
                if z<4 or z>28:return alloy([4,6,7,4][z%4])
                if abs(q-8)+abs(z-16)//2<7:return alloy(5+(q<9)+(z<9))
                if q in (0,1):return alloy(0)
                if q in (3,13) and z in (6,25):return alloy(15)
                return alloy(17+int(q<6))
            if style==2:
                # A drowned city under a rolling sea. One large watchful iris.
                if abs(v-64)<18 and dx<22:
                    z=dx*.64+w
                    if z<14:
                        d=hypot(dx,w)
                        return alloy(0 if d<4 else 10 if d<7 else 8 if d<9 else 11 if z<12 else 3)
                h=v+round(5*sin(p*3)+4*cos(a*9+p))
                if h%19<3:return alloy([11,10,9][h%19])
                if h%19 in (6,7):return alloy(8 if h%19==6 else 4)
                return alloy(1+int(h%19<8)+int(h%19<5))
            if style==3:
                z=hypot((u+6*sin(v*.14))%16-8,v%16-8)
                if dx<12 and w<25:
                    d=hypot(dx*1.8,w)
                    return alloy(11 if d<4 else 8 if d<9 else 13 if d<13 else 14 if d<15 else 12)
                return alloy([14,15,14,13,12,16,17,18,19,13,12,12][int(z)])
            if style in (4,5):
                # Stained glass roses, silver tracery and recessed galleries.
                h=(u+16*(v//32%2))%32-16
                z=v%32-16
                d=hypot(h,z)
                t=atan2(h,z)
                b=cos(t*(6 if style==4 else 4))*3
                if d<3:return alloy(11 if d<2 else 9)
                if abs(d-8-b)<1.15 or int(d)==13:return alloy(7 if z<1 else 6)
                if abs(h)+abs(z)>21:return alloy(18 if h<0 else 17)
                if d<12:return alloy((8 if int(t*8/pi)%2 else 4)+int(d/4))
                return alloy(1+int(d>18))
            if style==6:
                h=(u+16*(v//32%2))%32-16
                z=v%32-16
                d=hypot(h,z)
                t=atan2(h,z)
                if d<4:return alloy([15,14,13,0][int(d)])
                if d<13+(1.6 if cos(t*12)>0 else 0):
                    if 6<d<10 and sin(6*t)>.1:return alloy(1)
                    return alloy(7 if d<5 or d>12 else 6 if h+z<0 else 5 if d>11 else 4)
                return alloy(8+int(d>17))
            # The five vanes of the Harvester enclosing the captive sun.
            d=hypot(u-31.5,(v-63.5)*.6)
            t=atan2(u-31.5,(v-63.5)*.6)
            if d<7:return alloy([11,11,15,15,14,13,0][int(d)])
            if d<10:return alloy(7 if d<8 else 4)
            blade=(t*5/(2*pi)+d*.017)%1
            if d<28 and blade<.55:
                if blade<.065:return alloy(10)
                if d<12 or d>26:return alloy(6)
                if .29<blade<.38:return alloy(14 if d<22 else 13)
                return alloy(3 if blade<.2 else 2)
            if 29<d<31:return alloy(13 if blade<.86 else 0)
            return alloy(1 if blade>.65 else 0)
        for j in range(16):
            for i in range(8):out+=tile(i*8,j*8,body)
    return out
