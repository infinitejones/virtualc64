; menu and loader. The loader lives at $0110 (bottom of the stack page), which no part touches.
        .cpu "6502i"
* = $0801
        .word (+), 2026
        .null $9e, format("%d", start)
+       .word 0
start   ldx #size(stub)
-       lda stubsrc-1,x
        sta $0110-1,x
        dex
        bne -
        lda $ba             ; load everything from the drive we came from
        bne +
        lda #8
+       sta stub.dev
        lda #0
        sta $d020
        sta $d021
        lda #$17            ; lower case
        sta $d018
        lda #<text
        sta $fb
        lda #>text
        sta $fc
        ldy #0
-       lda ($fb),y
        beq key
        jsr $ffd2
        iny
        bne -
        inc $fc
        bne -
key     jsr $ffe4
        sec
        sbc #"1"
        cmp #4
        bcs key
        tay
        ldx namex,y
        ldy #0
-       lda names,x
        beq +
        sta stub.name,y
        inx
        iny
        bne -
+       sty stub.nlen
        ldy #0
-       lda text2,y
        beq +
        jsr $ffd2
        iny
        bne -
+       jmp stub.part
names
n1      .null "radiance"
n2      .null "splat"
n3      .null "march"
n4      .null "flutter"
namex   .byte n1-names, n2-names, n3-names, n4-names
        .enc "none"
text    .text $93,$0e,$05,13," Tomorrow 64",13,13,$9b
        .text " Graphics ideas from after 1990,",13," on a machine from 1982.",13,13,13
        .text $9e," 1",$05,"  Radiance",13,$9b,"    2D global illumination, all live",13,13
        .text $9e," 2",$05,"  Splat",13,$9b,"    a skull of 190 trained Gaussians",13,13
        .text $9e," 3",$05,"  March",13,$9b,"    ray marching on every CPU you own",13,13
        .text $9e," 4",$05,"  Flutter",13,$9b,"    a creature grown by a neural network",13,13,13
        .text $97," Joystick in port 2. Space: this menu.",0
text2   .text 13,13,$9e," Loading...",0
stubsrc .logical $0110
stub    .block
        .text "t6"
        lda #size(menu)     ; $0112: back to the menu
        sta nlen
        ldx #size(menu)-1
-       lda menu,x
        sta name,x
        dex
        bpl -
part    sei
        cld
        ldx #$ff
        txs
        lda #$2f
        sta $00
        lda #$37
        sta $01
        ldx #0              ; give the KERNAL a clean slate, then bring it back
        txa
-       sta $02,x
        sta $0200,x
        sta $0300,x
        inx
        cpx #$fe
        bne -
        sta $d01a
        lda #$04            ; screen page, normally set by the RAM test we skip
        sta $0288
        jsr $fda3
        jsr $fd15
        jsr $ff81
        lda #0
        sta $d020
        sta $d021
        cli
_again  lda #1
        ldx dev
        ldy #1
        jsr $ffba
        lda nlen
        ldx #<name
        ldy #>name
        jsr $ffbd
        lda #0
        jsr $ffd5
        bcs _again          ; a drive that is still resetting: keep asking
        jmp $080d
menu    .text "tomorrow64"
nlen    .byte 0
dev     .byte 8
name    .fill 10
        .bend
        .here
        .cerror size(stub) > 150, "stub ", size(stub)
        .cerror start != $080d
