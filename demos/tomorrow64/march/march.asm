; MARCH - one image, up to three CPUs: a ray-marched distance field shared between the C64's 6510
; and the 6502s inside the disk drives (1541 / Pi1541 at 1 MHz, 1571 switched to 2 MHz).
; Each helper gets a private wire: the first drive owns DATA, the second owns CLK. ATN stays idle.
        .cpu "6502i"
; ---- bootstrap's zero page in the drive
dp = $92
dc = $94
db = $95
; ---- C64 zero page
xl = $02
xh = $03
yl = $04
yh = $05
zl = $06
zh = $07
da = $08
tt = $09
n  = $0a
lx = $0b
lz = $0c
ld = $0d
px = $0e
sum = $0f
base = $10
tp = $11
lvv = $12
rel = $13           ; $dd00 with every line released
hld = $14           ; same with the current helper's wire held low
omsk = $15
imsk = $16
tb = $17
hk = $18            ; helper being served
nextrow = $19
myrow = $1a
ptr = $1b
src = $1d
cnt = $1f
params = $20        ; 88 bytes, sent verbatim to the helpers
dirx = params
dirz = params+40
hs   = params+80
camx = params+84
camz = params+86
outb = $78
row_ = $a0          ; row being computed by helper 0/1, $ff = none
need = $a2          ; helper needs this frame's parameters
have = $a4          ; helper present
yaw  = $a6
tick = $a7
front = $a8
tint = $a9
fire = $aa
busy = $ab
sn_  = $ac
cs_  = $ad
ax_  = $ae          ; 16 bit
az_  = $b0
last_ = $b2
lat_ = $b3
rowstep = $b5
drawn = $b6         ; rowstep of the image being composed
ndev = $b4          ; only during start-up, before the KERNAL is switched off
rowbuf = $c000      ; 50*40
scr0 = $4000
scr1 = $4400
chars = $4800
HOR1 = 14           ; first row below the horizon

* = $0801
        .word (+), 2026
        .null $9e, format("%d", start)
+       .word 0

start   lda #0
        sta $d020
        sta $d021
        lda #$93
        jsr $ffd2
        ldx #0
-       lda msg,x
        beq +
        jsr $ffd2
        inx
        bne -
+       lda #0
        sta ndev
        sta have
        sta have+1
        lda #8              ; look for up to two disk drives we can program
        sta dev
_find   jsr probe
        bcs _nx
        ldx ndev
        lda dev
        sta devs,x
        jsr upload
        inc ndev
        lda ndev
        cmp #2
        beq _fdone
_nx     inc dev
        lda dev
        cmp #12
        bne _find
_fdone  ldx #0
_ex     cpx ndev
        beq _run
        stx tb
        lda devs,x
        sta dev
        jsr listen
        ldx #0
-       lda mexec,x
        jsr $ffa8
        inx
        cpx #5
        bne -
        jsr $ffae
        ldx tb
        inx
        bne _ex
_run    sei
        lda #0
        sta have
        sta have+1
        ldx ndev
        beq +
        inc have
        dex
        beq +
        inc have+1
+       lda #0
        sta $d011
        lda #$7f
        sta $dc0d
        sta $dd0d
        lda $dc0d
        lda $dd0d
        lda #$7f
        sta $dc00
        lda #$35
        sta $01
        lda #<rtin
        sta $fffa
        sta $fffe
        lda #>rtin
        sta $fffb
        sta $ffff
        lda #$3f
        sta $dd02
        lda #$02            ; VIC bank $4000, all serial lines released
        sta rel
        sta $dd00
        ldx #20
        jsr wait
        lda rel             ; both lines low, ATN high, for 60 ms: "leave DOS alone, talk to me"
        ora #$30
        sta $dd00
        ldx #60
        jsr wait
        lda rel
        sta $dd00
        ldx #10
        jsr wait
        ldx #0
_dl     stx hk
        lda have,x
        beq +
        jsr sethelp
        jsr download
+       ldx hk
        inx
        stx hk
        cpx #2
        bne _dl
        jsr c64init
        jmp main
rtin    rti
wait    tya                 ; keeps Y
        pha
_ms     ldy #200            ; X milliseconds
-       dey
        bne -
        dex
        bne _ms
        pla
        tay
        rts
msg     .text 13,"march - looking for spare cpus on the",13,"serial bus...",13,0

dev     .byte 8
devs    .byte 0,0
mexec   .text "m-e",<$0146,>$0146

listen  txa                 ; give the drive time to see ATN go away
        pha
        ldx #5
        jsr wait
        pla
        tax
        lda #0
        sta $90
        lda dev
        jsr $ffb1
        lda #$6f
        jmp $ff93
; C=0 if a 1541/1570/1571 answers on this device number
probe   jsr listen
        lda $90
        bmi _no
        ldx #0
-       lda mread,x
        jsr $ffa8
        inx
        cpx #6
        bne -
        jsr $ffae
        lda $90
        bmi _no
        lda dev
        jsr $ffb4
        lda #$6f
        jsr $ff96
        jsr $ffa5
        pha
        jsr $ffab
        pla
        cmp #"4"
        beq _yes
        cmp #"7"
        beq _yes
_no     lda #0              ; drop the byte the KERNAL still wants to deliver
        sta $94
        jsr $ffae
        lda #0
        sta $94
        sec
        rts
_yes    clc
        rts
mread   .text "m-r",$c6,$e5,1

; memory-write the little bootstrap into the drive's stack page, patched for its wire
upload  lda ndev
        tay
        ldx #0
-       lda patchI,x
        beq _w
        sta ptr
        lda #>boot
        sta ptr+1
        lda wireI,y
        pha
        tya
        pha
        ldy #0
        pla
        sta tb
        pla
        sta (ptr),y
        ldy tb
        inx
        bne -
_w      ldx #0
-       lda patchO,x
        beq _w2
        sta ptr
        lda #>boot
        sta ptr+1
        lda wireO,y
        sty tb
        ldy #0
        sta (ptr),y
        ldy tb
        inx
        bne -
_w2     lda #0
        sta cnt
_blk    jsr listen
        lda #"m"
        jsr $ffa8
        lda #"-"
        jsr $ffa8
        lda #"w"
        jsr $ffa8
        lda cnt
        clc
        adc #<$0146
        jsr $ffa8
        lda #>$0146
        jsr $ffa8
        lda #31             ; 6*31 = up to $01ff exactly
        jsr $ffa8
        ldy #31
        ldx cnt
-       lda boot,x
        jsr $ffa8
        inx
        dey
        bne -
        stx cnt
        jsr $ffae
        lda cnt
        cmp #size(bootcode)
        bcc _blk
        rts
wireI   .byte $01,$04
wireO   .byte $02,$08
        .align 256,0
boot
        .logical $0146
bootcode .block
        sei
        lda #0
        sta $1800
        tay
        ldx #3
_w      lda $1800           ; idle politely until both lines stay low for ~20 ms with ATN high
        bpl _nq
        lda #$10
        sta $1800
        ldy #0
        ldx #3
        bne _w
_nq     and #$05
        cmp #$05
        beq _both
        lda #0
        sta $1800
        tay
        ldx #3
        bne _w
_both   lda #0
        sta $1800
        iny
        bne _w
        dex
        bne _w
-       lda $1800
        and #$05
        bne -
seg     jsr rx              ; segments: address, length, bytes...  high byte $ff = go
        sta dp
        jsr rx
        cmp #$ff
        beq go
        sta dp+1
        jsr rx
        sta dc
        ldy #0
-       jsr rx
        sta (dp),y
        iny
        cpy dc
        bne -
        beq seg
go      jmp dmain
rx      lda $1800
i1      and #$01
        beq rx
-       lda $1800
i2      and #$01
        bne -
        ldx #8
        .fill 8,$ea
-       lda $1800
i3      and #$01
        cmp #1
        rol db
        nop
        nop
        nop
        dex
        bne -
        lda db
        eor #$ff
        rts
tx      sta db
-       lda $1800
i4      and #$01
        beq -
-       lda $1800
i5      and #$01
        bne -
        ldx #8
-       asl db
        lda #0
        sbc #0
o1      and #$02
        sta $1800
        nop
        nop
        dex
        bne -
        pha                 ; the last bit needs its full 24 cycles too
        pla
        nop
        nop
        lda #0
        sta $1800
        rts
mI      .byte $01           ; our wire: input and output bit in $1800
mO      .byte $02
        .bend
        .here
patchI  .byte <(boot+bootcode.i1+1-$146), <(boot+bootcode.i2+1-$146), <(boot+bootcode.i3+1-$146), <(boot+bootcode.i4+1-$146), <(boot+bootcode.i5+1-$146), <(boot+bootcode.mI-$146), 0
patchO  .byte <(boot+bootcode.o1+1-$146), <(boot+bootcode.mO-$146), 0
        .cerror size(bootcode) > 186, "boot too long ", size(bootcode)

; ---------------------------------------------------------------- what runs inside the drive
dimg
drv     .block
        .logical $0200
; ---- drive zero page (DOS is never returned to)
params = $00
dirx = params
dirz = params+40
hs   = params+80
camx = params+84
camz = params+86
outb = $58
        .weak
xl = $80
xh = $81
yl = $82
yh = $83
zl = $84
zh = $85
da = $86
tt = $87
n  = $88
lx = $89
lz = $8a
ld = $8b
px = $8c
sum = $8d
base = $8e
tp = $8f
lvv = $90
cn = $91
        .endweak
main    lda $1801           ; talk at 1 MHz
        and #$df
        sta $1801
ready   lda bootcode.mO     ; pulling our wire low means "ready"
        sta $1800
        ldx #40
-       dex
        bne -
        stx $1800
        ldx #5
-       dex
        bne -
        lda $1800           ; still low? then the C64 is holding it: it wants to talk
        and bootcode.mI
        beq ready
cmd     jsr bootcode.rx
        cmp #$ff
        beq getpar
        cmp #$fe
        beq jres
        cmp #$fd
        beq reset
        cmp #0
        beq main
        sta lvv
        lda $1801           ; compute at 2 MHz (a 1571 obeys, a 1541 has nothing on this pin)
        ora #$20
        sta $1801
        jmp render
jres    jmp result
reset   jmp ($fffc)
getpar  ldy #0
-       jsr bootcode.rx
        sta params,y
        iny
        cpy #88
        bne -
        beq cmd
        .include "render.inc"
        dec px
        bmi +
        jmp pixel
+       jmp main
        .include "drv1.inc"
        .cerror * > $0400-28, "drive code too long: ", *
        .fill $0400-28-*, 0
        .include "drv2.inc"
result  ldy #0
-       lda outb,y
        asl
        asl
        asl
        asl
        ora outb+1,y
        jsr bootcode.tx
        iny
        iny
        cpy #40
        bne -
        beq cmd_
        .cerror * > $0500, "tail ", *
        .fill $0500-*, 0
        .include "drv3.inc"
        .include "light.inc"
cmd_    jmp cmd
        .cerror * > $0600
        .fill $0600-*, 0
        .include "drv4.inc"
dend
        .here
dimgend
; the distance function runs from the drive's zero page
dzp
        .logical $98
        .include "sdf.inc"
dzpend
        .cerror * > $100, "drive zp code too long ", *
        .here
        .bend
dmain = drv.main

; ---------------------------------------------------------------- C64 side of the private wire
sethelp stx hk              ; X = helper: pick masks
        lda c64in,x
        sta imsk
        lda c64out,x
        sta omsk
        ora rel
        sta hld
        rts
c64in   .byte $80,$40       ; DATA in, CLK in
c64out  .byte $20,$10       ; DATA out, CLK out
safe    lda $d012           ; a byte takes 3.7 raster lines and must not meet a badline
        and #7
        sec
        sbc #4
        cmp #3
        bcs safe
        rts
putbyte sta tb
        jsr safe
        ldx #8
        lda rel
        sta $dd00
-       asl tb
        lda #0
        sbc #0
        and omsk
        ora rel
        sta $dd00
        dex
        bne -
        jsr rtn
        lda hld
        sta $dd00
        ldx #14             ; let the drive digest it
-       dex
        bne -
rtn     rts
getbyte jsr safe
        ldx #8
        lda rel
        sta $dd00
        ldy #6
-       dey
        bne -
        nop
-       lda $dd00
        and imsk
        cmp imsk
        rol tb
        nop
        nop
        dex
        bne -
        lda hld
        sta $dd00
        ldx #14
-       dex
        bne -
        lda tb
        rts
engage  lda hld
        sta $dd00
        ldx #100
-       dex
        bne -
        rts
release lda rel
        sta $dd00
        rts

download
        jsr engage
        lda #<drv.dzp           ; zero page part first, then six pages
        sta src
        lda #>drv.dzp
        sta src+1
        lda #$98
        jsr putbyte
        lda #0
        jsr putbyte
        lda #size_dzp
        jsr putbyte
        ldy #0
-       sty cnt
        lda (src),y
        jsr putbyte
        ldy cnt
        iny
        cpy #size_dzp
        bne -
        lda #<dimg
        sta src
        lda #>dimg
        sta src+1
        lda #$02
        sta ptr
_p      lda #0
        jsr putbyte
        lda ptr
        jsr putbyte
        lda #0
        jsr putbyte
        ldy #0
-       sty cnt
        lda (src),y
        jsr putbyte
        ldy cnt
        iny
        bne -
        inc src+1
        inc ptr
        lda ptr
        cmp #$08
        bne _p
        lda #0
        jsr putbyte
        lda #$ff
        jsr putbyte
        jmp release
size_dzp = drv.dzpend-$98

; called between pixels: does a helper hold its wire low?
poll    lda $dd00
        eor #$ff
        and #$c0
        bne +
        rts
+       ldx #0
        asl
        bcc _b
        pha
        jsr serve
        pla
_b      asl
        bcc +
        ldx #1
        jsr serve
+       rts
serve   lda have,x
        beq _r
        lda row_,x
        bpl _go             ; a result is waiting
        lda nextrow
        cmp #50
        bcs _r              ; nothing to hand out
_go     jsr sethelp
        jsr engage
        ldx hk
        lda row_,x
        bmi _job
        tax
        lda rowL,x
        sta ptr
        lda rowH,x
        sta ptr+1
        txa
        lsr
        tax
        ldy hk
        lda tints,y
        sta owner,x
        lda #$fe
        jsr putbyte
        lda #0
        sta cnt
-       jsr getbyte
        ldy cnt
        pha
        lsr
        lsr
        lsr
        lsr
        sta (ptr),y
        iny
        pla
        and #15
        sta (ptr),y
        iny
        sty cnt
        cpy #40
        bne -
_job    ldx hk
        lda #$ff
        sta row_,x
        ldy nextrow
        cpy #50
        bcs _none
        lda need,x
        beq _send
        lda #0
        sta need,x
        lda #$ff
        jsr putbyte
        ldy #0
-       sty cnt
        lda params,y
        jsr putbyte
        ldy cnt
        iny
        cpy #88
        bne -
_send   ldx hk
        ldy nextrow
        jsr rowinc
        tya
        sta row_,x
        lda rowlv,y
        jsr putbyte
        jmp release
_none   lda #0              ; back to waiting
        jsr putbyte
        jmp release
_r      rts
tints   .byte 15,13         ; helper 1 = yellow highlights, helper 2 = green, C64 = cyan
owner   .fill 25,11

; ---------------------------------------------------------------- the C64's copy of the engine
c64     .block
        .include "sdf.inc"
        .include "render.inc"
        dec px
        bmi +
        jsr poll
        jmp pixel
+       rts
        .include "light.inc"
        .include "small.inc"
        .bend

main    jsr setup
_row    lda $dc01           ; SPACE: hand out no more rows, let the helpers finish, then go
        and #$10
        bne +
        lda #50
        sta nextrow
        sta quit
+       ldy nextrow
        cpy #50
        bcs _wait
        sty myrow
        jsr rowinc
        lda rowlv,y
        sta lvv
        jsr c64.render
        ldx myrow
        lda rowL,x
        sta ptr
        lda rowH,x
        sta ptr+1
        ldy #39
-       lda outb,y
        sta (ptr),y
        dey
        bpl -
        txa
        lsr
        tax
        lda #11
        sta owner,x
        jmp _row
_wait   lda row_            ; helpers still out there?
        and row_+1
        bmi _done
        jsr poll
        jmp _wait
_done   lda quit
        bne bye
        jsr compose
        jmp main
bye     ldx #0              ; give the drives back to their DOS
_h      stx hk
        lda have,x
        beq +
        jsr sethelp
        jsr engage
        lda #$fd
        jsr putbyte
        jsr release
+       ldx hk
        inx
        stx hk
        cpx #2
        bne _h
        lda #12
        sta cnt
-       ldx #250
        jsr wait
        dec cnt
        bne -
        jmp leave
quit    .byte 0
        .include "../common/exit.inc"

rowinc  lda nextrow         ; steering: every other line, for speed
        clc
        adc rowstep
        sta nextrow
        rts
setup   lda #HOR1
        sta nextrow
        lda have
        sta need
        lda have+1
        sta need+1
        lda #$ff
        sta row_
        sta row_+1
        jsr control
        ; spheres bounce, each with its own phase
        ldx #3
-       txa
        asl
        asl
        asl
        asl
        asl
        clc
        adc tick
        tay
        lda bounce,y
        sec
        sbc #64
        sta hs,x
        dex
        bpl -
        ; per column ray direction: (c*u + s, c - s*u), u = -39..39 / 39
        ldx yaw
        lda sint,x
        sta sn_
        txa
        clc
        adc #64
        tax
        lda sint,x
        sta cs_
        ldx #39
_c      lda col40,x         ; u in 1/39ths, scaled so 39 = 62/64
        sta tb
        lda cs_
        jsr smul
        clc
        adc snh
        jsr tolog
        sta dirx,x
        lda sn_
        jsr smul
        eor #$ff
        clc
        adc #1
        clc
        adc csh
        jsr tolog
        sta dirz,x
        dex
        bpl _c
        rts
snh     .byte 0
csh     .byte 0
; A (signed 7 bit) * tb (signed, 39 = full) -> A in 1/64
smul    sta ax_
        eor tb
        php
        lda ax_
        bpl +
        eor #$ff
        clc
        adc #1
+       sta ax_
        lda tb
        bpl +
        eor #$ff
        clc
        adc #1
+       sta az_
        lda #0
        ldy #8
-       lsr az_
        bcc +
        clc
        adc ax_
+       ror
        dey
        bne -
        ; A = |a|*|u|/256, up to 127*39/256 = 19 ; times 3.25 -> 62
        sta ax_
        asl
        adc ax_
        sta az_
        lda ax_
        lsr
        lsr
        adc az_
        plp
        bpl +
        eor #$ff
        clc
        adc #1
+       rts
tolog   cmp #$80            ; -> log|A| with the sign in bit 7
        bcs _n
        tay
        lda lgdir,y
        rts
_n      eor #$ff
        clc
        adc #1
        tay
        lda lgdir,y
        ora #$80
        rts

; combine two image rows per character row, then flip
compose lda rowstep
        sta drawn
        lda #0
        sta cnt
        lda front
        eor #1
        sta front
        tax
        lda scrH,x
        sta _s+2
        lda #0
        sta _s+1
_r      lda cnt
        asl
        tax
        lda rowL,x
        sta _t+1
        lda rowH,x
        sta _t+2
        lda drawn
        lsr
        bcc +
        inx
+       lda rowL,x
        sta _b+1
        lda rowH,x
        sta _b+2
        ldx #39
_t      ldy $ffff,x
        lda mul15,y
        clc
_b      adc $ffff,x
_s      sta $ffff,x
        dex
        bpl _t
        clc
        lda _s+1
        adc #40
        sta _s+1
        bcc +
        inc _s+2
+       inc cnt
        lda cnt
        cmp #25
        bne _r
-       lda $d012
        cmp #$f8
        bne -
        ldx front
        lda d018v,x
        sta $d018
        ; who rendered what
        lda #$d8
        sta ptr+1
        lda #0
        sta ptr
        tax
_o      lda #11
        ldy tint
        beq +
        lda owner,x
+       ldy #39
-       sta (ptr),y
        dey
        bpl -
        clc
        lda ptr
        adc #40
        sta ptr
        bcc +
        inc ptr+1
+       inx
        cpx #25
        bne _o
        rts
scrH    .byte >scr0, >scr1
d018v   .byte $02, $12

; joystick in port 2 steers, fire toggles the "who rendered this row" colours
control lda tick
        clc
        adc #7
        sta tick
        lda $dc00
        and #$1f
        eor #$1f
        ldx #1
        stx rowstep
        cmp #0
        beq _auto
        stx busy
        cmp #$10
        beq +
        inc rowstep
+
        lsr
        bcc +
        pha
        ldx #1
        jsr walk
        pla
+       lsr
        bcc +
        pha
        ldx #0
        jsr walk
        pla
+       lsr
        bcc +
        dec yaw
        dec yaw
        dec yaw
+       lsr
        bcc +
        inc yaw
        inc yaw
        inc yaw
+       lsr
        bcc _nf
        lda fire
        bne _half
        lda tint
        eor #1
        sta tint
        lda #1
        sta fire
        bne _half
_nf     lda #0
        sta fire
        beq _half
_auto   sta fire
        lda busy
        bne _half
        inc yaw
        ldx #1
        jsr walk
_half   ldx yaw             ; unit direction at 64 = 1.0
        lda sint,x
        cmp #$80
        ror
        sta snh
        txa
        clc
        adc #64
        tax
        lda sint,x
        cmp #$80
        ror
        sta csh
        rts
walk    ldy yaw             ; X=1 forward, 0 back:  cam += 8/64 .. of the heading
        lda sint,y
        jsr sgn16
        ldy #0
        jsr addcam
        lda yaw
        clc
        adc #64
        tay
        lda sint,y
        jsr sgn16
        ldy #2
addcam  cpx #0
        beq _sub
        clc
        lda camx,y
        adc ax_
        sta camx,y
        lda camx+1,y
        adc ax_+1
        sta camx+1,y
        rts
_sub    sec
        lda camx,y
        sbc ax_
        sta camx,y
        lda camx+1,y
        sbc ax_+1
        sta camx+1,y
        rts
sgn16   ldy #0              ; ax_ = A * 16
        cmp #0
        bpl +
        dey
+       sty ax_+1
        .rept 4
        asl
        rol ax_+1
        .next
        sta ax_
        rts

c64init ldx #0
-
        .for p in range(8)
        lda chsrc+p*256,x
        sta chars+p*256,x
        .next
        lda #0
        .for p in range(8)
        sta rowbuf+p*256,x
        .next
        .for p in range(8)
        sta scr0+p*256,x
        .next
        inx
        bne -
        ldx #params         ; clear engine state, keep rel/have
-       sta 0,x
        inx
        cpx #outb+40
        bne -
        sta yaw
        sta tick
        sta front
        sta fire
        sta busy
        lda #1
        sta tint
        ldy #0              ; the sky never changes
_s      lda rowL,y
        sta ptr
        lda rowH,y
        sta ptr+1
        lda skyl,y
        sty cnt
        ldy #39
-       sta (ptr),y
        dey
        bpl -
        ldy cnt
        iny
        cpy #HOR1
        bne _s
        lda #6
        sta $d022
        lda #14
        sta $d023
        lda #$d8
        sta $d016
        lda #$02
        sta $d018
        lda #$1b
        sta $d011
        rts

        .include "c64tab.inc"
rowL    .byte <(rowbuf+range(50)*40)
rowH    .byte >(rowbuf+range(50)*40)
        .align 256
        .include "big.inc"
chsrc   .binary "charset.bin"
        .cerror * > scr0, "too long ", *
