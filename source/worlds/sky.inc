; The World Loom. New code executes from LoROM bank $ed with DB=0.
.a16
.i16
.proc checkOrbit
 lda room
 xba
 asl
 sta skyEntry
 lda room
 cmp #59
 bne :+
 lda orbitIndex
 cmp #12
 bra :++
: lda orbitIndex
 cmp #8
:
 jcs loc_leave
 .repeat 6
 asl
 .endrepeat
 clc
 adc skyEntry
 sta skyEntry
 tax
 lda variant
 cmp #2
 beq loc_enter
 lda f:$6f8000,x
 beq loc_leave
 cmp wave
 beq loc_enter
 bcc loc_enter
loc_leave:
 lda planet
 beq :+
 stz planet
 stz rebuild
 stz echoAge
 stz atlasLoad
 set stream,8
 stz shotlife
 stz friendly
 set grace,113
 stz shock
 stz launch
 stz caption
 stz ripe
 stz blink
: rtl
loc_enter:
 stz rebuild
 lda room
 cmp #59
 bne :+
 lda orbitIndex
 cmp #7
 bcc :+
 sec
 sbc #6
 sta rebuild
:  lda f:$6f8002,x
 sta skyFamily
 lda f:$6f8004,x
 sta northSkin
 lda f:$6f8006,x
 sta southSkin
 lda f:$6f8008,x
 sta warden
 lda f:$6f800a,x
 asl
 sta sites
 sta siteLeft
 lda f:$6f800c,x
 sta fork
 lda f:$6f800e,x
 sta skyGuard
 ; The high path quiets the defence by pairing equal hemispheres.
 ; The low path inverts the lower material and moves the fight underground.
 lda rebuild
 bne loc_base
 lda variant
 cmp #3
 beq loc_low
 lda routeChoice
 beq loc_base
 cmp #1
 bne loc_low
 lda northSkin
 sta southSkin
 bra loc_base
loc_low:
 lda f:$6f8006,x
 eor #1
 sta northSkin
 lda skyFamily
 inc
 cmp #6
 bcc :+
 lda #0
: sta skyFamily
loc_base:
 stz skyLens
 stz now
 ldy #0
loc_site:
 lda f:$6f8010,x
 sta kind,y
 pha
 lda #0
 sta siteAge,y
 pla
 cmp #10
 bne :+
 tya
 inc
 sta skyLens
:
 lda f:$6f8012,x
 sta lat,y
 lda f:$6f8014,x
 sta lon,y
 iny
 iny
 txa
 clc
 adc #8
 tax
 cpy sites
 bcc loc_site
 lda planet
 bne loc_join
 stz north
 stz south
 stz spindle
 stz skyChain
 stz echoAge
 stz skyHide
 stz skyHeart
 stz skyReturn
 stz unroll
 stz flight
 stz caption
 stz hurt
 stz shock
 stz objVX
 stz objVY
 set held,1
 set grace,150
loc_join:
 set planet,1
 set road,1
 set op,16
 stz stream
 set atlasLoad,4
 stz shotlife
 stz friendly
 stz ripe
 stz skyAge
 stz skyTimer
 stz skyA
 stz skyV
 stz skyFX
 stz glow
 stz skyB
 stz skyM
 stz skyN
 stz skyO
 inc skyZones
 lda skyGuard
 ora rebuild
 beq :+
 lda wave
 sta stepSave
 lda orbitIndex
 sta orbitSave
 lda routeChoice
 sta routeSave
 jsl storeSettings
: nop
 lda rebuild
 beq loc_speech
 clc
 adc #cap_rebuild0-1
 sta textid
 set caption,74
 lda northSkin
 sta stage
 bra loc_launch
loc_speech:
 lda boss
 beq loc_launch
 lda orbitIndex
 bne loc_launch
 lda boss
 clc
 adc #cap_tell1-1
 sta textid
 set caption,60
loc_launch:
 set sound,9
 rtl
.endproc

.proc surfaceTransfer
 ; Four 2 KiB chunks, two independently chosen textures. Upload the
 ; hemisphere under construction but keep displaying the other one.
 lda #4
 sec
 sbc atlasLoad
 xba
 asl
 asl
 asl
 sta $2116
 and #$0800
 ora #$8000
 sta temp
 lda atlasLoad
 cmp #3
 bcc loc_bottom
 lda northSkin
 bra loc_page
loc_bottom:
 lda temp
 ora #$1000
 sta temp
 lda southSkin
loc_page:
 pha
 lsr
 lsr
 clc
 adc #116
 sta $4304
 pla
 and #3
 xba
 .repeat 5
 asl
 .endrepeat
 ora temp
 sta $4302
 set $4300,$1900
 set $4305,2048
 byteA
 set $420b,1
 wordA
 dec atlasLoad
 rtl
.endproc

.proc surfaceView
 ; HDMA channels 1,2,4,6 read the same contiguous ROM sheet. 3 changes
 ; pivot at the equator. H follows the two pivots out of double-buffered RAM.
 lda pageBank
 sta bank
 lda pageLo
 sta ptr
 ldy tickBank
 .macro table at,skip
 lda #240
 sta tm+at,y
 sta tm+at+3,y
 lda #0
 sta tm+at+6,y
 lda pageLo
 clc
 adc #skip
 sta tm+at+1,y
 clc
 adc afterPlane
 sec
 sbc pageLo
 clc
 adc #224
 sta tm+at+4,y
 .endmacro
 table 0,0
 table 8,1344
 table 40,896
 table 24,1920
 lda #112
 sta tm+16,y
 sta tm+19,y
 lda north
 clc
 adc #320
 sta tm+17,y
 lda south
 clc
 adc #320
 sta tm+20,y
 lda #0
 sta tm+22,y
 lda #240
 sta tm+32,y
 sta tm+35,y
 lda #0
 sta tm+38,y
 lda tickBank
 clc
 adc #streamH
 sta tm+33,y
 tax
 clc
 adc #224
 sta tm+36,y
 ; H = pivot minus local axis in screen coordinates.
 lda pageLo
 clc
 adc #448
 sta ptr
 ldy #0
 .macro side phase0,limit
 .local more
 lda phase0
 sta hold
more:
 .repeat 8
 lda [ptr],y
 clc
 adc hold
 sta $00,x
 iny
 iny
 inx
 inx
 .endrepeat
 cpy #limit
 jcc more
 .endmacro
 side north,224
 lda afterPlane
 clc
 adc #448
 sta ptr
 side south,448
 rtl
.endproc

.proc orbitTick
 lda finish
 jne loc_out
 lda skyTimer
 beq loc_play
 dec skyTimer
 bne loc_out
 lda variant
 cmp #2
 bne :+
 jsl nextEndless
 rtl
: inc orbitIndex
 jsl nextSegment
 lda planet
 beq loc_out
 bra loc_play
loc_out:rtl
loc_play:
 inc skyAge
 decnz glow
 decnz skyFX
 decnz skyB
 decnz skyM
 decnz skyN
 decnz skyO
 lda edge
 bit #$8000
 beq loc_spin
 lda chapter
 cmp #2
 bcc loc_spin
 lda mirror
 eor #1
 sta mirror
 inc swaps
 set sound,6
 lda north
 pha
 lda south
 sta north
 pla
 sta south
 lda objVX
 neg
 sta objVX
 lda shotvx
 neg
 sta shotvx
 lda #4096
 sec
 sbc shotX
 sta shotX
 set ripple,18
loc_spin:
 decnz ripple
 ; With no input, the hemispheres drift. The nearer one can be turned
 ; four times faster, without shifting a marker on the opposite face.
 lda skyAge
 and #7
 bne loc_manual
 lda mirror
 beq :+
 dec north
 inc south
 bra loc_manual
: inc north
 dec south
loc_manual:
 lda pad
 bit #$30
 beq loc_shrink
 lda skyAge
 and #1
 bne loc_shrink
 lda pad
 bit #$10
 beq loc_west
 lda #1
 bra loc_turn
loc_west:
 lda #$ffff
loc_turn:
 ldx cy
 cpx #112*16
 bcs loc_south
 clc
 adc north
 sta north
 bra loc_shrink
loc_south:
 clc
 adc south
 sta south
loc_shrink:
 jsl arcSpin
 lda north
 and #63
 sta north
 lda south
 and #63
 sta south
 ; Charge winds the surface, release relaxes it. Keep eight poses of
 ; range for a live travelling wave under sustained pressure.
 lda charge
 lsr
 sta hold
 lda rebuild
 beq :+
 lda #23
 sec
 sbc hold
 sta hold
: lda skyAge
 asl
 asl
 and #510
 tax
 lda sine,x
 asr 3
 clc
 adc #4
 clc
 adc hold
 sta spindle
 lda chapter
 bne :+
 ; Pull both horizon edges inward when the temple is closing.
 lda tower
 lsr
 lsr
 lsr
 lsr
 clc
 adc spindle
 cmp #32
 bcc loc_fold
 lda #31
loc_fold:
 sta spindle
: lda skyFamily
 xba
 lsr
 lsr
 lsr
 ora spindle
 tax
 txa
 asl
 tax
 lda polarBank,x
 sta pageBank
 lda polarOffset,x
 sta pageLo
 sta afterPlane
 jsr timeFold
 ; Protect the current force table while projecting all the passengers.
 lda ptr
 pha
 lda bank
 pha
 lda pageLo
 clc
 adc #1792
 sta ptr
 lda pageBank
 sta bank
 set nearest,$7fff
 ldx #0
loc_locate:
 lda lat,x
 ldy mirror
 beq :+
 eor #8
: asl
 asl
 asl
 tay
 cpy #64
 bcc :+
 lda afterPlane
 bra :++
: lda pageLo
: clc
 adc #1792
 sta ptr
 lda [ptr],y
 sta py,x
 iny
 iny
 lda [ptr],y
 sta skyC
 iny
 iny
 lda [ptr],y
 sta skyD
 iny
 iny
 lda [ptr],y
 sta ringGap
 cpy #64
 bcs :+
 lda north
 bra loc_roll
: lda south
loc_roll:
 sta hold
 lda lon,x
 sec
 sbc hold
 clc
 adc #32
 and #63
 sec
 sbc #32
 sta skyE
 magnitude
 byteA
 sta $4202
 lda skyD
 sta $4203
 wordA
 lda skyE
 pha
 pla
 lda $4216
 .repeat 5
 lsr
 .endrepeat
 clc
 adc ringGap
 ldy skyE
 bpl :+
 neg
: clc
 adc skyC
 sta px,x
 lda kind,x
 beq loc_next
 ; Closest point to the ring is the current guided release target.
 lda px,x
 times16
 sec
 sbc cx
 magnitude
 sta hold
 lda py,x
 times16
 sec
 sbc cy
 magnitude
 clc
 adc hold
 cmp nearest
 bcs loc_next
 sta nearest
 stx focus
 lda px,x
 sta gateX
 lda py,x
 sta gateY
loc_next:
 inx
 inx
 cpx sites
 jcc loc_locate
 pla
 sta bank
 pla
 sta ptr
 lda burst
 beq :+
 jsl dropSun
: jsr patrol
 rtl
.endproc

; Ordnance is simulated continuously through the seam. On parry, its
; owner changes and the bolt homes on the closest live return socket.
.proc patrol
 lda warden
 bne :+
 rts
: lda shotlife
 jeq loc_new
 dec shotlife
 lda friendly
 beq loc_foe
 ldx skyA
 lda kind,x
 cmp #8
 beq loc_track
 ldx focus
loc_track:
 lda px,x
 times16
 sec
 sbc shotX
 asr 3
 sta shotvx
 lda py,x
 times16
 sec
 sbc shotY
 asr 3
 sta shotvy
 jmp loc_move
loc_foe:
 lda warden
 cmp #5
 bne loc_check
 lda shotlife
 cmp #64
 bcc loc_check
 ; Warden's attack revolves until it unwinds on the tangent.
 asl
 asl
 and #510
 tax
 lda sine,x
 .repeat 5
 asl
 .endrepeat
 clc
 adc #2048
 sta shotX
 txa
 clc
 adc #128
 and #510
 tax
 lda sine,x
 .repeat 5
 asl
 .endrepeat
 clc
 adc #1792
 sta shotY
 lda shotlife
 cmp #64
 jne loc_end
 jmp loc_aim
loc_check:
 lda warden
 cmp #3
 bne loc_contest
 lda shotlife
 cmp #92
 bcc loc_contest
 ; The parasite rides its victim's sampled latitude until it breaks free.
 lda gateX
 times16
 sta shotX
 lda gateY
 times16
 sta shotY
 lda shotlife
 cmp #92
 jne loc_end
 jmp loc_aim
loc_contest:
 lda warden
 cmp #6
 bne loc_move
 lda shotlife
 cmp #93
 bne :+
 say warning,24
: lda shotlife
 cmp #65
 bne loc_move
 lda echoAge
 beq loc_playTurn
 lda south
 eor #32
 sta south
 set friendly,1
 bra loc_note
loc_playTurn:
 lda north
 eor #32
 sta north
loc_note:
 set skyB,26
 set sound,11
loc_move:
 lda warden
 cmp #2
 bne loc_fly
 lda friendly
 bne loc_fly
 ; The Harvester winds the drive across the equator. A held field
 ; pushes it back. The released front accelerates toward the ring.
 lda shotlife
 cmp #78
 bne loc_fly
 lda charge
 cmp #21
 bcc loc_lash
 lda shotvy
 neg
 sta shotvy
 lda shotvx
 neg
 sta shotvx
 set friendly,1
 inc reflects
 bra loc_fly
loc_lash:
 asl shotvy
loc_fly:
 lda shotX
 clc
 adc shotvx
 and #4095
 sta shotX
 lda shotY
 clc
 adc shotvy
 cmp #216*16
 bcc :+
 stz shotlife
: sta shotY
 rts
loc_new:
 lda skyAge
 cmp #42
 jcc loc_end
 lda skyAge
 and #15
 jne loc_end
 stz friendly
 set shotlife,114
 set sound,11
 set shotX,128*16
 set shotY,28*16
 lda mirror
 beq :+
 set shotY,190*16
: lda warden
 cmp #3
 beq loc_burrow
 cmp #4
 bne loc_aim
 lda gateX
 times16
 sta shotX
 lda gateY
 times16
 sta shotY
loc_burrow:
 lda gateY
 times16
 sta shotY
loc_aim:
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
loc_end:rts
.endproc

.proc orbitHits
 lda finish
 ora skyTimer
 jne loc_done
 lda cx
 div16
 sta aimX
 lda cy
 div16
 sta aimY
 lda objX
 div16
 sta bx
 lda objY
 div16
 sta by
 lda shotlife
 jeq loc_run
 lda shotX
 div16
 sta sx
 lda shotY
 div16
 sta sy
 lda friendly
 bne loc_run
 lda pressure
 bne loc_ouch
 lda charge
 cmp #5
 bcc loc_ouch
 ; A sustained outward shock can catch a bolt that arrived just late.
 near sx,sy,aimX,aimY,63,loc_ouch
 set friendly,1
 inc reflects
 set shotlife,62
 set sound,6
 bra loc_run
loc_ouch:
 near sx,sy,aimX,aimY,10,loc_run
 stz shotlife
 jsl pain
loc_run:
 lda skyAge
 cmp #12
 jcc loc_done
 stz skyH
 stz skyI
 ldx #0
loc_each:
 stx site
 lda kind,x
 jeq loc_skip
 cmp #8
 bne :+
 stx skyA
: lda px,x
 sta skyF
 lda py,x
 sta skyG
 lda kind,x
 cmp #10
 beq loc_echo
 lda friendly
 beq loc_body
 lda shotlife
 beq loc_body
 near sx,sy,skyF,skyG,17,loc_body
 lda kind,x
 cmp #9
 bne loc_redirect
 lda siteLeft
 cmp #2
 bne loc_body
loc_redirect:
 stz shotlife
 stz friendly
 set arcEvent,12
 inc skyReturn
 inc pulsehits
 say block,31
 jmp loc_break
loc_body:
 lda kind,x
 cmp #8
 jeq loc_sun
loc_echo:
 lda arcTwin
 beq @noTwin
 lda kind,x
 cmp #1
 beq @twin
 cmp #5
 beq @twin
 cmp #6
 bne @noTwin
@twin:
 near lookX,lookY,skyF,skyG,15,@noTwin
 set arcEvent,8
 say mirrorWin,24
 jmp loc_break
@noTwin:
 lda echoAge
 beq loc_sun
 near echoX,echoY,skyF,skyG,24,loc_sun
 lda kind,x
 cmp #9
 beq loc_sun
 inc echoHits
 lda echoAward
 beq :+
 set arcEvent,25
 say doubleWin,25
 bra @award
: set arcEvent,12
@award:
 inc echoAward
 set skyN,24
 jmp loc_break
loc_sun:
 lda kind,x
 cmp #10
 jeq loc_skip
 cmp #4
 bne loc_carry
 lda pressure
 jne loc_skip
 near aimX,aimY,skyF,skyG,29,loc_skip
 jmp loc_break
loc_carry:
 lda held
 ora flight
 jeq loc_skip
 near bx,by,skyF,skyG,16,loc_skip
 lda kind,x
 cmp #1
 jeq loc_break
 cmp #2
 beq loc_shot
 cmp #3
 beq loc_crush
 cmp #5
 beq loc_moon
 cmp #6
 beq loc_day
 cmp #7
 beq loc_portal
 cmp #8
 jeq loc_skip
 lda siteLeft
 cmp #2
 jne loc_skip
 lda room
 cmp #59
 bne loc_shot
 lda skyReturn
 ora rebuild
 jeq loc_skip
loc_shot:
 lda flight
 jeq loc_skip
 bra loc_break
loc_crush:
 lda charge
 cmp #38
 jcc loc_skip
 bra loc_break
loc_moon:
 lda mirror
 jeq loc_skip
 bra loc_break
loc_day:
 lda mirror
 jne loc_skip
 bra loc_break
loc_portal:
 ; A paired passage emits its passenger and any armed rebound on the
 ; other hemisphere. The jump preserves their incoming velocity.
 ldy #0
loc_find:
 cpy site
 beq loc_test
 lda kind,y
 cmp #7
 beq loc_jump
loc_test:
 iny
 iny
 cpy sites
 bcc loc_find
 bra loc_break
loc_jump:
 lda px,y
 times16
 sta objX
 sta cx
 lda py,y
 times16
 sta objY
 sta cy
 lda friendly
 beq :+
 lda cx
 sta shotX
 lda cy
 sta shotY
: set skyM,18
 inc warpHits
 inc through
 say skytele,26
loc_break:
 jsr lightSite
loc_skip:
 ldx site
 inx
 inx
 cpx sites
 jcc loc_each
loc_done:
 rtl
.endproc
.proc lightSite
 jsl sitePoints
 inc skyTotal
 lda fork
 beq loc_single
 stz fork
 lda py,x
 cmp #112
 bcs loc_deep
 set routeChoice,1
 say skylit,48
 bra loc_single
loc_deep:
 set routeChoice,2
 inc skyBreaks
 inc deepCount
 say skydeep,48
loc_single:
 lda kind,x
 cmp #10
 bne :+
 stz skyLens
 inc dreams
: lda kind,x
 cmp #9
 bne :+
 inc skyHeart
: stz kind,x
 lda #14
 sta siteAge,x
 dec siteLeft
 dec siteLeft
 set grace,56
 set glow,18
 set sound,7
 lda skyFX
 beq loc_first
 inc skyChain
 bra loc_streak
loc_first:
 set skyChain,1
loc_streak:
 set skyFX,76
 lda skyChain
 cmp bestChain
 bcc :+
 sta bestChain
: lda variant
 cmp #2
 bcs loc_wait
 lda skyChain
 cmp #3
 bcc loc_wait
 lda life
 cmp #3
 bcs :+
 inc life
: set sound,9
 say skychain,22
loc_wait:
 lda siteLeft
 bne loc_active
 set skyTimer,36
 lda rebuild
 beq :+
 set skyTimer,65
 inc restored
: nop
 set sound,10
 set shock,36
 stz shotlife
 lda variant
 cmp #1
 beq :+
 cmp #2
 beq :+
 set life,3
: stz friendly
 lda rebuild
 beq :+
 say restored,64
 rts
: say skybreak,36
 rts
loc_active:
 ; After a shot, redirect it to the closest remaining node. Crossing
 ; another beacon while it is in flight is a real collision.
 lda flight
 beq loc_end
 set launch,14
 set flight,45
 ldy #0
loc_target:
 lda kind,y
 beq loc_next
 lda px,y
 sta gateX
 lda py,y
 sta gateY
 rts
loc_next:
 iny
 iny
 cpy sites
 bcc loc_target
loc_end:rts
.endproc


.proc skyPaint
 ; Six selectable living cities. Icons remain the same size even when
 ; their host material is folded down to a handful of scanlines.
 ldx #0
 ldy #0
loc_next:
 jsr drawNode
 pha
 lda py,x
 sec
 sbc #9
 xba
 sta hold
 lda px,x
 sec
 sbc #8
 ora hold
 sta oam+112,y
 pla
 sta oam+114,y
loc_skip:
 iny
 iny
 iny
 iny
 inx
 inx
 cpx sites
 bcc loc_next
 lda shotlife
 beq loc_noshot
 lda shotX
 div16
 sta sx
 lda shotY
 div16
 sta sy
 sprite 34,sx,sy,-8,-8,$3c86
 lda friendly
 beq loc_noshot
 set oam+138,$3cac
loc_noshot:
 lda boss
 jeq loc_calm
 lda rebuild
 bne loc_calm
 lda sites
 dec
 dec
 tax
 lda kind,x
 cmp #9
 bne loc_calm
 lda px,x
 sta sx
 lda py,x
 sta sy
 ; Armoured crown retracts when the remaining defences fall.
 lda siteLeft
 cmp #2
 beq loc_calm
 sprite 38,sx,sy,-21,-8,$3c80
 sprite 39,sx,sy,5,-8,$7c80
loc_calm:
 lda skyLens
 beq loc_past
 dec
 tax
 lda #224
 sec
 sbc py,x
 sta sy
 lda px,x
 sta sx
 sprite 37,sx,sy,-8,-8,$3c8a
 sprite 63,sx,sy,-4,-4,$3c18
loc_past:
 lda echoAge
 beq loc_lone
 sprite 36,echoX,echoY,-8,-8,$3cce
 sprite 62,echoX,echoY,-4,-17,$3c18
loc_lone:
 lda siteLeft
 jeq loc_text
 lda skyLens
 jne loc_text
 sprite 60,gateX,gateY,-4,-19,$bc3b
 sprite 61,gateX,gateY,-4,11,$3c3b
 lda skyM
 beq :+
 sprite 35,aimX,aimY,-8,-8,$3cae
: lda held
 beq loc_text
 ldx focus
 lda kind,x
 cmp #2
 beq :+
 cmp #9
 bne loc_text
: jsl sight
loc_text:
 lda caption
 beq loc_goal
 lda textid
 jmp loc_line
loc_goal:
 lda skyLens
 beq loc_assist
 lda echoAge
 beq loc_wish
 lda #cap_onTape
 jmp loc_line
loc_wish:
 near aimX,aimY,sx,sy,23,loc_star
 lda #cap_castEcho
 jmp loc_line
loc_star:
 lda #cap_goEcho
 jmp loc_line
loc_assist:
 lda skyAge
 and #511
 cmp #230
 bcc :+
 cmp #319
 bcs :+
 lda #cap_rollB
 jmp loc_line
: lda echoAge
 beq :+
 lda skyN
 beq :+
 lda #cap_after
 jmp loc_line
: lda fork
 beq loc_lock
 lda #cap_skypair
 jmp loc_line
loc_lock:
 ldx focus
 lda kind,x
 cmp #4
 jeq loc_open
 cmp #5
 bne loc_day
 lda mirror
 beq loc_flip
 bra loc_power
loc_day:
 cmp #6
 bne loc_shield
 lda mirror
 beq loc_power
loc_flip:
 lda #cap_skyflip
 bra loc_line
loc_shield:
 cmp #8
 bne loc_core
 lda shotlife
 beq loc_return
 lda friendly
 bne loc_return
 lda shotX
 sec
 sbc cx
 magnitude
 cmp #71*16
 bcs loc_return
 lda shotY
 sec
 sbc cy
 magnitude
 cmp #71*16
 bcs loc_return
 lda #cap_skyready
 bra loc_line
loc_return:
 lda #cap_defend
 bra loc_line
loc_core:
 cmp #9
 bne loc_power
 lda siteLeft
 cmp #2
 beq loc_power
 lda #cap_skycore
 bra loc_line
loc_power:
 lda held
 bne loc_which
 lda #cap_skyline
 bra loc_line
loc_which:
 lda kind,x
 asl
 tax
 lda f:tips,x
 bra loc_line
loc_open:
 lda #cap_skyopen
loc_line:
 ldx #71*4
 ldy #213
 jsl spell
 rtl
glyphs:.word $3c84,$3c8c,$3ca8,$3cc2,$3cc4,$3cc6,$3cc8,$3cae,$3cca,$3ccc,$3cce
tips:.word cap_skybreak,cap_skypull,cap_skyshot,cap_skyhold,cap_skyopen,cap_skyLive,cap_skyLive,cap_skylink,cap_skyreturn,cap_heartShot,cap_goEcho
.endproc

; A rolling reverse-time recording. No save states. The upper half
; follows the live field. The lower half plays its own history backwards.
.proc timeFold
 lda echoAge
 beq loc_ready
 lda edge
 bit #$4000
 beq :+
 lda skyLens
 beq :+
 lda objX
 div16
 sta echoX
 lda #224
 sec
 sbc by
 sta echoY
 rts
: dec echoAge
 beq loc_end
 ldx echoSlot
 lda f:$7e2000,x
 sta echoX
 lda #224
 sec
 sbc f:$7e2100,x
 sta echoY
 lda f:$7e2200,x
 sta south
 lda f:$7e2400,x
 sta afterPlane
 dex
 dex
 txa
 and #254
 sta echoSlot
 rts
loc_end:
 stz echoSpan
 set sound,9
 rts
loc_ready:
 lda edge
 bit #$4000
 beq loc_done
 lda echoSpan
 cmp #12
 bcs :+
 lda skyLens
 beq loc_done
 lda #1
: nop
 sta echoAge
 lda echoTape
 dec
 dec
 and #254
 sta echoSlot
 tax
 lda f:$7e2000,x
 sta echoX
 lda #224
 sec
 sbc f:$7e2100,x
 sta echoY
 stz echoAward
 inc echoes
 set sound,6
loc_done:rts
.endproc

.proc traceSun
 lda echoAge
 bne loc_skip
 ldx echoTape
 lda objX
 div16
 sta f:$7e2000,x
 lda objY
 div16
 sta f:$7e2100,x
 lda north
 sta f:$7e2200,x
 lda pageLo
 ldy planet
 bne :+
 lda charge
 lsr
 asl
 tay
 lda polarOffset,y
: sta f:$7e2400,x
 inx
 inx
 txa
 and #254
 sta echoTape
 lda echoSpan
 cmp #128
 bcs loc_skip
 inc echoSpan
loc_skip:rtl
.endproc

.proc helpInput
 lda edge
 bit #$0100
 beq :+
 lda fxMute
 eor #1
 sta fxMute
: lda edge
 bit #$0400
 beq :+
 lda level
 eor #1
 sta level
: lda edge
 bit #$3080
 beq :+
 stz options
 jsl storeSettings
: rtl
.endproc
.macro panel slotn,msg,row
 lda #.ident(.concat("cap_",.string(msg)))
 ldx #slotn*4
 ldy #row
 jsl spell
.endmacro
.proc helpDraw
 stz oam+512
 stz oam+518
 stz oam+520
 stz oam+540
 panel 0,steer,16
 panel 13,cpad0,33
 panel 21,cpad1,50
 panel 37,cpad2,67
 panel 45,cpad3,84
 panel 55,cpad4,101
 panel 63,musicPad,118
 panel 72,pausePad,135
 lda fxMute
 bne :+
 panel 85,useFx,157
 bra :++
: panel 85,noFx,157
: lda level
 bne :+
 panel 99,classic,174
 bra :++
: panel 99,safe,174
: panel 114,bye,198
 rtl
.endproc

.proc recallCheckpoint
 stz chronicle
 lda restoreRoom
 beq loc_story
 stz restoreRoom
 lda stepSave
 beq loc_story
 cmp waveCount
 bcs loc_story
 ldx orbitSave
 cpx #12
 bcs loc_story
 sta wave
 stx orbitIndex
 lda routeSave
 sta routeChoice
 rtl
loc_story:
 stz stepSave
 stz orbitSave
 stz routeSave
 lda room
 asl
 tax
 lda f:notes,x
 sta chronicle
 rtl
notes:
 .word 1,0,0,0,0,2,0,0,0,0,0,0
 .word 6,0,0,0,0,7,0,0,0,0,0,0
 .word 3,4,5,0,0,0,0,0,0,0,0,0
 .word 8,0,0,0,0,0,0,0,0,0,0,0
 .word 9,0,0,0,0,0,0,0,10,0,0,0
.endproc
.proc awardWorld
 ldx #10
loc_find:
 lda room
 cmp f:ends,x
 beq loc_pass
 dex
 dex
 bpl loc_find
 rtl
loc_pass:
 lda f:signs,x
 ora medal
 sta medal
 set sound,10
 rtl
ends: .word 12,24,36,48,56,60
signs:.word 1,2,4,8,16,32
.endproc

.proc atlasDraw
 ; Each chapter is a small rendering of its material. The creatures
 ; underneath are the six hearts reassembled by the player.
 panel 51,chapterTag,22
 ldx #0
 ldy #0
loc_globe:
 lda f:xys,x
 sta oam+112,y
 lda f:palette,x
 sta oam+114,y
 txa
 lsr
 cmp choice
 bne loc_next
 lda f:xys,x
 clc
 adc #$1004
 sta oam+160
 set oam+162,$3c3b
loc_next:
 iny
 iny
 iny
 iny
 inx
 inx
 cpx #10
 bcc loc_globe
 ldx #0
 ldy #0
loc_heart:
 lda f:heartpos,x
 sta oam+448,y
 lda medal
 and f:heartbit,x
 beq loc_dim
 lda #$3c00
 bra loc_add
loc_dim:
 lda #$3c20
loc_add:
 sta oam+450,y
 iny
 iny
 iny
 iny
 inx
 inx
 cpx #12
 bcc loc_heart
 rtl
xys: .word $4220,$343c,$2778,$34b4,$42d0
palette: .word $3ce0,$3ce2,$3ce4,$3ce6,$3ce8
heartpos:.word $b032,$b04e,$b06a,$b086,$b0a2,$b0be
heartbit:.word 1,2,4,8,16,32
.endproc
.proc endingDraw
 lda credit
 asl
 and #510
 sta hold
 ldy #0
loc_stars:
 ldx hold
 lda sine,x
 asl
 clc
 adc sine,x
 clc
 adc #120
 sta temp
 txa
 clc
 adc #128
 and #510
 tax
 lda sine,x
 ; Use the same orbit throughout, then lift it clear of the results.
 ldx state
 cpx #7
 beq :+
 asl
 clc
 adc #103
 bra :++
: asr 1
 clc
 adc #59
: xba
 ora temp
 sta oam+448,y
 lda #$3cec
 ldx state
 cpx #7
 bne :+
 tya
 lsr
 tax
 lda f:planets,x
: sta oam+450,y
 lda hold
 clc
 adc #102
 and #510
 sta hold
 iny
 iny
 iny
 iny
 cpy #20
 bcc loc_stars
 set oam+468,$6778
 lda state
 cmp #7
 bne :+
 set oam+468,$3b78
: set oam+470,$3c00
 rtl
planets:.word $3ce0,$3ce2,$3ce4,$3ce6,$3ce8
.endproc
