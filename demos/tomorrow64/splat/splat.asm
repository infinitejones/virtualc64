; SPLAT - a trained 3D Gaussian splat model, rotated and splatted live on a stock C64
        .cpu "6502i"
zx   = $02
zp0  = $03
k_   = $04
amp  = $05
t_   = $06
zz   = $07
p1   = $08
dst  = $0a
az   = $0c          ; 8.8, high byte 0..127
el   = $0e
frame= $10
bank = $11
odd  = $12
w_   = $13
prf  = $14
bufp = $16
cnt  = $18
idle = $19
slot = $80
screen = $5c00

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
        lda #$35
        sta $01
        ldx #$ff
        txs
        lda #0
        sta $d011
        sta $d020
        sta $d021
        ldx #0              ; tables travel in the bitmap area, move them out of the way
-
        .for p in range((mv2-mv1+255)/256)
        lda mv1+p*256,x
        sta $0200+p*256,x
        .next
        .for p in range((mvend-mv2+255)/256)
        lda mv2+p*256,x
        sta $e000+p*256,x
        .next
        inx
        beq +
        jmp -
+       jsr genrows
        lda #0
        ldx #$7d
-       sta 2,x
        dex
        bpl -
        tax                 ; clear both bitmaps and flags
        lda #$40
        sta dst+1
        ldy #0
-       tya
-       sta (dst),y
        iny
        bne -
        inc dst+1
        ldx dst+1
        cpx #$80
        bne --
        ldx #0
-       lda #0
        sta $db00,x
        sta screen+$300,x
        lda #$bf            ; 01 = dark grey, 10 = light grey ... 11 = white in colour RAM
        sta screen,x
        sta screen+$100,x
        sta screen+$200,x
        lda #1
        sta $d800,x
        sta $d900,x
        sta $da00,x
        inx
        bne -
        lda #0              ; the "touched" flags live in the top two rows: keep them black
        ldx #79
-       sta screen,x
        sta $d800,x
        dex
        bpl -
        lda $dd00
        and #$fc
        ora #2
        sta $dd00
        lda #$78            ; screen $5c00, bitmap $6000
        sta $d018
        lda #$d8
        sta $d016
        lda #1
        sta idle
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
        lda #$3b
        sta $d011
        cli

main    jsr clear
        jsr setup
        jsr draw
        jsr blit0
        jsr flipbank
        lda bank
        bne +
        ldx #$70
        jmp _flip
+       ldx #$78
_flip   lda frame           ; swap in the lower border
-       cmp frame
        beq -
        stx $d018
        lda bank
        eor #1
        sta bank
        jsr chkspc
        jmp main
        .include "../common/exit.inc"

; ---------------------------------------------------------------- unroll the splatter:
; for each footprint and sub-pixel phase, 48 rows of  ldx slot / (lda prof,x / adc buf,y / sta buf,y)*w
genrows lda #0
        sta cnt
_v      ldx cnt
        lda vL,x
        sta dst
        lda vH,x
        sta dst+1
        lda vP,x
        sta prf+1
        lda vW,x
        sta w_
        lda #<buf
        sta bufp
        lda #>buf
        sta bufp+1
        lda #slot
        sta zz
_row    lda #$a6            ; ldx zp
        jsr put
        lda zz
        jsr put
        ldx #0
_px     lda #$bd            ; lda prof+i,x
        jsr put
        txa
        jsr put
        lda prf+1
        jsr put
        lda #$79            ; adc buf,y
        jsr put
        jsr putb
        lda #$99            ; sta buf,y
        jsr put
        jsr putb
        inx
        cpx w_
        bne _px
        clc
        lda bufp
        adc #48
        sta bufp
        bcc +
        inc bufp+1
+       inc zz
        lda zz
        cmp #slot+48
        bne _row
        lda #$60
        jsr put
        inc cnt
        lda cnt
        cmp #8
        bne _v
        rts
putb    txa
        clc
        adc bufp
        php
        jsr put
        plp
        lda bufp+1
        adc #0
put     ldy #0
        sta (dst),y
        inc dst
        bne +
        inc dst+1
+       rts
vL      .byte <ROW00, <ROW01, <ROW10, <ROW11, <ROW20, <ROW21, <ROW30, <ROW31
vH      .byte >ROW00, >ROW01, >ROW10, >ROW11, >ROW20, >ROW21, >ROW30, >ROW31
vP      .byte >prof00, >prof01, >prof10, >prof11, >prof20, >prof21, >prof30, >prof31
vW      .byte 3,3,5,5,7,7,9,9

; ---------------------------------------------------------------- per frame constants
; product a*c/128 = f(a+c) - f(a-c), so a constant factor is just an address offset
setup   sei
        lda az+1
        sta t_
        lda el
        cli
        tax
        lda sin,x           ; sin(elevation)
        ldy #0
        jsr ops
        txa
        clc
        adc #64
        tax
        lda sin,x
        ldy #2
        jsr ops             ; cos(elevation)
        lda t_
        asl
        tax
        lda sin,x
        ldy #4
        jsr ops             ; sin(azimuth)
        lda t_
        asl
        clc
        adc #64
        tax
        lda sin,x
        ldy #6
        jsr ops             ; cos(azimuth)
        lda t_
        and #2
        sta odd
        lda t_
        lsr
        lsr
        tax
        lda wtL,x
        sta wA
        lda wtH,x
        sta wA+1
        inx
        txa
        and #31
        tax
        lda wtL,x
        sta wB
        lda wtH,x
        sta wB+1
        .for c in range(4)
        lda wA
        sta cls[c].wa+1
        lda wA+1
        sta cls[c].wa+2
        lda wB
        sta cls[c].wb+1
        lda wB+1
        sta cls[c].wb+2
        lda opt+0
        sta cls[c].se1+1
        lda opt+1
        sta cls[c].se2+1
        lda opt+2
        sta cls[c].ce1+1
        lda opt+3
        sta cls[c].ce2+1
        lda opt+4
        sta cls[c].sa1+1
        sta cls[c].sb2+1
        lda opt+5
        sta cls[c].sa2+1
        sta cls[c].sb1+1
        lda opt+6
        sta cls[c].ca1+1
        sta cls[c].cb1+1
        lda opt+7
        sta cls[c].ca2+1
        sta cls[c].cb2+1
        .next
        rts
ops     sta opt,y
        eor #$ff
        clc
        adc #1
        sta opt+1,y
        rts
opt     .fill 8,0
wA      .word 0
wB      .word 0

; ---------------------------------------------------------------- the splatter
SPLATS  .macro n, c, w, last, r0L, r0H, r1L, r1H, kt
loop    ldy k_
        cpy #\last
        bcc +
        jmp done
+       inc k_
wa      lda wt0,y           ; brightness of this splat seen from this side
        ldx odd
        beq +
        clc
wb      adc wt0,y
        lsr
+       cmp #0
        beq loop            ; hidden: costs nothing more
        sta amp
        ldx PZ,y
        sec
sa1     lda sqF,x
sa2     sbc sqF,x
        sta t_
        sec
cb1     lda sqF,x
cb2     sbc sqF,x
        sta zz
        ldx PX,y
        sec
sb1     lda sqF,x
sb2     sbc sqF,x
        clc
        adc zz
        clc
        adc #128
        sta zz              ; depth after azimuth, needed for the tilt
        sec
ca1     lda sqF,x
ca2     sbc sqF,x
        clc
        adc t_
        clc
        adc #BX
        lsr
        sta t_              ; x in half pixels
        ldx zz
        sec
se2     lda sqF,x
se1     sbc sqF,x
        sta zz
        ldx PY,y
        sec
ce1     lda sqF,x
ce2     sbc sqF,x
        clc
        adc zz
        eor #$ff
        sec
        adc #BY
        lsr
        lsr
        tax                 ; row
        lda amp
        bcc +
        ora #16
+       tay
        .for i in range(\w)
        lda \kt+i*32,y
        sta slot-\w/2+i,x
        .next
        lsr t_
        bcs sub1
        lda \r0L-\w/2,x
        sta go+1
        lda \r0H-\w/2,x
        sta go+2
        lda \r0L-\w/2+\w,x
        sta p1
        lda \r0H-\w/2+\w,x
        jmp both
sub1    lda \r1L-\w/2,x
        sta go+1
        lda \r1H-\w/2,x
        sta go+2
        lda \r1L-\w/2+\w,x
        sta p1
        lda \r1H-\w/2+\w,x
both    sta p1+1
        ldy #0
        lda #$60            ; plant an RTS after the last row we want
        sta (p1),y
        lda t_
        sec
        sbc #\w/2
        tay
        clc
go      jsr $ffff
        ldy #0
        lda #$a6
        sta (p1),y
        jmp loop
done
        .endm

draw    lda #0
        sta k_
c0      SPLATS 0, 0, 3, CEND0, ra00L, ra00H, ra01L, ra01H, kt0_0
c1      SPLATS 1, 1, 5, CEND1, ra10L, ra10H, ra11L, ra11H, kt1_0
c2      SPLATS 2, 2, 7, CEND2, ra20L, ra20H, ra21L, ra21H, kt2_0
c3      SPLATS 3, 3, 9, CEND3, ra30L, ra30H, ra31L, ra31H, kt3_0
        rts
cls     = [c0, c1, c2, c3]

; ---------------------------------------------------------------- 50 Hz
irq     pha
        txa
        pha
        lda #1
        sta $d019
        inc frame
        lda $dc00
        and #$1f
        eor #$1f
        beq _none
        ldx #0
        stx idle
        lsr
        bcc +
        ldx el
        cpx #11
        beq +
        inc el
+       lsr
        bcc +
        ldx el
        cpx #256-11
        beq +
        dec el
+       lsr
        bcc +
        ldx #256-1
        ldy #0
        jsr spin
+       lsr
        bcc _end
        jsr spinr
        jmp _end
_none   lda idle
        beq _end
        jsr spinr
        lda frame           ; gentle nod
        lsr
        bcc _end
        inc nod
        ldx nod
        lda sin,x
        lsr
        lsr
        lsr
        lsr
        sec
        sbc #8
        sta el
_end    pla
        tax
        pla
rtin    rti
spin    pha
        sec
        lda az
        sbc #96
        sta az
        lda az+1
        sbc #0
        and #127
        sta az+1
        pla
        rts
spinr   pha
        clc
        lda az
        adc #96
        sta az
        lda az+1
        adc #0
        and #127
        sta az+1
        pla
        rts
nod     .byte 0
        .include "data.inc"
        .include "code.inc"
        .align 256
buf     .fill 48*48
        .cerror * > $4000, "too big ", *
* = $4000
        .include "moved.inc"
