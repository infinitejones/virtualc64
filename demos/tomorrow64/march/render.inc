; second half of the shared engine, see sdf.inc
render  ldx #39
        stx px
pixel   ldy px
        ldx #$18            ; clc / adc abs,x  or  sec / sbc abs,x
        lda dirx,y
        bpl +
        and #$7f
        ldx #$38
+       sta lx
        stx ox0
        lda #$7d
        cpx #$18
        beq +
        lda #$fd
+       sta ox1
        sta ox2
        ldx #$18
        lda dirz,y
        bpl +
        and #$7f
        ldx #$38
+       sta lz
        stx oz0
        lda #$7d
        cpx #$18
        beq +
        lda #$fd
+       sta oz1
        sta oz2
        lda camx
        sta xl
        lda camx+1
        sta xh
        lda camz
        sta zl
        lda camz+1
        sta zh
        lda #0
        sta yl
        lda #88
        sta yh
        lda #22
        sta n
march   jsr sdf
        cmp #2
        bcc hit
        tay
        lda lg,y
        sta ld
        clc
        adc lvv
        tax
        sec
        lda yl
        sbc exlo,x
        sta yl
        lda yh
        sbc exhi,x
        bcs +
        lda #0
+       sta yh
        clc
        lda ld
        adc lx
        tax
ox0     clc
        lda xl
ox1     adc exlo,x
        sta xl
        lda xh
ox2     adc exhi,x
        sta xh
        clc
        lda ld
        adc lz
        tax
oz0     clc
        lda zl
oz1     adc exlo,x
        sta zl
        lda zh
oz2     adc exhi,x
        sta zh
        dec n
        bne march
        lda #2
        bne store
hit     ldy #0              ; checkerboard only on the floor
        lda da
        cmp yh
        bcc +
        lda xh
        eor zh
        and #$40
        beq +
        ldy #25
+       sty base
        lda #0
        sta sum
        ldy #0
tap     sty tp
        clc
        lda xh
        adc offx,y
        sta xh
        clc
        lda yh
        adc offy,y
        sta yh
        clc
        lda zh
        adc offz,y
        sta zh
        jsr sdf
        ldy tp
        cmp tmax,y
        bcc +
        lda tmax,y
+       cpy #1
        bcc t0
        beq t1
        lsr
t1      lsr
t0      clc
        adc sum
        sta sum
        iny
        cpy #3
        bne tap
        clc
        adc base
        tax
        lda lumt,x
        ldx n               ; distance fog
        cpx #11
        bcs store
        cpx #7
        bcs +
        lda #2
        bne store
+       clc
        adc #2
        lsr
store   ldy px
        sta outb,y
