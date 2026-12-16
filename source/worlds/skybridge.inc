; Bank zero shims, DB remains zero.
.proc nextSegment
 jsr newWave
 rtl
.endproc
.proc dropSun
 jsr release
 rtl
.endproc
.proc pain
 jsr harm
 rtl
.endproc
.proc spell
 jsr write
 rtl
.endproc
.proc showGlobe
 ldx tickBank
 byteA
 lda #112
 sta tm+16,x
 sta tm+19,x
 ; HDMA A, window edges, M7X, inner window, H and V, layer enables.
 byteA
 stz $211f
 stz $211f
 stz $2120
 stz $2120
 stz $211c
 stz $211c
 stz $211d
 stz $211d
 stz $211e
 set $211e,1
 set $2123,11
 set $212e,1
 set $4320,$41
 set $4321,$26
 set $4330,2
 set $4331,$1f
 set $4340,$41
 set $4341,$28
 lda pageBank
 sta $4317
 sta $4327
 sta $4347
 sta $4367
 stz $4357
 set $420c,$fe
 rts
.endproc
.proc sight
 jsr thread
 rtl
.endproc
.proc storeSettings
 jsr save
 rtl
.endproc

.proc arcNext
 jsr advance::nextRoom
 rtl
.endproc
.proc arcLaunch
 jsr initRoom
 rtl
.endproc
.proc arcHome
 jsr start
 jsr restore
 rtl
.endproc
