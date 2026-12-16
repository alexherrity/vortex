; Four mirrored LoROM banks, two 64-bar scores per bank.
.if ::SPCSIZE
.include "boot.inc"
audioPitch=$0300
audioDelta=$0302
audioTarget=$0304
audioTime=$0306
audioCmd=$0308
audioNote=$030a
audioCue=$030e
audioRepeat=$0310

.proc audioSend
 byteA
 lda audioCmd
 sta $2143
 inc serial
 lda serial
 sta $2140
: cmp $2140
 bne :-
 wordA
 rts
.endproc

.proc musicStop
 stz audioPitch
 stz audioTime
 stz motif
 ldx #$6c
stop:
 stx audioCmd
 set $2141,$1000
 jsr audioSend
 txa
 sec
 sbc #16
 tax
 bpl stop
 rts
.endproc

.proc music
 lda fxHold
 beq :+
 dec fxHold
: lda state
 cmp #9
 bcs @arc
 cmp #5
 beq player
 bcs endroll
 cmp #1
 bne title
 lda rebuild
 bne endroll
 lda boss
 cmp #2
 bcs finale
 lda chapter
 bra selected
@arc:
 cmp #9
 beq @region
 cmp #12
 bne title
@region:
 lda chapter
 bra selected
finale:
 lda #5
 bra selected
endroll:
 lda #6
 bra selected
title:
 lda $1d02
 beq :+
 lda #8
 bra selected
: lda rush
 beq :+
 lda #3
 bra selected
: lda #7
 bra selected
player:
 lda choice
selected:
 cmp track
 bne restart
 ldx motif
 bne clockstep
restart:
 sta track
 asl
 tax
 lda tempo,x
 sta trackPtr
 stz beat
 stz timer
 stz audioTime
 stz audioPitch
 set motif,1
clockstep:
 lda quiet
 jne cue
 lda audioTime
 beq advance
 dec audioTime
 lda audioTarget
 ldx audioTime
 beq :+
 lda audioPitch
 clc
 adc audioDelta
: sta audioPitch
 sta $2141
 set audioCmd,$f0
 jsr audioSend
advance:
 lda timer
 ldx state
 cpx #1
 bne :+
 ldx danger
 beq :+
 sec
 sbc #22
: sec
 sbc trackPtr
 sta timer
 jpl cue
 clc
 adc #900
 sta timer
 lda track
 and #1
 xba
 .repeat 6
 asl
 .endrepeat
 ora beat
 tax
voice:
 lda track
 cmp #8
 bne :+
 lda f:$8c9000,x
 bra found
:
 cmp #2
 bcc page0
 cmp #4
 bcc page1
 cmp #6
 bcc page2
 lda f:$ff8000,x
 bra found
page2: lda f:$fe8000,x
 bra found
page1: lda f:$fd8000,x
 bra found
page0: lda f:$f88000,x
found:
 bne event
 ; Cut any ringing voices left over from the outgoing score.
 lda motif
 cmp #1
 jne next
 lda #$8000
event:
 sta audioNote
 txa
 and #14
 tay
 beq solo
 cmp #14
 bne attack
 lda fxHold
 jne next
 lda sound
 jne next
 bra attack
solo:
 lda audioNote
 and #$3fff
 cmp #$3800
 bcc normal
 and #$7ff
 asl
 asl
 sta audioTarget
 sec
 sbc audioPitch
 asr 2
 sta audioDelta
 set audioTime,4
 bra next
normal:
 sta audioPitch
 stz audioTime
attack:
 lda sources,y
 sta audioCmd
 lda audioNote
 cmp #$8000
 bne :+
 lda audioCmd
 and #$f0
 ora #12
 sta audioCmd
 lda #$1000
: bit #$4000
 beq :+
 lda other,y
 sta audioCmd
 lda audioNote
: and #$bfff
 sta $2141
 jsr audioSend
next:
 inx
 inx
 txa
 and #15
 jne voice
 txa
 and #$3fff
 sta beat
 set motif,2
cue:
 lda fxMute
 bne done
 lda sound
 bne newCue
 lda audioRepeat
 beq done
 dec audioRepeat
 bne done
 lda audioCue
 cmp #10
 beq victory
 cmp #9
 beq secret
 cmp #11
 beq warning
 cmp #13
 beq death
 bra done
victory:
 lda fxHold
 cmp #17
 bcc high
 set audioRepeat,6
 ldx #4
 bra melodic
high:
 ldx #6
 bra melodic
secret:
 ldx #10
 bra melodic
warning:
 lda #$8540
 bra shine
death:
 set audioCmd,$7b
 set $2141,832
 jmp audioSend
melodic:
 stx dynamics
 lda track
 times16
 ora dynamics
 tax
 lda chimes,x
shine:
 sta $2141
 set audioCmd,$7a
 jmp audioSend
done:
 rts
newCue:
 cmp #4
 bcs startCue
 ldx fxHold
 cpx #6
 bcs done
startCue:
 sta audioCue
 asl
 tax
 lda repeat,x
 sta audioRepeat
 lda holdtime,x
 sta fxHold
 lda fxsrc,x
 sta audioCmd
 lda audioCue
 cmp #7
 beq clear
 cmp #10
 beq fresh
 cmp #9
 beq link
 lda pitch,x
 sta $2141
 jmp audioSend
; Step through the chapter chord on each scored contact.
clear:
.ifdef planet
 lda planet
 beq :+
 lda sites
 sec
 sbc siteLeft
 lsr
 clc
 adc wave
 bra :++
: lda wave
:
.else
 lda wave
.endif
 and #3
 asl
 tax
 jmp melodic
fresh:
 ldx #0
 jmp melodic
link:
 ldx #6
 jmp melodic
; Minor thirds, fifths and octaves in the incoming chapter key.
chimes:
 .word 1520,1808,2278,3041,3616,4556,0,0
 .word 1355,1611,2030,2709,3222,4059,0,0
 .word 1808,2150,2709,3616,4300,5418,0,0
 .word 1279,1520,1916,2557,3041,3831,0,0
 .word 1139,1355,1707,2278,2709,3413,0,0
 .word 1207,1435,1808,2414,2870,3616,0,0
 .word 1279,1520,1916,2557,3041,3831,0,0
 .word 1707,2030,2557,3413,4059,5114,0,0

sources:.word $00,$11,$22,$33,$4d,$55,$66,$77
other:  .word $0d,$14,$2e,$34,$41,$5f,$6f,$78
tempo:  .word 162,146,158,175,168,182,136,154,180
fxsrc:  .word 0,$79,$7b,$7a,$7a,$79,$7f,$7a,$7b,$7a,$7a,$7a,$7b,$7b
pitch:  .word 0,$8640,$8d80,$8a80,1760,3100,3960,2349,2640,1960,1648,1450,1460,2200
holdtime:.word 0,8,8,6,13,8,9,13,11,21,27,14,16,30
repeat: .word 0,0,0,0,0,0,0,0,0,6,8,6,0,8
.endproc
.else
.proc music
 rts
.endproc
.endif
