; MARCH - one image, up to three CPUs: a ray-marched distance field shared between the C64's 6510
; and the 6502s inside the disk drives (1541 / Pi1541 at 1 MHz, 1571 switched to 2 MHz).
; Each helper gets a private wire: the first drive owns DATA, the second owns CLK. ATN stays idle.
        .cpu "6502i"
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
        ldx ndev
        lda #1
        sta have,x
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
        ldx ndev
        lda #0
        sta $d011
        lda #$7f
        sta $dc0d
        sta $dd0d
        lda $dc0d
        lda $dd0d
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
_dl     lda have,x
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
wait    ldy #200            ; X milliseconds
-       dey
        bne -
        dex
        bne wait
        rts
msg     .text 13,"march - looking for spare cpus on the",13,"serial bus...",13,0

dev     .byte 8
devs    .byte 0,0
mexec   .text "m-e",<$0146,>$0146

listen  lda #0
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
_no     jsr $ffae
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
        lda #32
        jsr $ffa8
        ldy #32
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
        lda #0
        sta $1800
        rts
        .bend
        .here
patchI  .byte <(boot+bootcode.i1+1-$146), <(boot+bootcode.i2+1-$146), <(boot+bootcode.i3+1-$146), <(boot+bootcode.i4+1-$146), <(boot+bootcode.i5+1-$146), 0
patchO  .byte <(boot+bootcode.o1+1-$146), <(dimg_o+1), 0
        .cerror size(bootcode) > 186, "boot too long ", size(bootcode)
