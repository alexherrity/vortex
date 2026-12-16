; Daybreak. A self-contained attract sequence with the game still on its
; original title selection. Do not advance the world simulation or write SRAM.
idleTicks=$1d00
showing=$1d02
filmTime=$1d04
keyOffset=$1d06
sunWidth=$1d08
sunLeft=$1d0a
sunTop=$1d0c
sunTile=$1d0e
sunRows=$1d10
sunCols=$1d12
starOffset=$1d14
starPhase=$1d16
starTile=$1d18
textX=$1d1a
textY=$1d1c
textAttr=$1d1e
cameraX=$1d20
cameraY=$1d22
movieMask=$1d24
srcBank=$1d26
filmMiss=$1d28
filmLate=$1d2a
filmOver=$1d2c
lastFilm=$1d2e
filmEdge=$1d30
narration=$1d32
orbX=$1d34
orbY=$1d36
ray=$1d38
particleAngle=$1d3a
starDelta=$1d3c

.segment "CODE"
.proc checkCinema
 lda state
 ora options
 bne resetIdle
 lda edge
 and #$fff0
 cmp #$4000
 beq begin
 lda pad
 bne resetIdle
 inc idleTicks
 lda idleTicks
 cmp #480
 bcs begin
 rts
resetIdle:
 stz idleTicks
 rts
begin:
 stz idleTicks
 jsr musicStop
 stz audioRepeat
 stz fxHold
 stz sound
 set showing,1
 stz filmTime
 stz keyOffset
 stz filmEdge
 jsl loadCinema
 ; The next auto-read is valid even when the cartridge was booted with Y held.
 lda tick
: cmp tick
 beq :-
 jsl waitPad
 lda $4218
 tax
 eor pad
 and $4218
 sta filmEdge
 stx pad
loop:
 lda filmEdge
 jne finished
 lda tick
 sta lastFilm
 jsl composeCinema
 jsr music
 lda tick
 cmp lastFilm
 beq :+
 inc filmMiss
: lda tick
: cmp tick
 beq :-
 jsl publishCinema
 jsl waitPad
 lda $4218
 tax
 eor pad
 and $4218
 sta filmEdge
 stx pad
 inc filmTime
 lda keyOffset
 clc
 adc #12
 sta keyOffset
 lda filmTime
 cmp #1120
 bcc loop
finished:
 jsr musicStop
 jsl restoreCinema
 stz showing
 stz filmTime
 ; START launches the highlighted selection. Other keys dismiss the movie.
 lda filmEdge
 and #$1000
 sta edge
 lda tick
 sta last
 rts
.endproc
.segment "SKY"

.proc waitPad
 byteA
: lda $4212
 and #1
 bne :-
 wordA
 rtl
.endproc

.proc loadCinema
 byteA
 stz $420c
 set $2100,$80
 stz $2131
 stz $212e
 stz $2123
 set $2107,$78
 set $2108,$7c
 set $210b,$66
 set $2115,$80
 wordA
 set $2116,$6000
 set $4300,$1801
 set $4302,$c000
 set $4304,$ec
 set $4305,$4000
 byteA
 set $420b,1
 wordA
 set $2116,$4000
 set $4302,$c000
 set $4304,$82
 set $4305,$4000
 byteA
 set $420b,1
 ; A single square at the center of the Mode 7 page. Everything
 ; outside maps to blank character zero, including out-of-range texels.
 stz $2115
 stz $2116
 stz $2117
 wordA
 set $4300,$1808
 set $4302,.loword(blackPixel)
 set $4304,$ed
 set $4305,$4000
 byteA
 set $420b,1
 ldx #0
 .repeat 16,i
 wordA
 set $2116,((56+i)*128+56)
 byteA
 .repeat 16
 txa
 sta $2118
 inx
 .endrepeat
 .endrepeat
 set $2115,$80
 set $211a,$80
 stz $2130
 pair $211f,512
 pair $2120,512
 wordA
 ldx #30
: stz oam+512,x
 dex
 dex
 bpl :-
 rtl
blackPixel:.byte 0
.endproc

.proc restoreCinema
 byteA
 stz $420c
 set $2100,$80
 stz $2131
 stz $4374
 set $2132,$e0
 stz $211a
 set $2105,7
 set $212c,$11
 set $2115,$80
 wordA
 stz $2116
 dma 1,$8000,$1801
 wordA
 set $2116,$4000
 dma 2,$4000,$1801
 wordA
 set stream,8
 ; Restore normal auto-read timing before preparing the first title frame.
 lda tick
: cmp tick
 beq :-
 byteA
: lda $4212
 bmi :-
 wordA
 rtl
.endproc

; Character sprites over the letterbox. Store tile number as ASCII minus 32.
.macro phrase label,txt
 label: .byte 128-.strlen(txt)*4,txt,0
.endmacro
phrase year,"A.D. 3096"
phrase united,"FIVE WORLDS SHARED ONE SUN."
phrase machine,"THEN THE HARVESTER CAME."
phrase theft,"IT STOLE THE SUN."
phrase clockLine,"SEVEN SECONDS OF LIGHT LEFT."
phrase escaped,"ONE SPARK GOT AWAY."
phrase catchIt,"CATCH IT."
phrase beaconLine,"LIGHT THE BEACONS!"
phrase steal,"STEAL BACK THE SUN!"
phrase readyLine,"PRESS START"

.proc wordsOnScreen
 sta narration
 lda #$3a00
 sta textAttr
 lda #$c900
 sta textY
 bra writeIt
top:
 sta narration
 set textY,$0c00
 set textAttr,$3e00
writeIt:
 phx
 ldx narration
 lda f:$ed0000,x
 and #255
 sta textX
 inx
 txy
 plx
next:
 phx
 tyx
 lda f:$ed0000,x
 plx
 and #255
 beq done
 cmp #32
 beq blank
 sec
 sbc #32
 ora textAttr
 sta oam+2,x
 lda textY
 ora textX
 sta oam,x
 .repeat 4
 inx
 .endrepeat
blank:
 lda textX
 clc
 adc #8
 sta textX
 iny
 bra next
done:rts
.endproc

.proc scriptMovie
 lda filmTime
 cmp #30
 jcc done
 cmp #230
 bcs act2
 lda #.loword(year)
 jsr wordsOnScreen::top
 lda filmTime
 cmp #65
 bcc done
 lda #.loword(united)
 jmp wordsOnScreen
act2:
 cmp #255
 bcc done
 cmp #380
 bcs :+
 lda #.loword(machine)
 jmp wordsOnScreen
: cmp #470
 bcs :+
 lda #.loword(theft)
 jmp wordsOnScreen
: cmp #495
 bcc done
 cmp #612
 bcs :+
 lda #.loword(clockLine)
 jmp wordsOnScreen
: cmp #617
 bcc done
 cmp #717
 bcs :+
 lda #.loword(escaped)
 jmp wordsOnScreen
: cmp #789
 bcs :+
 lda #.loword(catchIt)
 jmp wordsOnScreen
: cmp #822
 bcc done
 cmp #945
 bcs :+
 lda #.loword(beaconLine)
 jmp wordsOnScreen
: cmp #995
 bcc done
 lda #.loword(readyLine)
 jsr wordsOnScreen::top
command:
 lda #.loword(steal)
 jmp wordsOnScreen
done:rts
.endproc

sizes:.word 0,8,6,4,3,2,1
starts:.word 0,80,88,184,208,212,214
.proc sunDisk
 ldy keyOffset
 phy
 tyx
 lda f:cueSheet+10,x
 and #255
 asl
 tax
 lda f:sizes,x
 sta sunWidth
 sta sunRows
 lda f:starts,x
 sta sunTile
 plx
 ldx #0
 lda sunWidth
 beq done
 asl
 asl
 sta sunLeft
 lda orbY
 sec
 sbc sunLeft
 dec
 xba
 sta sunTop
 lda orbX
 sec
 sbc sunLeft
 sta sunLeft
row:
 lda sunWidth
 sta sunCols
 lda sunTop
 ora sunLeft
 tay
cell:
 tya
 sta oam,x
 lda sunTile
 ora #$3000
 sta oam+2,x
 inc sunTile
 tya
 clc
 adc #8
 tay
 .repeat 4
 inx
 .endrepeat
 dec sunCols
 bne cell
 lda sunTop
 clc
 adc #$0800
 sta sunTop
 lda sunTile
 clc
 adc #16
 sec
 sbc sunWidth
 sta sunTile
 dec sunRows
 bne row
done:rts
.endproc

; Polar star streaks run inwards under the harvester, outwards on takeoff.
.proc starfield
 lda filmTime
 cmp #240
 bcc city
 cmp #480
 bcc sink
 cmp #640
 bcc city
 asl
 sta starPhase
 set starTile,$3241
 bra stars
sink:
 neg
 sta starPhase
 set starTile,$3041
 bra stars
city:
 ; Aircraft across the elevator, with running lights fading into the distance.
 cmp #216
 bcs done
 asl
 sta starPhase
 ldy #0
car:
 lda starPhase
 and #255
 cmp #249
 bcs skip
 ora #$8a00
 sta oam,x
 tya
 clc
 adc #$3248
 sta oam+2,x
 .repeat 4
 inx
 .endrepeat
skip:
 dec starPhase
 dec starPhase
 dec starPhase
 dec starPhase
 dec starPhase
 iny
 cpy #8
 bcc car
done:rts
stars:
 stz starOffset
 stz ray
next:
 lda starPhase
 and #63
 asl
 ora starOffset
 phx
 tax
 lda f:$8cb000,x
 plx
 clc
 adc #$687c
 tay
 and #255
 cmp #249
 bcs skipStar
 tya
 xba
 and #255
 cmp #34
 bcc skipStar
 cmp #177
 bcs skipStar
 tya
 sta oam,x
 lda starPhase
 and #63
 .repeat 4
 lsr
 .endrepeat
 clc
 adc starTile
 ldy filmTime
 cpy #640
 bcc ordinary
 cpy #960
 bcs ordinary
 lda starPhase
 and #$30
 asl
 cmp #96
 bcc :+
 lda #64
: ora ray
 ora #$3300
ordinary:
 sta oam+2,x
 .repeat 4
 inx
 .endrepeat
skipStar:
 inc ray
 lda starPhase
 clc
 adc #23
 sta starPhase
 lda starOffset
 clc
 adc #128
 sta starOffset
 cmp #4096
 jcc next
 rts
.endproc

.proc composeCinema
 ldx #508
 lda #$e800
: sta oam,x
 dex
 dex
 dex
 dex
 bpl :-
 ldx keyOffset
 lda filmTime
 cmp #240
 bcc city
 cmp #480
 bcc action
 cmp #640
 bcs action
city:
 set movieMask,.loword(cityRows)
 set cameraX,128
 lda f:cueSheet+6,x
 eor #$ffff
 inc
 clc
 adc #84
 sta cameraY
 bra ready
action:
 set movieMask,.loword(spaceRows)
 lda f:cueSheet+4,x
 sta cameraX
 lda f:cueSheet+6,x
 sta cameraY
ready:
 lda cameraX
 sta orbX
 lda cameraY
 sta orbY
 lda filmTime
 cmp #480
 bcc :+
 cmp #800
 bcs :+
 sec
 sbc #480
 asl
 tax
 lda f:freeFlight,x
 and #255
 sta orbX
 lda f:freeFlight+1,x
 and #255
 sta orbY
: jsr sunDisk
 jsr scriptMovie
 jsr starfield
 ; Two expanding shells mark the capture and the title impact.
 lda filmTime
 cmp #758
 jcc done
 cmp #976
 bcs impact
 sec
 sbc #758
 bra shell
impact:
 sec
 sbc #976
shell:
 cmp #31
 bcs done
 asl
 asl
 sta starPhase
 stz particleAngle
burst:
 lda particleAngle
 ora starPhase
 phx
 tax
 lda f:$8cb000,x
 plx
 sta starDelta
 and #255
 clc
 adc orbX
 sec
 sbc #4
 and #255
 cmp #249
 bcs skip
 sta starTile
 lda starDelta
 xba
 and #255
 clc
 adc orbY
 sec
 sbc #5
 and #255
 cmp #33
 bcc skip
 cmp #173
 bcs skip
 xba
 ora starTile
 sta oam,x
 lda starPhase
 .repeat 5
 lsr
 .endrepeat
 eor #$3047
 sta oam+2,x
 .repeat 4
 inx
 .endrepeat
skip:
 byteA
 inc particleAngle+1
 lda particleAngle+1
 cmp #16
 wordA
 bcc burst
done:
 rtl
.endproc
cityRows:.byte 32,$10,76,$13,76,$13,40,$10,0
spaceRows:.byte 32,$10,76,$11,76,$11,40,$10,0

; Stream one 2 KiB page at a time while the other background is on screen.
.proc streamPicture
 lda filmTime
 cmp #8
 jcc first
 cmp #480
 jcc done
 cmp #488
 jcc second
 cmp #956
 jcc done
 cmp #960
 jcs done
 ; Remove the old wing and tail cells above and below the 32px logo.
 cmp #956
 bne :+
 byteA
 stz $2115
 wordA
 .repeat 2,i
 set $2116,(56+i*10)*128
 set $4300,$1808
 set $4302,.loword(loadCinema::blackPixel)
 set $4304,$ed
 set $4305,768
 byteA
 set $420b,1
 wordA
 .endrepeat
 byteA
 set $2115,$80
 wordA
 lda filmTime
: sec
 sbc #956
 xba
 asl
 asl
 sta srcBank
 ora #$8000
 sta $4302
 lda srcBank
 clc
 adc #6144
 sta $2116
 set $4304,$8c
 set $4305,1024
 bra send
second:
 sec
 sbc #480-8
first:
 clc
 adc #$bc
 sta $4304
 and #7
 ; $BC starts at offset four within an eight-bank group.
 eor #4
 xba
 asl
 asl
 asl
 sta $2116
 set $4302,$f800
 set $4305,2048
send:
 set $4300,$1900
 byteA
 set $420b,1
 wordA
done:rts
.endproc

.macro twoWrites reg
 byteA
 sta reg
 xba
 sta reg
 wordA
.endmacro
.proc publishCinema
 byteA
 stz $420c
 stz $2102
 stz $2103
 stz $2121
 lda $213e
 and #$c0
 beq :+
 wordA
 inc filmOver
: wordA
 set $4300,$0400
 set $4302,oam
 stz $4304
 set $4305,544
 byteA
 set $420b,1
 wordA
 ldx keyOffset
 lda f:cueSheet+8,x
 and #255
 xba
 asl
 ora #$a000
 sta $4302
 set $4304,$8c
 set $4300,$2200
 set $4305,512
 byteA
 set $420b,1
 wordA
 jsr streamPicture
 ldx keyOffset
 lda movieMask
 sta $4372
 byteA
 set $4374,$ed
 set $4370,0
 set $4371,$2c
 lda f:cueSheet+11,x
 ora #$e0
 sta $2132
 set $2131,$3f
 wordA
 lda movieMask
 cmp #.loword(cityRows)
 bne space
 byteA
 set $2105,1
 wordA
 lda f:cueSheet+4,x
 twoWrites $210d
 lda f:cueSheet+4,x
 lsr
 lsr
 twoWrites $210f
 lda f:cueSheet+6,x
 twoWrites $210e
 lda f:cueSheet+6,x
 cmp #$8000
 ror
 twoWrites $2110
 bra ready
space:
 byteA
 set $2105,7
 wordA
 lda #512
 sec
 sbc cameraX
 twoWrites $210d
 lda #511
 sec
 sbc cameraY
 twoWrites $210e
 lda f:cueSheet,x
 twoWrites $211b
 lda f:cueSheet+2,x
 neg
 twoWrites $211c
 lda f:cueSheet+2,x
 twoWrites $211d
 lda f:cueSheet,x
 twoWrites $211e
ready:
 byteA
 set $420c,$80
 lda f:cueSheet+9,x
 sta $2100
 lda $4212
 bmi :+
 wordA
 inc filmLate
: wordA
 rtl
.endproc
freeFlight: .incbin "build/dawnflight.bin"
cueSheet: .incbin "build/dawnposes.bin"
