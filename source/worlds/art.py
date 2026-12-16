from math import hypot
letters='A E11F11 B 1E111E111E C F101010F D 1E1111111E E 1F101E101F F 1F101E1010 G F101311F H 11111F1111 I E040404E J 70101110E K 11121C1211 L 101010101F M 111B151111 N 1119151311 O E111111E P 1E111E1010 Q E111115F R 1E111E1211 S F100E011E T 1F04040404 U 111111110E V 1111110A04 W 1111151B11 X 110A040A11 Y 110A040404 Z 1F0204081F'.split()
glyph=dict(zip(letters[::2],letters[1::2]))
glyph.update(A='0E111F1111',C='0F1010100F',G='0F1013110F',I='0E0404040E',O='0E1111110E',Q='0E1111150F',S='0F100E011E')
from math import hypot,atan2,sin,cos,pi,log
glyph.update({'0':'0E1315110E','1':'040C04040E','2':'1E010E101F','3':'1E0106011E','4':'12121F0202','5':'1F101E011E','6':'0E101E110E','7':'1F01020404','8':'0E110E110E','9':'0E110F010E'})
# Narrow cartridge capitals with a full seven-pixel cap height. Keep the
# five-line face above for the compact counter tiles and movie typography.
caps="""0e11111f111111 1e11111e11111e 0f10101010100f 1e11111111111e
1f10101e10101f 1f10101e101010 0f10101711110f 1111111f111111 0e04040404040e
0702020202120c 11121418141211 1010101010101f 111b1515111111 11191915131311
0e11111111110e 1e11111e101010 0e11111115120d 1e11111e141211 0f10100e01011e
1f040404040404 1111111111110e 111111110a0a04 11111115151b11 11110a040a1111
11110a04040404 1f01020408101f 0e11131519110e 040c040404040e 0e11010204081f
1e01010601011e 02060a121f0202 1f10101e01011e 0e10101e11110e 1f010204080808
0e11110e11110e 0e11110f01010e""".split()
def draw(put):
    assert len(caps)==36
    for c,code in zip(' ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789',['00'*7]+caps):
        rows=bytes.fromhex(code)
        for y in range(8):
            for x in range(8):
                ink=y<7 and 1<=x<=5 and rows[y]&(32>>x)
                put(32+ord(c),x,y,(8 if y<6 else 10) if ink else 1)
    # Hinged white teeth, clasped turquoise when locked. X flip for right side.
    for y in range(16):
        for x in range(16):
            d=abs(y-7.5)
            for t,bright in [(128,7),(130,10)]:
                if x>=1 and x<16-d*1.4:
                    c=1 if x<3 or x>13-d*1.4 or d>6 else (bright if x>8-d*1.3 or x==3 else 15)
                    put(t,x,y,c)
            r=hypot(x-7.5,y-7.5)
            # Rune stone and a barbed pulse.
            if max(d,abs(x-7.5))+r*.24<9:
                c=1 if r>=7 else 14 if y<4 else 15
                if abs(abs(x-7.5)+d-4)<1:c=9
                put(132,x,y,c)
            if r<5 or r<8 and (d<1 or abs(x-7.5)<1):
                put(134,x,y,8 if r<2 else 13 if r<4 else 1 if r<5 else 12)
            # Brass shield. Its face slides aside when the guardian is staggered.
            if d<8 and abs(x-7.5)<7-d*.3:
                put(136,x,y,1 if d>6 else 7 if d<1 or x in (4,11) else 5 if x<7 else 3)
    for y in range(32):
        for x in range(32):
            a=abs(x-15.5);b=abs(y-15.5)
            eye=hypot(a,b)
            for t,flash in [(160,False),(164,True)]:
                v=0
                if a+b*.6<17 and b<12:v=1 if b>10 else 3 if y>16 else 4
                if 10<a<15 and y>2 and y<25-a*.35 and (y>8 or a>12):v=6 if a>12 else 2
                if a+b<14:v=7 if a+b>11 else 2
                if a+2*b<14:v=1
                if eye<7:v=1 if eye>5 else 13 if eye>3 else 8
                if y>22 and a<4 and y<31-a:v=6 if y<27 else 3
                if v:put(t,x,y,8 if flash and v>1 else v)
    for y in range(8):
        for x in range(8):
            d=abs(x-3.5)+abs(y-3.5)
            for t,c in ((52,14),(54,10),(55,13)):
                if d<5:put(t,x,y,1 if d>3 else c if d>1 else 8)
            for t,c in ((56,9),(57,6),(58,10)):
                put(t,x,y,[1,c,8 if x<6 else c,14,15,15,1,1][y] if x else 1)
            if abs((y-1)-abs(x-3.5))<1:put(59,x,y,8)
            if d<4:put(60,x,y,1 if d==3 else 7)
