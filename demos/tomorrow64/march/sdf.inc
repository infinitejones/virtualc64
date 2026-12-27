; ------------------------------------------------------------------------------------------------
; The ray marcher. This exact source is assembled twice: once for the 6510 in the C64 and once for
; the 6502 in the disk drive(s). Sphere tracing (Hart 1996) of an endless field of spheres melted
; into a floor by a polynomial smooth minimum (Quilez), lit by three taps towards the light, which
; gives diffuse shading, soft shadow and ambient occlusion in one go.
; in: lvv = log slope of this row; dirx/dirz = log|direction| per column, bit 7 = negative
; out: outb,0..39 = brightness 0..14
; ------------------------------------------------------------------------------------------------
sdf     ldx xh              ; -> A = distance, da = distance to nearest sphere
        ldy zh
        clc
        lda sqf,x
        adc sqf,y
        bcs far
        sta tt
        lda #0              ; four spheres per tile, each on its own bounce
        bit zh
        bpl +
        ora #2
+       bit xh
        bpl +
        ora #1
+       tax
        lda yh
        sec
        sbc hs,x            ; hs = height - 64
        tay
        clc
        lda tt
        adc sqf,y
        bcs far
        tax
        lda dist,x
        bcc near
far     lda #38
near    sta da
        sec
        sbc yh
        bcs floorn
        eor #$ff
        adc #1
        tax
        lda da
        sec
        sbc sm,x
        bcs +
        lda #0
+       rts
floorn  tax
        lda yh
        sbc sm,x
        bcs +
        lda #0
+       rts

