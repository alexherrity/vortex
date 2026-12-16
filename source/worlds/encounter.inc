.macro near ax,ay,bx0,by0,rad,fail
 lda ax
 sec
 sbc bx0
 clc
 adc #rad
 cmp #2*rad+1
 jcs fail
 lda ay
 sec
 sbc by0
 clc
 adc #rad
 cmp #2*rad+1
 jcs fail
.endmacro

.proc coils
 ; Sample the body at equal path intervals. Holding compresses
 ; the loop until head and tail can meet. Motion of the eye sets radius.
 lda charge
 lsr
 clc
 adc #13
 sta swing
 lda clock
 asl
 sta socket
 ldx #0
local_body:
 lda socket
 and #255
 asl
 tay
 lda sine,y
 asl
 clc
 adc #128
 sta snakeX,x
 lda socket
 clc
 adc #64
 and #255
 asl
 tay
 lda sine,y
 asl
 clc
 adc #112
 sta snakeY,x
 lda socket
 sec
 sbc swing
 sta socket
 inx
 inx
 cpx #16
 bcc local_body
 lda snakeX
 sta gateX
 lda snakeY
 sta gateY
 lda snakeX+14
 sta hazX
 lda snakeY+14
 sta hazY
 rts
.endproc
.proc threats
 lda cx
 div16
 sta aimX
 lda cy
 div16
 sta aimY
 lda flags
 bit #2
 jeq local_shoot
 lda foey
 bne local_follow
 set foex,38*16
 set foey,174*16
local_follow:
 lda ripe
 beq local_hunt
 lda foex
 sec
 sbc cx
 asr 4
 clc
 adc foex
 cmp #13*16
 bpl :+
 lda #13*16
: cmp #242*16
 bcc :+
 lda #242*16
: sta foex
 lda foey
 sec
 sbc cy
 asr 4
 clc
 adc foey
 cmp #28*16
 bpl :+
 lda #28*16
: cmp #196*16
 bcc :+
 lda #196*16
: sta foey
 bra local_shoot
local_hunt:
 .macro stalk coord,target
 .local subtract,done
 lda coord
 cmp target
 bcs subtract
 clc
 adc #12
 sta coord
 bra done
subtract:
 sec
 sbc #12
 sta coord
done:
 .endmacro
 stalk foex,cx
 stalk foey,cy
local_shoot:
 lda flags
 bit #4
 jeq local_out
 lda shotlife
 jne local_move
 inc fire
 lda fire
 ldx boss
 beq :+
 clc
 adc #25
: cmp #102
 jcc local_out
 stz fire
 stz friendly
 set shotlife,106
 set sound,11
 lda op
 cmp #13
 bcc local_launcher
 lda boss
 cmp #4
 bne local_centre
 lda hazX
 times16
 sta shotX
 bra local_height
local_centre:
 lda gateX
 times16
 sta shotX
local_height:
 lda gateY
 times16
 sta shotY
 bra local_aim
local_launcher:
 lda clock
 bit #128
 beq :+
 lda flags
 bit #32
 beq :+
 set shotX,232*16
 bra :++
: set shotX,24*16
: set shotY,30*16
local_aim:
 lda cx
 sec
 sbc shotX
 asr 6
 sta shotvx
 lda cy
 sec
 sbc shotY
 asr 6
 sta shotvy
local_out:rts
local_move:
 dec shotlife
 lda friendly
 bne @straight
 lda boss
 cmp #3
 bne @straight
 ; Bubbles follow the tide in the Leviathan's stomach.
 lda shotY
 clc
 adc rise
 sta shotY
@straight:
 lda shotX
 clc
 adc shotvx
 sta shotX
 cmp #248*16
 bcs local_kill
 lda shotY
 clc
 adc shotvy
 sta shotY
 cmp #214*16
 bcc local_out
local_kill:
 stz shotlife
 rts
.endproc

.proc harm
 lda grace
 ora finish
 bne local_out
 jsl arcLoss
 set grace,130
 lda variant
 cmp #1
 bne :+
 set grace,166
:
 set hurt,33
 set ripe,32
 set sound,12
 say damage,55
 lda variant
 bne :+
 lda level
 beq :+
 set grace,252
 lda life
 cmp #1
 beq local_out
: dec life
 bne local_out
 set finish,62
 inc falls
 say retry,63
 set sound,13
local_out:rts
.endproc
.proc encounter
 lda free
 ora finish
 jne local_out
 lda state
 cmp #1
 jne local_out
 lda objX
 div16
 sta bx
 lda objY
 div16
 sta by
 lda road
 jeq local_bullets
 lda reward
 jne local_bullets
 lda flight
 beq local_walk
 near bx,by,gemX,gemY,17,local_walk
 lda boss
 bne local_collect
 lda wave
 clc
 adc #3
 cmp waveCount
 bcs local_collect
 set hot,1
 bra local_collect
local_walk:
 near aimX,aimY,gemX,gemY,15,local_bullets
local_collect:
 lda gemY
 cmp #21
 bcc local_bullets
 inc found
 ldx gem
 lda starbits,x
 ora gemset
 sta starbits,x
 set reward,1
 set life,3
 set sound,9
 say gem,60
 lda hot
 beq local_bullets
 say skip,50
 jsr complete
local_bullets:
 lda shotlife
 jeq local_hound
 lda shotX
 div16
 sta sx
 lda shotY
 div16
 sta sy
 lda seam
 beq local_normal
 lda road
 beq local_normal
 near sx,sy,stoneX,stoneY,20,local_normal
 lda gateY
 cmp #205
 bcs local_normal
 stz shotlife
 inc through
 say close,52
 jmp local_hit
local_normal:
 lda friendly
 beq local_bad
 near sx,sy,gateX,gateY,26,local_hound
 stz shotlife
 set arcEvent,12
 inc pulsehits
 say block,48
 jmp local_hit
local_bad:
 near aimX,aimY,sx,sy,9,local_hound
 stz shotlife
 jsr harm
local_hound:
 lda flags
 bit #2
 jeq local_spikes
 lda foex
 div16
 sta enemyX
 lda foey
 div16
 sta enemyY
 lda seam
 beq local_check
 lda road
 beq local_check
 near enemyX,enemyY,stoneX,stoneY,20,local_check
 lda gateY
 cmp #205
 bcs local_check
 stz foey
 inc through
 say close,52
 jmp local_hit
local_check:
 lda ripe
 beq local_danger
 near enemyX,enemyY,gateX,gateY,21,local_spikes
 set arcEvent,10
 inc shortcuts
 say shot,50
 stz foey
 jmp local_hit
local_danger:
 lda flight
 beq local_claw
 near enemyX,enemyY,bx,by,18,local_claw
 set ripe,55
 set sound,6
 bra local_spikes
local_claw:
 near aimX,aimY,enemyX,enemyY,11,local_spikes
 jsr harm
local_spikes:
 lda flags
 bit #1
 jeq local_target
 lda op
 jeq local_target
 cmp #15
 jeq local_target
 lda cold
 jne local_target
 lda flight
 beq local_spike
 near bx,by,hazX,hazY,16,local_spike
 set cold,108
 set sound,8
 inc blocks
 bra local_target
local_spike:
 near aimX,aimY,hazX,hazY,10,local_more
 jsr harm
local_more:
 lda flags
 bit #128
 beq local_target
 lda road
 beq local_target
 near aimX,aimY,arcX,arcY,11,local_target
 jsr harm
local_target:
 lda op
 jeq local_out
 cmp #15
 bne local_object
 near gateX,gateY,hazX,hazY,12,local_out
 near aimX,aimY,gateX,gateY,44,local_out
 lda pressure
 jeq local_out
 say crash,40
 jmp complete
local_object:
 lda held
 ora flight
 jeq local_out
 lda arcTwin
 beq :+
 lda op
 cmp #4
 bcs :+
 near lookX,lookY,gateX,gateY,16,local_direct
 set arcEvent,8
 say mirrorWin,22
 jmp local_hit
local_direct:
: near bx,by,gateX,gateY,19,local_out
 lda op
 cmp #4
 bcc local_hit
 cmp #7
 beq local_hit
 cmp #9
 bcc local_range
 cmp #13
 bcc local_hit
local_range:
 lda flight
 beq local_out
 inc pulsehits
 lda objVX
 neg
 sta objVX
 lda objVY
 neg
 sta objVY
 set flight,16
local_hit:
 lda op
 beq local_out
 cmp #15
 beq local_out
 cmp #9
 beq local_reverse
 cmp #14
 beq local_reverse
 cmp #10
 beq local_front
 jmp complete
local_reverse:
 lda mirror
 bne local_live
 rts
local_front:
 lda mirror
 bne local_out
local_live:
 jmp complete
local_out:rts
.endproc
