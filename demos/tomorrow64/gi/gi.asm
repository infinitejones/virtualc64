; RADIANCE - 2D global illumination on a stock C64
; Holographic Radiance Cascades (2025) with multi-bounce feedback. See gen.py and ../README.md
        .cpu "6502i"
zt   = $02
zp1  = $04
zp2  = $06
ptr  = $08
src  = $0a
cnt  = $0c
q_   = $0d
n_   = $0e
c_   = $0f
k_   = $10
j_   = $11
L_   = $12
m_   = $13
st_  = $14
y_   = $15
a_   = $16
ulp  = $17
lt   = $19          ; which light
t_   = $1a
op   = $1b
walk = $1d
frame= $1f
lxs  = $20          ; light positions (2) as the solver sees them
lys  = $22
lxt  = $24          ; light positions wanted by the interrupt
lyt  = $26
manual = $28
px   = $29          ; 8.8 joystick lamp
py   = $2b
ph1  = $2d
ph2  = $2f
ax   = $31
ay   = $32
passes = $33
uvp  = $34
back = $36          ; high byte of the screen being drawn

mapbuf = FR

* = $0200
raycode .fill 128
radidx  .fill 64
zeros   .fill 64
        .align 64
        .include "tabs.inc"
        .cerror * > $0700
* = $0801
        .word (+), 2026
        .null $9e, format("%d", start)
+       .word 0
start   jmp init

        .include "gen.inc"

init    sei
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
        lda #$0b
        sta $d011
        lda #0
        sta $d020
        sta $d021
        lda #9
        sta $d022
        lda #8
        sta $d023
        lda #$d8
        sta $d016
        lda $dd00
        and #$fc
        sta $dd00
        lda #$02            ; screen $c000, chars $c800
        sta $d018
        ldx #0
-
        .for p in range(8)
        lda chsrc+p*256,x
        sta charset+p*256,x
        .next
        inx
        bne -
        ; clear all working RAM
        ldx #0
        txa
-
        .for p in range(2,7)
        sta p*256,x
        .next
        inx
        bne -
        lda #<bss
        sta ptr
        lda #>bss
        sta ptr+1
        ldy #0
        tya
-       sta (ptr),y
        iny
        bne -
        inc ptr+1
        ldx ptr+1
        cpx #>(bss1end+255)
        bne -
        ldx #0
        txa
-
        .for p in range($e0,$ff)
        sta p*256,x
        .next
        inx
        bne -
        ldx #0
-       lda #15
        sta $d800,x
        sta $d900,x
        sta $da00,x
        sta $db00,x
        lda #0
        sta screen,x
        sta screen+$100,x
        sta screen+$200,x
        sta screen+$300,x
        .for p in range(4)
        sta screen+$400+p*256,x
        .next
        inx
        bne -
        ; wall colours
        ldx #NWC-1
-       lda wcL,x
        sta ptr
        lda wcH,x
        ora #$d8
        sta ptr+1
        ldy #0
        lda #11
        sta (ptr),y
        dex
        cpx #$ff
        bne -
        ldx #63
        lda #0
-       sta radidx,x
        sta tab0,x
        dex
        bpl -
        ldx #$34
        lda #0
-       sta zt,x
        dex
        bpl -
        lda #>(screen+$400)
        sta back
        lda #>undo
        sta ulp+1
        lda #>undov
        sta uvp+1
        lda #20
        sta px+1
        lda #12
        sta py+1
        jsr trace           ; build ray hits for the static room (4 quadrants)
        lda #<irq
        sta $fffe
        lda #>irq
        sta $ffff
        lda #<rtin
        sta $fffa
        lda #>rtin
        sta $fffb
        lda #$fa
        sta $d012
        lda #1
        sta $d01a
        sta $d019
        lda #$1b
        sta $d011
        cli

main    ; one full light-transport update; each quadrant is re-solved with the newest light
        jsr bounceupd
        jsr updtabs
        jsr movelights
        jsr mergeR
        jsr mergeL
        jsr show
        jsr mergeD
        jsr mergeU
        jsr show
        lda #1
        sta passes
        jsr chkspc
        jmp main
        .include "../common/exit.inc"

show    jsr resolve
        ; walls
        ldx #NWC-1
-       lda wcL,x
        sta ptr
        lda wcH,x
        ora back
        sta ptr+1
        ldy wcI,x
        lda radidx,y
        cmp #WALLCH2
        bcc +
        lda #WALLCH2-1
+       clc
        adc #WALLCH
        ldy #0
        sta (ptr),y
        dex
        cpx #$ff
        bne -
        ; lamps
        ldx #1
_l      ldy lys,x
        clc
        lda rowL,y
        adc lxs,x
        sta ptr
        lda rowH,y
        adc back
        sta ptr+1
        lda #LAMPCH
        ldy #0
        sta (ptr),y
        iny
        sta (ptr),y
        ldy #40
        sta (ptr),y
        iny
        sta (ptr),y
        dex
        bpl _l
        jmp flip
WALLCH2 = 30

; every wall face re-emits what fell on it last time round: infinite bounces, one per update
bounceupd
        lda #0
        sta radidx
        lda #31
        sta radidx+62
        lda #22
        sta radidx+63
        ldx #NW-1           ; the last id is the hidden inside of thick walls
_l      lda smpL,x
        sta ptr
        lda smpH,x
        sta ptr+1
        ldy #0
        clc
        lda (ptr),y
        .for i in range(3)
        tay
        lda ptr+1
        adc #4
        sta ptr+1
        tya
        ldy #0
        adc (ptr),y
        bcs _sat
        .next
        bcc +
_sat    lda #255
+       tay
        lda bounce,y
        sta radidx,x
        dex
        bne _l
        rts

; ---------------------------------------------------------------- quadrant parameters
setq    ; X = quadrant 0..3 (R,L,D,U)
        stx q_
        cpx #2
        bcs _v
        lda #25
        sta m_
        rts
_v      lda #40
        sta m_
        rts
faceL_  .byte <faceR, <faceL, <faceD, <faceU
faceH_  .byte >faceR, >faceL, >faceD, >faceU
sqL     .byte <SR, <SL, <SD, <SU
sqH     .byte >SR, >SL, >SD, >SU
sbL     .word sbRL, sbLL, sbDL, sbUL
sbH     .word sbRH, sbLH, sbDH, sbUH
baseqn  ; ptr = S base for quadrant q_, level n_
        lda q_
        asl
        tax
        lda sbL,x
        sta src
        lda sbL+1,x
        sta src+1
        ldy n_
        lda (src),y
        pha
        lda sbH,x
        sta src
        lda sbH+1,x
        sta src+1
        lda (src),y
        sta ptr+1
        pla
        sta ptr
        rts
getnc   ldy n_
        ldx q_
        cpx #2
        bcs +
        lda ncH,y
        rts
+       lda ncV,y
        rts

; ---------------------------------------------------------------- trace the static room
; For every probe that matters and every direction, a small unrolled ray is generated on the
; fly and run for a whole row/column of probes at once.
trace   ldx #0
_q      jsr setq
        jsr orient
        lda #0
        sta n_
_n      ldx n_
        lda pow2,x
        sta L_
        jsr baseqn
        lda #0
        sta c_
_c      lda n_
        cmp #NLEV
        beq _do
        lda c_
        lsr
        bcc _nextc
_do     ldx n_
        lda ofsL,x
        sta op
        lda ofsH,x
        sta op+1
        lda #0
        sta k_
_k      jsr mkray
        jsr raycode
        clc
        lda ptr
        adc m_
        sta ptr
        bcc +
        inc ptr+1
+       clc
        lda op
        adc L_
        sta op
        bcc +
        inc op+1
+       lda n_
        beq _nextc          ; level 0 has a single, shared segment
        inc k_
        lda L_
        cmp k_
        bcs _k
_nextc  inc c_
        jsr getnc
        cmp c_
        bne _c
        inc n_
        lda n_
        cmp #NLEV+1
        bne _n
        ldx q_
        inx
        cpx #4
        beq _done
        jmp _q
_done   ; the oriented map shared memory with the results: wipe it
        ldx #0
        txa
-
        .for p in range(16)
        sta FR+p*256,x
        .next
        inx
        bne -
        rts
pow2    .byte 1,2,4,8,16

; ldx #m-1 / loop: (lda map+..,x / bne hit)*L / hit: sta dest,x / dex / bpl loop / rts
mkray   lda #$a2
        sta raycode
        ldx m_
        dex
        stx raycode+1
        ldx #2
        ldy #0
        ; first map column = c*L
        lda c_
        sta t_
        ldy n_
        beq +
-       asl t_
        dey
        bne -
+       ldy #0              ; step
_s      sty j_
        lda (op),y
        sta zt              ; signed offset
        ldy #0
        lda zt
        bpl +
        dey
+       sty zt+1
        lda t_
        clc
        adc j_
        tay
        lda #$bd
        sta raycode,x
        lda q_
        cmp #2
        bcs _mv
        lda mapHL,y
        clc
        adc zt
        sta raycode+1,x
        lda mapHH,y
        adc zt+1
        jmp _mc
_mv     lda mapVL,y
        clc
        adc zt
        sta raycode+1,x
        lda mapVH,y
        adc zt+1
_mc     sta raycode+2,x
        lda #$d0
        sta raycode+3,x
        ; branch distance = 5*(L-1-j)
        lda L_
        clc
        sbc j_
        sta zt
        asl
        asl
        adc zt
        sta raycode+4,x
        txa
        clc
        adc #5
        tax
        ldy j_
        iny
        cpy L_
        bne _s
        lda #$9d
        sta raycode,x
        lda ptr
        sta raycode+1,x
        lda ptr+1
        sta raycode+2,x
        lda #$ca
        sta raycode+3,x
        lda #$30            ; bmi +3
        sta raycode+4,x
        lda #3
        sta raycode+5,x
        lda #$4c
        sta raycode+6,x
        lda #<(raycode+2)
        sta raycode+7,x
        lda #>(raycode+2)
        sta raycode+8,x
        lda #$60
        sta raycode+9,x
        rts

; copy the room into mapbuf, turned so that +a is "forward" for this quadrant
orient  ldx #0
        txa
-
        .for p in range(12)
        sta mapbuf+p*256,x
        .next
        inx
        bne -
        lda #0
        sta y_
_y      ldy y_
        clc
        lda rowL,y
        adc #<room
        sta src
        lda rowH,y
        adc #>room
        sta src+1
        lda #0
        sta a_
_x      ldy a_
        lda (src),y
        beq _nx
        sta t_
        lda q_
        cmp #2
        bcs _v
        lsr                 ; q=0: a=x, q=1: a=39-x
        tya
        bcc +
        eor #$ff
        adc #39             ; carry is set: 39-x
+       tay
        lda mapHL,y
        sta zp1
        lda mapHH,y
        sta zp1+1
        ldy y_
        jmp _put
_v      lsr
        lda y_
        bcc +
        eor #$ff
        adc #24
+       tay
        lda mapVL,y
        sta zp1
        lda mapVH,y
        sta zp1+1
        ldy a_
_put    lda t_
        sta (zp1),y
_nx     inc a_
        lda a_
        cmp #40
        bne _x
        inc y_
        lda y_
        cmp #25
        bne _y
        rts

; ---------------------------------------------------------------- moving lights
; Only the ray segments a lamp touches are patched; the old values are kept for undo.
movelights
        lda passes          ; nothing to patch if no lamp crossed into a new cell
        beq _go
        lda lxs
        cmp lxt
        bne _go
        lda lys
        cmp lyt
        bne _go
        lda lxs+1
        cmp lxt+1
        bne _go
        lda lys+1
        cmp lyt+1
        bne _go
        rts
_go
_u      lda ulp+1
        cmp #>undo
        bne _pop
        lda ulp
        beq _empty
_pop    lda ulp
        bne +
        dec ulp+1
        dec uvp+1
+       dec ulp
        dec ulp
        lda ulp
        sta uvp
        ldy #0
        lda (ulp),y
        sta ptr
        iny
        lda (ulp),y
        sta ptr+1
        dey
        lda (uvp),y
        sta (ptr),y
        jmp _u
_empty
        sei
        ldx #1
-       lda lxt,x
        sta lxs,x
        lda lyt,x
        sta lys,x
        dex
        bpl -
        cli
        lda #0
        sta lt
_lamp   ldx #0
_q      jsr setq
        lda faceL_,x
        sta faceop+1
        lda faceH_,x
        sta faceop+2
        jsr lampq
        ldx q_
        inx
        cpx #4
        bne _q
        inc lt
        lda lt
        cmp #2
        bne _lamp
        rts

; show the finished screen during the vertical blank and move the lamps' colour cells with it
flip    lda frame
-       cmp frame
        beq -
        lda back
        and #4
        asl
        asl
        ora #$02
        sta $d018
        ldx #7              ; put back what was under the lamps, newest first
        lda painted
        beq _new
-       lda lcL,x
        sta ptr
        lda lcH,x
        sta ptr+1
        ldy #0
        lda lcV,x
        sta (ptr),y
        dex
        bpl -
_new    ldx #0
        stx t_
_l      ldx t_
        txa
        lsr
        lsr
        tay
        lda lxs,y
        sta lt
        lda lys,y
        tay
        txa
        and #3
        tax
        clc
        lda rowL,y
        adc lt
        sta ptr
        lda rowH,y
        adc #$d8
        sta ptr+1
        clc
        lda ptr
        adc cell4,x
        sta ptr
        bcc +
        inc ptr+1
+       ldx t_
        lda ptr
        sta lcL,x
        lda ptr+1
        sta lcH,x
        ldy #0
        lda (ptr),y
        sta lcV,x
        lda #9
        sta (ptr),y
        inc t_
        lda t_
        cmp #8
        bne _l
        sta painted
        lda back            ; draw into the other screen from now on
        eor #4
        sta back
        ldx #24
-       lda rwL,x
        sta ptr
        lda rwH,x
        sta ptr+1
        ldy #0
        lda (ptr),y
        eor #4
        sta (ptr),y
        dex
        bpl -
        rts
cell4   .byte 0,1,40,41
painted .byte 0
lcL     .fill 8
lcH     .fill 8
lcV     .fill 8

lampq   ldx lt              ; oriented lamp corner: ax along, ay across (2x2)
        lda q_
        cmp #2
        bcs _v
        lda lys,x
        sta ay
        lda q_
        lsr
        lda lxs,x
        bcc +
        eor #$ff
        adc #38
+       sta ax
        jmp _go
_v      lda lxs,x
        sta ay
        lda q_
        lsr
        lda lys,x
        bcc +
        eor #$ff
        adc #23
+       sta ax
_go     lda #0
        sta n_
_n      ldx n_
        lda pow2,x
        sta L_
        lda ax
        jsr seg
        lda ax
        clc
        adc #1
        jsr seg
        inc n_
        lda n_
        cmp #NLEV+1
        bne _n
        rts

; patch all level n_ segments that pass forward position A
seg     sta a_
        ldx L_
        dex
        stx t_
        and t_
        sta j_
        lda a_
        ldy n_
        beq +
-       lsr
        dey
        bne -
+       sta c_
        lda n_
        cmp #NLEV
        beq _top
        lda c_
        lsr
        bcs _all
        rts
_top
_all    ldy n_              ; base address of this probe column's ray table
        lda q_
        cmp #2
        bcs _bv
        lda csH,y
        adc c_
        tay
        lda cbHL,y
        sta ptr
        lda cbHH,y
        jmp _bb
_bv     lda csV,y
        clc
        adc c_
        tay
        lda cbVL,y
        sta ptr
        lda cbVH,y
_bb     sta ptr+1
        ldx q_
        clc
        lda ptr
        adc sqL,x
        sta ptr
        lda ptr+1
        adc sqH,x
        sta ptr+1
_z      ldx n_
        lda ofsL,x
        sta op
        lda ofsH,x
        sta op+1
        lda #0
        sta k_
_k      ldy j_
        lda ay
        sec
        sbc (op),y
        sta y_
        jsr plot
        inc y_
        jsr plot
        lda n_
        beq _r
        clc
        lda ptr
        adc m_
        sta ptr
        bcc +
        inc ptr+1
+       clc
        lda op
        adc L_
        sta op
        bcc +
        inc op+1
+       inc k_
        lda L_
        cmp k_
        bcs _k
_r      rts

plot    ldy y_
        cpy m_
        bcs plotno
        lda (ptr),y
        beq plotset
        cmp #62
        bcs plotno             ; a lamp is already there
        tax                 ; a wall face: which comes first along the ray?
faceop  lda faceR,x
        cmp a_
        bcc plotno
        txa
plotset    pha
        tya
        clc
        adc ptr
        ldy #0
        sta (ulp),y
        lda ptr+1
        adc #0
        iny
        sta (ulp),y
        dey
        pla
        sta (uvp),y
        lda lt
        ora #62
        ldy y_
        sta (ptr),y
        lda ulp
        clc
        adc #2
        sta ulp
        sta uvp
        bcc plotno
        inc ulp+1
        inc uvp+1
plotno     rts

; ---------------------------------------------------------------- 50 Hz: where should the lamps be?
irq     pha
        txa
        pha
        tya
        pha
        lda #1
        sta $d019
        inc frame
        lda $dc00
        and #$1f
        cmp #$1f
        beq _auto
        ldx #1
        stx manual
_auto   ldx manual
        beq _path
        tax
        ; joystick in port 2, 8.8 speed
        txa
        lsr
        bcs +
        ldy #0
        jsr decpy
+       lsr
        bcs +
        jsr incpy
+       lsr
        bcs +
        jsr decpx
+       lsr
        bcs +
        jsr incpx
+       lda px+1
        sta lxt
        lda py+1
        sta lyt
        jmp _l2
_path   clc
        lda ph1
        adc #<90
        sta ph1
        lda ph1+1
        adc #>90
        sta ph1+1
        tax
        lda sinx,x
        sta lxt
        sta px+1
        lda ph1+1
        asl
        clc
        adc #40
        tax
        lda siny,x
        sta lyt
        sta py+1
_l2     clc
        lda ph2
        adc #<37
        sta ph2
        lda ph2+1
        adc #0
        sta ph2+1
        tax
        lda siny2,x
        sta lyt+1
        lda ph2+1
        adc #64
        tax
        lda sinx2,x
        sta lxt+1
        pla
        tay
        pla
        tax
        pla
rtin    rti
SPD = 48
decpy   pha
        sec
        lda py
        sbc #SPD
        sta py
        lda py+1
        sbc #0
        bmi +
        sta py+1
+       pla
        rts
incpy   pha
        clc
        lda py
        adc #SPD
        sta py
        lda py+1
        adc #0
        cmp #24
        bcs +
        sta py+1
+       pla
        rts
decpx   pha
        sec
        lda px
        sbc #SPD
        sta px
        lda px+1
        sbc #0
        bmi +
        sta px+1
+       pla
        rts
incpx   pha
        clc
        lda px
        adc #SPD
        sta px
        lda px+1
        adc #0
        cmp #39
        bcs +
        sta px+1
+       pla
        rts
        .include "paths.inc"
; ---------------------------------------------------------------- uninitialised RAM
        .align 256
bss
FR                          ; the character set is loaded here and moved before RAM is cleared
FL = FR+1024
chsrc   .binary "charset.bin"
FD      .fill 1024
FU      .fill 1024
undo    .fill 2048
undov   .fill 2048
HA      .fill RSH
HB      .fill RSH
VA      .fill RSV
VB      .fill RSV
SR      .fill SSH
SL      .fill SSH
bss1end
        .cerror * > $c000, "bss too big ", *
screen  = $c000
charset = $c800
* = $e000
SD      .fill SSV
SU      .fill SSV
bss2end
        .cerror * > $fff0, "bss2"
