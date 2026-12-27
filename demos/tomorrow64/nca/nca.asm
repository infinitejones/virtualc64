; FLUTTER - a neural cellular automaton living in a stock C64
; Each cell only sees its 3x3 neighbourhood and adds up nine learned table entries per output bit.
        .cpu "6502i"
res  = $02
row  = $03
col  = $04
ptr  = $05
np_  = $07
scr  = $09
clr  = $0b
hold = $0d
age  = $0e
rng  = $0f
cx_  = $11
cy_  = $12
frame= $13
auto = $14
mode = $15
tmp  = $16
fire = $17
idle = $18
wound= $19
dp   = $1a
wait_= $1c
last = $1d
screen = $0400
SX = 6
SY = 1

* = $0801
        .word (+), 2026
        .null $9e, format("%d", start)
+       .word 0
start   sei
        lda #$7f
        sta $dc0d
        sta $dd0d
        lda $dc0d
        lda $dd0d
        lda #$7f
        sta $dc00
        ldx #$ff
        txs
        lda #$35
        sta $01
        lda #0
        sta $d020
        sta $d021
        ldx #$1f
-       sta 2,x
        dex
        bpl -
        lda #1
        sta auto
        lda #$a5
        sta rng
        lda #20
        sta cx_
        lda #12
        sta cy_
        ldx #0
-       lda #0
        sta screen,x
        sta screen+$100,x
        sta screen+$200,x
        sta screen+$2f8,x
        lda #0
        sta state,x
        sta state+$100,x
        sta state+$200,x
        sta state+$300,x
        inx
        bne -
        ldx #0
-       lda glyphs,x
        sta $3000,x
        inx
        cpx #17*8
        bne -
        lda #$33            ; borrow the ROM letters for the caption
        sta $01
        ldx #0
-       lda $d000,x
        sta $3200,x
        lda $d100,x
        sta $3300,x
        inx
        bne -
        lda #$35
        sta $01
        ldx #39
-       lda text,x
        and #$3f
        clc
        adc #$40
        sta screen+24*40,x
        lda #11
        sta $d800+24*40,x
        dex
        bpl -
        lda #$1c
        sta $d018
        lda #$c8
        sta $d016
        lda #$1b
        sta $d011
        ; scalpel sprite
        ldx #62
-       lda #0
        sta $3400,x
        dex
        bpl -
        ldx #0
-       lda ring,x
        sta $3400,x
        inx
        cpx #48
        bne -
        lda #$d0
        sta screen+$3f8
        lda #1
        sta $d027
        lda #<irq
        sta $fffe
        lda #>irq
        sta $ffff
        lda #<rtin
        sta $fffa
        lda #>rtin
        sta $fffb
        lda #$f8
        sta $d012
        lda #1
        sta $d01a
        sta $d019
        jsr sow
        cli

main    jsr cuts
        jsr step
        jsr show
-       lda frame           ; five frames a step at most, so the growth can be watched
        sec
        sbc last
        cmp #5
        bcc -
        lda frame
        sta last
        jsr chkspc
        jmp main
        .include "../common/exit.inc"

sow     jsr wipe
        ldx #8              ; plant the seed: nine cells
-       ldy seedo,x
        lda seedt,x
        sta state+SEEDPOS,y
        dex
        bpl -
        lda #0
        sta age
        jmp redraw

; ---------------------------------------------------------------- one synchronous update
step    lda #0
        sta row
        lda #<(state)
        sta ptr
        lda #>(state)
        sta ptr+1
        lda #<(next+33)
        sta np_
        lda #>(next+33)
        sta np_+1
_row    ; patch the nine neighbour fetches for this row (ptr = row above, column 0 of border)
        .for r in range(3)  ; (rows are 32-byte aligned, so only the row offset can carry)
        clc
        lda ptr
        adc #r*32
        tax
        lda ptr+1
        adc #0
        .for k in range(3)
        stx n0+1+(r*3+k)*27
        sta n0+2+(r*3+k)*27
        inx
        .next
        .next
        clc
        lda ptr
        adc #<(dirty-state+33)
        sta _drd+1
        sta _dwr+1
        lda ptr+1
        adc #>(dirty-state+33)
        sta _drd+2
        sta _dwr+2
        ldy #GW-1
_col    sty col
_drd     lda dirty,y         ; nothing changed around here since last time: same answer as before
        beq _skip
        lda #0
_dwr     sta dirty,y
        jsr busy            ; anything alive around here?
        beq _w
        ldy col
        jsr cell
_w      ldy col
        sta (np_),y
_skip   dey
        bpl _col
        clc
        lda ptr
        adc #32
        sta ptr
        bcc +
        inc ptr+1
+       clc
        lda np_
        adc #32
        sta np_
        bcc +
        inc np_+1
+       inc row
        lda row
        cmp #GH
        bne _row
        inc age
        rts
busy    lda (ptr),y
        iny
        ora (ptr),y
        iny
        ora (ptr),y
        bne _y
        tya
        clc
        adc #30
        tay
        lda (ptr),y
        iny
        ora (ptr),y
        iny
        ora (ptr),y
        bne _y
        tya
        clc
        adc #30
        tay
        lda (ptr),y
        iny
        ora (ptr),y
        iny
        ora (ptr),y
_y      rts

; ---------------------------------------------------------------- commit and draw changes
show    lda #0
        sta row
        lda #<(state+33)
        sta ptr
        lda #>(state+33)
        sta ptr+1
        lda #<(next+33)
        sta np_
        lda #>(next+33)
        sta np_+1
        lda #<(screen+SY*40+SX)
        sta scr
        sta clr
        lda #>(screen+SY*40+SX)
        sta scr+1
        clc
        adc #$d4
        sta clr+1
_r      ldy #GW-1
_c      lda (np_),y
        cmp (ptr),y
        beq +
        sta (ptr),y
        tax
        lda tokchr,x
        sta (scr),y
        lda tokcol,x
        sta (clr),y
        jsr mark
+       dey
        bpl _c
        clc
        lda ptr
        adc #32
        sta ptr
        bcc +
        inc ptr+1
+       clc
        lda np_
        adc #32
        sta np_
        bcc +
        inc np_+1
+       clc
        lda scr
        adc #40
        sta scr
        sta clr
        bcc +
        inc scr+1
        inc clr+1
+       inc row
        lda row
        cmp #GH
        bne _r
        rts

; the 3x3 cells around this one must be looked at again
mark    tya
        clc
        adc ptr
        sta dp
        lda ptr+1
        adc #>(dirty-state)
        sta dp+1
        sec
        lda dp
        sbc #33
        sta dp
        bcs +
        dec dp+1
+       sty tmp
        lda #1
        .for o in [0,1,2,32,33,34,64,65,66]
        ldy #o
        sta (dp),y
        .next
        ldy tmp
        rts

; ---------------------------------------------------------------- damage
cuts    lda auto
        beq _man
        lda age
        cmp #60             ; grown: now hurt it, differently each time
        bcc _x
        lda #0
        sta age
        inc wound
        lda wound
        cmp #6
        bne _w
        lda #0              ; sometimes only a scrap survives
        sta wound
        jmp sow
_w      tax
        lda woundx,x
        sta cx_
        lda woundy,x
        sta cy_
        jmp cut
_man    lda fire
        beq _x
        lda #0
        sta fire
        jmp cut
_x      rts
woundx  .byte 0, 12, 27, 20, 14, 26
woundy  .byte 0, 7, 16, 6, 16, 8
wipe    ldx #0
        txa
-
        .for p in range(3)
        sta state+p*256,x
        .next
        inx
        bne -
        rts
; remove a disc of cells around the cursor
cut     ldx #48
_l      lda cutx,x
        clc
        adc cx_
        sec
        sbc #SX
        cmp #GW
        bcs _n
        sta tmp
        lda cuty,x
        clc
        adc cy_
        sec
        sbc #SY
        cmp #GH
        bcs _n
        tay
        lda rl,y
        clc
        adc tmp
        sta ptr
        lda rh,y
        adc #0
        sta ptr+1
        ldy #0
        tya
        sta (ptr),y
_n      dex
        bpl _l
redraw  ldx #0              ; force every changed cell to be drawn
-
        .for p in range(3)
        lda state+p*256,x
        sta next+p*256,x
        lda #1
        sta dirty+p*256,x
        .next
        inx
        bne -
        lda #0
        sta row
        lda #<(state+33)
        sta ptr
        lda #>(state+33)
        sta ptr+1
        lda #<(screen+SY*40+SX)
        sta scr
        sta clr
        lda #>(screen+SY*40+SX)
        sta scr+1
        clc
        adc #$d4
        sta clr+1
_r      ldy #GW-1
-       lda (ptr),y
        tax
        lda tokchr,x
        sta (scr),y
        lda tokcol,x
        sta (clr),y
        dey
        bpl -
        clc
        lda ptr
        adc #32
        sta ptr
        bcc +
        inc ptr+1
+       clc
        lda scr
        adc #40
        sta scr
        sta clr
        bcc +
        inc scr+1
        inc clr+1
+       inc row
        lda row
        cmp #GH
        bne _r
        rts
rl      .byte <(state+33+range(GH)*32)
rh      .byte >(state+33+range(GH)*32)
cutx    .char [-3,-2,-1,0,1,2,3]..[-3,-2,-1,0,1,2,3]..[-3,-2,-1,0,1,2,3]..[-3,-2,-1,0,1,2,3]..[-3,-2,-1,0,1,2,3]..[-3,-2,-1,0,1,2,3]..[-3,-2,-1,0,1,2,3]
cuty    .char [-3,-3,-3,-3,-3,-3,-3]..[-2,-2,-2,-2,-2,-2,-2]..[-1,-1,-1,-1,-1,-1,-1]..[0,0,0,0,0,0,0]..[1,1,1,1,1,1,1]..[2,2,2,2,2,2,2]..[3,3,3,3,3,3,3]

irq     pha
        txa
        pha
        lda #1
        sta $d019
        inc frame
        lda $dc00
        and #$1f
        eor #$1f
        beq _pos
        ldx #0
        stx auto
        ldx hold
        beq _go
        dec hold
        jmp _btn
_go     ldx #3
        stx hold
        lsr
        bcc +
        ldx cy_
        cpx #SY
        beq +
        dec cy_
+       lsr
        bcc +
        ldx cy_
        cpx #SY+GH-1
        beq +
        inc cy_
+       lsr
        bcc +
        ldx cx_
        cpx #SX
        beq +
        dec cx_
+       lsr
        bcc _btn
        ldx cx_
        cpx #SX+GW-1
        beq _btn
        inc cx_
_btn    lda $dc00
        and #$10
        bne _pos
        lda #1
        sta fire
_pos    lda auto
        eor #1
        sta $d015
        lda #0
        sta $d010
        lda cx_
        asl
        asl
        asl
        bcc +
        inc $d010
+       clc
        adc #16
        sta $d000
        bcc +
        lda #1
        sta $d010
+       lda cy_
        asl
        asl
        asl
        clc
        adc #46
        sta $d001
        pla
        tax
        pla
rtin    rti
ring    .byte 0,$7e,0, 1,$81,$80, 2,0,$40, 4,0,$20, 4,0,$20, 8,0,$10, 8,0,$10, 8,$18,$10
        .byte 8,$18,$10, 8,0,$10, 8,0,$10, 4,0,$20, 4,0,$20, 2,0,$40, 1,$81,$80, 0,$7e,0
        .enc "screen"
text    .text " joystick: aim   fire: cut   it heals.  "[:40]
        .enc "none"
        .include "data.inc"
        .include "cell.inc"
        .align 256
state   .fill 1024
next    .fill 1024
dirty   .fill 1024
        .cerror * > $3000, "low part too long ", *
* = $3600
        .include "rule.inc"
        .cerror * > $c000
