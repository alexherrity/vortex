.macro asr n
 .repeat n
 cmp #$8000
 ror
 .endrepeat
.endmacro
.macro magnitude
 .local positive
 bpl positive
 neg
positive:
.endmacro
.macro decnz addr
 .local skip
 lda addr
 beq skip
 dec addr
skip:
.endmacro
.macro say msg,n
 set textid,.ident(.concat("cap_",.string(msg)))
 set caption,n
.endmacro
.proc nextskin
 stz layer
 lda stage
 inc
 and #7
 sta stage
 set stream,8
 rts
.endproc
; Two alternating SRAM pages. Commit stamp is always written last.
.proc restore
 ldx #0
 jsr read
 ldx #64
 jsr read
 rts
read:
 lda f:$700000,x
 cmp #$5ef4
 jne fail
 phx
 ldy #2
 lda #$2973
: eor f:$700002,x
 asl
 adc #0
 inx
 inx
 iny
 iny
 cpy #60
 bcc :-
 cmp f:$700002,x
 beq :+
 plx
 rts
: plx
 lda f:$700004,x
 cmp #60
 jcs fail
 lda f:$700006,x
 cmp #61
 jcs fail
 lda f:$700002,x
 cmp slot
 jcc fail
 sta slot
 lda f:$700004,x
 sta saved
 lda f:$700006,x
 sta bestRoom
 lda f:$700008,x
 sta falls
 lda f:$70000a,x
 sta seconds
 lda f:$70000c,x
 sta found
 lda f:$70000e,x
 sta quiet
 lda f:$700010,x
 sta record
 lda f:$70001a,x
 sta selectChapter
 lda f:$70001c,x
 sta rushBest
 lda f:$70001e,x
 cmp #$0201
 bne :+
 lda f:$700022,x
 and #1
 sta fxMute
 lda f:$700024,x
 and #1
 sta level
 lda f:$700026,x
 sta bestChain
 lda f:$700028,x
 sta medal
 lda f:$70002a,x
 sta deepCount
 lda f:$70002c,x
 sta orbitSave
 lda f:$70002e,x
 sta stepSave
 lda f:$700030,x
 sta routeSave
 lda f:$700032,x
 sta softRun
: .repeat 4,i
 lda f:$700012+2*i,x
 sta starbits+2*i
 .endrepeat
fail:rts
fail2:rts
.endproc
.proc save
 lda variant
 beq :+
 rts
:
 inc slot
 lda slot
 and #1
 .repeat 6
 asl
 .endrepeat
 tax
 lda #0
 sta f:$700000,x
 lda slot
 sta f:$700002,x
 lda saved
 sta f:$700004,x
 lda bestRoom
 sta f:$700006,x
 lda falls
 sta f:$700008,x
 lda seconds
 sta f:$70000a,x
 lda found
 sta f:$70000c,x
 lda quiet
 sta f:$70000e,x
 lda record
 sta f:$700010,x
 lda selectChapter
 sta f:$70001a,x
 lda rushBest
 sta f:$70001c,x
 lda #$0201
 sta f:$70001e,x
 ; Previous cartridges read 1 as SNES prompts. Ignore their label setting on load.
 lda #1
 sta f:$700020,x
 lda fxMute
 sta f:$700022,x
 lda level
 sta f:$700024,x
 lda bestChain
 sta f:$700026,x
 lda medal
 sta f:$700028,x
 lda deepCount
 sta f:$70002a,x
 lda orbitSave
 sta f:$70002c,x
 lda stepSave
 sta f:$70002e,x
 lda routeSave
 sta f:$700030,x
 lda softRun
 sta f:$700032,x
 .repeat 4,i
 lda starbits+2*i
 sta f:$700012+2*i,x
 .endrepeat
 phx
 ldy #2
 lda #$2973
: eor f:$700002,x
 asl
 adc #0
 inx
 inx
 iny
 iny
 cpy #60
 bcc :-
 sta f:$700002,x
 plx
 lda #$5ef4
 sta f:$700000,x
 rts
.endproc
.proc inputMenu
 ; Y holds the number of choices
 sty len
 lda edge
 bit #$0f00
 beq local_done
 lda state
 cmp #5
 beq :+
 set sound,3
: lda edge
 bit #$0a00
 beq local_next
 dec choice
 bpl local_done
 lda len
 dec
 sta choice
 rts
local_next:
 inc choice
 lda choice
 cmp len
 bcc local_done
 stz choice
local_done:rts
.endproc
.proc controller
 stz sound
 lda options
 beq :+
 jsl helpInput
 rts
: lda edge
 bit #$0040
 beq :+
 lda quiet
 eor #1
 sta quiet
 .if ::SPCSIZE
 beq :+
 jsr musicStop
 .endif
:
 lda state
 cmp #9
 bcc :+
 jsl arcControl
 lda state
 cmp #1
 jeq game
 jmp music
: lda state
 jeq title
 cmp #3
 jeq pause
 cmp #4
 jeq atlas
 cmp #5
 jeq player
 cmp #8
 jeq results
 cmp #6
 jcs ending
 lda edge
 bit #$2000
 jne home
 bit #$1000
 beq local_run
 lda state
 sta previous
 set state,3
 set paused,1
 .if ::SPCSIZE
 lda motif
 pha
 jsr musicStop
 pla
 sta motif
 .endif
 stz choice
 rts
local_run:
 lda free
 jne game
 lda level
 beq :+
 set trial,1
 set softRun,1
: jsl arcTick
 inc frames
 lda frames
 cmp #60
 bcc :+
 stz frames
 inc seconds
: jmp game
home:
 lda variant
 beq :+
 jsr start
 jsr restore
 jmp idle
: jsr save
 jsr start
idle:
 inc age
 inc phase
 inc phase
 inc phase
 lda age
 lsr
 and #255
 asl
 tax
 lda sine,x
 asl
 asl
 clc
 adc #112*16
 sta cy
 lda objX
 sec
 sbc #3
 cmp #65*16
 bcs :+
 lda #185*16
: sta objX
 set charge,29
 jmp music
title:
 lda edge
 bit #$2000
 jne help
 ldy #6
 jsr inputMenu
 lda edge
 bit #$1080
 beq idle
 lda choice
 cmp #1
 beq wild
 cmp #2
 beq map
 cmp #5
 jeq songs
 cmp #4
 jeq sprint
 cmp #3
 bne :+
 stz choice
 set state,10
 rts
: stz revive
 lda saved
 bne :+
 stz falls
 stz seconds
 stz frames
 stz selectChapter
 stz softRun
: set restoreRoom,1
 lda saved
 sta room
 launchRoom:
 jsr initRoom
 jmp game
results:
 lda edge
 bit #$2000
 jne home
 bit #$1080
 bne sprint
 rts
sprint:
 jsr start
 jsr rushStart
 bra commonFree
wild:
 jsr start
commonFree:
 set free,1
 set state,2
 stz dives
 stz score
 stz pearls
 stz layer
 jmp game
map:
 stz choice
 stz selected
 stz pickMode
 set state,4
 rts
songs:
 stz choice
 stz quiet
 set state,5
 rts
player:
 lda edge
 bit #$3000
 jne home
 ldy #8
 jsr inputMenu
 lda choice
 sta stage
 jmp idle
atlas:
 jsl selectRoom
 lda edge
 bit #$2000
 jne home
 bit #$0c00
 beq :+
 ldy #5
 jsr inputMenu
: lda edge
 bit #$1080
 jeq idle
 lda choice
 asl
 tax
 lda selected
 cmp bestRoom
 beq :+
 jcs idle
: pha
 jsr save
 pla
 sta room
 lda pickMode
 sta variant
 stz revive
 stz falls
 stz seconds
 stz frames
 lda room
 sta selectChapter
 stz softRun
 stz restoreRoom
 jmp launchRoom
chapters:.word 0,12,24,36,48
pause:
 ldy #5
 jsr inputMenu
 lda edge
 bit #$2000
 jne home
 bit #$1000
 bne local_do
 bit #$0080
 beq local_remain
local_do:
 lda choice
 cmp #4
 jeq help
 cmp #3
 jeq home
 cmp #2
 bne :+
 lda quiet
 eor #1
 sta quiet
 .if ::SPCSIZE
 beq local_remain
 jsr musicStop
 .endif
 rts
: stz paused
 lda choice
 beq local_resume
 stz restoreRoom
 stz revive
 lda rush
 jne sprint
 lda free
 jne wild
 lda variant
 beq :+
 cmp #3
 beq :+
 jsl startTrial
 jmp music
: jmp launchRoom
local_resume:
 lda previous
 sta state
local_remain:rts
help:
 set options,1
 rts
ending:
 inc credit
 lda state
 cmp #7
 beq local_credits
 lda credit
 cmp #70
 bcc local_fall
 lda pad
 bit #$80
 bne local_fall
 set state,7
 stz credit
 set sound,10
local_credits:
 decnz charge
 lda edge
 bit #$1000
 jne map
 bit #$2000
 jne home
 inc phase
 jmp music
local_fall:
 inc spin
 lda spin
 cmp #640
 bcc :+
 stz spin
: inc depth
 inc phase
 inc phase
 jmp music
.endproc
