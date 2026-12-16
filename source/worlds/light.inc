; Each scored contact energizes the inlaid bands of the current road or
; planet. Progress persists until the next stage. The front passes over the
; eight bands in 32 ticks. The pressure and collision tables are unchanged.
.segment "CODE"
.proc chargeSurface
 lda state
 cmp #1
 bne done
 lda road
 beq done
 lda stage
 asl
 clc
 adc #$90
 sta $4304
 lda powerAge
 beq rest
 lsr
 eor #15
 clc
 adc #8
 cmp #12
 bcc page
 inc $4304
 bra page
rest:
 lda circuits
page:
 asl
 tax
 lda glowAddr,x
 sta $4302
 set $4305,40
 byteA
 set $2121,204
 set $420b,1
 wordA
done:
 rts
.endproc

; Only a scored road contact can draw a filled socket. The collected
; beacon stays in its lane as the player flies through it.
.proc litRoad
 lda op
 beq done
 cmp #4
 bcc show
 cmp #7
 beq show
 cmp #9
 bcc done
 cmp #11
 bcs done
show:
 lda gateY
 cmp #20
 bcc done
 cmp #202
 bcs done
 sprite 28,gateX,gateY,-8,-8,$3cec
 lda arm
 cmp #12
 bcs done
 set oam+114,$3cee
done:rts
.endproc

.segment "SKY"
; Empty sockets flash gold on contact and leave a recessed blue window.
; Use their actual projected coordinates, including opposite-face turns.
.proc drawNode
 lda kind,x
 bne active
 lda skyTimer
 bne flash
 lda siteAge,x
 beq spent
 dec siteAge,x
flash:
 lda #$3cec
 rts
spent:
 lda #$3cee
 rts
active:
 cmp #5
 bne :+
 lda mirror
 beq shutter
 lda #5
: cmp #6
 bne :+
 lda mirror
 bne shutter
 lda #6
: phx
 asl
 tax
 lda f:skyPaint::glyphs,x
 plx
 rts
shutter:
 lda #$3cea
 rts
.endproc

; A moving demonstration above the launch prompt uses the same cells as
; the field. These four OAM slots sit between the heading and first line.
.proc showLaunch
 byteA
 set oam+516,$aa
 wordA
 lda boss
 jeq standard
 lda variant
 cmp #2
 beq standard
 lda boss
 asl
 tax
 lda paint::faces,x
 sta oam+66
 inc
 inc
 sta oam+70
 clc
 adc #30
 sta oam+74
 inc
 inc
 sta oam+78
 set oam+64,$2770
 set oam+68,$2780
 set oam+72,$3770
 set oam+76,$3780
 rts
standard:
 lda room
 beq lesson
 lda chapter
 asl
 tax
 lda f:worldIcons,x
 sta oam+66
 set oam+64,$3078
 rts
lesson:
 byteA
 set oam+516,$2a
 wordA
 set oam+72,$309c
 set oam+74,$3c8c
 lda age
 sec
 sbc launchStart
 and #127
 cmp #96
 bcc travel
 set oam+74,$3cec
 rts
travel:
 cmp #42
 bcs :+
 pha
 set oam+76,$3480
 set oam+78,$3c3d
 pla
: sec
 sbc #20
 bcs :+
 lda #0
: cmp #72
 bcc :+
 lda #72
: clc
 adc #$3054
 sta oam+64
 sta oam+68
 set oam+66,$3c8a
 set oam+70,$3c00
 rts
worldIcons:.word $3ce0,$3ce2,$3ce4,$3ce6,$3ce8
.endproc
