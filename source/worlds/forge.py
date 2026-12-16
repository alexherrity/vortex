"""Offline quantization of the inverse lens, color ramps and force lookup."""
from math import pi,sin,cos,sqrt,atan2,log,exp,hypot
from pathlib import Path
from struct import pack
from random import Random
import sys,hashlib

root=Path("build")
def wr(s,data):(root/(s+".bin")).write_bytes(data)
def words(*seq):return pack('<'+'H'*len(seq),*(round(q)&65535 for q in seq))
if len(sys.argv)>1:
    cart=bytearray([255])*(4<<20)
    occupied=set()
    for name,start,count in [('code',0,1),('mode',1,1),('actors',2,1),('color',3,8),('incline',11,1),('forces',12,4),('lens',16,44),('planet',60,16),('newcode',109,1),('orbits',111,1),('bodies',116,2),('strip',76,32),('atlas',108,1),('dim',110,1),('worlds',112,4),('torque',118,1),('audio',119,1),('song',120,1),('swell',121,4),('extra',125,3)]:
        d=(root/(name+'.bin')).read_bytes()
        banks=range(start,start+count)
        assert start+count<=128 and occupied.isdisjoint(banks),name
        occupied.update(banks)
        assert len(d)<=count*32768,name
        cart[start*32768:start*32768+len(d)]=d
    # The cinematic shares the cartridge with the campaign. Guard every
    # claimed gap, including the unused zero-force field and planet padding.
    def fill(bank,offset,d,empty=255):
        k=bank*32768+offset
        assert offset+len(d)<=32768 and cart[k:k+len(d)]==bytes([empty])*len(d),(bank,offset)
        cart[k:k+len(d)]=d
    fill(2,16384,(root/'dawnobj.bin').read_bytes())
    fill(108,16384,(root/'dawncity.bin').read_bytes())
    fill(12,0,(root/'dawnfx.bin').read_bytes(),0)
    art=(root/'dawnart.bin').read_bytes()
    assert len(art)==32768
    for i in range(16):fill(60+i,30720,art[2048*i:2048*i+2048],0 if i<15 else 255)
    # Each bank of fourteen 2,304-byte matrix records leaves 512 bytes.
    # Twelve new palettes fit there without moving a single lens coefficient.
    beams=(root/'light.bin').read_bytes()
    assert len(beams)==16*480
    for i in range(16):fill(16+i,32256,beams[i*480:i*480+480],0)
    ck=sum(cart)&65535
    cart[32732:32736]=words(ck^65535,ck)
    assert sum(cart)&65535==ck
    Path('../dist/worlds.sfc').write_bytes(cart)
    print(hashlib.sha256(cart).hexdigest())
    exit()

# Half-width logarithmic texture. Palette slots encode angle and unwrapped depth.
def grid(x,y):
    x=x%32;y=y%32
    # Interlocking, stepped paving. A glint runs around the inlaid cross.
    y0=y
    if style in (2,3,4,7):x,y=(x+y)%32,(x-y)%32
    a=min(x,32-x);b=min(y,32-y)
    d=max(a,b);h=min(a,b)
    r=a+b
    if d<=2:return 197 if d==1 else 194
    if 4<=r<=6:return 195 if r==4 else 194
    if h==0:return 195 if d>7 else 193
    if h==1:return 194
    if d>=15 and h>5:return 195 if d==15 else 192
    if d==12 and h>=5 or h==5 and d>=12:return 196
    if d==11 and h>=5 or h==4 and d>=12:return 194
    if d==10 and h>=7 or h==7 and d>=10:return 194
    if h==8 and d==8:return 197
    return 192 if (x<16)^(y<16) else 193
def tex(x,y):
    u=x+.5;v=y+.5
    r=hypot(u,v)
    angle=atan2(v,u)
    if style==1:r=max(abs(u),abs(v),.707*(abs(u)+abs(v)))
    if style==2:r=.88*r+.16*(abs(u)+abs(v))
    if style==3:r*=1+.083*cos(5*angle+2*sin(.075*r))
    if r>60:
        a=angle+max(0,(72-r)/12)**3*.25
        k=r-18*max(0,(72-r)/12)**3
        return grid(round(cos(a)*k),round(sin(a)*k)) if r<72 else grid(x,y)
    if r>58:return 199 if r<59 else 200
    if r<4.5:return 201
    if r<6:return 202
    if r<7:return 203
    z=log(58/r)
    a=angle/(2*pi)
    if style==0:
        z*=2.32
        t=a*9-z*.54
    if style==1:
        z*=1.18
        t=a*8
    if style==2:
        z*=1.52
        t=a*6+.74*sin(z*3.14)
    if style==3:
        z*=1.61
        t=a*5+1.22*z
    if style==4:
        z*=2.03;t=a*8+.58*cos(4*z)
    if style==5:
        z*=1.58;t=a*10+.65*z
    if style==6:
        z*=1.34;t=a*4+1.55*sin(z*2)
    if style==7:
        z*=1.9;t=a*11-.19*z
    return int(z*24)%24+int(t%1*8)*24
def tile(x,y,f):return bytes(f(x+i,y+j) for j in range(8) for i in range(8))
# Every 32-tile slice covers one larger annulus. Peripheral periodic
# material moves last, after the new opening has reached the edges.
from atlas import landscape,tones,extras,profile
sites=sorted((hypot(x+.5,y+.5),x,y) for y in range(-8,8) for x in range(-8,8))[:128]
worlds=bytearray()
# An entire 1024-high strip occupies one part of the map. The spiral
# is centred half a world away. The tile indices are common to all skins.
board=bytearray((128+x%4+4*(y%4) for y in range(128) for x in range(128)))
for i,(_,x,y) in enumerate(sites):board[(y+64)*128+x+64]=i
for style in range(8):
    tiles=[tile(x*8,y*8,lambda u,v:tex(round(1.43*u),round(1.43*v))) for _,x,y in sites]
    tiles.extend(tile(x*8,y*8,grid) for y in range(4) for x in range(4))
    tiles+=landscape(style,board,tile)
    assert len(tiles)==256
    worlds+=b''.join(tiles)
wr('worlds',worlds)
from planets import sheets,surfaces
wr('bodies',surfaces(tile,board))
wr('planet',sheets(words))
mode=bytearray(32768)
mode[0::2]=board;mode[1::2]=worlds[:16384]
wr('mode',mode)

palettes=[
    ('030421','0a1b62','0861c9','01ded0','78ffff','FF765A'),
    ('100424','3c0936','a12239','ff5329','ffc777','78e5ff'),
    ('010626','081b69','0c52bd','15c5dc','d5fffe','935cfe'),
    ('100323','410e46','9a1f65','f65879','ffbea5','57f8db'),
    ('0a042b','270f65','7131b9','d571fe','fde4ff','5ce5ff'),
    ('070d31','132962','295fc0','64cfff','e3ffff','fe82ce'),
    ('10031d','3f0f25','a33b1a','f98524','ffe59a','4fffd4'),
    ('050327','290d58','8f1c78','fb3860','ffd677','35e4ff')]
def rgb(h):return tuple(bytes.fromhex(h))
def light(c,f):return tuple(min(255,max(0,round(x*f))) for x in c)
def mix(a,b,k):return tuple(round(x+(y-x)*k) for x,y in zip(a,b))
def palette(seq):
    assert len(seq)==256
    return words(*(r//8+32*(g//8)+1024*(b//8) for r,g,b in seq))
def shade(k,pal):
    k=min(3.999,max(0,k))
    return mix(pal[int(k)],pal[int(k)+1],k%1)
data=bytearray()
for style,p in enumerate(palettes):
    pal=list(map(rgb,p))
    for frame in range(64):
        seq=[]
        for i in range(192):
            a=i//24
            z=((i%24)-frame*24/64)%24
            if style==0:
                s=[1.5,1.3,1.15,1,.8,.64,.48,.23][a]
                k=3.5 if z<2 else (.12 if z>22 else 2.13-z*.055)
                if a==0:k+=.68
                if a==1 and z<5:k+=.68
                c=shade(s*k,pal)
                if 15<z<=17 and a==3:c=pal[5]
            if style==1:
                # Alternating copper and dark garnet bevelled checkerboard
                bright=(z<12)^(a<4)
                face=z%12
                k=(2.6 if bright else .45)+.33*cos(a*1.57)-face*.052
                if face<1:k+=1.24
                if face>11:k-=.56
                c=shade(k,pal)
                if a%4==3 and face<1:c=pal[5]
            if style==2:
                k=.37+.3*sin((a+z/3)*.78)
                if z<2:k=3.25
                elif z<6:k+=1.5-z*.14
                if a in (0,7):k+=1.44
                if a==0:k+=.9
                c=shade(k,pal)
                if a==4 and z<3:c=pal[5]
            if style==3:
                h=cos(z*pi/12)+1.3*sin((a+z/6)*pi/4)
                k=1.62+h
                c=shade(k,pal)
                if h>2:c=pal[5]
            if style>=4:
                edge=[.28,-.52,0,.23,.37,.1,-.3,-.7][a]
                k=1.62+edge+.45*cos(z*pi/12)
                if style==4:k+=.52*sin(z*.45+.3*a)
                if style==5:k+=.61*cos(1.57*a+.22*z)
                if style==6:k+=.59*cos(a*.78+.66*z)
                if style==7:k+=.56*sin(a*.76-z*.48)
                if z<1.5:k=3.27+edge
                if z>21:k=.19
                if a==3 and 6<z<15:k=.3
                c=shade(k,pal)
                if a in (3,4) and 9<z<11:c=pal[5]
            # Keep the silhouette of the gold sun readable at every depth.
            seq.append(light(c,.78 if style!=7 else .73))
        seq[0]=rgb("020313");seq+=[rgb('080a20'),rgb('10122c'),light(pal[1],.85),light(pal[2],.45),light(pal[2],.85),pal[4],pal[5]]
        seq+=[pal[3],pal[1],rgb('030012'),mix(pal[3],pal[4],.45+.35*sin(frame*pi/32)),pal[1]]
        seq+=tones(style,frame,rgb,light,mix);assert len(seq)==224
        seq+=list(map(rgb,['000000','030217','661954','bd2852','ff592e','ffab0c','ffdf27','ffff82','ffffff','46b3db','2aeaff','ffd9b4','935fff','eb51ff','5f6ca6','110f40']))
        seq+=seq[224:240]
        seq[248]=rgb('fff399');seq[250]=rgb('ff952e')
        data+=palette(seq)
        if style==0:
            if frame==0:dim=bytearray()
            dim+=palette([light(c,.4) for c in seq[:224]]+seq[224:])
wr('color',data)
wr('dim',dim)
from light import optics,energy
wr('light',b''.join(words(*(r//8+32*(g//8)+1024*(b//8) for r,g,b in energy(i,n,rgb,light,mix)))
                    for i in range(8) for n in range(24)))

# Native 4bpp carrier, sun and wake.
obj=bytearray(16384)
def put(t,x,y,c):
    at=(t+x//8+16*(y//8))*32
    for k in range(4):
        if c&(1<<k):obj[at+(k//2)*16+k%2+(y%8)*2]|=128>>(x%8)
def ball(t,r,seq):
    for y in range(8):
        for x in range(8):
            d=hypot(x-3.5,y-3.5)
            if d<=r:put(t,x,y,seq[min(len(seq)-1,int(d*len(seq)/r))])
for y in range(16):
    for x in range(16):
        r=hypot(x-7.5,y-7.5)
        if r<=7.5:
            c=[8,8,8,7,6,5,3,1][int(r)]
            if x<7 and y<7 and r<5:c=8
            put(0,x,y,c)
        if r<7.9 and r>=4.1 and abs(x-7.5)>.7 and abs(y-7.5)>.7:
            lit=r<7.2 and r>=5 and abs(x-7.5)>1 and abs(y-7.5)>1
            put(2,x,y,8 if lit else 1)
            put(4,x,y,5 if lit else 1)
            put(32,x,y,9 if lit else 1)
ball(8,3,[8,7,5,1])
ball(10,1,[8])
for i in range(6):ball(11+i+(11+i)//16*32,4-.6*i,[7,6,5,4] if i<3 else [5,4,3])
for i in range(8):
    put(24,i,3,8 if i in (2,3,4) else 6)
    put(24,3,i,8 if i in (2,3,4) else 5)
ball(25,2.8,[8,8,10,1])
ball(26,3,[8,8,6,1])

from art import draw
draw(put)
extras(put)
optics(put)
# Bolder HUD numerals with alternating gold, ice and warning red ink.
from art import caps
for i,col in enumerate(((8,7,6,5),(8,10,9,14),(8,6,4,3))):
    for n,c in enumerate('0123456789X'):
        bits=bytes.fromhex(caps[26+n if n<10 else 23])
        for y,row in enumerate(bits):
            for x in range(6):
                if row&(32>>x):put(448+i*16+n,x+1,y,col[y//2])
for y in range(8):
    for x in range(8):
        r=hypot(x-3.5,y-3.5)
        if r<4:put(459,x,y,[8,7,6,4][int(r)])
        if x==0 or y==0:put(460,x,y,4)
        if y in (1,2,3) and x>=1 and x<=6:put(461,x,y,10)
        if y==4 and x>=1 and x<=6:put(461,x,y,9)
        if (x==3 or y==3) and max(abs(x-3),abs(y-3))<4:put(462,x,y,8)
for portion in range(9):
    for x in range(8):
        for y in range(3):
            put(496+portion,x,y,[8,7,5][y] if x<portion else [14,1,14][y])
wr('actors',obj)

# Directional field sampled every four display pixels, clamped outside.
forces=bytearray()
for power in range(8):
    for j in range(-32,32):
        for i in range(-32,32):
            dx,dy=i*4,j*4
            r=hypot(dx,dy)
            f=power*.47/(1+(r/73)**1.8)
            forces+=words(f*dx/max(r,14),f*dy/max(r,14))
wr('forces',forces)
# Local shear at the moving eye, with the opposite bank deflecting back.
wr('incline',words(*(s*3.1*(exp(-(y/27)**2)-.26*exp(-((abs(y)-50)/18)**2)) for s in range(-16,16) for _ in range(2) for y in range(-128,128))))

# Inverse affine coefficients sampled across an extended 384 line strip.
# The ROM selects a moving 224-line viewport and focal point independently.
lens=bytearray()
# Three distinct matrix strips per shape (D shares A). Fourteen
# 384-row profiles fit per bank, including 40 reversible recoil paths.
# Ease the withdrawal with a smaller family of recoil angles.
def compact(i):return i if i<688 else 688+((i-688)//16*9//40)*16+(i%16)
# Sample 424 of 640 rotations, leaving all 48 pull and 144 recoil poses.
def atlas_index(i):
    i=compact(i)
    if i<48:return i
    if i<688:return 48+(i-48)*424//640
    return i-216
for ix in range(616):
    si=ix if ix<48 else (48+round((ix-48)*640/424) if ix<472 else ix+216)
    sample=si if si<688 else 688+round((si-688)//16*40/9)*16+si%16
    if ix%14==0 and sample:lens+=bytes(32768-len(lens)%32768)
    u=min(1,sample/48)
    p=max(0,sample-48)*2*pi/640
    if sample>=688:
        p=((sample-688)//16)*2*pi/40
        u=((sample-688)%16+1)/16
    turns=round(p/pi)
    size=.995*(.235**u)
    waves=[[],[],[],[]]
    for y in range(-192,192):
        d=y/105
        q=abs(d)
        t=exp(-d*d)
        seam=1-exp(-d*d*4)
        # Evolving tunnel, horizontal crest, twisting vanes and a returning roll.
        curl=(.5-.5*cos(2*p))**2
        tide=(.5-.5*cos(3*p))**2
        roll=(.5-.5*cos(p))**3
        wave=sin(5.25*d+5*p)
        k=size*exp(u*(.36*sin(p*4-.66*q)+.18*sin(p*9+q*3)*seam
                     -.42*roll*t+.30*tide*wave*seam+.075*d*d))
        theta=u*(.69*t+2*p+.65*sin(3*p)+.31*sin(6*p+2*d)
                 +seam*(1.03*curl*sin(3.4*d-4*p)+1.18*roll*d+.28*tide*wave))
        theta+=turns*2*pi*(1-u)
        c=cos(theta)*k*256;s=sin(theta)*k*256
        for a,v in zip(waves,[c,-s,s,c]):a.append(v)
    lens+=b''.join(words(*a) for a in waves[:3])
wr('lens',lens)
# Additional player-written deformation. Preserve a straight throat and
# wind the two hemispheres in opposite directions as torque builds up.
torque=bytearray()
for energy in range(-16,16):
    torque+=words(*(energy*(sin(y/36)*(1-exp(-y*y/1100))*2.65-.012*y) for y in range(-192,192))).ljust(1024,b'\0')
wr('torque',torque)
# A second wave travels up the walls, entering from the edge and
# dispersing at the throat. $210E varies independently of $210D.
swell=bytearray()
for n in range(128):
    p=n*2*pi/128
    swell+=words(*(8*(1-exp(-y*y/3400))*sin(p+abs(y)/23)*(.5+.5*sin(p/2)**2) for y in range(-192,192))).ljust(1024,b'\0')
wr('swell',swell)
wr('strip',profile(words))
from map import campaign
if Path('sound.py').exists():
    import sound
    spc=sound.program()
    songs=sound.chapters()
else:
    spc=b''
    songs=[bytes(64)]*8
wr('audio',spc)
wr('song',b''.join(songs[:2]))
wr('extra',b''.join(songs[2:]))
t=f'SPCSIZE={len(spc)}\nSONGSIZE={len(songs[0])}\n'
def tab(name,seq):
    global t
    t+=name+': .word '+','.join(str(round(x)&65535) for x in seq)+'\n'
tab('shift',[min(7,1+int(i*.19)) for i in range(48)])
tab('slopeBase',[32768+1024*i+512 for i in range(32)])
tab('fieldx',[128+91*cos(i*2*pi/13) for i in range(13)])
tab('fieldy',[112+73*sin(i*2*pi/13) for i in range(13)])
tab('speedx',[-15*sin(i*2*pi/13) for i in range(13)])
tab('speedy',[15*cos(i*2*pi/13) for i in range(13)])
tab('orbitX',[round(15*cos(i*2*pi/256)) for i in range(256)])
tab('orbitY',[round(15*sin(i*2*pi/256)) for i in range(256)])
tab('throat',[round(sqrt(169-i*i)) for i in range(-13,14)])
tab('glowAddr',[0xfe00+40*(n%12) for n in range(24)])
tab('tailtiles',[11,12,13,14,15,48])
tab('lensBank',[16+atlas_index(i)//14 for i in range(1328)])
tab('lensAddress',[32768+atlas_index(i)%14*2304 for i in range(1328)])
tab('sine',[32*sin(i*pi/128) for i in range(256)])
tab('arc',[i*i//1120 for i in range(-256,256)])
tab('width',[max(16,60-i) for i in range(48)])
from script import compile_script
charts=compile_script(words)
wr('orbits',charts)
from map import rooms
# B, A and S use one, two and three times these room thresholds.
par=[]
for i,desc in enumerate(rooms):
    n=len(desc[4])+sum(charts[i*512+j*64+10] for j in range(8))
    par.append(55 if i==0 else round(n*18*[1.12,1.30,1.40,2.50,1.80][i//12]))
(root/'par.inc').write_text('.word '+','.join(map(str,par))+'\n')
from planets import phases
tab('polarBank',phases()[0])
tab('polarOffset',phases()[1])
data,defs=campaign(words)
wr('atlas',data)
t+=defs
(root/'coords.inc').write_text(t)
