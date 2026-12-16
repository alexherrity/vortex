"""World Dives. Original BRR bank, DSP envelopes & serial SPC700 player."""
from math import sin, cos, exp, tanh, pi
from random import Random
from struct import pack
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent.parent/'depth'))
from brr import compress

def chapters():
    import score
    songs=list(score.chapters())
    assert len(songs)==8 and all(len(song)==16384 for song in songs)
    return songs

def bank():
    rng=Random(9317852)
    rand=lambda:rng.uniform(-1,1)
    def make(a,loop=None):
        g=.935/max(.87,max(abs(v) for v in a))
        return compress([g*x for x in a],loop)

    # One octave per pitch doubling, 64 samples per fundamental.
    # Timbral attack and periodic motion are built into the source.
    def voice(k,attack,period):
        a=[]
        for i in range(64*(attack+period)):
            p=i/64
            t=p*2*pi
            v=(p-attack)*2*pi/period
            transient=exp(-p/3)
            sweep=max(0,1-p/attack)**2
            if k==0:
                # Reed sync. The resonance starts above harmonic 6, catching
                # the fundamental twice as the breath pressure relaxes.
                x=t+1.16*transient+.11*sin(v)
                z=x+(.27+.11*cos(v)+.44*sweep)*sin(x-.7)
                # Window the oscillator inside a single fundamental cycle.
                bright=sin((z%(2*pi))*(2.25+4.5*sweep+.17*sin(v)))*(.5-.5*cos(z))
                val=.89*tanh((1.24-.52*sweep)*sin(z)+(.79+.11*sweep)*bright+.36*sin(2*z+.4)+.25*sin(3*z+.4))
                val+=transient*(.35*rand()+.16*sin(10*t))
            elif k==1:
                # Liquid glass. Modulator opens with an inharmonic ping,
                # then becomes a hollow fifth.
                x=t+.14*sin(v)
                val=.87*sin(x+(.23+2.5*exp(-p/9))*sin(1.5*t+.21))
                val+=.26*exp(-p/7)*sin(6.74*t)+.18*sin(3*x-.6)
                val*=.65+.35*exp(-p/10)
            elif k==2:
                # Metallic struck bass. Moving resonant lowpass approximated
                # by a sliding peak through the first 16 partials.
                x=t-1.12*transient
                center=2.6+9.2*exp(-p/5)
                ring=sum(exp(-.32*(j-center)**2)*sin(j*x+.06*j) for j in range(2,17))
                edge=.21*sin(5*x+.41)+.13*sin(8*x+.34)+.12*sin(11*x-.34)+.06*sin(17*x+.25)
                val=.93*tanh(1.48*sin(x)+.54*sin(2*x+.3)+.32*sin(3*x+.6)+(.29+sweep*.33)*ring+edge)
                val+=transient*(.24*rand()+.15*sin(13*x))
            elif k==3:
                # Short synth horn. A sharp bright bite followed by a
                # separately articulated, much darker body.
                x=t+.7*transient+.19*sin(v)
                z=t+.57*cos(v)+.2
                val=tanh((1+.48*sweep)*sin(x)+.61*sin(2*x)+.37*sin(3*z)+.18*sin(4*z))
                val+=sweep*(.33*sin(6*x+.4)+.25*sin(8*z)+.18*rand())
            elif k==4:
                # Slowly beating string ensemble.
                x=t+.74*sin(v)
                y=t-.74*sin(v)+.14
                z=t+.8*cos(v)+.25
                val=tanh(.59*sum((sin(j*x+.19)+sin(j*y)+.94*sin(j*z+.27))/j**.85 for j in range(1,13)))
            elif k==13:
                x=t+.23*sin(v)+.86*transient
                val=.78*sin(x)+.16*sin(2*x+.31)+.21*sin(3*x-.11)+.14*sin(5*x+.5)
                val+=sweep*(.24*rand()+.15*sin(4*x))
            elif k==14:
                # Rounded, elastic alternative to the struck bass.
                x=t-1.1*sweep
                val=tanh(1.46*sin(x+.31*sin(2*x)+.42*sweep*sin(4*x))+.25*sin(2*x+.11)+.2*sin(3*x))
            a.append(val)
        return make(a,64*attack)

    for k,a,l in [(0,38,64),(1,34,18),(2,30,16),(3,27,24),(4,16,64)]:
        yield voice(k,a,l)
    kick=[];snare=[];hat=[];crash=[];tom=[]
    swoop=[];sun=[];fall=[]
    last=prev=0
    for i in range(4352):
        t=i/16000
        n=rand()
        air=n-1.7*last+.7*prev
        cym=.37*air+.24*sin(1.73*i+1.45*sin(2.3*i))+.31*sin(1.39*i+.96*sin(1.67*i))
        x=2*pi*(59*t+2.32*(1-exp(-96*t)))
        kick.append(tanh(1.76*exp(-22*t)*(sin(x)+.35*sin(2*x)*exp(-51*t))+1.55*n*exp(-460*t)))
        x=2*pi*(211*t+.92*(1-exp(-143*t)))
        rattle=(n-.29*last)*(1+.16*sin(75*t))
        snare.append(tanh(exp(-35*t)*(1.47*sin(x)+.59*sin(1.59*x))+
                          exp(-22*t)*rattle*1.74+.3*exp(-19*t)*sin(x*3.07)))
        hat.append(tanh(1.54*cym)*exp(-41*t))
        crash.append(tanh(cym+.68*n-.59*last+.21*sin(i*.82)*cos(i*.61))*exp(-10*t))
        x=2*pi*(98*t+.84*(1-exp(-116*t)))
        tom.append(tanh(1.82*exp(-14*t)*(sin(x)+.49*sin(1.55*x)+.52*n*exp(-140*t))))
        x=2*pi*(110*t+1220*t*t)
        swoop.append(tanh(1.3*exp(-15*t)*sin(x+.3*sin(x*4))+.46*air*exp(-32*t)))
        x=2*pi*444*t
        sun.append(exp(-t*20)*(.64*sin(x+.48*sin(2*x))+.23*sin(x*1.5))+
                   min(1,max(0,(t-.047)*220))*.67*exp(-max(0,t-.05)*20)*sin(2*x))
        x=2*pi*(47*t+29*(1-exp(-15*t)))
        fall.append(tanh(1.54*exp(-12*t)*(sin(x)+.37*sin(1.99*x))+.37*n*exp(-20*t)))
        prev,last=last,n
    for a in [kick[:3008],snare[:3456],hat[:1344],crash,swoop[:2496],sun[:3104],fall[:4096],[0]*32]:
        yield make(a)
    yield voice(13,28,48)
    yield voice(14,22,16)
    yield make(tom[:3456])


def program():
    code=bytearray()
    def emit(*b):code.extend(b)
    def mov(r,v):emit(0x8f,v,r)
    def dsp(r,v):mov(0xf2,r);mov(0xf3,v)
    emit(0x20)
    dsp(108,0x60);dsp(93,4);dsp(92,0);dsp(76,0)
    dsp(12,69);dsp(28,69);dsp(61,0);dsp(45,0)
    voices=[(72,62),(41,60),(89,88),(65,20),(16,60),(83,83),(53,57),(45,52)]
    # Envelope changes with the BRR source, including cross-channel swaps.
    envelopes=[(0xbd,0xaf),(0xce,0x72),(0xce,0x91),(0xce,0x53),(0xab,0xcf)]
    envelopes.extend([(0x8f,0xe0)]*8)
    envelopes.extend([(0xbc,0xaf),(0xbe,0xb0),(0x8f,0xe0)])
    mov(4,0);mov(5,0xa0)
    emit(0xe8,0,0x8d,0,0xd7,4,0xfc,0xd0,251,0xab,5,0xd0,247)
    dsp(109,0xa0);dsp(125,9);dsp(15,78);dsp(13,61)
    emit(0xe8,31,0xc4,242,0x8f,0,243,0x60,0x88,16,0x10,246)
    dsp(31,35);dsp(47,11)
    dsp(44,41);dsp(60,53);dsp(77,0x1b);dsp(108,0)
    mov(0,0);mov(244,0)
    loop=len(code)
    emit(0xe4,244,0x64,0,0xf0,250,0xc4,0) # Wait for a new host serial
    # $f0 writes voice 0 pitch only, leaving its envelope and phase alive.
    emit(0xe4,247,0x68,240,0xd0,16)
    mov(242,2);emit(0xfa,245,243,0xab,242,0xfa,246,243,0xfa,0,244,0x2f,0)
    skip=len(code)-1
    emit(0xe4,247,0x28,0xf0,0xc4,242,0x9f,0x5d) # DSP index, X=voice
    emit(0xf5,0x40,4,0xc4,1) # Save KON bit
    emit(0xe4,246,0x10,4,0x7d,0x08,8,0x5d) # Negative high pitch selects soft dynamics
    for base in (0x48,0x58):
        emit(0xf5,base,4,0xc4,243,0xab,242) # Voice volumes from stereo tables
    emit(0xfa,245,243,0xab,242,0xe4,246,0x28,63,0xc4,243) # Pitch
    emit(0xab,242,0xe4,247,0x28,15,0xc4,243) # BRR source
    # Return the serial as soon as the last input byte is consumed.
    # The host can prepare a new event as we program ADSR and KON.
    emit(0x5d,0xfa,0,244)
    for base in (0x68,0x78):
        emit(0xab,242,0xf5,base,4,0xc4,243)
    mov(242,76);emit(0xfa,1,243)
    code[skip]=len(code)-skip-1
    emit(0x5f,loop&255,2+(loop>>8))
    assert len(code)<512
    code+=bytes(512-len(code))
    samples=bytearray()
    for data,offset in bank():
        a=0x500+len(samples)
        code+=pack('<HH',a,a+offset)
        samples+=data
    assert len(code)==0x240
    code+=bytes(1<<i for i in range(8))
    for ch in range(2):
        for scale in (1,.6):
            code+=bytes(round(voice[ch]*scale) for voice in voices)
    for ch in range(2):
        code+=bytes(e[ch] for e in envelopes)
    code+=bytes(0x300-len(code))
    code+=samples
    assert len(code)<32768,len(code)
    return code
