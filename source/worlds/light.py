"""The sun circuit. Native palette sequences, etched conduits and readable OBJ cells."""
from math import sin, cos, hypot, pi, atan2, exp

# Four shadow values, four structural colours, four live conductors,
# four reflected lights and four ceramic shades. 204..223 in CGRAM.
materials=[
 '03061b 0b1234 13224c 25527e 201535 66375a ba6356 ffa862 143a60 117699 23d5cb b7fff1 362347 864169 ef685d ffb96d 08152e 15284c 214572 43739a',
 '080419 210a2b 431648 742059 351030 802339 c7432e ff9650 681c35 cd3935 ff6931 ffe8a5 2a1841 80254d c74376 ff8494 190c26 3f183d 62224b 983a56',
 '01051e 061644 073375 095a98 081440 10377a 1059ae 2baade 034478 057dba 1ce5ef a2fff3 161b62 4034ad 805bea d5aeff 07143b 102869 1e4391 307dc7',
 '100421 260d39 531555 8a245f 30113c 681855 bf356f fd6385 343464 426da0 36cdbf a2fff1 391249 802561 d95178 ff8779 180b2f 321748 51225a 813366',
 '060120 110933 341a60 653999 1c0e4d 49208d 874bd1 dd8df8 1a3069 375db7 58c9f6 b8ffff 311644 962472 ed4cb0 ffb9bd 120930 22114e 382074 62459c',
 '02071d 091333 152454 394887 152150 274489 467cc3 88cdef 0e3268 1a70ad 41cced d0feff 322060 6938ae b460ec f5b1f5 0a0e28 151d46 2b3975 566497',
 '080212 1a0921 37102b 872831 301524 76302b ba4a22 ff8738 133752 196286 32cecd b8ffdf 491527 ac2930 f94c1c ffac43 160917 36122b 59253b a74639',
 '02031a 140931 30114e 652083 400f50 8c216b df4581 ff956b 143a73 1d75c2 46e5e8 d6ffff 430b4e a72375 ff4674 ffb565 090830 201047 47186b 772a89']
def energy(style,index,rgb,light,mix):
    # Eight resting charge levels plus a 16-step outward travelling wave.
    # Only the inset conductors reach white. The playfield never flashes white.
    source=list(map(rgb,materials[style].split()))
    source[16]=mix(source[0],source[16],.35)
    depth=[0,0,0,0,4,5,6,7,7,8,9,10,1,2,3,4,0,0,0,0]
    target=rgb(['8cfff5','ffce6c','75fff2','ff96bf','ed9eff','c0faff','ffbe48','ffd997'][style])
    result=[]
    for k,c in enumerate(source):
        strength=min(index,7)/7
        gain=.68+.29*strength if depth[k] else .77+.14*strength
        col=light(c,gain)
        if index>=8 and depth[k]:
            a=exp(-((index-8-depth[k])/2.05)**2)
            col=mix(col,target,.84*a)
        result.append(col)
    return result

def road(style):
    # A conductor in the centre and a pair at the physical lane coordinates.
    # Ornament lives on the two outer banks, never in the sockets' flight paths.
    def path(x,y):
        u=abs(x-63.5);q=int(u);r=y%24
        d=abs(q-36);v=abs(r-12)
        if q>=63:return 204
        if q>=59:return 204+[3,2,1,0][q-59]
        if d==0 or q==0:return 204+(8 if r>3 else 10)
        if d==1 or q==1:return 204
        if q>=49:
            e=q-49
            if style==0:
                if r in (0,23):return 204
                if e in (0,1,8,9):return 204+[7,5,4,6][e%8 if e<2 else e-6]
                return 204+(10 if 4<=e<=5 and v in (4,5,6) else 5 if v>8 else 1)
            if style==1:return 204+([4,5,6,7,0,16,17,17,18,16][e] if (e+r)%12>2 else 13)
            if style==2:return 204+([2,9,10,3,2,1,1,2,9,2][(e+round(2*sin(r*pi/12)))%10])
            if style==3:return 204+int(12+3*(.5+.5*cos(e*.87+pi*r/12)))
            if style in (4,5):return 204+([0,6,7,9,8,2,4,5,6,0][e] if v+e//2>3 else 14)
            if style==6:return 204+([4,7,6,5,0,14,0,6,5,4][e] if r%8>1 else 1)
            return 204+[1,5,6,7,0,3,2,14,15,3][e]
        if q>=45:return 204+[1,8,9,0][q-45]
        if q>=41:return 204+int(q==43)
        if d<5 or q<5:return 205
        # Temple arcades, furnace, waves, gills, twin prisms, rotor and nova.
        h=q-18
        if style<2:
            if q in (5,31):return 206
            if style==0:
                t=abs(h)+v
                if t in (8,9):return 204+(5 if t==8 else 4)
                if v>=10:return 204+int(v==10)
                if abs(h)<3 and v<5:return 204+[13,12,0][abs(h)]
                return 204+int(t>8)+16
            t=(r+q)%12
            return 204+([0,4,5,4,16,16,17,17,17,17,17,16][t] if abs(h)<10 else 2)
        if style==2:
            t=(q+round(3*cos(y*pi/12)+2*sin(y*pi/24)))%13
            return 204+[9,3,2,2,2,1,1,1,16,16,1,2,3][t]
        if style==3:
            t=int(hypot(h,v*.9))%13
            return 204+[1,1,4,4,5,4,1,1,12,13,4,2,1][t]
        if style in (4,5):
            a=abs(h)+v
            if a==12:return 210
            if a==6:return 213
            return 204+([16,17,18,17] if style==4 else [2,4,5,4])[int(h>v)+2*int(-h>v) if r<12 else 3]
        if style==6:
            t=max(abs(h),v)
            if t<2:return 218
            if t in (6,7,8) and min(abs(h),v)>2:return 204+[4,6,5][t-6]
            return 204+int(t>3)+16
        t=(q-2*abs(r-12))%18
        return 204+([13,14,12,1,2,3,1,1,1,1,17,16,16,16,16,16,12,12][t])
    return path

def sky(style):
    # A quiet atmospheric band outside the bent rail, without dot-like specks.
    def sample(x,y):
        s=sin((x+2*y)*pi/16)+.45*cos(y*pi/8)
        if style==2:s=sin(x*pi/16+sin(y*pi/16))
        if style in (4,5):s=cos((x-y)*pi/16)
        return 204 if s<.64 else 220
    return sample

def optics(put):
    def stamp(t,*rows):
        assert all(len(s)==16 for s in rows),(t,rows)
        for y,s in enumerate(rows):
            for x,c in enumerate(s):
                if c!='.':put(t,x,y,int(c,16))
    # Square dark socket inside two gold rails with polarized contacts.
    stamp(140,
      '....11111111....','..117888888711..','.18776677667781.','1876111771116781',
      '1861111111111681','1861111111111681','1751111111111571','1766111111116671',
      '1766111111116671','1751111111111571','1651111111111561','1651111111111561',
      '1565111661115651','.16765566556761.','..116777777611..','....11111111....')
    for y,row in enumerate(['........','.....11.','....181.','...18a1.','..18a91.','.18a9f11',
                            '18a9ffa1','1a9faaa1','19ff9911','1f99111.','1a91....','191.....',
                            '1a1.....','11......','........','........']):
        for x,c in enumerate(row):
            if c!='.':put(6,x,y,int(c,16))
    # Closed night-side beacon. The diagonal shutter asks for a flip.
    stamp(234,
      '.....111111.....','....1eeeeee1....','...1effffffe1...','..1ef11111ffe1..',
      '.1ef11111eee1e1.','1ef11111eeef1fe1','1ef1111eeef11fe1','1ef111eeef111fe1',
      '1ef11eeef1111fe1','1ef1eeef11111fe1','1e1eeef111111fe1','.1eeef111111fe1.',
      '..1eff11111fe1..','...1effffffe1...','....1eeeeee1....','.....111111.....')
    for y in range(16):
        for x in range(16):
            u=x-7.5;v=y-7.5;a=abs(u);b=abs(v);d=a+b;r=hypot(u,v)
            # A charged star, then a small recessed window. Same anchor at both sizes.
            if r<7.8:
                put(236,x,y,1 if r>=7 else 8 if min(a,b)<1 or r<3 else 7 if r<4.5 or r>=6 else 5)
            if d<=6:
                put(238,x,y,1 if d==6 else 9 if d==5 else 15 if d>=3 else 10)
            # The interceptor keeps its forked wings around the sun while towing.
            if 4.2<r<7.9:
                put(138,x,y,1 if r>=7 or r<5 else 8 if r<6.2 or a<1 else 10)
            if r<7.9:
                # Directional blue launch seal, opposed to the empty gold well.
                ink=1 if r>=7 or r<5 else 10 if u+v<0 else 9
                if b<4 and abs(u-2+b)<1.2:ink=8
                put(168,x,y,ink)
            # The midday and night switches keep the same gold rim when live.
            if r<7.9:
                rim=1 if r>=7 else 7 if r>=5.6 else 1
                put(198,x,y,8 if r<4.6 and hypot(u-1.9,v+1.6)>3.6 else rim)
                put(200,x,y,7 if r<2.7 or min(a,b)<1 and r<4.7 else rim)
            # Return shields and reactor hearts have distinct silhouettes.
            if b<7 and a<min(7,9-v*.8):
                c=1 if a>min(6,8-v*.8) or b>5.9 else 9 if a>min(4,6-v*.8) or b>4.2 else 15
                if abs(u+2-abs(v))<1.2 and b<4.5:c=8
                put(202,x,y,c)
            if d<8 or (v<0 and hypot(a-3,v+2)<4.5):
                put(204,x,y,1 if d>=7 else 8 if r<=2.6 else 13 if u+v<0 else 12)
            if r<=7.8:
                put(206,x,y,1 if r>7 else 13 if r>5 else 15 if min(a,b)>1 and d>3 else 8)
    for y in range(8):
        for x in range(8):
            a,b=abs(x-3.5),abs(y-3.5)
            # A sight line uses narrow cyan dashes, never the sun's orange wake.
            if a+b<=2:put(9,x,y,10 if a+b==1 else 9)
            # Progress lamps in the top rail and the new launch diagram arrows.
            if max(a,b)<3 and a+b<5:
                put(27,x,y,14 if max(a,b)>2 else 15)
                put(53,x,y,8 if a+b<=2 else 6)
            if b<3.5 and abs(5-x-b)<1.25:put(61,x,y,10 if x<4 else 8)

            if a+b<=2:put(50,x,y,8 if a+b==1 else 4)
            for t,h,k in ((62,a,y),(63,b,x)):
                if (h<3 and k in (3,4)) or h<1 and 1<=k<=6:
                    put(t,x,y,8 if k==4 and h<2 else 4 if k>=3 else 3)
