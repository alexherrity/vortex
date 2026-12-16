"""Daybreak. Four sets of native character data, camera cues and a 14-bar overture."""
from math import sin,cos,pi,tau,hypot,atan2,exp
from struct import pack
from random import Random
from pathlib import Path
from art import glyph
from score import Bar,ALT,P
out=Path('build')
def words(*v):return pack('<'+'H'*len(v),*(round(i)&65535 for i in v))
def color(c):
    r,g,b=bytes.fromhex(c)
    return r//8+g//8*32+b//8*1024
def ramp(s):
    c=list(map(color,s.split()))
    assert len(c)==16
    return c
# The city uses three pairs of 16-colour palettes. Zero in any tile is transparent.
sky=ramp('000000 070524 160e43 291556 512069 802979 b53378 e7446e ff6552 ff9346 ffc15e ffe991 fffdd8 9a4887 67266b 431860')
city=ramp('000000 100a26 1c123b 392153 612565 913275 c53f73 ed6164 ffa36a ffe693 fffcd5 21adce 8efaff 522656 35174e 260f3c')
tower=ramp('000000 030516 0c0a24 151338 211c49 352455 5d2658 b03463 fd4776 ffa24b fffab5 1475b6 21e5ff c6ffff 6121ae ff184c')
steel=ramp('000000 080617 191434 23234e 373669 56528e 8080b5 a5aff4 e3faff 244480 226ab1 23aeef 6af9ff ffffff b1459f 75275c')
red=ramp('000000 140721 330e39 59113b 891636 c22438 ff2939 ff501d ff8424 ffc338 ffff7d ffffee ffffff fc147b 9c124d 531647')
white=ramp('000000 0a0925 1a1547 2a286c 4355aa 587add 6caaf7 94ddff c5fbff ffffff ffdf78 f48a42 e42e51 981142 501648 241239')
fire=ramp('000000 590c41 96134b d72247 ff3439 ff5416 ff7e0a ff9d17 ffb429 ffc72b ffe34c fff56a ffff94 ffffc3 ffffe4 ffffff')
ice=ramp('000000 131047 211969 342594 3e48ce 3064f1 1784f6 1aafff 23e3ff 5affff 9cffff d9ffff ffffff ffe179 ff9949 ff3e48')
def clamp(x,a,b):return max(a,min(b,x))
def smooth(t):
    t=clamp(t,0,1)
    return t*t*(3-2*t)
def planar(t):
    return bytes(sum((t[8*y+x]>>bit&1)<<(7-x) for x in range(8))
        for base in (0,2) for y in range(8) for bit in (base,base+1))
def skyport():
    rng=Random(3069)
    tiles={bytes(64):0}
    maps=[]
    def tile(pal,fn):
        b=bytes(fn(x,y) for y in range(8) for x in range(8))
        i=tiles.setdefault(b,len(tiles))
        return i+1024*pal
    skymap=[]
    # The skyline silhouetted against the cloud deck scrolls behind the near towers.
    for row in range(32):
        for col in range(32):
            def bg(x,y):
                v=row*8+y
                if v>=160:return 2
                q=v/13-1
                ink=clamp(int(q+((x+y)%2)*.28),1,12)
                if 4<=row<=14:
                    h=(col+row*11)%32
                    if h in (7,8,9,19,20,21,22) and y in (3,5) and 4<ink<10:
                        return ink-1
                return ink
            skycol=tile(0,bg)
            # Far horizon. Spires drown in the haze.
            height=[16,17,15,17,16,17,18,16,16,15,17,16,14,15,17,18,17,16,17,16,18,17,16,14,16,15,16,17,17,14,16,16][col]
            if row>=height:
                side=col%3
                def distant(x,y):
                    if row>=21:return 2
                    if row==height and x in (0,7):return 5
                    if x==6:return 7
                    if x in (1,3,4) and y in (2,5):return [9,7,4][side]
                    return (4 if x<5 else 6) if row<19 else 3
                skycol=tile(1,distant)
            skymap.append(skycol)
    maps.append(words(*skymap))
    fg=[[0]*256 for _ in range(256)]
    def rect(x,y,w,h,c):
        for j in range(max(y,0),min(y+h,256)):
            for i in range(max(x,0),min(x+w,256)):fg[j][i]=c
    # A hanging suspension line and pylons, with a double-deck maglev.
    for i in range(256):
        y=150-int(21*((i%128-64)/64)**2)
        rect(i,y,1,1,4)
        if i%8==0:rect(i,y,1,18,4)
    for n,(x,y,w) in enumerate([(0,81,24),(26,121,16),(43,101,15),(61,132,22),(85,145,28),
            (127,143,18),(147,123,20),(168,108,12),(180,132,32),(213,68,28),(241,101,16)]):
        cx=x+w//2
        sign=1 if x<128 else -1
        # Thin spindles, communication lanterns and cantilevered balconies.
        rect(cx,y-22,1,24,4);rect(cx,y-23,1,2,15)
        rect(cx-2,y-10,5,11,3);rect(cx+sign,y-9,1,10,8)
        rect(x+3,y-3,w-6,5,5)
        rect(x,y,w,197-y,1)
        rect(x+1,y+2,w-2,189-y,3)
        rect(cx,y+1,w//2-1,179-y,2)
        for i in range(y+4,185,4):
            for j in range(x+2,x+w-2,4):
                c=rng.choice([2,3,4,6,9,11 if n%2 else 8])
                rect(j,i,2,1,c)
            if i%16==0:rect(x,i+2,w,1,1)
        rect(x+(w-2 if sign>0 else 1),y+1,1,180-y,7)
        rect(x+2,y,w-4,1,9)
        if n in (0,2,7,10):
            for i in [y+5,y+28]:
                rect(x-2,i,w+4,5,1);rect(x-2,i,w+4,1,6);rect(x+1,i+2,w-2,1,11)
            rect(cx-2,y+12,4,13,1);rect(cx-1,y+13,2,11,12)
    # A massive split orbital elevator. Backlit rails and obstruction lamps.
    for k in (-1,1):
        for y in range(38,190):
            x=219+k*(3+min(10,(y-38)//4))
            rect(x-2,y,5,1,1);rect(x-k,y,1,1,6 if k<0 else 3)
            if y%9==0:rect(x-1,y,3,1,8)
        rect(219+3*k,23,1,25,4);rect(219+3*k,21,1,2,15)
    for y,w in [(44,9),(56,14),(80,19),(85,16),(129,19)]:
        rect(219-w,y,w*2,5,1);rect(220-w,y+1,2*w-2,1,7);rect(219-w,y+3,w,1,12)
    for j,c in enumerate([7,1,1,1,4,1,1,3,1,1,1,1,2,1,1,1]):
        rect(0,159+j,256,1,c)
    for i in range(0,256,16):
        rect(i,161,10,1,12);rect(i,169,2,13,3)
        rect(i+3,171,5,1,15)
    for j in range(174,200):
        rect(0,j,256,1,1)
        for i in range(0,256,32):
            rect(i+(j-174),j,4,1,3)
            rect(i+22-(j-174),j,4,1,2)
    near=[]
    for row in range(32):
        for col in range(32):
            near.append(tile(2,lambda x,y:fg[row*8+y][col*8+x] if row<24 else 0))
    print('City characters',len(tiles))
    assert len(tiles)<=384
    return b''.join(map(planar,tiles)).ljust(12288,b'\0')+words(*near)+maps[0]
def objects():
    tiles=[bytearray(64) for i in range(512)]
    def put(t,x,y,p):
        tiles[t+x//8+y//8*16][x%8+y%8*8]=p
    glyph.update({'.':'0000000004','!':'0404040004','-':'00001f0000'})
    for c,shape in glyph.items():
        t=ord(c)-32
        for y,v in enumerate([0,1,1,2,3,3,4]):
            r=bytes.fromhex(shape.zfill(10))[v]
            for x in range(6):
                if ((r<<1)|r)&(32>>x):put(t,x+1,y+1,[12,12,12,11,10,10,9][y])
    # Six starbursts, two navigation lamps and jets of escaping gas.
    for i in range(8):
        for y in range(8):
            for x in range(8):
                a,b=abs(x-3),abs(y-3)
                if a+b==0 or min(a,b)==0 and max(a,b)<i-1 or i>=6 and a+b<=2:
                    put(64+i,x,y,max(1,min(12,3*i+1)-2*(a+b)))
                if x+y<=7 and y==3:put(72+i,x,y,clamp(12-x-i,1,12))
    # The foreground corona has hand-stepped sizes, independent of the enemy BG.
    for t,w in [(80,64),(88,48),(184,32),(208,24),(212,16),(214,8)]:
        rng=Random(8)
        for y in range(w):
            for x in range(w):
                u=x+.5-w/2;v=y+.5-w/2
                a=atan2(v,u);r=hypot(u,v)*64/w
                n=sin(8*a+.2*r)+.7*cos(17*a-.22*r)+.3*sin(23*a+.39*r)
                h=sin(.6*x+n)+cos(.41*y-n)+.6*sin(4*a+.4*r)
                if r<20:c=15 if r>=18 else 13+1.25*h+1.45*n+rng.random()
                elif r<31:c=11-(r-20)*1.47+3.4*n+1.4*h
                else:continue
                if c>0:put(t,x,y,clamp(round(c),1,15))
    # Radial speed lines. Each angle has three lengths.
    for a in range(32):
        u=tau*a/32
        for j in range(3):
            for d in range(1+j):
                put(256+a+32*j,round(3+d*cos(u)),round(3+d*sin(u)),7+2*d)
                put(256+a+32*j,round(3-d*cos(u)),round(3-d*sin(u)),7-2*d)
    return b''.join(map(planar,tiles))
def texture(fn):
    data=bytearray(16384)
    for y in range(128):
        for x in range(128):
            k=(x//8+16*(y//8))*64+x%8+8*(y%8)
            if k>=64:data[k]=int(fn(x-63.5,y-63.5))
    return data

def harvester(x,y):
    # Five serrated mandibles moving inwards on a spiral. Red and cold
    # steel share an unbroken rim, interrupted only by the reactor pods.
    a=atan2(y,x);r=hypot(x,y)
    if r<16 or r>64:return 0
    b=(a/tau*5+.5)%1-.5
    p=(b+.017*(r-38)+.5)%1-.5
    q=abs(p);d=abs(b)
    def metal(v):return 48+clamp(int(v),1,13)
    def hot(v):return 64+clamp(int(v),1,12)
    c=0
    if 30<r<51:
        c=metal(2+int(r%4==0))
        if r<33 or 48<r<49:c=metal(6)
        elif r>49:c=hot(4+int(b*52)%4)
        elif int(b*44)%4<2:c=metal(4)
    if 17<r<38 and p>-.39 and p<.38-(38-r)*.033:
        # White-hot cutting edge.
        h=min((p+.39)*40,(.38-(38-r)*.033-p)*40,r-17)
        c=hot(12-h*1.9) if h<5 else metal(2+int(h%4))
        if .02<p+.39<.05:c=hot(12)
    if 32<r<62 and q<.365-.0085*max(0,r-43):
        h=min((.365-.0085*max(0,r-43)-q)*49,62-r,r-32)
        c=metal(2 if h<1 else 8 if h<2 else 5 if h<3 else 3 if p>0 else 4)
        if h>4:
            if r>=49:c=metal(1 if int(r)%3 else 6)
            elif q>.16:c=metal(5+2*(p<0))
            else:c=metal(1)
    if 32<r<57 and abs(b)<.118:
        c=metal(7 if b<-.088 else 2 if b>.075 else 4)
        if 52<r<55:c=hot(8)
    e=hypot(r-41,b*50)
    if e<10:
        c=metal([13,13,9,4,3,7,2,6,8,1][int(e)])
        if e<6:c=hot(13-e*1.65)
        if e<3 and abs(b)<.018:c=metal(1)
    if 24<r<29 and d<.056:c=hot(12-abs(r-26)*2)
    if 54<r<64 and d>.46:c=hot(10) if r>62 else metal(4)
    return c

def interceptor(x,y):
    # A swept fork around a hollow gyroscope. Seen head-on, without a cockpit.
    u=abs(x);r=hypot(x,y);a=atan2(y,x)
    def hull(n):return 80+clamp(int(n),1,15)
    def blue(n):return 96+clamp(int(n),1,12)
    c=0
    for i in (0,1):
        v=u-32-10*i
        if -49+12*i<y<6 and abs(v)<(5-2*i)*(y+52)/49:
            c=blue(3+8*(1-abs(v)/(5-2*i))+y*.06)
    # Forked swept-back fins with polished edges and red identification bands.
    if u>20 and y<13 and y>6-.74*u and y<34-.95*u:
        edge=min(y-6+.74*u,34-.95*u-y)
        c=hull(2 if edge<1 else 8 if edge<2 else 6 if edge<4 else 4)
        if 42<u<48:c=hull(12 if u>44 else 10)
        if y<-23 and u>54:c=hull(9)
    if 15<u<42 and -10<y<16-.25*u:
        c=hull(3 if y<0 else 6 if y<2 else 2)
        if y<-6 and int(u)%4<2:c=hull(5)
    k=abs(u-32)
    if -14<y<28 and k<min(6,(28-y)*.21):
        c=hull(1 if k>5 else 5 if u>32 else 7 if u<30 else 9)
        if -10<y<-4:c=blue(12 if k<4 else 6)
        if -1<y<4:c=hull(12)
    if 15<r<26:
        # Concentric bearings, ceramic plating and lit notches.
        c=hull([9,8,5,2,3,6,8,9,6,3,1][int(r-15)])
        if int((a+pi)*24/pi)%6==0 and 18<r<24:c=hull(2)
        if 16<r<19:c=blue(12 if r<17 else 8)
        if 20<r<23 and abs(sin(3*a))<.28:c=hull(10 if r>22 else 12)
    if 13<r<15:c=blue(7 if r<14 else 12)
    if 18<y<47 and u<min(13,(47-y)*.47):
        c=hull(2 if u>(47-y)*.47-1 else 6 if x>0 else 8)
        if u<2:c=hull(10 if y<28 else 12)
        if y<24:c=hull(3)
    if y<-18 and y>-35 and u<(-y*-1+35)*.38:c=blue(11 if u<2 else 7)
    if abs(y+12)<1 and 25<u<39:c=blue(12)
    return c

def brand():
    from wordmark import wordmark
    return wordmark((out/'actors.bin').read_bytes(),112)

def music():
    # Five worlds, a falling tritone and finally the ascending gate call.
    data=bytearray()
    for n in range(14):
        b=Bar()
        if n<3:
            b.bass([40,36,38][n],'0... ..07 .... 0...',ALT)
            b.pad(['b F#','g E','a F#'][n])
            b.line(4,['0.B 3.E+ 6.F#+ a.B e.A','0.G 3.B 6.E+ a.G d.B','0.A 3.D+ 6.F#+ a.E+ d.D+'][n],ALT)
            b.line(0,['8B a~E+ f-','8G a~B f-','8A a~D+ f-'][n],P)
            b.kit('06c','', '!0' if n==0 else 'x08', 'cMdLeX' if n==2 else '0X')
        elif n<6:
            b.bass([34,34,35][n-3],'0-00 .0-C 0-0. 00C0',ALT)
            b.jab(['bb E','bb E','b F'][n-3],'036a',2)
            b.line(0,['0E+ 1~Bb 5~E 9- cBb eE+','0F+ 2~B 6~F a- cB eF+','0B 2C+ 4D+ 6F+ 8B+ 9~B a~b c-'][n-3])
            b.line(4,'0.E 3.Bb 6.E+ 9.Bb c.E',ALT)
            b.kit('0368ab','4c','!0 x26ae','cHdMeLfX' if n==5 else '6L')
            if n==5:
                b.clear(range(5),12);b.kit('c','','!c','cX')
        elif n<8:
            if n==6:
                b.clear(range(8))
                b.bass(28,'0-.. .... 0-.. ....',ALT)
                b.kit('08','','','0X8X')
            else:
                b.line(1,'0.B 4.E+ 8.B c.E+')
                b.line(4,'2.B 6.E+ a.B e.E+',ALT|P)
                b.kit('08','','','8LcMdHeLfX')
        elif n<12:
            m=n-8
            b.bass([40,36,38,35][m],'0.0C .07- 00.C -A7.')
            b.pad(['g B','g E','a F#','f# D#'][m], '08',ALT)
            b.line(0,['0B 1~E+ 7- 9B bG eB','0G 2~B 6E+ 9~G+ dE+','0D+ 1~F#+ 6A+ a~F#+ eD+','0B 3D#+ 6~F#+ 9B+ a~B c-'][m])
            b.line(4,['2.G 6.B b.G e.E','2.E 6.G b.B e.G','2.F# 6.A b.F# e.D','2.D# 6.B 9.F# c-'][m],ALT)
            b.kit('0368b','4c','!0 x248a oe','aHbMcLdXeLfX' if m==3 else '6g')
        elif n==12:
            b.bass(40,'0..0 ..0. .... ....',ALT)
            b.pad('g B','036',ALT)
            b.line(0,'0B 3E+ 6B+ 7~E+ d-')
            b.line(4,'0E 3G 6B 9.E+ c.B',ALT)
            b.kit('036','36','!06','0X')
        else:
            b.clear(range(5),2)
            b.line(4,'4.G 7.B a.E+ e-',ALT)
        for row in b.rows:data.extend(words(*row))
    return data
def palette(i):
    logo=list(__import__('struct').unpack('<16H',(out/'color.bin').read_bytes()[448:480]))
    p=sky+city+tower+steel+red+white+ice+logo+fire+ice+white+steel+fire+ice+ice+fire
    if i in (1,2,3):
        for j in range(48):
            r,g,b=[p[j]>>k&31 for k in (0,5,10)]
            a=(r*2+g+b)//4
            if i==1:p[j]=(a//2)+32*(a//5)+1024*(a//2)
            else:
                q=(j%16 if j<16 else 1+int(j%16 in (6,7,8,9,12,15))*3)
                p[j]=q//5+32*(q//2)+1024*(min(22,q+2) if j else 0)
                if i==3 and j in (40,47):p[j]=color('fd2562')
    if i in (4,5):
        p[64:80]=red[:2]+red[2:14][i-3:]+red[2:2+i-3]+red[14:]
        p[129:144]=fire[1+i-3:]+[fire[15]]*(i-3)
    if i==6:p[96:112]=[ice[0]]+ice[4:13]+ice[9:15]
    if i==7:
        p[112:128]=[color('ffffff')]*16
    assert len(p)==256
    return words(*p)
def pose(n):
    x,y=128,106
    t=0;s=256;l=15;i=0;size=0;glint=0
    if n<240:
        # Pan upwards through two different depths of skyline.
        y=round(7-30*smooth(n/225))
        x=(n//3)
        l=min(15,n//2+1)
        size=1
        i=[0,4,5,4][n//8%4] if n<216 else 1
        glint=int(n>=216)*(239-n)//2
        if n>=224:l=max(0,239-n)
    elif n<480:
        f=n-240
        i=[0,4,5,4][(n//4)%4]
        l=min(15,f*2+2)
        s=148-105*max(0,1-f/80)**2+40*smooth((f-100)/90)
        t=f*.008+.000035*f*f+1.24*smooth((f-152)/66)
        size=1+sum(f>=q for q in (103,134,159,182,201,219))
        if size==7:size=0
        glint=max(0,18-abs(f-220)*2)
        if f>=216:
            s-=158*smooth((f-216)/24)
            x+=round(5*sin(f*2.7));y+=round(4*sin(f*1.5))
        l=min(l,2*(240-f))
    elif n<640:
        f=n-480
        x=80+f//5
        y=-23
        i=2 if n%64<56 else 3
        glint=max(0,12-f)
        if f>=48:
            size=6 if f<104 else 5
        if f>=137:glint=min(24,(f-137)*2)
    elif n<960:
        f=n-640
        # A rolling launch. Gyroscope tracks the original orb through the bank.
        i=6 if n%10<5 else 0
        t=2.9*max(0,1-f/104)**2+.27*sin(f*.041)+.92*smooth((f-173)/48)-1.7*smooth((f-237)/52)
        s=174+512*max(0,1-f/120)**3+18*sin(f*.045)-142*smooth((f-260)/55)
        x+=round(27*sin(f*.038)*smooth(f/80))
        y+=round(11*sin(f*.063)*smooth(f/60))
        x+=round(155*max(0,1-f/123)**2)
        size=5 if f<110 else 4 if f<275 else 3 if f<298 else 1
        if f<140:glint=max(0,13-abs(f-120)*2)
        glint=max(glint,24-f*2,2*(f-304))
        if n>=956:l=0
    else:
        f=n-960
        t=-.56*max(0,1-f/16)**2
        s=150+320*max(0,1-f/16)**2-9*max(0,1-abs(f-16)/7)
        if 15<=f<19:i=7
        glint=max(0,16-abs(f-16)*2)
        l=min(15,159-f)
    return words(s*cos(t),s*sin(t),x,y)+bytes((i,l,size,glint))
def make():
    (out/'dawncity.bin').write_bytes(skyport())
    (out/'dawnobj.bin').write_bytes(objects())
    (out/'dawnart.bin').write_bytes(texture(harvester)+texture(interceptor))
    (out/'dawnposes.bin').write_bytes(b''.join(pose(n) for n in range(1120)))
    # Orb leaves the city, then the interceptor dives in from the right.
    flight=bytearray()
    for n in range(480,800):
        if n<640:
            q=smooth((n-525)/120)
            x=150+51*sin(q*pi)-104*q
            y=123-62*q-20*sin(2*q*pi)
        else:
            f=n-640
            q=smooth(f/120)
            x=46+(82+27*sin(f*.038)*smooth(f/80)+155*max(0,1-f/123)**2)*q
            y=61+45*q+11*sin(f*.063)*smooth(f/60)*q+48*sin(q*pi)
        flight+=bytes((round(x),round(y)))
    (out/'dawnflight.bin').write_bytes(flight)
    data=brand()+music()
    assert len(data)==7680
    data=data.ljust(8192,b'\0')+b''.join(palette(n) for n in range(8))
    for i in range(32):
        a=tau*(i/32+.006*sin(i*13))
        for j in range(64):
            d=10+j*2
            u=round(d*cos(a));v=round(d*sin(a))
            data+=bytes((u&255,v&255))
    assert len(data)==16384
    (out/'dawnfx.bin').write_bytes(data)
if __name__=='__main__':make()
