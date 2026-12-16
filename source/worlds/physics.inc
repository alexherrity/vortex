.proc takeSun
 lda free
 beq local_play
 inc dives
 set sound,7
 set shock,48
 lda stream
 bne :+
 jsr nextskin
: jmp throwBack
local_play:
 lda finish
 bne local_out
 lda arm
 bne local_carry
 lda op
 bne local_carry
 jsr complete
 lda wave
 inc
 cmp waveCount
 bcs local_keep
 asl
 clc
 adc anchor
 tax
 lda f:$6c8010,x
 jeq throwBack
local_keep:
 set held,1
 stz objVX
 stz objVY
 rts
local_carry:
 set held,1
 set sound,4
 set shock,16
 stz flight
 stz objVX
 stz objVY
local_out:rts
.endproc

.proc throwBack
 lda objVX
 sta temp
 lda objVY
 neg
 asr 2
 clc
 adc cvx
 sta hold
 lda cx
 cmp #128*16
 lda #76
 bcc :+
 neg
: clc
 adc hold
 sta objVX
 lda temp
 asr 2
 clc
 adc cvy
 sta hold
 lda cy
 cmp #112*16
 lda #51
 bcc :+
 neg
: clc
 adc hold
 sta objVY
 stz held
 set shock,40
 rts
.endproc

; A loose shot has a clear flight path for the first part of its arc.
; With no direction held the echo of the nearest chime supplies aim.
.proc release
 lda banks
 sta lastBanks
 lda charge
 cmp #13
 jcc local_weak
 set spring,13
 set velocity,0
 inc rewind
 set ripe,41
 lda shotlife
 beq local_weak
 lda shotX
 sec
 sbc cx
 magnitude
 cmp #73*16
 bcs local_weak
 lda shotY
 sec
 sbc cy
 magnitude
 cmp #73*16
 bcs local_weak
 set friendly,1
 inc reflects
 lda gateX
 times16
 sec
 sbc shotX
 asr 4
 sta shotvx
 lda gateY
 times16
 sec
 sbc shotY
 asr 4
 sta shotvy
 set shotlife,45
 set sound,6
local_weak:
 lda held
 beq local_out
 stz held
 inc fired
 set sound,5
 stz launch
 set flight,44
 set shock,14
 lda pad
 and #$0f00
 beq local_seek
 xba
 asl
 tax
 lda dirx,x
 sta objVX
 lda diry,x
 sta objVY
local_out:rts
local_seek:
 set launch,13
 lda waveRush
 beq :+
 set launch,26
:
 lda gateX
 times16
 sec
 sbc cx
 asr 4
 sta objVX
 lda gateY
 times16
 sec
 sbc cy
 asr 4
 sta objVY
 lda objVX
 magnitude
 cmp #56
 bcs local_out
 lda objVY
 magnitude
 cmp #56
 bcs local_out
 asl objVX
 asl objVY
 rts
dirx:.word 0,119,65417,0,0,85,65451,0,0,85,65451,0,0,0,0,0
diry:.word 0,0,0,0,119,85,85,0,65417,65451,65451,0,0,0,0,0
.endproc
.proc ballistic
 .macro bounce coord,vel,lim
 .local hit,done
 lda coord
 clc
 adc vel
 cmp #8*16
 bpl :+
 lda #8*16
 bra hit
: cmp #(lim-8)*16
 bcc done
 lda #(lim-8)*16
hit:
 sta coord
 lda vel
 neg
 sta vel
 inc banks
 lda coord
done:
 sta coord
 .endmacro
 lda launch
 beq local_straight
 dec launch
 lda gateY
 cmp #219
 bcs local_straight
 .macro homeAim coord,target,vel
 lda target
 times16
 sec
 sbc coord
 asr 3
 cmp #156
 bmi :+
 lda #156
: cmp #$ff64
 bpl :+
 lda #$ff64
: sta vel
 .endmacro
 homeAim objX,gateX,objVX
 homeAim objY,gateY,objVY
local_straight:
 bounce objX,objVX,256
 bounce objY,objVY,224
 dec flight
 lda pressure
 beq local_out
 lda flight
 cmp #26
 bcs local_out
 stz flight
 lda objVX
 asr 2
 sta objVX
 lda objVY
 asr 2
 sta objVY
local_out:rts
.endproc

.proc roadView
 ; The 4096-byte page holds A, H, V, inverse rows and three lanes.
 ; A second A field on the same page reads the reverse face.
 lda ground
 sta bank
 ldy tickBank
 lda deep
 ldx mirror
 beq :+
 clc
 adc #3584
: sta tm+1,y
 clc
 adc #224
 sta tm+4,y
 lda #240
 sta tm+32,y
 sta tm+35,y
 sta tm+40,y
 sta tm+43,y
 lda #0
 sta tm+38,y
 sta tm+46,y
 lda tickBank
 clc
 adc #streamH
 sta tm+33,y
 clc
 adc #224
 sta tm+36,y
 lda tickBank
 clc
 adc #streamV
 sta tm+41,y
 tax
 clc
 adc #224
 sta tm+44,y
 lda holdY
 neg
 clc
 adc #128
 and #255
 asl
 sta gx
 lda ground
 sta ptr+2
 lda deep
 clc
 adc #1024
 sta ptr
 ldy #0
local_write:
 .repeat 8
 lda [ptr],y
 sec
 sbc scroll
 sta $00,x
 inx
 inx
 iny
 iny
 .endrepeat
 cpy #448
 jcc local_write
 lda deep
 clc
 adc #512
 sta ptr
 lda tickBank
 clc
 adc #streamH
 sta tile
 lda gx
 clc
 adc holdX
 tax
 ldy #0
local_warp:
 .repeat 8
 lda [ptr],y
 sec
 sbc f:$0b8000,x
 sta (tile),y
 iny
 iny
 inx
 inx
 .endrepeat
 cpy #448
 jcc local_warp
 rts
.endproc
