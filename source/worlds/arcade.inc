; The sunlight clock counts active ticks. One point unit is 100 displayed points.
.a16
.i16
.proc arcBegin
 ldx #$58
: stz lightTime,x
 dex
 dex
 bpl :-
 stz arcTwin
 stz trial
 stz echoAward
 stz stolen
 stz dangerLevel
 stz score
 stz circuits
 stz powerAge
 stz activeWell
 stz growth
 stz flood
 stz arcEvent
 set combo,1
 set bestMult,1
 set stageReady,1
 lda room
 asl
 tax
 lda f:initial,x
 sta startTime
 lda variant
 beq go_normal
 cmp #3
 bne go_mode
 lda flags
 ora #$87
 sta flags
 lda terrain
 inc
 and #7
 sta terrain
 set mirror,1
 set startTime,480
 bra go_standard
go_mode:
 lda roundNo
 beq go_first
 lda clearCarry
 sta lightTime
 lda lastClear
 sta life
 bra go_done
go_first:
 set startTime,900
 bra go_standard
go_normal:
 lda level
 beq :+
 set lightTime,5940
 set trial,1
 set softRun,1
 bra go_done
: lda revive
 beq go_standard
 set strikes,1
 lda startTime
 clc
 adc #180
 sta startTime
go_standard:
 lda startTime
 sta lightTime
go_done:
 lda variant
 cmp #2
 bne go_exit
 ; Survival starts inside a chart. No road objectives in this mode.
 set wave,3
 lda roundNo
 and #1
 sta orbitIndex
go_exit:
 rtl
initial:
 .word 420,600,540,600,660,600,540,540,540,600,600,660
 .word 660,600,540,540,540,540,540,600,540,600,660,600
 .word 660,720,600,540,540,540,540,540,660,600,660,660
 .word 600,540,540,540,540,540,480,540,540,540,600,600
 .word 660,600,600,600,540,660,720,780,600,600,660,840
.endproc

.proc arcLoss
 lda variant
 bne :+
 lda level
 bne go_done
: inc strikes
 set combo,1
 stz fuse
 stz tailwind
 stz chargeCount
 lda lightTime
 cmp #91
 bcc go_done
 sec
 sbc #75
 sta lightTime
go_done:rtl
.endproc

.proc arcTick
 lda finish
 jne go_dying
 decnz powerAge
 lda planet
 beq :+
 lda skyTimer
 jne go_idle
: inc elapsed
 decnz tipWindow
 decnz pointFlash
 decnz tailwind
 decnz waveRush
 decnz surge
 decnz ghostTime
 decnz chargeCount
 decnz skyMode
 decnz arcTwin
 lda fuse
 beq :+
 dec fuse
 bne :+
 set combo,1
 stz tailwind
: lda level
 beq :+
 lda variant
 jeq go_laws
: lda lightTime
 beq go_out
 dec lightTime
 lda variant
 cmp #3
 beq go_faster
 cmp #2
 bne go_check
 lda roundNo
 cmp #5
 bcc go_check
go_faster:
 lda elapsed
 and #3
 bne go_check
 lda lightTime
 beq go_out
 dec lightTime
go_check:
 lda lightTime
 beq go_out
 cmp #301
 jcs go_safe
 set danger,1
 lda lightTime
 lsr
 lsr
 lsr
 lsr
 lsr
 sta arcTemp
 lda #11
 sec
 sbc arcTemp
 sta dangerLevel
 lda lightTime
 and #31
 bne :+
 set sound,11
: lda dangerLevel
 asl
 jmp go_fold
go_out:
 set finish,67
 inc falls
 inc sunDeaths
 set sound,13
 stz life
 say goTime,70
go_dying:
 set danger,1
 set dangerLevel,14
 lda finish
 cmp #42
 bcc :+
 neg
 clc
 adc #68
 asl
 asl
 bra go_bound
: lda #95
go_bound:
 cmp #96
 bcc go_fold
 lda #95
go_fold:
 ; Main-screen mask closes around the active scanlines. OBJ remains live.
 sta arcTemp
 lda tickBank
 eor #$0200
 lsr
 lsr
 lsr
 lsr
 lsr
 tax
 lda arcTemp
 clc
 adc #15
 ora #$1000
 sta arcField,x
 sta arcField+6,x
 lda #97
 sec
 sbc arcTemp
 ora #$1100
 sta arcField+2,x
 sta arcField+4,x
 stz arcField+8,x
 lda finish
 bne go_idle
 bra go_laws
go_safe:
 stz danger
go_laws:
 jsr worldLaw
go_idle:rtl
.endproc

.proc roadPoints
 stz skill
 lda op
 bne go_target
 lda objX
 sec
 sbc cx
 magnitude
 cmp #120
 bcs go_target
 lda objY
 sec
 sbc cy
 magnitude
 cmp #120
 bcs go_target
 lda #5
 sta skill
 say quick,20
go_target:
 lda op
 cmp #12
 bne :+
 set skill,12
 set tailwind,180
: lda op
 cmp #13
 bcc :+
 set skill,10
: lda hot
 beq :+
 set skill,25
: lda arcEvent
 beq :+
 sta skill
 stz arcEvent
: jmp scoreHit
.endproc
.proc sitePoints
 stz skill
 lda kind,x
 cmp #9
 bne :+
 set skill,15
: cmp #7
 bne :+
 set skill,12
 set tailwind,170
: lda arcEvent
 beq :+
 sta skill
 stz arcEvent
: jmp scoreHit
.endproc

.proc scoreHit
 phx
 phy
 lda finish
 jne go_done
 inc chargeCount
 stz tower
 lda #22
 sta burstGain
 lda skill
 bne go_skill
 lda flight
 beq go_base
 lda banks
 cmp lastBanks
 beq go_shot
 set skill,10
 say cash,27
 bra go_skill
go_shot:
 set skill,4
 bra go_skill
go_base:
 set skill,1
 bra go_special
go_skill:
 lda skill
 cmp #10
 bcc :+
 set burstGain,54
 bra go_special
: set burstGain,35
go_special:
 lda chapter
 cmp #1
 bne go_engine
 lda waveRush
 beq go_engine
 lda skill
 asl
 sta skill
 set burstGain,50
 say tideWin,23
go_engine:
 lda chapter
 cmp #3
 bne :+
 lda tailwind
 beq :+
 lda skill
 clc
 adc #5
 sta skill
 inc growth
: lda variant
 cmp #2
 bne go_expert
 ; Survival time gains taper continuously to a floor.
 lda roundNo
 cmp #20
 bcc :+
 lda #20
: sta arcTemp
 lda #41
 sec
 sbc arcTemp
 sta burstGain
 bra go_gain
go_expert:
 cmp #3
 bne go_gain
 ; Expert drains 25% faster. An uninterrupted run can buy back
 ; the time between shots. Each new chain can heal once at x8.
 lda combo
 cmp #4
 bcc go_gain
 cmp #7
 bne :+
 lda life
 cmp #3
 bcs :+
 inc life
 set sound,9
: lda combo
 cmp #8
 bcc :+
 lda #27
 bra go_moreTime
: lda #15
go_moreTime:
 clc
 adc burstGain
 sta burstGain
go_gain:
 lda level
 beq :+
 lda variant
 beq go_mult
: lda lightTime
 clc
 adc burstGain
 ldx variant
 bne :+
 cmp startTime
 bcc go_saved
 lda startTime
 bra go_saved
: cmp #901
 bcc :+
 lda #900
:
go_saved: sta lightTime
go_mult:
 lda skill
 sta $4202
 byteA
 lda combo
 sta $4203
 wordA
 set pointFlash,20
 set powerAge,31
 lda circuits
 cmp #7
 bcs :+
 inc circuits
: lda points
 clc
 adc $4216
 bcc :+
 lda #65535
: sta points
 lda combo
 cmp #16
 bcs :+
 inc combo
: lda combo
 cmp bestMult
 bcc :+
 sta bestMult
: lda variant
 cmp #3
 bne :+
 set fuse,74
 bra go_done
: set fuse,113
go_done:
 ply
 plx
 rtl
.endproc

; World rules and feedback. Each has an input that can turn a hazard into points.
.proc worldLaw
 lda chapter
 jeq go_temple
 cmp #1
 jeq go_surf
 cmp #2
 jeq go_twin
 cmp #3
 jeq go_motor
 ; The Origin learns which direction the player has been steering.
 lda pad
 bit #$0200
 beq :+
 inc leftMemory
: bit #$0100
 beq :+
 inc rightMemory
: lda elapsed
 and #127
 bne go_track
 lda leftMemory
 cmp rightMemory
 bcc go_east
 lda cx
 sec
 sbc #432
 cmp #26*16
 bpl go_lock
 lda #26*16
 bra go_lock
go_east:
 lda cx
 clc
 adc #432
 cmp #230*16
 bcc go_lock
 lda #230*16
go_lock:
 sta lookX
 lda cy
 sta lookY
 set targetMark,53
 stz leftMemory
 stz rightMemory
 set sound,11
 inc arcChanges
go_track:
 lda targetMark
 jeq go_end
 dec targetMark
 bne go_wind
 lda burst
 ora echoAge
 bne go_turn
 lda cx
 sec
 sbc lookX
 magnitude
 cmp #368
 bcs go_miss
 lda cy
 sec
 sbc lookY
 magnitude
 cmp #368
 bcs go_miss
 jsl pain
 rts
go_miss:
 lda leftMemory
 ora rightMemory
 beq :+
 set arcEvent,10
: set surge,19
 rts
go_turn:
 set arcEvent,15
 set surge,24
 set sound,6
 say side,25
 rts
go_wind:
 lda targetMark
 cmp #12
 bcs go_end
 lda cx
 sec
 sbc lookX
 asr 6
 sta arcTemp
 lda cvx
 sec
 sbc arcTemp
 cmp #60
 bpl go_end
 cmp #$ffc4
 bmi go_end
 sta cvx
go_end:rts
go_temple:
 ; A missed chime gives the walls time to advance. Every hit opens them.
 lda room
 cmp #2
 bcc go_end
 lda tower
 cmp #216
 bcs go_crack
 inc tower
 rts
go_crack:
 stz tower
 lda burst
 ora snapback
 bne go_guard
 jsl pain
 rts
go_guard:
 set arcEvent,10
 set sound,6
 rts
go_surf:
 lda elapsed
 and #127
 sta phaseStep
 cmp #78
 bcc go_ebb
 cmp #115
 bcs go_ebb
 set crest,1
 lda burst
 beq go_end
 lda charge
 cmp #12
 bcc go_end
 set waveRush,70
 set sound,9
 inc arcChanges
 lda cvx
 asl
 sta cvx
 lda cvy
 asl
 sta cvy
 rts
go_ebb:
 stz crest
 rts
go_twin:
 ; A second carried sun follows across the seam.
 lda held
 beq go_end
 set arcTwin,2
 lda objX
 div16
 sta lookX
 lda #224
 sec
 sbc by
 sta lookY
 rts
go_motor:
 lda tailwind
 jeq go_end
 lda pressure
 jeq go_end
 lda velocity
 jmi go_end
 cmp #64
 jcs go_end
 inc velocity
 rts
.endproc


; The hardware divider runs during the OAM writes for the next pair of digits.
.proc two
 ; A in 0..99, X in bytes, arcPos is packed y,x.
 asl
 phx
 tax
 lda f:pairs,x
 plx
 sta arcLen
 lda arcPos
 sta oam,x
 clc
 adc #8
 sta oam+4,x
 clc
 adc #8
 sta arcPos
 lda arcLen
 and #15
 clc
 adc arcTile
 sta oam+2,x
 lda arcLen
 lsr
 lsr
 lsr
 lsr
 clc
 adc arcTile
 sta oam+6,x
 txa
 clc
 adc #8
 tax
 rts
pairs:
 .repeat 100,i
 .word (i / 10)+16*(i .mod 10)
 .endrepeat
.endproc

.proc value
 ; 0..65535 units of 100 points, always seven digits.
 sta $4204
 byteA
 set $4206,100
 wordA
 sty arcPos
 nop
 nop
 set arcTile,$3dc0
 lda $4216
 pha
 lda $4214
 sta $4204
 byteA
 set $4206,100
 wordA
 lda arcPos
 sta oam,x
 clc
 adc #8
 sta arcPos
 lda $4214
 clc
 adc arcTile
 sta oam+2,x
 inx
 inx
 inx
 inx
 lda $4216
 jsr two
 pla
 jsr two
 lda #0
 jmp two
.endproc

.proc clockDigits
 lda lightTime
 clc
 adc #59
 sta $4204
 byteA
 set $4206,60
 wordA
 set arcTile,$3dd0
 lda danger
 beq :+
 set arcTile,$3de0
: lda $4214
 jmp two
.endproc

.proc arcadeHud
 lda points
 ldx #384
 ldy #$0425
 jsr value
 set oam+412,$0465
 set oam+414,$3dcb
 set arcPos,$046e
 ldx #416
 jsr clockDigits
 set oam+424,$048a
 set oam+426,$3dda
 set arcPos,$0492
 lda pointFlash
 beq :+
 set arcTile,$3dc0
: lda combo
 ldx #428
 jsr two
 lda pointFlash
 beq go_law
 ; Gold cross as the clock is replenished.
 set oam+436,$0457
 set oam+438,$3dce
go_law:
 ; A constant-scale sunlight gauge. Each pixel is half a second.
 lda lightTime
 clc
 adc #29
 sta $4204
 byteA
 set $4206,30
 wordA
 ldx #0
 set arcPos,$0c64
 nop
 nop
 lda $4214
 sta arcTemp
go_bar:
 lda arcPos
 sta oam+160,x
 clc
 adc #8
 sta arcPos
 lda arcTemp
 sec
 sbc #8
 bcc go_part
 sta arcTemp
 lda #8
 bra go_color
go_part:
 lda arcTemp
 stz arcTemp
go_color:
 clc
 adc #$3df0
 sta oam+162,x
 inx
 inx
 inx
 inx
 cpx #16
 bcc go_bar
 lda chapter
 jeq go_walls
 cmp #1
 jeq go_sea
 cmp #2
 jeq go_twin
 cmp #3
 jeq go_drive
 lda targetMark
 jeq go_end
 lda lookX
 div16
 sta sx
 lda lookY
 div16
 sta sy
 sprite 19,sx,sy,-4,-4,$3c32
 sprite 66,sx,sy,-16,-4,$3c3f
 sprite 67,sx,sy,8,-4,$7c3f
 sprite 68,sx,sy,-4,-16,$3c3e
 sprite 69,sx,sy,-4,8,$bc3e
 rtl
go_walls:
 lda tower
 cmp #72
 jcc go_end
 lsr
 lsr
 sec
 sbc #14
 sta sx
 lda #248
 sec
 sbc sx
 sta sy
 ldx #0
go_wall:
 lda f:rows,x
 ora sx
 sta oam+176,x
 lda f:rows,x
 ora sy
 sta oam+200,x
 lda #$3c34
 sta oam+178,x
 sta oam+202,x
 inx
 inx
 inx
 inx
 cpx #24
 bcc go_wall
 rtl
rows: .word $2000,0,$4000,0,$6000,0,$8000,0,$a000,0,$c000,0
go_sea:
 lda phaseStep
 asl
 clc
 adc #$1300
 sta oam+264
 set oam+266,$3dcb
 .repeat 8,i
 set oam+176+i*4,$139c+8*i
 set oam+178+i*4,$3dcd
 .endrepeat
 lda crest
 beq go_done
 ldx #52*4
 ldy #187
 lda #cap_flood
 jsl spell
go_done:rtl
go_twin:
 lda arcTwin
 beq go_end
 lda echoAge
 bne go_end
 sprite 119,lookX,lookY,-8,-8,$3c8a
 rtl
go_drive:
 lda tailwind
 beq go_end
 set oam+264,$135c
 set oam+266,$3c3d
 set oam+268,$139c
 set oam+270,$3c3d
go_end:rtl
.endproc

; Each record is independently sealed. Separate standard, expert and arcade tables.
.proc readMark
 ; X is the offset. Returns stageRecord, gradeRecord, bestHi.
 stz stageRecord
 stz gradeRecord
 stz bestHi
 lda f:$700100,x
 eor f:$700102,x
 eor f:$700104,x
 eor #$48d3
 cmp f:$700106,x
 bne go_done
 lda f:$700102,x
 cmp #5
 bcs go_done
 sta gradeRecord
 lda f:$700100,x
 sta stageRecord
 lda f:$700104,x
 sta bestHi
go_done:rts
.endproc
.proc writeMark
 lda stageRecord
 sta f:$700100,x
 lda gradeRecord
 sta f:$700102,x
 lda bestHi
 sta f:$700104,x
 eor gradeRecord
 eor stageRecord
 eor #$48d3
 sta f:$700106,x
 rts
.endproc
.proc offsetOf
 asl
 asl
 asl
 ldx variant
 cpx #3
 bne :+
 ora #512
: tax
 rts
.endproc

; Base 10000 keeps both halves of an 8 digit arcade score printable.
.proc tally
 lda points
 clc
 adc runScore
 bcc reduce
 inc runHi
 sec
 sbc #10000
reduce:
 cmp #10000
 bcc store
 inc runHi
 sec
 sbc #10000
 bra reduce
store:
 ldy runHi
 cpy #100
 bcc :+
 set runHi,99
 lda #9999
: sta runScore
 rts
.endproc

.proc total
 sty arcPos
 pha
 set arcTile,$3dc0
 pla
 jsr two
 lda arcLow
 sta $4204
 byteA
 set $4206,100
 wordA
 .repeat 9
 nop
 .endrepeat
 lda $4216
 pha
 lda $4214
 jsr two
 pla
 jsr two
 lda #0
 jmp two
.endproc

.proc conclude
 ; Populated only on completing the final objective.
 stz perfect
 stz newBest
 stz danger
 lda lightTime
 sta clearCarry
 lda life
 sta lastClear
 lda strikes
 bne :+
 set perfect,1
: lda lightTime
 lsr
 lsr
 lsr
 lsr
 clc
 adc points
 bcc :+
 lda #65535
: sta points
 lda perfect
 beq :+
 lda points
 clc
 adc #60
 bcc go_clean
 lda #65535
go_clean:
 sta points
 inc cleanCount
: lda variant
 cmp #1
 jeq go_rush
 cmp #2
 jeq go_rush
 lda room
 jsr offsetOf
 jsr readMark
 lda level
 ora trial
 beq go_count
 lda variant
 jeq go_show
go_count:
 lda room
 asl
 tax
 lda f:par,x
 sta bestAim
 lda points
 set clearRank,1
 lda points
 cmp bestAim
 bcc go_rate
 inc clearRank
 sec
 sbc bestAim
 cmp bestAim
 bcc go_rate
 inc clearRank
 sec
 sbc bestAim
 cmp bestAim
 bcc go_rate
 lda perfect
 beq go_rate
 inc clearRank
go_rate:
 lda clearRank
 cmp gradeRecord
 bcc go_pts
 sta gradeRecord
go_pts:
 lda points
 cmp stageRecord
 bcc go_store
 beq go_store
 sta stageRecord
 inc newBest
go_store:
 lda perfect
 ora bestHi
 sta bestHi
 lda room
 jsr offsetOf
 jsr writeMark
 bra go_show
go_rush:
 inc roundNo
 jsr tally
go_show:
 set sound,10
 set state,9
 set screenWait,122
 stz arm
 stz planet
 stz road
 stz atlasLoad
 set stream,8
 stz shotlife
 stz finish
 stz echoAge
 stz revive
 rtl
par:
 .include "build/par.inc"
.endproc


.proc arcSpin
 lda variant
 cmp #3
 bne :+
 lda skyAge
 and #3
 bne :+
 inc south
 dec north
: lda chapter
 cmp #1
 bne go_engine
 ; A tidal wave moves both surfaces in the same direction.
 lda skyAge
 and #1
 bne go_out
 lda phaseStep
 cmp #64
 bcs go_low
 inc south
 inc north
 rtl
go_low:
 dec south
 dec north
 rtl
go_engine:
 cmp #3
 bne go_endgame
 lda tailwind
 beq go_out
 lda skyAge
 and #3
 bne go_out
 inc north
 dec south
 rtl
go_endgame:
 cmp #4
 bne go_out
 lda targetMark
 cmp #40
 bcc go_out
 lda leftMemory
 cmp rightMemory
 bcc :+
 dec north
 rtl
: inc south
go_out:rtl
.endproc

.proc arcIntro
 lda skipIntro
 beq :+
 stz skipIntro
 rtl
: lda revive
 bne go_go
 lda variant
 beq go_main
 lda roundNo
 bne go_go
 bra go_ready
go_main:
 lda wave
 bne go_go
 lda room
 cmp #0
 beq go_ready
 cmp #12
 beq go_ready
 cmp #24
 beq go_ready
 cmp #36
 beq go_ready
 cmp #48
 beq go_ready
 cmp #2
 beq go_ready
 cmp #25
 beq go_ready
 lda boss
 beq go_go
 lda room
 cmp #4
 beq go_ready
 cmp #9
 beq go_ready
 cmp #21
 beq go_ready
 cmp #33
 beq go_ready
 cmp #45
 beq go_ready
 cmp #53
 beq go_ready
 cmp #57
 bne go_go
go_ready:
 lda pad
 and #$80
 sta pending
 lda age
 sta launchStart
 set state,12
 set screenWait,20
go_go:rtl
.endproc
.proc selectRoom
 lda edge
 bit #$0c00
 beq go_walk
 ; inputMenu applies the vertical choice just after this.
 lda edge
 bit #$0800
 beq go_down
 lda choice
 bne :+
 lda #5
: dec
 bra go_base
go_down:
 lda choice
 inc
 cmp #5
 bcc go_base
 lda #0
go_base:
 asl
 tax
 lda f:base,x
 sta selected
 stz pickMode
 rtl
go_walk:
 lda choice
 asl
 tax
 lda edge
 bit #$0200
 beq go_right
 lda selected
 cmp f:base,x
 bne :+
 clc
 adc #12
: dec
 sta selected
 bra go_normal
go_right:
 bit #$0100
 beq go_mode
 lda selected
 inc
 cmp f:base+2,x
 bcc :+
 sec
 sbc #12
: sta selected
go_normal:
 stz pickMode
 rtl
go_mode:
 bit #$8000
 beq go_exit
 lda selected
 cmp bestRoom
 bcs go_exit
 lda pickMode
 eor #3
 sta pickMode
 set sound,6
go_exit:rtl
base: .word 0,12,24,36,48,60
.endproc

.proc startTrial
 stz runScore
 stz runHi
 stz roundNo
 stz restoreRoom
 stz revive
 stz softRun
 stz skipIntro
 stz frames
 stz seconds
 stz falls
 lda variant
 cmp #1
 bne go_endless
 lda #11
 bra go_go
go_endless:
 lda #1
go_go:
 sta room
 jsl arcLaunch
 rtl
.endproc
.proc arcRecord
 ldx #1024
 lda variant
 cmp #1
 beq :+
 ldx #1032
: jsr readMark
 lda runHi
 cmp bestHi
 bcc go_done
 bne go_new
 lda runScore
 cmp stageRecord
 bcc go_done
 beq go_done
go_new:
 set newBest,1
 lda runHi
 sta bestHi
 lda runScore
 sta stageRecord
 jsr writeMark
go_done:rts
.endproc
.proc endTrial
 jsr tally
 stz newBest
 jsr arcRecord
 stz planet
 stz road
 stz atlasLoad
 set stream,8
 stz danger
 stz finish
 set screenWait,28
 set state,11
 rtl
.endproc

.proc nextEndless
 jsr tally
 inc roundNo
 lda lightTime
 sta clearCarry
 lda life
 sta lastClear
 ; Unique rotation through the 59 multi-chart rooms. Skip the last reconstruction.
 lda room
 clc
 adc #17
 cmp #59
 bcc :+
 sec
 sbc #59
: sta room
 bne :+
 inc room
: lda combo
 pha
 lda fuse
 pha
 jsl arcLaunch
 pla
 sta fuse
 pla
 sta combo
 rtl
.endproc

.proc arcControl
 inc phase
 inc age
 decnz screenWait
 lda edge
 bit #$2000
 beq go_state
 lda variant
 bne :+
 jsl storeSettings
: jsl arcHome
 rtl
go_state:
 lda state
 cmp #10
 jeq go_choose
 cmp #12
 jeq go_begin
 cmp #11
 jeq go_score
 ; Stage card. A retry always starts at the entrance.
 lda variant
 cmp #1
 beq go_auto
 lda edge
 bit #$4000
 beq go_auto
 stz restoreRoom
 set skipIntro,1
 jsl arcLaunch
 rtl
go_auto:
 lda screenWait
 beq go_next
 cmp #101
 bcs go_wait
 lda edge
 bit #$1080
 beq go_wait
go_next:
 lda variant
 beq go_story
 cmp #3
 beq go_expert
 lda roundNo
 cmp #6
 bcs go_all
 asl
 tax
 lda f:bossRooms,x
 sta room
 lda clearCarry
 clc
 adc #240
 cmp #901
 bcc :+
 lda #900
: sta clearCarry
 lda lastClear
 cmp #3
 bcs :+
 inc lastClear
: jsl arcLaunch
 rtl
go_all:
 jsr arcRecord
 set state,11
 set screenWait,26
 rtl
go_expert:
 jsl arcHome
 set state,4
 lda room
 sta selected
 lda chapter
 sta choice
 set pickMode,3
 rtl
go_story:
 jsl arcNext
go_wait:rtl
go_choose:
 lda edge
 bit #$0f00
 beq :+
 lda choice
 eor #1
 sta choice
 set sound,3
: lda edge
 bit #$1080
 beq go_wait
 jsl storeSettings
 lda choice
 inc
 sta variant
 jml startTrial
go_score:
 lda screenWait
 bne go_wait
 lda edge
 bit #$1080
 beq go_wait
 jml startTrial
go_begin:
 lda pad
 and #$80
 bne :+
 stz pending
: lda screenWait
 bne go_wait
 lda edge
 bit #$1000
 bne go_launch
 lda pending
 bne go_wait
 lda pad
 bit #$80
 beq go_wait
go_launch:
 set state,1
 set sound,9
 rtl
bossRooms: .word 11,23,35,47,55,59
.endproc

.proc clearPanel
 ldx #0
 lda #$e800
: sta oam,x
 inx
 inx
 inx
 inx
 cpx #512
 bcc :-
 stz oam+512
 stz oam+518
 stz oam+520
 stz oam+540
 rts
.endproc
.macro msg slotn,row
 ldx #(4*slotn)
 ldy #row
 jsl spell
.endmacro
.proc arcadeMap
 jsr clearPanel
 lda choice
 clc
 adc #cap_c1
 msg 0,18
 lda selected
 clc
 adc #cap_room0
 msg 20,63
 lda selected
 inc
 ldx #39*4
 set arcTile,$3dc0
 set arcPos,$2a78
 lda selected
 inc
 jsr two
 panel 42,selectStage,191
 lda selected
 cmp bestRoom
 beq go_open
 jcs go_locked
 lda pickMode
 beq go_unlock
 panel 62,hardPad,163
 bra go_open
go_unlock:
 panel 62,expPad,163
go_open:
 ; Track one persistent crystal per stage, independent of score.
 lda selected
 and #15
 asl
 tax
 lda f:crystals,x
 sta arcTemp
 lda selected
 lsr
 lsr
 lsr
 and #6
 tax
 lda starbits,x
 and arcTemp
 beq :+
 panel 116,vault,78
: lda selected
 asl
 asl
 asl
 ldx pickMode
 beq :+
 ora #512
: tax
 jsr readMark
 lda gradeRecord
 beq go_fresh
 eor #$ffff
 sec
 adc #cap_gradeC+1
 msg 79,92
 lda stageRecord
 ldx #90*4
 ldy #$7064
 jsr value
 lda bestHi
 beq go_go
 set oam+388,$70a8
 set oam+390,$3c35
 bra go_go
go_fresh:
 panel 79,empty,98
go_go:
 lda pickMode
 beq :+
 panel 100,expert,136
 rtl
: panel 100,play,136
 rtl
go_locked:
 panel 80,locked,110
 rtl
crystals:
 .repeat 16,i
 .word 1 << i
 .endrepeat
.endproc

.proc arcadeScreen
 jsr clearPanel
 lda state
 cmp #9
 jeq go_stage
 cmp #12
 jeq go_ready
 cmp #11
 jeq go_final
 panel 0,arcades,20
 lda choice
 beq go_boss
 panel 9,survival,58
 panel 20,goSurvive,88
 panel 44,endlessTip,106
 ldx #1032
 bra go_board
go_boss:
 panel 9,gauntlet,58
 panel 20,goBattle,88
 panel 44,arcPlay,106
 ldx #1024
go_board:
 jsr readMark
 panel 68,highLabel,139
 lda stageRecord
 sta arcLow
 lda bestHi
 ldx #80*4
 ldy #$9b60
 jsr total
 panel 90,playHint,192
 rtl
go_final:
 lda variant
 cmp #1
 bne go_lost
 lda roundNo
 cmp #6
 bne go_lost
 panel 0,winner,24
 bra go_totals
go_lost:
 panel 0,lossTitle,24
go_totals:
 panel 20,stageNum,55
 lda roundNo
 cmp #100
 bcc :+
 lda #99
: pha
 set arcPos,$4778
 set arcTile,$3dd0
 ldx #30*4
 pla
 jsr two
 panel 32,runScore,96
 lda runScore
 sta arcLow
 lda runHi
 ldx #40*4
 ldy #$7060
 jsr total
 lda newBest
 beq :+
 panel 50,recordSet,144
 bra go_more
: panel 50,highLabel,144
go_more:
 lda stageRecord
 sta arcLow
 lda bestHi
 ldx #70*4
 ldy #$a060
 jsr total
 panel 80,runAgain,195
 rtl
go_ready:
 jsr showLaunch
 lda variant
 cmp #1
 bne :+
 panel 0,gauntlet,22
 panel 20,goBattle,78
 panel 44,arcPlay,97
 jmp go_go
: cmp #2
 bne :+
 panel 0,survival,22
 panel 20,goSurvive,78
 panel 44,endlessTip,97
 bra go_go
: lda room
 clc
 adc #cap_room0
 msg 0,22
 lda room
 bne :+
 panel 20,prepare,78
 panel 44,recharge,97
 bra go_go
: lda chapter
 clc
 adc #cap_quest1
 msg 20,78
 lda boss
 beq :+
 clc
 adc #cap_tell1-1
 msg 44,97
 bra go_go
: lda chapter
 clc
 adc #cap_learn1
 msg 44,97
go_go:
 lda variant
 cmp #3
 bne go_badge
 panel 108,chainHeart,115
 panel 68,expert,135
 bra go_time
go_badge:
 lda variant
 bne :+
 lda level
 beq :+
 panel 68,safeTitle,135
 bra go_launch
: panel 68,tag,135
go_time:
 set arcPos,$9878
 ldx #87*4
 jsr clockDigits
go_launch:
 panel 90,tapPad,192
 rtl
go_stage:
 lda variant
 cmp #1
 beq ordinary
 lda chapter
 asl
 tax
 lda room
 cmp f:finalRooms,x
 bne ordinary
 lda chapter
 clc
 adc #cap_ret0
 bra heading
finalRooms:.word 11,23,35,47,59
ordinary:
 lda room
 clc
 adc #cap_room0
heading:
 msg 0,19
 lda variant
 cmp #1
 beq go_bossWin
 lda clearRank
 beq go_safe
 eor #$ffff
 sec
 adc #cap_gradeC+1
 msg 20,48
 bra go_detail
go_safe:
 panel 20,safety,48
 bra go_detail
go_bossWin:
 panel 20,result,48
go_detail:
 lda newBest
 beq :+
 panel 34,recordSet,76
 bra go_score
: panel 34,runScore,76
go_score:
 lda points
 ldx #48*4
 ldy #$5c64
 jsr value
 lda perfect
 beq :+
 panel 55,bonusStar,108
: panel 66,chainLabel,122
 lda bestMult
 pha
 set arcPos,$8578
 set arcTile,$3dd0
 ldx #80*4
 pla
 jsr two
 lda variant
 cmp #1
 jeq go_rush
 lda clearRank
 beq go_noGoal
 cmp #4
 beq go_ace
 cmp #3
 bne go_goal
 lda perfect
 bne go_goal
 panel 110,sReq,156
 bra go_noGoal
go_goal:
 panel 110,reach,150
 lda bestAim
 ldx clearRank
 dex
 beq go_print
: clc
 adc bestAim
 dex
 bne :-
go_print:
 ldx #116*4
 ldy #$a064
 jsr value
 bra go_noGoal
go_ace:
 panel 110,ace,156
go_noGoal:
 panel 90,tryPad,191
 rtl
go_rush:
 panel 90,gauntlet,191
 rtl
.endproc
