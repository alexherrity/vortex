; Keep the uninterrupted motion of Free Dive. All suns sample the same
; field as the campaign sun but have independent launch immunity.
.proc rushStart
 set rush,1
 set fuel,12
 set rushTicks,60
 set rushLevel,4
 stz locks
 stz locks+2
 stz locks+4
 set objX+2,52*16
 set objY+2,151*16
 set caption,170
 rts
.endproc
.proc rushCatch
 inc dives
 set sound,7
 set shock,32
 lda #42
 sta locks,x
 lda cx
 cmp #128*16
 lda #91
 bcc :+
 neg
: sta objVX,x
 lda cy
 cmp #112*16
 lda #66
 bcc :+
 neg
: sta objVY,x
 ; Each crossing adds a second at first. A third sun arrives at eight.
 ; After sixteen diminish returns until the run ends on skill alone.
 lda dives
 cmp #8
 bne :+
 set rushLevel,6
 set objX+4,128*16
 set objY+4,32*16
 set objVX+4,56
 set objVY+4,38
 set locks+4,18
 set caption,80
 set sound,10
: lda dives
 cmp #16
 bcc @full
 cmp #32
 bcs @late
 lda #30
 bra @add
@late:
 cmp #64
 bcs @done
 lda #15
@add:
 clc
 adc rushTicks
 cmp #61
 bcc @store
 sec
 sbc #60
 inc fuel
@store:
 sta rushTicks
 bra @done
@full:
 inc fuel
@done:
 lda stream
 bne :+
 jsr nextskin
: rts
.endproc
.proc rushUpdate
 decnz locks
 decnz locks+2
 decnz locks+4
 dec rushTicks
 bne @done
 set rushTicks,60
 dec fuel
 beq @over
 lda fuel
 cmp #4
 bcs @done
 set sound,3
@done:rts
@over:
 set state,8
 set sound,13
 lda dives
 cmp rushBest
 bcc @done
 sta rushBest
 jmp save
.endproc
.proc rushDraw
 lda objX+2
 div16
 sta sx
 lda objY+2
 div16
 sta sy
 sprite 28,sx,sy,-8,-8,$3c00
 lda rushLevel
 cmp #6
 bcc :+
 lda objX+4
 div16
 sta sx
 lda objY+4
 div16
 sta sy
 sprite 29,sx,sy,-8,-8,$3c00
: lda caption
 beq @hud
 lda rushLevel
 cmp #6
 beq @third
 line 71,refuel,213
 bra @hud
@third:
 line 71,triple,213
@hud:
 line 98,rush,4
 lda fuel
 ldx #16*4
 ldy #$040c
 jsr number
 lda dives
 ldx #60*4
 ldy #$04d4
 jmp number
.endproc
.proc rushEnd
 jsr boardClear
 line 2,timeup,49
 line 40,count,83
 line 50,bestRush,120
 line 71,againRush,166
 line 96,hint,213
 lda dives
 ldx #18*4
 ldy #$5d70
 jsr number
 lda rushBest
 ldx #22*4
 ldy #$8270
 jmp number
.endproc
