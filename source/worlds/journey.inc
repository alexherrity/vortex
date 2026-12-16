; Clear local state without disturbing velocity or the saved campaign.
.proc initRoom
 lda planet
 beq :+
 set stream,8
: stz planet
 stz echoAge
 stz echoSpan
 stz rebuild
 stz skyLens
 stz atlasLoad
 stz orbitIndex
 stz routeChoice
 stz streak
 ldx #$58
: stz $240,x
 dex
 dex
 bpl :-
 stz finish
 stz ready
 stz shake
 stz wound
 stz grace
 stz clock
 stz free
 stz paused
 stz caption
 stz shock
 stz hurt
 stz cold
 stz knot
 stz spring
 set bow,32
 set tilt,16
 stz seam
 stz ripple
 stz sweep
 stz returnState
 stz trail
 stz snake
 stz arm
 stz gemset
 stz hot
 stz column
 stz rise
 stz wing
 stz deep
 stz layer
 lda room
 sta saved
 cmp bestRoom
 bcc :+
 sta bestRoom
: asl
 asl
 asl
 asl
 asl
 asl
 sta anchor
 tax
 lda f:$6c8000,x
 cmp stage
 beq :+
 sta stage
 set stream,8
: lda f:$6c8002,x
 sta terrain
 lda f:$6c8004,x
 sta flags
 lda f:$6c8006,x
 sta waveCount
 lda f:$6c8008,x
 sta boss
 lda f:$6c800a,x
 sta chapter
 set state,1
 set life,3
 set grace,100
 set tiptime,100
 lda room
 and #15
 asl
 tax
 lda masks,x
 sta gemset
 lda room
 lsr
 lsr
 lsr
 lsr
 asl
 tax
 stx gem
 lda starbits,x
 and gemset
 sta reward
 jsl recallCheckpoint
 jsl arcBegin
 jsr save
 jsr newWave
 jsl arcIntro
 lda op
 beq :+
 lda charge
 cmp #25
 bcs :+
 set charge,26
: rts
masks:.word 1,2,4,8,16,32,64,128,256,512,1024,2048,4096,8192,16384,32768
.endproc

.proc newWave
 stz arm
 stz road
 stz latch
 stz fxt
 stz drop
 stz sweep
 stz ripe
 jsl checkOrbit
 lda planet
 bne local_sky
 lda wave
 asl
 clc
 adc anchor
 tax
 lda f:$6c8010,x
 sta op
 bne local_locate
 lda held
 beq local_wild
 jsr throwBack
local_wild:
 stz flight
 stz held
 rts
local_sky:rts
local_locate:
 cmp #7
 beq local_orbit
 cmp #8
 beq local_orbit
 cmp #13
 bcs local_orbit
 set road,1
 lda op
 cmp #4
 bcc local_lane
 cmp #7
 bcs local_color
 sec
 sbc #3
 bra local_lane
local_color:
 and #1
 asl
 inc
local_lane:
 dec
 sta lane
 lda distance
 div16
 clc
 adc #72
 and #511
 sta goal
 lda op
 cmp #12
 bne local_done
 lda seam
 beq local_done
 ; The anchored half of a link comes in from the other end.
 lda node
 clc
 adc #128
 and #511
 sta goal
local_done:rts
local_orbit:
 lda wave
 clc
 adc room
 and #7
 asl
 tax
 lda positions,x
 sta baseY
 lda positions+8,x
 sta wall
 lda op
 cmp #15
 bne :+
 stz snake
: rts
positions:.word 64,107,73,127,95,68,128,103,56,141,89,150
.endproc

.proc complete
 lda arm
 jne local_out
 lda grace
 cmp #57
 bcs :+
 set grace,57
: jsl roadPoints
 inc hits
 lda variant
 bne :+
 ; A run of four chimes repairs one heart.
 lda wave
 and #3
 cmp #3
 bne :+
 lda life
 cmp #3
 bcs :+
 inc life
: nop
 inc dives
 set sound,7
 set shock,44
 set arm,26
 lda op
 bne local_contact
 set arm,16
 rts
local_contact:
 cmp #11
 bne local_notJ
 inc links
 set seam,1
 lda goal
 sta node
 say linked,32
local_notJ:
 cmp #12
 bne local_other
 stz seam
 inc knot
 say close,36
 set sound,9
local_other:
 lda op
 cmp #13
 bcc local_out
 set blink,23
 set sound,8
local_out:rts
.endproc
.proc advance
 inc wave
 lda hot
 beq local_plain
 stz hot
 lda wave
 clc
 adc #2
 cmp waveCount
 bcs local_plain
 sta wave
 inc shortcuts
 say skip,57
local_plain:
 lda wave
 cmp waveCount
 jcc newWave
 jsl conclude
 rts
nextRoom:
 inc room
 lda room
 cmp #60
 bcs local_sunrise
 set sound,10
 jsl awardWorld
 jsr initRoom
 set shock,48
 rts
local_sunrise:
 jsl awardWorld
 dec room
 set state,6
 stz credit
 stz road
 set held,1
 set charge,47
 set stream,8
 stz stage
 set bestRoom,60
 stz saved
 stz stepSave
 stz orbitSave
 stz routeSave
 lda softRun
 ora selectChapter
 bne local_saved
 lda record
 beq :+
 cmp seconds
 bcc local_saved
: lda seconds
 sta record
local_saved:
 set sound,10
 jmp save
.endproc

.proc world
 inc clock
 decnz caption
 decnz grace
 decnz hurt
 decnz blink
 decnz tiptime
 decnz cold
 decnz ripe
 decnz wound
 lda free
 jne local_out
 lda finish
 beq local_normal
 dec finish
 jne local_out
 lda variant
 beq :+
 cmp #3
 bne local_gameover
 stz restoreRoom
 stz revive
 set skipIntro,1
 bra local_respawn
local_gameover:
 jsl endTrial
 rts
: inc revive
 set restoreRoom,1
local_respawn:
 stz flight
 stz held
 jsr initRoom
 set cx,128*16
 set cy,112*16
 set objX,154*16
 set objY,79*16
local_normal:
 lda arm
 beq local_active
 dec arm
 bne local_active
 jsr advance
 lda state
 cmp #1
 jne local_out
local_active:
 lda planet
 beq :+
 jsl orbitTick
 lda planet
 beq :+
 rts
: jsr climate
 lda burst
 beq :+
 jsr release
: lda edge
 bit #$8000
 beq local_move
 lda room
 cmp #24
 bcc local_move
 lda mirror
 eor #1
 sta mirror
 inc swaps
 set sound,6
 set ripple,22
 set shock,25
 lda shotvx
 neg
 sta shotvx
 lda objVX
 neg
 sta objVX
 lda shotlife
 beq local_move
 lda shotX
 neg
 clc
 adc #256*16
 sta shotX
local_move:
 decnz ripple
 jsr convey
 lda road
 beq local_orb
 jsr chart
 bra local_test
local_orb:
 jsr orbit
local_test:
 jsr threats
local_out:rts
.endproc

.proc convey
 ; Holding pulls material through the map. Releasing snaps it back.
 lda spring
 beq :+
 dec spring
 bne :+
 set velocity,$ffca
: lda pressure
 beq local_loose
 lda held
 beq local_loose
 lda velocity
 cmp #0
 bpl :+
 clc
 adc #4
 sta velocity
 rts
: lda chapter
 asl
 clc
 adc #23
 sta speed
 lda flags
 bit #8
 beq :+
 lda clock
 asl
 and #$1fe
 tax
 lda sine,x
 asr 2
 clc
 adc speed
 sta speed
: lda velocity
 cmp speed
 bcs local_coast
 inc velocity
 bra local_coast
local_loose:
 lda velocity
 beq local_coast
 bpl local_slow
 inc velocity
 bra local_coast
local_slow:
 dec velocity
 decnz velocity
local_coast:
 lda velocity
 clc
 adc distance
 and #8191
 sta distance
 div16
 sta scroll
 lda flags
 bit #16
 beq :+
 lda clock
 and #1
 bne :+
 inc goal
 lda goal
 and #511
 sta goal
: lda seam
 beq local_out
 lda op
 cmp #12
 bne local_out
 ; Stitch shortens the physical circuit to 256 texels. Preserve
 ; each moving object at the seam instead of respawning it.
 lda scroll
 sec
 sbc node
 and #511
 cmp #216
 bcc local_out
 cmp #236
 bcs local_out
 lda distance
 eor #4096
 sta distance
 div16
 sta scroll
 inc through
local_out:rts
.endproc

; Lookup one passenger's inverse row and column in the active strip.
; A is absolute belt distance, X is 0/1/2 left/centre/right.
.proc project
 stx rail
 sta temp
 lda scroll
 sec
 sbc temp
 clc
 adc #256
 and #511
 clc
 adc #1536
 tay
 lda [ptr],y
 and #255
 sta sy
 cmp #224
 bcs local_outside
 asl
 clc
 adc #2048
 sta temp
 lda rail
 cmp #1
 beq local_mid
 lda mirror
 beq local_norm
 lda rail
 eor #2
 sta rail
local_norm:
 lda temp
 clc
 adc #512
 ldx rail
 beq local_pos
 clc
 adc #512
local_pos:
 sta temp
local_mid:
 ldy temp
 lda [ptr],y
 cmp #10
 bpl :+
 lda #10
: cmp #246
 bcc :+
 lda #246
: pha
 lda sy
 sec
 sbc holdY
 clc
 adc #128
 and #255
 asl
 clc
 adc holdX
 tax
 pla
 clc
 adc f:$0b8000,x
 cmp #10
 bpl :+
 lda #10
: cmp #246
 bcc :+
 lda #246
: sta sx
 rts
local_outside:
 set sy,255
 set sx,128
 rts
.endproc
.proc chart
 ; Choose matching inverse and display profiles. The bend has inertia.
 lda cx
 sec
 sbc #128*16
 asr 7
 sta hold
 lda clock
 and #$1fe
 tax
 lda sine,x
 asr 3
 clc
 adc rise
 clc
 adc hold
 sta hold
 lda chapter
 bne :+
 lda tower
 lsr
 lsr
 lsr
 lsr
 sta temp
 lda hold
 bmi local_squeeze
 clc
 adc temp
 bra local_add
local_squeeze:
 sec
 sbc temp
local_add:
 sta hold
: lda pad
 bit #$20
 beq :+
 lda #$fff1
 sta hold
: lda pad
 bit #$10
 beq :+
 set hold,15
: lda hold
 clc
 adc #16
 bpl :+
 lda #0
: cmp #32
 bcc :+
 lda #31
: cmp tilt
 beq :+
 bcc local_left
 inc tilt
 bra :+
local_left:
 dec tilt
: lda terrain
 .repeat 5
 asl
 .endrepeat
 clc
 adc tilt
 sta shape
 lsr
 lsr
 lsr
 clc
 adc #76
 sta ground
 sta $3f2
 lda shape
 and #7
 xba
 asl
 asl
 asl
 asl
 ora #$8000
 sta deep
 sta $3f0
 lda cy
 div16
 sta holdY
 lda cx
 div16
 lsr
 lsr
 ldx pressure
 bne :+
 lda #32
: cmp bow
 beq :+
 bcc local_tug
 inc bow
 bra :+
local_tug:
 dec bow
: lda bow
 and #62
 xba
 asl
 sta holdX
 lda ptr
 pha
 lda bank
 pha
 lda deep
 sta ptr
 lda ground
 sta bank
 ldx lane
 lda goal
 jsr project
 lda sx
 sta gateX
 lda sy
 sta gateY
 cmp #224
 bcc :+
 ; Arrow marks the returning stone. No contact with a hidden goal.
 lda scroll
 sec
 sbc goal
 and #511
 sta gateplane
:
 lda goal
 sec
 sbc #54
 ldx #1
 jsr project
 lda sx
 sta hazX
 lda sy
 sta hazY
 lda goal
 clc
 adc #57
 ldx #2
 jsr project
 lda sx
 sta arcX
 lda sy
 sta arcY
 lda #184
 ldx #0
 jsr project
 lda sx
 sta gemX
 lda sy
 sta gemY
 lda seam
 beq :+
 lda node
 ldx #0
 jsr project
 lda sx
 sta stoneX
 lda sy
 sta stoneY
: pla
 sta bank
 pla
 sta ptr
 rts
.endproc
.proc orbit
 lda age
 asl
 and #$1fe
 tax
 lda sine,x
 asl
 clc
 adc #128
 sta gateX
 lda age
 asl
 asl
 and #$1fe
 tax
 lda sine,x
 clc
 adc baseY
 sta gateY
 lda op
 cmp #13
 bcc local_plain
 lda clock
 asl
 and #$1fe
 tax
 lda sine,x
 asl
 sta swing
 lda mirror
 beq :+
 lda swing
 neg
 sta swing
: lda swing
 clc
 adc #128
 sta gateX
 lda clock
 and #$1fe
 tax
 lda sine,x
 clc
 adc #68
 sta gateY
 jsr signature
local_plain:
 lda gateX
 neg
 clc
 adc #256
 sta hazX
 lda gateY
 neg
 clc
 adc #224
 sta hazY
 lda boss
 cmp #4
 bne :+
 lda gateY
 sta hazY
: lda op
 cmp #15
 bne local_normal
 jmp coils
local_normal:
 set arcY,255
 set gemY,255
 rts
.endproc

.proc climate
 ; Tidal force applies to loose objects only. Stripping a biological
 ; node changes the breathing period later on the outside.
 lda chapter
 cmp #1
 bne @unstable
 lda clock
 ldx room
 cpx #23
 bne :+
 lsr
: and #$1fe
 tax
 lda sine,x
 asr 2
 sta rise
 lda held
 ora flight
 bne @done
 lda rise
 asr 2
 clc
 adc objVY
 sta objVY
 rts
@unstable:
 lda flags
 bit #64
 beq @done
 ; The machine tries to pull the span away. Counter-steering with a
 ; shoulder input wins. A stitched connection cuts power to the motor.
 lda seam
 bne @relax
 lda clock
 asl
 and #$1fe
 tax
 lda sine,x
 asr 2
 sta rise
 lda boss
 cmp #6
 bne @done
 lda arm
 bne @done
 lda rise
 asl
 clc
 adc cvx
 cmp #53
 bpl @done
 cmp #$ffcc
 bmi @done
 sta cvx
 rts
@relax:
 stz rise
@done:rts
.endproc
; Individual boss motion uses live field state. Clamps reserve room for
; the 32px mask at the top and bottom and the outriggers on either side.
.proc signature
 lda boss
 cmp #2
 beq @architect
 cmp #3
 beq @leviathan
 cmp #6
 beq @weaver
 cmp #7
 jeq @origin
 rts
@architect:
 ; A ratchet slides between columns. Each release drops the face
 ; one floor before the arch climbs back up the wall.
 lda gateX
 and #$ffe0
 clc
 adc #16
 sta gateX
 lda snapback
 asl
 clc
 adc #53
 sta gateY
 rts
@leviathan:
 ; Breach and submerge on the same tide that pushes the loose sun.
 lda rise
 asl
 asl
 asl
 clc
 adc #105
 sta gateY
 lda clock
 asl
 asl
 and #$1fe
 tax
 lda sine,x
 clc
 adc gateX
 sec
 sbc #12
 bra @clampX
@weaver:
 ; The loom draws its eye away from the hand on the other face.
 lda cy
 div16
 lsr
 sta swing
 lda #156
 sec
 sbc swing
 sta gateY
 lda cx
 div16
 lsr
 sta swing
 lda gateX
 clc
 adc #64
 sec
 sbc swing
@clampX:
 cmp #36
 bpl :+
 lda #36
: cmp #220
 bcc :+
 lda #220
: sta gateX
 rts
@origin:
 ; The last body shares the player's axis. It orbits their own
 ; aperture and drops towards the centre as the field unwinds.
 lda cy
 div16
 lsr
 clc
 adc #56
 sta swing
 lda clock
 asl
 clc
 adc charge
 and #255
 asl
 tax
 lda sine,x
 ldy charge
 cpy #20
 bcc :+
 asl
: clc
 adc swing
 cmp #38
 bpl :+
 lda #38
: cmp #185
 bcc :+
 lda #185
: sta gateY
 txa
 clc
 adc #128
 and #510
 tax
 lda cx
 div16
 lsr
 clc
 adc #64
 sta swing
 lda sine,x
 ldy charge
 cpy #20
 bcc :+
 asl
: clc
 adc swing
 jmp @clampX
.endproc
