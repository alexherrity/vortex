.macro sprite id,posx,posy,dx,dy,num
 lda posx
 clc
 adc #(dx & $ffff)
 and #255
 sta txpos
 lda posy
 clc
 adc #((dy-1) & $ffff)
 xba
 and #$ff00
 ora txpos
 sta oam+id*4
 set oam+id*4+2,num
.endmacro
.macro line slotN,msg,row
 lda #.ident(.concat("cap_",.string(msg)))
 ldx #slotN*4
 ldy #row
 jsr write
.endmacro
.proc write
 sty typos
 pha
 lda #$3c00
 cpy #18
 bcc :+
 cpy #31
 bcs :+
 lda #$3e00
: sta textInk
 pla
 asl
 asl
 asl
 asl
 asl
 phx
 tax
 lda f:$6c9000,x
 and #255
 sta txpos
 lda f:$6c9001,x
 and #255
 sta len
 txa
 tay
 plx
local_next:
 lda typos
 xba
 ora txpos
 sta oam,x
 phx
 tyx
 lda f:$6c9002,x
 plx
 and #255
 ora textInk
 sta oam+2,x
 lda txpos
 clc
 adc #8
 sta txpos
 iny
 inx
 inx
 inx
 inx
 dec len
 bne local_next
 rts
.endproc
.proc escort
 ; Two vanes close around the active ring. Its inner rim is the contact area.
 sprite 6,xx,yy,-14,-8,$3c06
 sprite 7,xx,yy,-14,0,$3c16
 sprite 8,xx,yy,6,-8,$7c06
 sprite 9,xx,yy,6,0,$7c16
 rts
.endproc
.proc paint
 lda options
 beq :+
 jsr boardClear
 jsl helpDraw
 rts
: lda state
 jeq front
 cmp #9
 bcc :+
 jsl arcadeScreen
 rts
: cmp #3
 jeq pausedScreen
 cmp #4
 jeq chapterScreen
 cmp #5
 jeq listen
 cmp #6
 jeq liftOff
 cmp #7
 jeq credits
 cmp #8
 jeq rushEnd
 lda held
 beq :+
 ; White reticle always stays over the sun.
 set oam+2,$3c8a
 set oam+6,$3c00
 jsr escort
: lda free
 beq local_adventure
 lda rush
 jne rushDraw
 line 100,trail,4
 lda dives
 ldx #71*4
 ldy #$d674
 jmp number
local_adventure:
 lda grace
 beq :+
 lda age
 bit #4
 beq :+
 set oam+2,$3c02
 ldx held
 bne :+
 set oam+2,$3c00
 set oam+6,$3c04
:
local_hearts:
 .repeat 3,i
 set oam+64+i*4,$0408+10*i
 lda life
 cmp #i+1
 lda #$3c1d
 bcc :+
 dec
: sta oam+66+i*4
 .endrepeat
 lda planet
 beq local_lane
 lda sites
 sec
 sbc siteLeft
 lsr
 sta lampCount
 lda sites
 lsr
 dec
 bra local_lamps
local_lane:
 lda wave
 lsr
 sta lampCount
 lda waveCount
 dec
 lsr
local_lamps:
 tax
 ldy #0
local_lights:
 tya
 asl
 clc
 adc #$04c0
 sta oam+480,y
 tya
 lsr
 lsr
 cmp lampCount
 lda #$3c1b
 bcs :+
 lda #$3c35
: sta oam+482,y
 iny
 iny
 iny
 iny
 dex
 bpl local_lights
 lda planet
 beq :+
 jsl skyPaint
 rts
: lda finish
 jne local_label
 lda flags
 bit #4
 beq local_fox
 lda shotlife
 beq local_warn
 lda shotX
 div16
 sta sx
 lda shotY
 div16
 sta sy
 sprite 37,sx,sy,-8,-8,$3c86
 lda friendly
 beq local_fox
 set oam+150,$3cac
 bra local_fox
local_warn:
 lda fire
 cmp #73
 bcc local_fox
 lda clock
 bit #4
 beq local_fox
 set oam+148,$1610
 set oam+150,$3c8e
local_fox:
 lda flags
 bit #2
 beq local_ground
 sprite 38,enemyX,enemyY,-8,-8,$3caa
 lda ripe
 beq local_ground
 set oam+154,$3c84
local_ground:
 lda road
 jeq local_sky
 lda seam
 beq :+
 lda stoneY
 cmp #202
 bcs :+
 sprite 32,stoneX,stoneY,-8,-8,$3cc0
:
 lda reward
 bne local_sky
 lda gemY
 cmp #22
 bcc local_sky
 cmp #198
 bcs local_sky
 sprite 39,gemX,gemY,-8,-8,$3cac
local_sky:
 lda boss
 cmp #4
 jne local_foe
 lda op
 cmp #13
 jcc local_foe
 sprite 112,hazX,hazY,-16,-16,$7d0e
 sprite 113,hazX,hazY,0,-16,$7d0c
 sprite 114,hazX,hazY,-16,0,$7d2e
 sprite 115,hazX,hazY,0,0,$7d2c
local_foe:
 lda op
 jeq local_label
 cmp #15
 jeq local_serpent
 lda flags
 bit #1
 beq local_target
 lda cold
 bne local_target
 lda hazY
 cmp #203
 bcs :+
 cmp #20
 bcc :+
 sprite 35,hazX,hazY,-8,-8,$3c8e
: lda flags
 bit #128
 beq local_target
 lda road
 beq local_target
 lda arcY
 cmp #203
 bcs local_target
 sprite 36,arcX,arcY,-8,-8,$3c8e
local_target:
 lda arm
 beq :+
 jsr litRoad
 jmp local_label
:
 lda gateY
 cmp #17
 bcc local_above
 cmp #205
 bcc local_onscreen
 lda gateY
 cmp #255
 bne local_below
 lda gateplane
 cmp #256
 bcc local_below
local_above:
 lda gateX
 sec
 sbc #4
 and #255
 ora #$1300
 sta oam+240
 set oam+242,$3c3b
 jmp local_label
local_below:
 lda gateX
 sec
 sbc #4
 and #255
 ora #$c200
 sta oam+240
 set oam+242,$bc3b
 jmp local_label
local_onscreen:
 lda op
 cmp #13
 jcs local_mask
 sprite 28,gateX,gateY,-8,-8,$3c8c
 lda op
 cmp #4
 bcc local_brackets
 cmp #7
 beq local_brackets
 cmp #9
 bcc local_seal
 cmp #11
 bcs local_link
 cmp #9
 beq local_rev
 lda mirror
 beq local_brackets
 bra local_dark
local_rev:
 lda mirror
 bne local_brackets
local_dark:
 set oam+114,$3cea
 bra local_brackets
local_link:
 set oam+114,$3cae
 bra local_brackets
local_seal:
 set oam+114,$3ca8
local_brackets:
 lda clock
 and #16
 bne local_wide
 sprite 60,gateX,gateY,-4,-20,$bc3b
 sprite 61,gateX,gateY,-4,12,$3c3b
 jmp local_label
local_wide:
 sprite 60,gateX,gateY,-4,-23,$bc3b
 sprite 61,gateX,gateY,-4,15,$3c3b
 jmp local_label
local_serpent:
 ldx #0
 ldy #0
local_vertebra:
 lda snakeX,x
 sec
 sbc #8
 sta temp
 lda snakeY,x
 sec
 sbc #9
 xba
 ora temp
 sta oam+448,y
 lda #$3c84
 sta oam+450,y
 iny
 iny
 iny
 iny
 inx
 inx
 cpx #16
 bcc local_vertebra
 set oam+478,$3cae
local_mask:
 lda boss
 asl
 tax
 lda faces,x
 sta tile
 sprite 28,gateX,gateY,-16,-16,0
 sprite 29,gateX,gateY,0,-16,0
 sprite 30,gateX,gateY,-16,0,0
 sprite 31,gateX,gateY,0,0,0
 lda tile
 sta oam+114
 inc
 inc
 sta oam+118
 clc
 adc #30
 sta oam+122
 inc
 inc
 sta oam+126
 lda op
 cmp #14
 bne :+
 lda mirror
 bne :+
 sprite 32,gateX,gateY,-8,-8,$3c88
: lda op
 cmp #15
 beq local_label
 sprite 33,gateX,gateY,-34,-8,$3c80
 sprite 34,gateX,gateY,18,-8,$7c80
local_label:
 jsr thread
 lda caption
 beq local_guide
 lda textid
 jmp local_bottom
local_guide:
 lda arm
 beq :+
 lda op
 beq :+
 cmp #4
 bcs :+
 lda #cap_before
 jmp local_bottom
: lda hot
 beq :+
 lda #cap_skip
 jmp local_bottom
: lda op
 beq local_sun
 lda held
 bne local_goal
 lda #cap_returning
 jmp local_bottom
local_sun:
 lda room
 bne :+
 lda wave
 beq :+
 lda #cap_caught
 bra local_bottom
: lda #cap_sun
 bra local_bottom
local_goal:
 cmp #0
 lda op
 cmp #9
 beq local_reverse
 cmp #14
 beq local_reverse
 cmp #10
 bne local_valid
 lda mirror
 bne local_flip
 bra local_valid
local_reverse:
 lda mirror
 bne local_valid
local_flip:
 lda #cap_moon
 bra local_bottom
local_valid:
 lda road
 beq local_which
 lda gateY
 cmp #206
 bcc local_which
 lda gateplane
 cmp #256
 bcs local_which
 lda #cap_back
 bra local_bottom
local_which:
 lda op
 cmp #15
 bne :+
 lda #cap_coil
 bra local_bottom
: cmp #4
 bcc local_tutor
 cmp #7
 bne local_lookup
local_tutor:
 lda room
 cmp #2
 bne local_lookup
 lda wave
 cmp #4
 bcs local_lookup
 lda #cap_red
 bra local_bottom
local_lookup:
 lda op
 asl
 tax
 lda tips,x
local_bottom:
 ldx #71*4
 ldy #213
 jmp write
tips:.word cap_pull,cap_gold,cap_gold,cap_gold,cap_aim,cap_aim,cap_aim,cap_gold,cap_aim,cap_moonlit,cap_moonlit,cap_join,cap_join,cap_boss,cap_boss,cap_coil
faces:.word $3d00,$3d00,$3d04,$3d08,$3d0c,$3d40,$3d44,$3d48
.endproc
.proc thread
 ; Four dashes connect the sun to the guided target. Slots 40-43 hold the gauge.
 lda pad
 bit #$0f00
 jne @done
 lda held
 jeq @done
 lda arm
 jne @done
 lda op
 cmp #4
 jcc @done
 cmp #7
 jeq @done
 cmp #9
 bcc @draw
 cmp #13
 jcc @done
 cmp #15
 jeq @done
@draw:
 lda gateY
 cmp #202
 bcs @done
 cmp #24
 bcc @done
 lda gateX
 sec
 sbc xx
 times16
 asr 3
 sta gx
 lda gateY
 sec
 sbc yy
 times16
 asr 3
 sta gy
 lda cx
 clc
 adc gx
 sta sx
 lda cy
 clc
 adc gy
 sta sy
 ldx #0
@each:
 lda sx
 clc
 adc gx
 sta sx
 div16
 sec
 sbc #4
 sta temp
 lda sy
 clc
 adc gy
 sta sy
 div16
 sec
 sbc #5
 xba
 ora temp
 sta oam+8,x
 lda #$3c09
 sta oam+10,x
 inx
 inx
 inx
 inx
 cpx #16
 bcc @each
@done:rts
.endproc
.proc boardClear
 ldx #156
 lda #$e800
: sta oam,x
 dex
 dex
 dex
 dex
 bpl :-
 rts
.endproc
.proc logo
 .repeat 8,i
 set oam+112+i*4,$2a40+16*i
 set oam+114+i*4,$3d80+i*2
 .if i<4
 set oam+144+i*4,$3a40+16*i
 set oam+146+i*4,$3da0+i*2
 .else
 set oam+480+(i-4)*4,$3a40+16*i
 set oam+482+(i-4)*4,$3da0+i*2
 .endif
 .endrepeat
 rts
.endproc
.proc front
 jsr boardClear
 jsr logo
 lda age
 asl
 and #510
 tax
 lda sine,x
 asl
 clc
 adc #128
 sta sx
 txa
 clc
 adc #128
 and #510
 tax
 lda sine,x
 asr 1
 clc
 adc #58
 sta sy
 stz oam+540
 set oam+542,$02aa
 sprite 124,sx,sy,-8,-8,$3c00
 line 96,help,4
 lda saved
 beq :+
 line 40,cont,92
 bra :++
: line 40,new,92
: line 65,trail,112
 line 74,atlas,132
 line 87,rush,172
 line 20,arcades,152
 line 51,music,192
 line 2,select,213
 jmp pointer
.endproc
.proc pausedScreen
 jsr boardClear
 line 40,resume,104
 line 65,again,124
 lda quiet
 beq :+
 line 80,off,144
 bra :++
: line 80,on,144
: line 90,home,164
 line 51,settings,184
 line 2,pause,58
 line 14,hint,213
 jmp pointer
.endproc
.proc pointer
 lda choice
 asl
 asl
 sta temp
 asl
 asl
 clc
 adc temp
 clc
 adc #104
 ldx state
 bne :+
 sec
 sbc #12
: xba
 ora #62
 sta oam+252
 set oam+254,$3c3d
 rts
.endproc
.proc chapterScreen
 jsr boardClear
 jsl arcadeMap
 rts
.endproc
.proc listen
 jsr boardClear
 line 2,music,53
 lda choice
 clc
 adc #cap_tune1
 ldx #70*4
 ldy #110
 jsr write
 line 88,listen,213
 rts
.endproc
.proc liftOff
 jsr boardClear
 jsl endingDraw
 line 70,end,213
 rts
.endproc
.proc number
 ; Four decimal positions with leading zeros.
 sty temp
 ldy #0
local_digit:
 stz len
local_less:
 cmp units,y
 bcc local_emit
 sec
 sbc units,y
 inc len
 bra local_less
local_emit:
 pha
 lda temp
 sta oam,x
 clc
 adc #8
 sta temp
 lda len
 clc
 adc #$3c50
 sta oam+2,x
 inx
 inx
 inx
 inx
 pla
 iny
 iny
 cpy #8
 bcc local_digit
 rts
units:.word 1000,100,10,1
.endproc
.proc credits
 jsr boardClear
 stz oam+512
 stz oam+518
 lda medal
 cmp #63
 bne :+
 line 0,trueEnd,19
 bra :++
: line 0,complete,19
: jsl endingDraw
 lda record
 beq :+
 line 102,best,106
 lda record
 ldx #28*4
 ldy #$7470
 jsr number
:
 line 40,time,141
 line 46,lost,141
 line 51,found,141
 ; The three statistics share a baseline, clear of the central orbit.
 .repeat 4,i
 set oam+160+4*i,$8d1c+8*i
 .endrepeat
 .repeat 7,i
 set oam+204+4*i,$8db8+8*i
 .endrepeat
 line 62,credit,187
 line 86,finish,213
 lda seconds
 ldx #24*4
 ldy #$991c
 jsr number
 lda falls
 ldx #20*4
 ldy #$9970
 jsr number
 lda found
 ldx #58*4
 ldy #$99c4
 jmp number
.endproc
