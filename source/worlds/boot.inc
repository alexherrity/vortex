.proc audioBoot
: lda $2140
 cmp #$bbaa
 bne :-
 set $2142,$0200
 set $2140,$01cc
 byteA
: lda $2140
 cmp #$cc
 bne :-
 ldx #0
@next:
 lda f:$778000,x
 sta $2141
 txa
 sta $2140
: cmp $2140
 bne :-
 inx
 cpx #SPCSIZE
 bne @next
 stz $2141
 stz $2142
 set $2143,2
 txa
 inc
 inc
 sta $2140
: cmp $2140
 bne :-
: lda $2140
 bne :-
 wordA
 rts
.endproc
