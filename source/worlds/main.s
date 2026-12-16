.setcpu "65816"
.smart
.macpack longbranch
.macro byteA
 sep #$20
.endmacro
.macro wordA
 rep #$20
.endmacro
.macro set addr,val
 lda #val
 sta addr
.endmacro
.macro pair reg,val
 lda #<val
 sta reg
 lda #>val
 sta reg
.endmacro
.macro dma bank,amount,kind
 wordA
 set $4300,kind
 set $4302,$8000
 set $4304,bank
 set $4305,amount
 byteA
 set $420b,1
.endmacro
.macro neg
 eor #$ffff
 inc
.endmacro
.macro div16
 .repeat 4
 lsr
 .endrepeat
.endmacro
.macro times16
 .repeat 4
 asl
 .endrepeat
.endmacro
tick=$00
pad=$02
edge=$04
age=$06
cx=$08
cy=$0a
cvx=$0c
cvy=$0e
charge=$10
pressure=$12
stage=$14
shock=$16
dives=$18
paused=$1a
rings=$1c
miss=$1e
over=$20
last=$22
late=$24
phase=$26
burst=$28
count=$2a
xx=$2c
yy=$2e
gx=$30
gy=$32
ptr=$34
bank=$36
temp=$38
hold=$3a
dir=$3c
score=$3e
stream=$40
pupil=$42
spin=$44
storm=$46
splash=$48
lock=$4a
objX=$0100
objY=$0120
objVX=$0140
objVY=$0160
histX=$0180
histY=$01a0
tickBank=$4c
pearls=$4e
jackpots=$50
bend=$52
aim=$54
direction=$56
room=$58
free=$5a
gateX=$5c
gateY=$5e
gap=$60
latch=$62
close=$64
wall=$66
face=$68
baseY=$6a
clock=$6c
enemyX=$6e
enemyY=$70
hurt=$72
shield=$74
fire=$76
pulse=$78
drift=$7a
depth=$7c
blocks=$7e
banks=$80
hits=$82
returns=$84
textid=$86
caption=$88
tension=$8a
txpos=$8c
typos=$8e
sx=$90
sy=$92
maxline=$94
sound=$96
serial=$98
beat=$9a
timer=$9c
motif=$9e
pulling=$a0
drop=$a2
snapback=$a4
held=$a6
flight=$a8
fired=$aa
pulsehits=$ac
rise=$b0
bow=$b2
swing=$b4
played=$b6
opened=$b8
tip=$ba
sweep=$bc
socket=$be
tile=$c0
len=$c2
distanceY=$c4
cold=$c6
jolt=$c8
spring=$ca
holdX=$cc
holdY=$ce
bendvel=$d0
barrier=$d2
column=$d4
sail=$d6
columnhits=$d8
brake=$da
kick=$dc
lift=$de
layer=$e0
reward=$e2
marker=$e4
heat=$e6
warp=$e8
gatefall=$ea
stone=$ec
gateclock=$ee
gateplane=$f0
tilt=$f2
rail=$f4
angleWord=$f8
leftY=$fa
rightY=$fc
hot=$fe
ripe=$21a
stoneX=$21c
stoneY=$21e
state=$200
saved=$202
choice=$204
quiet=$206
bestRoom=$208
previous=$20a
falls=$20c
seconds=$20e
frames=$210
found=$212
prior=$214
selectChapter=$216
slot=$218
starbits=$220
gemset=$230
op=$240
wave=$242
waveCount=$244
terrain=$246
flags=$248
boss=$24a
chapter=$24c
road=$24e
life=$250
distance=$252
velocity=$254
goal=$256
lane=$258
anchor=$25a
shape=$25c
scroll=$25e
arm=$260
grace=$262
rewind=$264
mirror=$266
ripple=$268
knot=$26a
seam=$26c
node=$26e
foex=$270
foey=$272
fxt=$274
fxworld=$276
finish=$278
cool=$27a
bx=$27c
by=$27e
shotX=$280
shotY=$282
shotvx=$284
shotvy=$286
shotlife=$288
friendly=$28a
blink=$28c
gem=$28e
gemX=$290
gemY=$292
arcX=$294
arcY=$296
hazX=$298
hazY=$29a
shake=$29c
outcome=$29e
ready=$2a0
tiptime=$2a2
charging=$2a4
launch=$2a6
swaps=$2a8
revives=$2aa
returnState=$2ac
credit=$2ae
record=$2b0
speed=$2b2
debug=$2b4
links=$2b6
shortcuts=$2b8
through=$2ba
reflects=$2bc
route=$2be
trail=$2c0
track=$2c2
trackPtr=$2c4
fxHold=$2c8
dynamics=$2ca
pulseTime=$2cc
aimX=$2ce
aimY=$2d0
ground=$2d2
deep=$2d4
subtick=$2d6
wound=$2d8
lastMove=$2da
wing=$2dc
snake=$2de
snakeX=$2e0
snakeY=$2f0
rush=$0320
fuel=$0322
rushBest=$0324
rushTicks=$0326
locks=$0328
rushLevel=$0330
.include "skydefs.inc"
.include "arcdefs.inc"
tm=$0400
streamH=$1000
streamV=$1400
oam=$0800
.segment "CODE"
.include "build/coords.inc"
.proc reset
 sei
 clc
 xce
 cld
 rep #$38
 ldx #$1fff
 txs
 lda #0
 tcd
 byteA
 sta $4200
 sta $420b
 sta $420c
 set $2100,$80
 ldx #$1dff
: stz $00,x
 dex
 bpl :-
 stz $2133
 stz $2130
 stz $2131
 stz $212d
 stz $212e
 stz $212f
 stz $211a
 set $2101,2
 set $2105,7
 set $212c,$11
 set $2115,$80
 pair $211f,512
 pair $2120,512
 wordA
 stz $2116
 dma 1,$8000,$1801
 wordA
 set $2116,$4000
 dma 2,$4000,$1801
 wordA
 .repeat 4,I
 set $4310+16*I,$1b42+256*I
 set $4312+16*I,tm+I*8
 byteA
 stz $4314+16*I
 set tm+8*I,240
 set tm+3+8*I,240
 stz tm+6+8*I
 wordA
 .endrepeat
 set $4360,$0e42
 set $4350,$0d42
 byteA
 stz $4364
 stz $4367
 stz $4354
 stz $4357
 wordA
 set $4370,$2c00
 stz $4374
 .if ::SPCSIZE
 jsr audioBoot
 .endif
 jsr restore
 jsr start
 byteA
: lda $4212
 bmi :-
: lda $4212
 bpl :-
 lda $4210
 set $4200,$81
 set $420d,1
 wordA
 .byte $5c
 .addr @loop
 .byte $80
@loop:
 lda tick
 sta last
 lda $4218
 tax
 eor pad
 and $4218
 sta edge
 stx pad
 jsr checkCinema
 jsr controller
 jsr render
 ; The menu rows have fixed nonoverlapping scanlines. The two-band
 ; estimate is for moving objects only and can cull letters on static rows.
 lda state
 cmp #1
 bne :+
 jsr budget
:
 byteA
 lda $2137
 lda $213d
 pha
 lda $213d
 and #1
 xba
 pla
 wordA
 cmp #225
 bcs :+
 cmp maxline
 bcc :+
 sta maxline
: lda tick
 cmp last
 beq :+
 inc miss
: lda tick
: cmp tick
 beq :-
 jsr publish
 byteA
 lda $4212
 bmi :+
 wordA
 inc late
: wordA
 jmp @loop
.endproc
.proc nmi
 php
 wordA
 pha
 lda $4210
 inc tick
 pla
 plp
 rti
.endproc
irq:rti
.proc start
 stz variant
 stz revive
 stz danger
 stz skipIntro
 stz pickMode
 stz selected
 stz roundNo
 stz targetMark
 stz planet
 stz echoSpan
 stz echoAge
 stz atlasLoad
 stz routeChoice
 stz orbitIndex
 stz rush
 set stream,8
 set cx,128*16
 set cy,112*16
 stz cvx
 stz cvy
 stz held
 stz flight
 stz pressure
 stz charge
 stz shock
 stz waveRush
 stz tailwind
 stz spin
 stz bend
 stz depth
 stz road
 stz stage
 stz caption
 stz arm
 stz state
 stz choice
 stz paused
 stz free
 stz hurt
 ldx #24
: lda fieldx,x
 times16
 sta objX,x
 lda fieldy,x
 times16
 sta objY,x
 lda speedx,x
 sta objVX,x
 lda speedy,x
 sta objVY,x
 dex
 dex
 bpl :-
 set objX,176*16
 set objY,82*16
 ldx #14
: lda objX
 sta histX,x
 lda objY
 sta histY,x
 dex
 dex
 bpl :-
 rts
.endproc
.macro axis pos,velocity,lo,hi,minus,plus
 .local less,more,slow,fix,store,done
 lda pad
 bit #minus
 bne less
 bit #plus
 bne more
 lda velocity
 beq done
 bmi :+
 sec
 sbc #5
 bpl store
 bra slow
: clc
 adc #5
 bmi store
slow:
 lda #0
 bra store
less:
 lda velocity
 sec
 sbc #6
 cmp #$ffcc
 bpl store
 lda #$ffcc
 bra store
more:
 lda velocity
 clc
 adc #6
 cmp #53
 bmi store
 lda #52
store:
 sta velocity
 clc
 adc pos
 cmp #lo*16
 bpl :+
 lda #lo*16
 bra fix
: cmp #hi*16
 bmi :+
 lda #hi*16
fix: stz velocity
: sta pos
done:
.endmacro
.include "common.inc"
.include "songs.inc"
.include "journey.inc"
.include "physics.inc"
.include "encounter.inc"
.proc game
 inc age
 axis cx,cvx,26,230,$0200,$0100
 axis cy,cvy,32,192,$0800,$0400
 lda shock
 beq :+
 dec shock
: lda snapback
 beq :+
 dec snapback
: stz burst
 lda pad
 bit #$0080
 beq @release
 inc pulling
 lda pressure
 bne :+
 set sound,1
: set pressure,1
 lda charge
 cmp #47
 bcs @advance
 inc charge
 bra @advance
@release:
 lda pressure
 beq :+
 set burst,1
 set snapback,22
 set sound,2
: stz pressure
 stz pulling
 lda charge
 beq @advance
 dec charge
 bne @advance
 stz spin
 stz brake
@advance:
 ; Travel through folded space rather than idling at full charge.
 lda charge
 asl
 sta temp
 lda shock
 lsr
 clc
 adc temp
 lsr
 lsr
 lsr
 inc
 sta temp
 lda pressure
 bne :+
 lda phase
 sec
 sbc temp
 and #511
 sta phase
 bra @deform
: lda phase
 clc
 adc temp
 and #511
 sta phase
 inc depth
 lda charge
 cmp #47
 bcc @deform
 stz brake
 inc spin
 lda shock
 beq :+
 inc spin
 inc spin
: lda spin
 cmp #640
 bcc :+
 sec
 sbc #640
 sta spin
: inc layer
 lda layer
 cmp #252
 bcc @deform
 lda stream
 bne @deform
 lda free
 beq @deform
 jsr nextskin
@deform:
 ; Gently wind up the lens. Horizontal motion shears remote rows
 ; while the actual mouth stays registered with the player.
 lda cvx
 cmp #$8000
 ror
 cmp #$8000
 ror
 sta temp
@base:
 lda bend
 cmp temp
 beq @forces
 bmi :+
 dec bend
 bra @forces
: inc bend
@forces:
 ldx #12
: lda histX,x
 sta histX+2,x
 lda histY,x
 sta histY+2,x
 dex
 dex
 bpl :-
 lda objX
 sta histX
 lda objY
 sta histY
 lda charge
 asl
 tax
 lda shift,x
 sta hold
 and #1
 xba
 .repeat 6
 asl
 .endrepeat
 ora #$8000
 sta ptr
 lda hold
 lsr
 clc
 adc #12
 sta bank
 jsr world
 lda state
 cmp #9
 bcc :+
 jmp music
: ldx #0
@next:
 cpx #0
 bne @do
 lda held
 bne @carry
 lda flight
 beq @do
 jsr ballistic
 bra @sunNext
@carry:
 lda cx
 sta objX
 lda cy
 sta objY
 bra @sunNext
@do:
 jsr moveSun
@sunNext:
 lda rush
 beq @done
 inx
 inx
 cpx rushLevel
 bcc @next
@done:
 jsl traceSun
 lda planet
 beq :+
 jsl orbitHits
 bra :++
: jsr encounter
:
 lda rush
 beq :+
 jsr rushUpdate
: jsr music
 rts
.endproc
.macro distance pos,target
 lda target
 sec
 sbc pos,x
 clc
 adc #128*16+32
 bpl :+
 lda #0
: cmp #256*16
 bcc :+
 lda #256*16-1
: .repeat 6
 lsr
 .endrepeat
.endmacro
.macro move pos,vel,limit,acc
 .local decel,accel,norm,store,flip
 lda vel,x
 clc
 adc acc
 cmp #$ff9c
 bpl :+
 lda #$ff9c
: cmp #101
 bmi :+
 lda #100
: sta vel,x
 clc
 adc pos,x
 cmp #8*16
 bpl :+
 lda #8*16
 bra flip
: cmp #(limit-8)*16
 bcc store
 lda #(limit-8)*16
flip:
 sta pos,x
 lda vel,x
 neg
 sta vel,x
 bra norm
store:
 sta pos,x
norm:
.endmacro
.proc moveSun
 distance objY,cy
 xba
 sta temp
 distance objX,cx
 asl
 asl
 ora temp
 tay
 lda [ptr],y
 sta gx
 iny
 iny
 lda [ptr],y
 sta gy
 lda pressure
 cmp #2
 jeq @reverse
 cmp #1
 jne @coast
 ; Sun has enough inertia to clear the exit. No frame of reversed gravity.
 lda rush
 beq :+
 cpx rushLevel
 bcs @stone
 lda locks,x
 bne @move
 bra @steady
: cpx #0
 bne @stone
 lda shock
 beq @steady
 lda gx
 cmp #$8000
 ror
 sta gx
 lda gy
 cmp #$8000
 ror
 sta gy
 bra @move
@steady:
 lda age
 and #3
 bne @move
 lda objVX
 beq :+
 bmi @right
 dec objVX
 bra :+
@right: inc objVX
: lda objVY
 beq @move
 bmi @down
 dec objVY
 bra @move
@down: inc objVY
 bra @move
@stone:
 cpx #18
 bne @move
 lda pulse
 bne @move
 rts
@coast:
 lda burst
 beq @flat
 lda gx
 asl
 asl
 asl
 asl
 sta gx
 lda gy
 asl
 asl
 asl
 asl
 sta gy
 bra @reverse
@flat:
 stz gx
 stz gy
 bra @move
@reverse:
 lda gx
 neg
 sta gx
 lda gy
 neg
 sta gy
@move:
 move objX,objVX,256,gx
 move objY,objVY,224,gy
 lda rush
 beq @classic
 cpx rushLevel
 bcs :+
 lda locks,x
 jne @no
 bra :+
@classic:
 cpx #0
 bne :+
 lda shock
 jne @no
:  lda pressure
 cmp #1
 jne @no
 lda charge
 cmp #6
 jcc @no
 lda cx
 sec
 sbc objX,x
 clc
 adc #13*16
 cmp #27*16
 jcs @no
 div16
 asl
 tay
 lda throat,y
 times16
 sta temp
 lda cy
 sec
 sbc objY,x
 clc
 bpl :+
 neg
: cmp temp
 jcs @no
 lda rush
 beq :+
 cpx rushLevel
 jcc rushCatch
:
@through:
 jsr takeSun
 ldx #0
@no:
 rts
.endproc
.macro screen pos,n,sub
 lda pos,n
 div16
 sec
 sbc #sub
.endmacro
.proc render
 ldx #508
 lda #$e800
: sta oam,x
 dex
 dex
 dex
 dex
 bpl :-
 set oam+512,$000a
 set oam+518,$aa00
 set oam+520,$aaaa
 set oam+540,$aaaa
 stz oam+542
 stz oam+516
 lda objX
 div16
 sec
 sbc #8
 sta temp
 lda objY
 div16
 sec
 sbc #9
 xba
 ora temp
 sta oam
 set oam+2,$3c00
 lda cx
 div16
 sec
 sbc #8
 sta temp
 lda cy
 div16
 sec
 sbc #9
 xba
 ora temp
 sta oam+4
 set oam+6,$3c02
 lda pressure
 beq @unlit
 cmp #2
 bne @blue
 set oam+6,$3c04
 bra @blue
@unlit:
 set oam+6,$3c20
@blue:
 ; Only a moving loose sun has a wake. The interceptor itself is crisp.
 lda held
 bne @noWake
 lda rush
 bne @noWake
 ldx #0
 ldy #40
@tail:
 screen histX,x,4
 sta temp
 screen histY,x,5
 xba
 ora temp
 sta oam,y
 lda tailtiles,x
 ora #$3c00
 sta oam+2,y
 iny
 iny
 iny
 iny
 inx
 inx
 cpx #8
 bcc @tail
@noWake:
 ; Recoil follows a reversible scale path based on the current rotation.
 lda charge
 cmp #47
 bcs @full
 lda spin
 beq @start
 clc
 adc #8
 and #$fff0
 cmp #640
 bcc :+
 lda #0
: clc
 adc #688
 sta brake
 lda charge
 lsr
 tax
 lda retreat,x
 and #255
 clc
 adc brake
 bra @select
@full:
 lda spin
 clc
 adc #48
 bra @select
@start:
 lda charge
@select:
 sta pupil
 asl
 tax
 lda lensBank,x
 sta bank
 lda cy
 div16
 sta yy
 lda cx
 div16
 sta xx
 jsr paint
 lda state
 cmp #1
 bne :+
 jsl arcadeHud
:
 lda tickBank
 eor #$0200
 sta tickBank
 tay
 lda #192
 sec
 sbc yy
 asl
 sta hold
 lda pupil
 asl
 tax
 lda lensAddress,x
 clc
 adc hold
 .repeat 3,I
 sta tm+1+8*I,y
 clc
 adc #224
 sta tm+4+8*I,y
 clc
 adc #544
 .endrepeat
 lda tm+1,y
 sta tm+25,y
 lda tm+4,y
 sta tm+28,y
 lda state
 cmp #9
 bcs @lens
 lda planet
 beq :+
 jsl surfaceView
 rts
: lda road
 jeq @lens
 jmp roadView
@lens:
 ; Build the live horizontal displacement profile into the free page.
 lda #512
 sec
 sbc xx
 sta temp
 lda bend
 clc
 adc #16
 xba
 asl
 asl
 clc
 adc hold
 tax
 lda #240
 sta tm+32,y
 sta tm+35,y
 lda #0
 sta tm+38,y
 lda tickBank
 clc
 adc #streamH
 sta tm+33,y
 clc
 adc #224
 sta tm+36,y
 .repeat 224,I
 lda f:$768000+I*2,x
 clc
 adc temp
 sta streamH+I*2,y
 .endrepeat
 lda #511
 sec
 sbc yy
 sta temp
 lda depth
 lsr
 lsr
 and #127
 xba
 asl
 asl
 clc
 adc hold
 tax
 lda #240
 sta tm+40,y
 sta tm+43,y
 lda #0
 sta tm+46,y
 lda tickBank
 clc
 adc #streamV
 sta tm+41,y
 clc
 adc #224
 sta tm+44,y
 lda bank
 pha
 ; Read the selected 384-line wave strip through direct page indirect.
 lda depth
 .repeat 7
 lsr
 .endrepeat
 and #3
 clc
 adc #121
 sta ptr+2
 txa
 ora #$8000
 sta ptr
 tya
 clc
 adc #streamV
 tax
 ldy #0
@v:
 .repeat 8
 lda [ptr],y
 clc
 adc temp
 sta $00,x
 inx
 inx
 iny
 iny
 .endrepeat
 cpy #448
 jcc @v
 pla
 sta bank
 rts
retreat:.byte 0,0,1,1,2,3,3,4,5,5,6,7,7,8,9,9,10,11,11,12,13,13,14,15
.endproc
.include "draw.inc"
.include "rush.inc"
.include "budget.inc"
.proc publish
 byteA
 stz $420c
 stz $2102
 stz $2103
 stz $2121
 wordA
 set $4300,$0400
 set $4302,oam
 stz $4304
 set $4305,544
 byteA
 set $420b,1
 wordA
 set $4300,$2200
 lda phase
 lsr
 lsr
 and #63
 xba
 asl
 ora #$8000
 sta $4302
 lda stage
 clc
 adc #3
 ldx state
 beq @dim
 cpx #3
 bcc @light
 cpx #6
 beq @light
@dim:
 lda #110
@light:
 sta $4304
 set $4305,512
 byteA
 set $420b,1
 wordA
 jsr chargeSurface
 byteA
 lda $213e
 and #$c0
 beq :+
 wordA
 lda tick
 cmp #4
 bcc :+
 inc over
: wordA
 lda atlasLoad
 beq @ordinary
 jsl surfaceTransfer
 bra @steady
@ordinary:
 ; March across the 16 KiB texture page, 2 KiB at a time,
 ; in order of increasing source radius from the throat.
 lda stream
 beq @steady
 lda stage
 lsr
 clc
 adc #112
 sta $4304
 lda #8
 sec
 sbc stream
 xba
 asl
 asl
 asl
 sta $2116
 ora #$8000
 sta temp
 lda stage
 and #1
 xba
 .repeat 6
 asl
 .endrepeat
 ora temp
 sta $4302
 set $4300,$1900
 set $4305,2048
 byteA
 set $420b,1
 wordA
 dec stream
@steady:
 lda tickBank
 clc
 adc #tm
 .repeat 6,I
 sta $4312+16*I
 clc
 adc #8
 .endrepeat
 byteA
 lda #240
 ldx tickBank
 .repeat 4,I
 sta tm+8*I,x
 sta tm+3+8*I,x
 stz tm+6+8*I,x
 .endrepeat
 wordA
 set $4372,rows
 lda danger
 beq :+
 lda state
 cmp #1
 bne :+
 lda tickBank
 lsr
 lsr
 lsr
 lsr
 lsr
 clc
 adc #arcField
 sta $4372
:
 lda state
 cmp #9
 bcs @flat
 lda planet
 beq @flat
 jsr showGlobe
 jmp @back
@flat:
 byteA
 stz $212e
 stz $2123
 set $4320,$42
 set $4321,$1c
 set $4330,$42
 set $4331,$1d
 set $4340,$42
 set $4341,$1e
 stz $4334
 stz $4344
 stz $4367
 wordA
 lda state
 cmp #9
 bcs @normal
 lda road
 beq @normal
 byteA
 stz $211f
 stz $211f
 stz $2120
 stz $2120
 stz $211c
 stz $211c
 stz $211d
 stz $211d
 stz $211e
 set $211e,1
 lda bank
 sta $4317
 stz $4357
 set $420c,$e2
 bra @back
@normal:
 byteA
 stz $4357
 pair $211f,512
 pair $2120,512
 lda bank
 sta $4317
 sta $4327
 sta $4337
 sta $4347
 set $420c,$fe
@back:
 lda paused
 beq :+
 lda #11
 bra @bright
: lda #15
@bright:
 sta $2100
 lda #0
 ldx state
 cpx #1
 bne @normalColor
 ldx danger
 beq @normalColor
 lda dangerLevel
 ora #$c0
 sta $2132
 lda #$81
@normalColor:
 sta $2131
 wordA
 rts
.endproc
rows: .byte 15,$10,97,$11,97,$11,15,$10,0
.include "skybridge.inc"
.segment "SKY"
.include "sky.inc"
.include "arcade.inc"
.include "dawn.inc"
.include "light.inc"
.segment "HEADER"
.byte "VORTEX   WORLD DIVES "
.byte $30,2,12,3,1,$33,2
.word $ffff,0
.word 0,0,irq,irq,irq,nmi,0,irq
.word 0,0,irq,0,irq,nmi,reset,irq
