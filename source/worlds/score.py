"""Vortex / World Dives. Eight pieces for the SPC700.

One line = one measure. The first digit of an event is its sixteenth,
0..f. C is middle C, c the register below, C+ the one above. ~ gliss,
. piano, * alternate patch, - damp. Bass figures are interval tablature.
"""
from struct import pack

ALT, P = 16384, 32768
album = []

def chapters():
    return [song() for song in album]

def pitch(n):
    return round(4096*.88*2**((n-69)/12))

def note(s):
    return (60 if s[0].isupper() else 48) + 'C D EF G A B'.index(s[0].upper()) + (
        12*s.count('+') - 12*s.count('_') + s.count('#') - s[1:].count('b'))

def song(write):
    def render():
        data = bytearray()
        for bar in range(64):
            b = Bar()
            write(b, bar%8, bar//8%4, bar//32)
            for row in b.rows:
                data.extend(pack('<8H', *row))
        return bytes(data)
    album.append(render)
    return render

class Bar:
    def __init__(self):
        self.rows = [[0]*8 for _ in range(16)]

    def line(self, channel, line, flags=0):
        for e in line.split():
            t, k = int(e[0],16), e[1:].strip('~.*')
            v = P
            if k != '-':
                v = pitch(note(k))
                assert 0 < v < 14336, (k,v)
                if '~' in e:
                    assert channel == 0 and v < 8192
                    v = 0x3800 | (v>>2)
                else:
                    v |= flags | (P if '.' in e else 0) | (ALT if '*' in e else 0)
            self.rows[t][channel] = v

    def bass(self, root, grid, flags=0):
        steps = grid.replace(' ','')
        assert len(steps)==16, steps
        for t,k in enumerate(steps):
            if k == '.': continue
            if k == '-':
                self.rows[t][2] = P
                continue
            i = '0123456789ABCDEFGHI'.index(k.upper())
            self.rows[t][2] = pitch(root+i) | flags | (P if k.islower() else 0)

    def pad(self, pair, hits='0', flags=ALT|P):
        for ch,k in zip((3,1),pair.split()):
            self.line(ch,' '.join(t+k for t in hits),flags)

    def jab(self, pair, hits, length=2, flags=0):
        for ch,k in zip((3,1),pair.split()):
            for step in hits:
                t = int(step,16)
                self.line(ch,step+k,flags)
                self.rows[(t+length)%16][ch] = P if t+length<16 else self.rows[0][ch]

    def kit(self, kick='', snare='', metal='', toms=''):
        # Uppercase snare positions and '+' accent. Toms descend H M L X.
        for t in kick: self.rows[int(t,16)][5] = 2020
        for t in snare: self.rows[int(t,16)][6] = 2090
        for p in metal.split():
            for t in p[1:]:
                self.rows[int(t,16)][7] = {'!':ALT|2090,'o':3050,'x':3870|P}[p[0]]
        for i in range(0,len(toms),2):
            t, k = toms[i:i+2]
            self.rows[int(t,16)][6] = ALT | {'H':3070,'M':2590,'L':2050,'X':1660,'g':P|2130}[k]

    def clear(self, channels, t=0):
        for ch in channels:
            self.rows[t][ch] = P

# The rising fourth and suspended ninth of the gate signal return in the
# last chapter, the credits and the title. The rhythm belongs to the bass.
gate = [
    '0B 1~E+ 7- aB dA', '0F# 2~G 8- cE eF#',
    '0B 6~C#+ 9B dA', '0F# 3~E a-',
    '0G 1~D+ 8B bA eG', '2F# 4~A b- dE eF#',
    '0B 3D+ 6~E+ cD+ eB', '0A 3~B 9-',
]

@song
def slipstream(b,m,s,r):
    if s == 0:
        b.bass(40,['0-0C .07- 00.C -A7.',
                   '0-0C .07- 0.0- 5.70',
                   '0-0C .07- 00.C -A7.',
                   '0-0C .07- A.-. 97-.'][m%4])
        b.kit('038b' if m%2==0 else '037a','4c' if m%4!=3 else '4',
              '!0 x28 oe' if not m else 'x08 o6e',
              ['','bg','', 'aHcMdLeX'][m%4])
        if m<4:
            b.clear((0,4))
            b.jab(['g D','a E','g D','a F#'][m], ['6b','3a','6b','38'][m])
            if m==1: b.line(4,'bB e.F#',ALT)
            if m==3: b.line(0,'cE eG fA')
            if r and m==2: b.line(0,'0*B 3~A 8-')
        else:
            b.clear((1,3))
            b.line(0,gate[m-4])
            b.line(4,['9.E+ d.B','8B bA e.F#','6.E+ b.B','aA cG eE'][m%4],ALT)
    elif s in (1,3):
        lift = s==3
        root=[36,38,40,43,36,33,38,35][m]
        h=['g E','a F#','b G','b F#','g E','g C','a F#','a D#'][m]
        b.pad(h,flags=ALT if lift else ALT|P)
        b.bass(root,['0.C- 007. 0.0C -707','0-C0 .07- 0.7. C-70'][m%2])
        b.kit('0368b' if m%2 else '068b','4c','!0 o6e' if not m else 'x048c o26ae')
        b.line(0,gate[m] if not lift else [
            '0B 1~E+ 6G+ 9~E+ eB','0A 6~D+ b- dF# eA',
            '0B 5~E+ bD+ eB','0A 2~G a- cB eD+',
            '0E+ 6~G+ bE+ eD+','1C+ 3~B 9A cG eE',
            '0F# 4~A 8B b~D+ eA','0B 7~F# 9-'][m])
        b.line(4,['3B 6G b.E','2A 7.D+','3G 9E d.B','3D b.-',
                  '3G 9B','3E 8G bA','3F# 8A','3F# 8-'][m],P if lift else ALT|P)
        if m==7:
            b.clear(range(5),10)
            b.kit('','ab','', 'cHdHeMfL')
    else:
        # A hole in the floor. High tolling bells over an elastic low E.
        b.clear((0,1,3,4))
        b.bass([40,40,40,40,33,36,35,35][m],
               ['0..- ..C. ...7 .0..','0..- ..C. .-.. 707-'][m%2],ALT)
        b.kit('06b','8','x26ae','cgfL' if m%2 else '')
        b.line(1,['0F# 3B 6E+ b.B e.F#','3G 6B aD+ d.A'][m%2])
        b.line(4,['3.F# 6.B 9.E+','6.G 9.B d.D+'][m%2],ALT)
        if m>=4:
            b.line(0,['0A 2~C+ bB','0G 4~E 9-','0F# 2~A bF#','0D# 6~B b- dA eB'][m-4],ALT)
            b.kit('38','4c','o6e')


@song
def undertow(b,m,s,r):
    # Ocean. Dotted eighth waves in two registers over the backbeat.
    chorus=s in (1,3)
    root=([34,36,38,41,31,33,34,36] if chorus else
          [38,38,41,41,43,43,38,33] if s==0 else [34,33,31,29,34,33,36,33])[m]
    b.bass(root, ['0..C ..7. .0.. C.7.', '0..C .0A. .7.. 5.7.'][m%2]
           if not chorus else '0.7C .07. .0.C 7.0.',ALT)
    b.kit('039e' if m%2==0 else '069','8' if not chorus else '4c',
          '!0 x369c' if not m else 'x0369 o e'.replace('o e','oe'),
          'bMcLeX' if m==7 else 'cg' if not chorus else '')
    if not chorus:
        b.clear((1,3,4))
        body=['a E','a F','c G','c A','d A','d Bb','a E','g C#'][m]
        if s==2: body=['f D','e C','d Bb','c A','f D','e C','g E','g C#'][m]
        k,j=body.split()
        b.line(1,f'0{k} 6{j} c.{k}')
        b.line(4,f'3{k} 9{j} e.{j}',ALT)
        b.line(3,'0'+k,ALT|P)
        b.line(0,(['0-','3A 5~D+ cC+','0A 3~G 9-','9G cA eC+',
                   '0D+ 6~A b-','6Bb 8~G eF','0E 3~F 9D','0C# 5- 9E cG eA'] if s==0 else
                  ['0F+ 3~D+ a-','6E+ 9C+ cA','0D+ 3~Bb a-','6C+ 9A cF',
                   '0Bb 2~A 9F','0E 3~A b-','0G 3A 6C+ cG','0E 5~C# 9- cE eA'])[m],
               ALT if s==0 else 0)
    else:
        b.pad(['f D','g E','a F','a E','f Bb','g C','a D','g E'][m])
        b.line(0,['0C+ 2~D+ 9A cF','0G 3~A 9- cA eC+',
                  '0D+ 6~F+ 9E+ cD+','0C+ 6A 9~G eF',
                  '0D 3~Bb 9A cG','0E 3~A 9C+ eD+',
                  '0F+ 4~D+ bA','0C+ 5~G 9- cE eF'][m],ALT if s==3 else 0)
        b.line(4,['3F 9.D','3E 9F cG','3A 9C+','3G 9E cC',
                  '3F 9.D','3E 9G','3A 9F','3G 9-'][m],P if s==1 else ALT)
        if r and s==3:
            b.line(1,['6A c.D+','6G c.E+','6A c.F+','6C+ c.E+'][m%4],P)

@song
def afterimage(b,m,s,r):
    # Paired figures fan out from D like reflections in two mirrors.
    if s in (0,2):
        b.clear((1,3,4))
        b.bass([43,43,39,39,36,36,38,38][m] if s==0 else
               [39,41,43,41,39,36,38,38][m], '0... -..0 ..7. 00-.' if m%2 else
               '0..7 .-0. ..0C -.0.',ALT if s==2 else 0)
        b.kit('067a' if m%2 else '03a','4c' if s==2 else '8',
              '!0 x26ae' if not m else 'o2a x6e','cLdMeH' if m==7 else '')
        u,v=(['G Bb','A D+','G Bb','Bb F+','G C+','Eb G','F# A','A D+']
             if s==0 else ['G Bb','A C+','Bb D+','A C+','G Bb','Eb G','F# A','A D+'])[m].split()
        b.line(1,f'0D 2{u} 4{v} 7.{u} a.{v}')
        b.line(4,f'6{v} 8{u} aD d.{u} f.D',ALT|P)
        b.line(0,['0-','0-' if s==0 else '0A 3~C+ 9-',
                  '0D+ 1~G+ 9F+','0D+ 4~Bb 9-','3G 5~C+ cBb',
                  '0G 2~Eb a-','0D 3~A bF#','0D 7- aD eF#'][m],ALT if s==0 else 0)
        if s==2: b.line(3,'0'+['bb','c','d','c','bb','g','a','a'][m],ALT|P)
    else:
        b.bass([34,33,31,38,39,41,36,38][m],
               '0.70 -C.7 0.0. -7.0' if s==3 else '0... 70C. -07. .0-.')
        b.pad(['a D','a C','bb D','a F','bb G','c A','g Eb','a F#'][m],flags=ALT)
        b.kit('058d','4c','x048c o26ae','aHbM' if m==3 else '')
        b.line(0,['0G 2~F aD dF','0A 6~C+ aA dG',
                  '0Bb 2~D+ 9- cG eA','0F 4~E 8- aD cF eA',
                  '0G 4~Bb 9D+ eF+','0E+ 3~C+ 9- cA eG',
                  '0Eb 3~G 9C+ dBb','0A 3~D+ 9-'][m], ALT if r and s==3 else 0)
        b.line(4,['4D+ 9.C+ d.Bb','4A 9.G d.F','4G 9.Bb d.D+','4A 9.F d.D',
                  '4Bb 9.G d.F','4A 9.C+ d.E+','4G 9.Eb d.C','4F# 9-'][m],ALT|P)
        if m==7:
            b.clear(range(5),10)
            b.kit('','ab','', 'cHeM')

@song
def rotor(b,m,s,r):
    if s in (0,3):
        # Five teeth cross the bar line. The snare holds its position.
        root=[37,37,37,37,38,38,37,36][m]
        b.bass(root,['00-7 .00- 7.00 -7.0','0-7. 00-7 .00- 7.00',
                     '-7.0 0-7. 00-7 .00-','7.00 -7.0 0-7. 00-7',
                     '.00- 7.00 -7.0 0-7.'][m%5])
        hit=['05a','49e','38d','27c','16b'][m%5]
        b.clear((1,3,4))
        b.jab(['g# C#','a D','g# C#','e B','a D','a C#','g# C#','g C'][m],hit,2)
        b.kit(hit,'4c','!0 xe' if not m else 'x26ae',
              ['','aMbg','','9HbMeL'][m%4])
        b.line(0,['0-' if s==0 else '0C# 1~C#+ a-',
                  '6G# 9~A d-','0C#+ 5- aB dA','0G# 4~E 8-',
                  '0F# 1~D+ aC#+','0A 5~F# 9-','0G# 5B a~C#+','0C+ 5~G 9-'][m])
        if s==3: b.line(4,'2G# 7.C#+ c.G#' if m<4 else '2A 7.D+ c.A',ALT)
    elif s==1:
        b.bass([33,35,37,40,33,35,38,32][m],'0-C0 .0-7 0-C0 .7-0')
        b.kit('0378b','4c','x048c o26ae','de'.replace('e','H') if m==7 else '')
        b.pad(['e C#','f# D#','g# E','b D#','e C#','f# D#','a F#','f# C'][m])
        b.line(0,['0E 1~A 7B a~C#+','0D#+ 5~B b- dG# eB','0C#+ 6~G#+ dE+',
                  '0D#+ 4~B b-','0C#+ 5B 8A bG# eE','0F# 3~B aD#+',
                  '0D+ 6~A bF#','0G# 5~C+ 9-'][m],ALT if r else 0)
        b.clear((4,))
    else:
        b.clear((0,1,3,4))
        b.bass(37,'0... .-.. 00.. ..-.' if m<4 else '0-00 -00- 0-00 -00-',ALT)
        b.kit('08','4c' if m>=4 else '', 'x26ae' if m>=4 else '',
              ['3H6MbgdX','2g5H8MbLeX','3H6MbgdX','4L6L9MbMdHeH'][m%4])
        b.line(1,'2C# 5G# 8C#+ b.B e.G#' if m%2 else '2D 5A 8D+ b.C#+ e.A')
        if m>=4: b.jab('g# C#','058d',1)


@song
def first_light(b,m,s,r):
    # One long line across an entire sixteen-bar crest. Reharmonise on
    # the second circuit. The bottom falls out beneath the held high A.
    if s<2:
        i = m+8*s
        root = ([35,33,31,30,28,38,33,30,31,33,35,38,40,42,43,33] if not r else
                [31,33,35,30,36,38,40,42,43,45,42,35,36,38,31,33])[i]
        pads = (['d F#','e C#','b D','a D','g D','a F#','g B','e A#',
                 'd B','e C#','f# D','a F#','g D','a E','b F#','g E'] if not r else
                ['b F#','e C#','b D','a D','g E','a F#','g B','e A#',
                 'd B','e C#','a E','b F#','g E','a F#','b F#','g E'])[i]
        b.pad(pads,flags=ALT)
        b.line(0,[
            '0F# 2~B cA', '0E 4~A dF#', '0D 2~G cA eB', '0F# 9- cD eF#',
            '0B 3~E+ cD+', '0A 5~F# a- dE fF#', '0B 4~A bG eE','0F# 6~A# a- cF# eA#',
            '0B 5D+ a~F#+','4E+ 8~C#+ dA','0B 3~D+ cF#+','0A+ 7~F#+ dE+',
            '0D+ 4~G+ cF#+ eD+','0A 4~E+ b- dA fB','0D+ 3~F#+ cG+','0A+'][i],
            ALT if (not s) ^ bool(r) else 0)
        b.line(4,[
            '4F# aD e.B','4C# aE e.A','4D 8G c.B','4F# 8A c.D+',
            '4G 8B c.E+','4F# 8A c.D+','4E a.G','4C# 8F# c.A#',
            '4D 8G c.B','4E 8A c.C#+','4F# 8B c.D+','4A 8D+ c.F#+',
            '4B 8D+ c.G+','4A 8C#+ c.E+','4B 8D+ c.G+','0-'][i],ALT|P)
        if i==15:
            b.clear((1,2,3),6)
            b.kit('0','','!0','cHdMeLfX')
        elif not s:
            b.bass(root,'0... 7..C ...7 0.7.',ALT)
            b.kit('07b','8','!0 xae' if not m else 'x26ae','cgfL' if m%2 else '')
        else:
            b.bass(root,'0070 .C07 0070 .C07')
            b.kit('048c','4c','!0 o6ae' if not m else 'x048c o26ae')
    elif s==2:
        b.clear((0,1,3,4))
        b.bass(35,['0-0C .07- 00.C -A7.','0-0C .07- 0.0- 5.70'][m%2])
        b.kit('038b','4c','x06ae','aHbgdMeL' if m%2 else '')
        b.jab(['f# D','a E','b F#','a E'][m%4], '6b' if m%2==0 else '3a')
        if m>3:
            b.line(0,['0F# 1~B 7- aF# dE','0C# 2~D 8- cB eC#+',
                      '0F#+ 6~G#+ 9F#+ dE+','0C#+ 3~B a-'][m-4])
    else:
        b.pad(['d B','e C#','a F#','b D','g D','a E','b F#','e A#'][m])
        b.bass([31,33,42,35,40,42,43,30][m], '0.70 -C.7 0.0. -7.0')
        b.kit('038a','4c','o26ae','9HbMdLeX' if m==7 else '')
        b.line(0,['0D+ 2~G+ aF#+', '0E+ 3~C#+ 9A dE','0F# 5A 9~C#+',
                  '0D+ 4~B 8- cA eB','0G 3~B 9D+ eG+', '0F#+ 4~E+ 9C#+',
                  '0D+ 3~B aG dD', '0F# 6~A# 9-'][m])
        b.line(4,['2B 6G aD','2C#+ 6A aE','2A 6F# aC#','2B 6F# aD',
                  '2G 6E aB','2A 6F# aC#+','2B 6G aD','2A# 6F# 9-'][m],P)

@song
def red_giant(b,m,s,r):
    # Two drumheads answer like a pair of huge footsteps. Short phrases
    # contract as the bass moves in minor thirds, then break into flight.
    if s in (0,3):
        b.clear((0,1,3,4))
        b.bass([36,36,36,36,39,39,42,33][m],
               ['00-. 00-0 6-0. 00-C','00-. 00-0 6-0. C-61'][m%2])
        b.kit('047ad','8' if not s else '4c','!0 x7a' if not m else 'x27ad',
              '2H3M6LbX' if m%2==0 else '2g6LcHdMeLfX')
        b.jab(['gb C','g Db','gb C','g Eb','a Eb','a Gb','c Gb','eb A'][m],
              '47d' if m%2 else '08',2)
        if m%2 or s:
            b.line(0,['0C 1~Gb 7-','4D 6~Eb c-','0G 2~Db 9-','0C+ 2~Gb 8- aC dDb',
                      '0Eb 1~A a-','0C+ 2~Gb 9-','0Eb+ 1~C+ 7-','0A 2~Eb 6-'][m])
    elif s==1:
        b.bass([36,37,36,37,39,42,41,35][m],'0C00 0700 0C00 70C0')
        b.pad(['g Eb','ab F','g Eb','ab F','bb G','a Eb','ab C','a D#'][m],flags=ALT)
        b.kit('048c','4c','x06ae','9HaMdLeX' if m==7 else '')
        b.line(0,['0G 1~C+ 7D+ aEb+', '0Db+ 4~Ab cF',
                  '0G 2~Eb+ 8D+ aC+ eG','0Ab 3~F 8-',
                  '0Bb 3~G+ aEb+','0C+ 4~A cGb','0F 4~C+ aAb','0D# 3~B 8-'][m])
        b.clear((4,))
    else:
        b.clear((0,1,3,4))
        b.bass(36,'0..- ..0. -... 00..',ALT)
        b.line(1,['0C 3Eb 6Gb 9A cC+','0Db 3E 6G 9Bb cDb+'][m%2])
        b.line(4,['3C 6Eb 9Gb cA fC+','3Db 6E 9G cBb fDb+'][m%2],ALT|P)
        b.kit('06c','' if m<4 else '4c','','3H9M' if m<4 else '2H6M8LaX')
        if m>=4:
            b.line(0,['0C 3~C+ cA','0Bb 3~E cDb','0Eb 3~A cGb','0G 4~Db 9-'][m-4],ALT)
            if r: b.line(3,'0g' if m%2 else '0gb',ALT)


@song
def homecoming(b,m,s,r):
    # Recast the temple's call in E major. The bells that were keeping
    # score get the tune for themselves, then hand it back to the flute.
    if s in (0,3):
        b.pad(['g# D#','a C#','g# E','b F#','a E','g# D#','a C#','a D#'][m])
        b.bass([40,42,44,37,33,32,30,35][m],
               '0... ..7. .... C.7.' if s==3 else '0... .... ..7. ....',ALT)
        b.line(4,['0B 2E+ aB dA','0F# 2G# cE eF#','0B 6C#+ 9B dA','0F# 3E a-',
                  '0G# 2D#+ 8B bA eG#','2F# 4G# dE eF#','0B 3C#+ 6E+ cC#+ eB','0A 3B 9-'][m],ALT)
        b.clear((0,))
        if s==3 or r:
            b.line(0,['4G# aF# eE','0C# 4~E 9-','0E 5~G# aF#','0D# 4~B a-',
                      '0C#+ 4~B aE','0D# 3~G# b-','0F# 6~A cF#','0D# 3~E a-'][m],ALT)
        if s==3: b.kit('0a','8','x26ae' if m<7 else '')
    else:
        b.pad(['e C#','f# D#','g# B','b E','a C#','g# D#','a E','a D#'][m],flags=ALT)
        b.bass([33,35,32,37,42,40,35,35][m],'0... ..7. C..7 ..0.',ALT)
        b.kit('06a','8','x26ae','cMeL' if m==7 else '')
        b.line(0,(['0E 3~A bB eC#+','0D#+ 4~B a- cF# eA','0G# 6B cD#+',
                   '0E+ 6~C#+ b-','0A 3~E+ cC#+','0B 4~G# aF# eE',
                   '0F# 4~A aC#+','0B 4~D#+ a-'] if s==1 else
                  ['0C#+ 4~E+ bF#+','0D#+ 5B 9- cD#+ eE+','0G#+ 6~F#+ cD#+',
                   '0E+ 5~B a- cG# eB','0C#+ 3~A cE','0G# 6~B cE+',
                   '0D#+ 3~C#+ 9B dA','0F# 5~B a-'])[m],ALT if s==1 else 0)
        b.line(4,['3C# 7E bA','3D# 7F# bB','3B 7G# bD#','3C#+ 7G# bE',
                  '3C# 7F# bA','3D# 7G# bB','3A 7F# bE','3F# 7D# bB'][m],ALT|P)

@song
def night_flight(b,m,s,r):
    if s==0:
        # Title curtain. An upward slingshot, then a tumbling reply.
        b.clear((1,3,4))
        b.line(0,['0C# 1~C#+ 6~B aG# dA','0F# 6~C# b-',
                  '0C# 1~C#+ 6~B aG# dA','0E 5~F# a- cC# eE',
                  '0A 2~E+ 9C#+ dB','0G# 5~B a- dF# eG#',
                  '0A 2~C#+ bA','0G# 4~C# 9-'][m],ALT if r else 0)
        b.bass([42,42,42,42,38,40,35,37][m],
               '0..- .C70 -00. 7.C7' if m%2 else '0..0 -C70 -00- 7.C7')
        b.kit('059e','4c','!0 x6a' if not m else 'x26ae','bgdHeMfL' if m==7 else '')
        if m%2==1:
            b.line(1,'5C#+ 8B aG# cF# eC#')
            b.line(4,'8C#+ bB dG# fF#',ALT|P)
        b.line(3,'0'+['a','b','a','g#','f#','g#','d','f'][m],ALT|P)
    elif s==2:
        b.clear((0,1,3,4))
        b.bass(42,'0C7. 00-C 7.00 -C7.',ALT)
        b.kit('047ad','8','x26ae','2H5MbgdL' if m%2 else '')
        b.jab(['a E','b F#','a C#','g# B'][m%4],'37c')
        if m>=4: b.line(0,['0E 3~F# 9-','0G# 3~B a-','0C#+ 3~A aF#','0C# 2~G# a-'][m-4])
    else:
        b.pad(['a F#','b G#','c# E','a C#','b D','a E','g# D','b F'][m],flags=ALT)
        b.bass([38,40,37,42,35,33,32,37][m],'0-70 C..7 0-70 C..7')
        b.kit('038b','4c','o26ae x48','aHbMdLeX' if m==7 else '')
        b.line(0,['0F# 2~A aC#+ eE+','0B 3~G# 9- dB',
                  '0E+ 3~C#+ 9B eG#','0A 5~F# a- cA eC#+',
                  '0D+ 5~F#+ cE+', '0C#+ 5~A aB eC#+',
                  '0D+ 6~B aG#','0C#+ 6~G# b-'][m],ALT if s==1 else 0)
        b.line(4,['2D 6A bF#','2E 6B bG#','2E 6C#+ bG#','2F# 6C#+ bA',
                  '2D 6B bF#','2C# 6A bE','2D 6B bG#','2C# 6G# b-'][m],ALT|P)
