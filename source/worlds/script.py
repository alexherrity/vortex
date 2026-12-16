"""Orbit score. Each line belongs to one room. Slash cuts back to a dive.
colours b beacon, s launch, c compress, u unfurl, m moon, d day, l link,
r return enemy fire, h heart, t echo. Number selects the geometry, optional letter
selects a local threat. Two directions through the same chart remain playable."""
from random import Random
from map import rooms,texts
scores=[
'0bb',
'0bbb 0bbbb / 0bbb',
'0cbb 0ccb / 0ccbc 0bbc',
'0ss 0ssb / 1sbs 0sscc',
'0asbs 0accs / 0abss 0ah',
'0bcb 3ccbb / 0ssbb 3scsc',
'3csb 3ssbb / 3asssc 0acsbb',
'0wcccb 3wsbb / 0wcscs 0wscbc',
'0arr 3arsc / 0asssr 3arssc',
'0acbss 3arsc / 0arrss 3ah',
'3wcssc 3wcbs 0arrc / 3wrscc 0ah',
'3asrcc 0wrscb / 3arrss 0arrr 3ah',

'1bbc 1csc / 1ub 1ucb',
'1ubc 1uub / 1csbs 1ussu',
'1wubc 1wcsc / 1wsscu 4wubs',
'1arus 1arsb / 4accrs 1arus',
'1bbsc 1ubss / 1pbss 4pucs 4puss',
'4pcbc 1pusu / 4pussc 1pcsu',
'4psus 4pussc / 1pcusb 4pussu',
'1arus 4arru / 4pussu 1arssc',
'1wccsu 4pusu / 4aruss 1wusbc 4wuscs',
'1wusbc 1arssc / 4arrcu 1aussh',
'4puss 4pussu 1pucs / 4pussc 4pussh',
'1wussb 1arccu / 4wussc 1arrsc 1arh',

'2mm 2dd / 2md 2mmd',
'2bmd 2sdm / 2smdc 2dmdm',
'2kmsc 3kdmb / 2kdmms 2kdscm',
'2kuds 3kmms / 2kucdm 3kdmsu',
'2krms 2kdms / 3krdmc 2krmsd',
'3wmmcd 2wudc / 2wmmdd 3wmsdc',
'2kmsd 1kudm / 2kmdus 1kucsd 2kmscd',
'2wmuds 3wdum / 3wscdm 2wmmds',
'2krmds 2krcsu / 3wrudm 2kmdrs 2krmmd',
'2kdmms 2krmd / 3kdmsd 2kmh',
'2kmdcu 3krdsm 2kmcds / 2krumd 2kdh',
'2kmdms 2krdms / 3kdmrs 2krmdm 2kmrh',

'0ll 3llb / 3llsb 3llc',
'3olls 3ollcc / 3olls 3ollrs',
'3ollms 2olldc / 3ollur 2olldm',
'3ollrs 3ollsr / 0ollcb 3ollrs 3ollls',
'0allrc 3wllsc / 1wllud 3ollmr',
'3ollsb 2olldc / 3ollrs 0allrc 3ollms',
'4wllsu 3ollud / 3wllcu 3ollrr',
'3olldm 2ollms 3allrs / 0wllsc 3ollru',
'1ollsc 1wllud / 4pllss 3ollrm 1wllcc',
'3ollcb 3ollsr / 0ollrc 3ollrh',
'3ollmd 2ollus 3ollrc / 3ollmr 3ollsh',
'3ollcu 3ollrm / 2ollrd 3ollrs 3ollrh',

'5llbs 0wllcu / 1wllud 2kllmd 3ollrs',
'0wucbs 2kllmd 3ollrs / 4pussm 5allcr',
'3ollru 4pllus 1wlluc / 4pussc 3ollrm 5wllsd',
'5xllsd 2xmmcs / 3xllrr 1xucms 5xlldc',
'1wllmu 2kllrs 3ollcd / 0allrr 5xllms 5xllru',
'3xllms 0xrrsc / 2xllmd 5xllsr 5xmh',
'2xllms 1xllcu 3xllrs / 5xllmr 4xllud 5xllrh',
'5xllrd 2xllmc 3xllru / 5xllmr 2xllrs 5xllrh',
'0bbb 1uuc 2mmd / 3llsc 5llbc',
'0allcr 1wllus 2kllmd / 3ollrs 5xllrm 5xllrh',
'3ollru 4pllus 2kllms / 1wllcu 3ollrm 5xllrh',
'0xllrc 1xllus 2xllmd / 3xllrr 5xllcm 5xllrh 5xrh 0bbt 1uct 2mdt 3llst 5bcth'
]

def compile_script(words):
    assert len(scores)==len(rooms)==60
    data=bytearray(32768)
    # The compiler optimises longitude and latitude jointly for both faces.
    # Score 96 possible constellations before committing to one.
    rng=Random(614)
    total=0;points=0
    for i,score in enumerate(scores):
        waves=score.split(' / ')
        acts=len(rooms[i][4])
        slot=0
        for cut,w in enumerate(waves):
            trigger=3 if not cut else acts-1
            if i==0:trigger=5
            for j,part in enumerate(w.split()):
                family=int(part[0]);part=part[1:]
                foe=' awpkox'.find(part[0])
                if foe>0:part=part[1:]
                else:foe=0
                # The double enters alone first, then shares its sky with
                # physical nodes. The last five layers rebuild the worlds.
                if (i,slot) in ((25,0),(26,1),(31,2),(35,3),(40,3),(44,3),(47,3),(50,4),(54,2),(55,3),(57,4),(58,3),(59,5)):
                    part='t' if i==25 else 't'+part[1:] if part[0]!='l' else part+'t'
                if i==59 and slot>=7: top=low=family
                assert 1<=len(part)<=6 and slot<14 and part.count('l')!=1
                def arrangement():
                    ls=rng.sample(range(1,7),3)+rng.sample(range(9,15),3)
                    ds=list(zip(ls[:3],ls[3:]))
                    a=[x for pair in ds for x in pair][:len(part)]
                    return [(r,rng.randrange(6,59)) for r in a]
                def metric(a):
                    z=[((b&7)*(-1 if b<8 else 1),x) for b,x in a]
                    return min([((x-u)**2+(v-y)**2*.045) for n,(x,y) in enumerate(z) for u,v in z[:n]] or [0])-sum(abs(y-32) for x,y in z)*.022
                best=max((arrangement() for _ in range(96)),key=metric)
                top=rooms[i][1];low=top
                if i>=12 and i<24:low=3 if family==4 else 2
                if 24<=i<36:low=9-top
                if 36<=i<48:low=1 if top==6 else 6
                if i>=48:top=[0,2,4,6,3,7][family];low=[1,3,5,1,6,7][family]
                # One of two routes, chosen by which side is lit first.
                branch=(slot==0 and i in (5,7,13,16,20,25,29,32,38,40,43,48,49,50,51,52,56))
                if i==59 and slot>=7:low=top
                spec=[trigger,family,top,low,foe,len(part),int(branch),int(j==0)]
                for c,(lat,lon) in zip(part,best):spec+=[' bscumdlrht'.index(c),lat,lon,0]
                raw=words(*spec)
                at=i*512+slot*64
                data[at:at+len(raw)]=raw
                slot+=1;total+=1;points+=len(part)
    print('orbital charts',total,'sites',points)
    return data
