"""Registered Mode 7 terrain. All sample paths are inverses of the collision chart."""
from math import sin,cos,hypot,pi,exp,atan2,sqrt
def profile(words):
    out=bytearray()
    for family in range(8):
        for step in range(32):
            # Vary the angle between the two ends of the span. The narrow
            # point remains attached while the far bank moves independently.
            k=(step-16)/16
            a=[];h=[];v=[];sy=[];mid=[];left=[];right=[]
            for y in range(256):
                d=(y-112)/112
                p=k*2.6
                j=family
                z=[.88*d+.18*d**3, .78*d+.41*d**3,1.22*d+.21*sin(4*d+p)/1.7,
                   .67*d+.80*d**3,1.44*d+.22*sin(4.7*d+p),.82*d+.50*d**3,
                   1.21*d+.36*sin(3*d-p),.73*d+.88*d**3][j]
                x=[52*d*k+11*sin(3*d),36*sin(3*d+p)+23*k*d,46*sin(d*4+p)+12*k,
                   48*d*k+26*cos(d*3+p),34*cos(5*d+p)+16*sin(3*d-p),
                   45*sin(4*d-p)+14*d,44*sin(d*3+p)+15*sin(6*d-p),
                   42*cos(5*d+2*p)+12*sin(7*d-p)][j]
                c=[1.46-.8*d*d,.75+.87*exp(-d*d*8),1.15+.49*cos(4*d+p),
                   2.65*exp(-d*d*18)+.55,.84+.75*abs(sin(5*d+p)),
                   .6+min(2.8,1/max(.26,abs(cos(3.4*d+p)))-1),1.2+.75*cos(3*d-p),1.35+.89*sin(5*d+p)][j]
                # Compressed centre and distant horizon. Keep every
                # visible lane within the signed 10-bit transform domain.
                sc=round(256*min(2.09,max(.51,c)))
                cen=128+round(x)
                world=round(112*z)
                sy.append(world)
                a.append(sc)
                h.append(-cen)
                v.append(world-y-1)
                mid.append(cen)
                left.append(cen-round(36*256/sc))
                right.append(cen+round(36*256/sc))
            assert all(sy[i]<=sy[i+1] for i in range(223))
            inv=bytearray()
            n=0
            for dy in range(-256,256):
                while n<223 and sy[n]<dy:n+=1
                row=n if n==0 or abs(sy[n]-dy)<abs(sy[n-1]-dy) else n-1
                inv.append(row if sy[0]<=dy<=sy[223] else 255)
            out+=words(*a)+words(*h)+words(*v)+inv+words(*mid)+words(*left)+words(*right)+words(*(-i for i in a))
    assert len(out)==32*32768
    return out

colors=[
'020516 081331 153357 316993 482337 924741 d48842 ffcd75 13406a 1692ad 45edd7 e6ffe1 2a1837 69304a fd8650 ffdc80 08162b 233955 456a82 819fb0',
'100821 1f0c36 4d2451 9c4464 2d2047 673d5d a96153 f39864 954452 d64f45 ff9c37 fff3a8 431541 a53843 ff5e28 ffdf81 280d36 482044 874454 b58482',
'010e24 051f40 104c71 247e92 082856 115281 1685aa 67c9d5 004068 0088b1 3efbf1 d7ffed 121956 383098 8779ef d7f6ff 071c41 092b54 184e85 4a94b2',
'120b2b 1e143c 582455 8e4776 490d41 8a245a cd4463 fc807c 383367 545db3 55dfce d6ffd3 812444 e24058 ff9256 ffd589 330e38 67174e 943466 d15a76',
'0a0521 161037 2d1e5f 5b4f9f 241359 4c308f 7456bd c79bee 363f76 2974a4 5fdff0 ebfbff 381852 8c3598 e56abc ffeab9 171637 393065 635c9c 9a9fc8',
'080b26 091736 212959 596698 193151 395a88 6083bd a5e1ed 275677 358eaa 63faf9 f1ffff 2c2154 7e2c78 ff70ae ffe4af 101836 25345e 4c7099 96c2dd',
'110817 251125 3e2738 865042 4c2a32 944731 e28334 ffc053 21496a 1c96ae 68f1ea e4ffe1 6e1836 c73725 ff7b19 ffea91 17102b 392442 784057 c28363',
'04021f 1b0f3a 372964 8168ae 433267 75529b d18799 ffdeaf 263c78 287ab4 46edee e2feff 782150 e74e62 ff9450 ffffbc 130938 342463 69478d b27db4']
def tones(style,f,rgb,light,mix):
    pal=list(map(rgb,colors[style].split()))
    for i in (3,10,14):
        pal[i]=mix(pal[i-1],pal[i],.77+.23*sin(f*pi/32))
    return pal

def landscape(style,board,tile):
    # 96 road tiles and 16 deep-sky tiles. Each chapter has its own material.
    from light import road,sky
    path=road(style)
    space=sky(style)
    data=[tile(i*8,j*8,path) for j in range(6) for i in range(16)]
    data.extend(tile(i*8,j*8,space) for j in range(4) for i in range(4))
    for y in range(128):
        for x in range(-56,56):
            if -8<=x<8:idx=144+(y%6)*16+x+8
            else:idx=240+(y%4)*4+x%4
            board[y*128+x%128]=idx
    return data


def extras(put):
    def stamp(t,lines):
        for y,line in enumerate(lines):
            for x,c in enumerate(line):
                if c!='.':put(t,x,y,int(c,16))
    stamp(142,[
    '.......11.......','..11..1331..11..','..141133331141..','..134435543431..',
    '..135416614531..','.13451333315431.','1346184114816431','1346134884316431',
    '1346134884316431','1346184114816431','.13451333315431.','..135416614531..',
    '..134435543431..','..141133331141..','..11..1331..11..','.......11.......'])
    stamp(170,[
    '..11........11..','.1441......1441.','.13441....14431.','.11433111133411.',
    '..143333333341..','..144111111441..','.13418811881431.','1344188118814431',
    '1344311111134431','1144334554334411','.11433577533411.','..113315513311..',
    '...1111331111...','...11..11..11...','..11........11..','................'])
    for y in range(16):
        for x in range(16):
            u=x-7.5;v=y-7.5;r=hypot(u,v);d=abs(u)+abs(v)
            if d<=7:put(172,x,y,1 if d==7 else 8 if d in (1,6) else 10 if u<v else 9)
            if 3<r<7.9:put(174,x,y,1 if r>7 or r<4 else 8 if r<5 else 13 if u>v else 12)
            if d<8:put(192,x,y,1 if d==7 else 6 if d==6 else 8 if d<2 else 13 if u>v else 12)
    for i,c in enumerate([4,14,7,10,13]):
        stamp(28+i if i<4 else 49,
              [s.replace('c',hex(c)[2:]) for s in ['.11.11..','1cc1cc1.','18cccc1.','1ccccc1.','.1ccc1..','..1c1...','...1....','........']])
    # Eight masks with individual crowns, jaw lines, gems and eyes.
    for n in range(8):
        t=256+n%4*4+n//4*64
        p=[(2,3,4,6),(2,5,6,7),(15,9,10,8),(2,12,13,8),(15,14,10,8),(2,4,5,7),(15,12,13,10),(2,5,7,8)][n]
        def fill(x,y):
            a=abs(x-15.5);b=y-15.5;d=hypot(a,b)
            if n in (0,1,5,7):
                if d<15 and (d<13 or cos(atan2(b,a)*12)>.05):
                    if d>11:return p[2 if d<14 else 0]
                    if d>8:return p[1] if int(a+b)%4 else p[0]
                    return 1
                if a<3 and abs(b)<16:return p[3]
            if n in (2,3,4,6):
                if a>6 and y<10 and y>16-a and a<16-y*.23:return p[2] if y<18-a else p[0]
                if a<15-abs(b)*.36 and b<14-.6*a and b>-12+.43*a:
                    if a+abs(b)*.63<10:return 1
                    if a>7 and b>0:return p[2] if int(b+a)%6<2 else p[1]
                    return p[2] if b<-6 else p[1]
            return 0
        for y in range(32):
            for x in range(32):
                a=abs(x-15.5);b=y-15.5;d=hypot(a,b)
                val=fill(x,y)
                if not val and any(fill(x+i,y+j) for i,j in ((0,1),(0,-1),(1,0),(-1,0))):val=1
                if d<8:val=p[1] if d>7 else 1
                if n in (0,2,4,6):
                    if abs(b+int(a/3))+abs(a-5)*.72<3.5:val=8 if a<5 else 6 if n!=2 else 10
                    if a+abs(b-7)<3:val=p[3]
                else:
                    if a+abs(b)*1.6<10:val=8 if d>4 else p[2] if d>=2 else 1
                    if d<1:val=8
                if abs(b+10)+a<3:val=8 if a<1 else p[3]
                if val:put(t,x,y,val)
    # One continuous 128x32 die-cut wordmark, packed as a pair of OBJ rows.
    def letter(i,x,y):
        if not (0<=x<18 and 0<=y<23):return False
        h=abs(x-8.5)
        if i==0:return y*.215-1<=x<18-y*.215 and h>2.9-y*.215
        if i==1:
            return h+abs(y-11)<16 and (h>3.5 or abs(y-11)>6)
        if i==2:
            if y>=13:return x<5 or 7+(y-13)*.55<=x<13+(y-13)*.55
            return h+abs(y-6)<12 and (x<5 or x>=12 or y<4 or y>=9)
        if i==3:return y<5 or h<3
        if i==4:return x<5 or y<5 or y>=18 or 9<=y<13 and x<15
        return abs(h-abs(y-11)*.59)<3.6
    dots=set()
    for y in range(23):
        for x in range(120):
            if letter(x//20,x%20,y):dots.add((x+8-y//4,y+2))
    for y in range(32):
        for x in range(128):
            if (x,y) in dots:
                c=[8,8,11,7,7,6,6,5,5,4,3,2,14,9,10,8,10,9,9,14,12,12,13][y-2]
                if (x,y-1) not in dots:c=8
                elif (x-1,y) not in dots:c=7 if y<14 else 10
                elif (x+1,y) not in dots:c=4 if y<14 else 14
            elif (x+1,y-2) in dots or (x+2,y-4) in dots:c=3 if y<14 else 15
            elif any((x+i,y+j) in dots for i,j in [(0,1),(1,0),(-1,0),(0,-1)]):c=1
            else:continue
            put(384,x,y,c)

    # Field icons. Solid outline, shape and hue encode the contact rule.
    for y in range(16):
        for x in range(16):
            u=x-7.5;v=y-7.5;r=hypot(u,v);a=abs(u);b=abs(v)
            if r>7.9:continue
            put(194,x,y,1 if r>=6.8 else 7 if a+b<3 or abs(a-(b+2))<1 else 4)
            put(196,x,y,1 if r>=6.8 else 10 if a<1 or b<1 or 3<r<4 else 2)
    for n,(shadow,mid,lit) in enumerate([(2,5,7),(15,9,10),(12,13,8),(4,6,11),(15,12,7)]):
        for y in range(16):
            for x in range(16):
                a=x-7.5;b=y-7.5
                if a*a+b*b>61:continue
                lighting=-.53*a-.47*b+.23*(61-a*a-b*b)**.5
                cut=int(b+9+2*sin((a+n)*.58))
                c=1 if a*a+b*b>51 else lit if lighting>3 else mid if lighting>0 else shadow
                if cut%5==1 and c==mid:c=lit
                if (x,y)==(5,4):c=8
                put(224+2*n,x,y,c)
