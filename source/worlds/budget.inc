; Conservative scanline guard. A sprite can occupy up to two 16-row
; bands. Each byte begins at $60. Adding $01 to both bands charges one
; tile sliver, $02 charges two. Preserve essential sprites before secondary cues.
.proc budget
 lda #$6060
 .repeat 8,i
 sta $1a00+2*i
 .endrepeat
 sep #$10
 .i8
 .macro chargeSprite id,weight,optional
 .local skip,discard
 ldx oam+4*(id)+1
 cpx #224
 bcs skip
 lda bands,x
 tax
 lda $1a00,x
 clc
 adc #weight*$101
 .if optional
 bit #$8080
 bne discard
 .endif
 sta $1a00,x
 .if optional
 bra skip
discard:
 ldx #$e8
 stx oam+4*(id)+1
 .endif
skip:
 .endmacro
 chargeSprite 0,2,0
 chargeSprite 1,2,0
 .repeat 12,i
 chargeSprite 28+i,2,0
 .endrepeat
 .repeat 6,i
 chargeSprite 60+i,1,0
 .endrepeat
 .repeat 24,i
 chargeSprite 71+i,1,0
 .endrepeat
 lda $1a01
 pha
 .repeat 16,i
 chargeSprite 96+i,1,0
 .endrepeat
 .repeat 3,i
 chargeSprite 16+i,1,0
 .endrepeat
 .repeat 8,i
 chargeSprite 120+i,1,1
 .endrepeat
 ; During play these three HUD groups are all 8x8 at y=4.
 ; They cannot occupy row band 1. Keep its budget for the crest cue.
 pla
 ldx state
 cpx #1
 bne :+
 sep #$20
 .a8
 sta $1a01
 rep #$20
 .a16
: .repeat 6,i
 chargeSprite 10+i,1,1
 chargeSprite 40+i,1,1
 .endrepeat
 .repeat 8,i
 chargeSprite 112+i,2,1
 .endrepeat

 .repeat 11,i
 chargeSprite 46+i,1,1
 .endrepeat
 .repeat 4,i
 chargeSprite 66+i,1,1
 .endrepeat
 .repeat 8,i
 chargeSprite 2+i,1,1
 chargeSprite 20+i,1,1
 .endrepeat
 rep #$10
 .i16
 rts
bands:
 .repeat 256,i
 .byte i/16
 .endrepeat
.endproc
