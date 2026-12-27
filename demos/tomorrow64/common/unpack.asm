; self-extractor: packed data moves up under the ROMs, then unpacks from $0801 with all RAM visible
        .cpu "6502i"
in   = $f7
out  = $f9
bits = $fb
from = $fc
len  = $fe          ; 16 bit
TOP  = $d000-ZLEN
* = $0801
        .word (+), 2026
        .null $9e, format("%d", start)
+       .word 0
start   sei
        lda #$34
        sta $01
        ldx #size(code)
-       lda codesrc-1,x
        sta code-1,x
        dex
        bne -
        lda #<(zdata+(ZLEN/256)*256)   ; last page first, the areas may overlap
        sta in
        lda #>(zdata+(ZLEN/256)*256)
        sta in+1
        lda #<(TOP+(ZLEN/256)*256)
        sta out
        lda #>(TOP+(ZLEN/256)*256)
        sta out+1
        ldx #ZLEN/256+1
        ldy #<ZLEN
        beq _next
_cp     dey
        lda (in),y
        sta (out),y
        tya
        bne _cp
_next   dec in+1
        dec out+1
        dex
        bne _cp
        lda #<TOP
        sta in
        lda #>TOP
        sta in+1
        lda #<$0801
        sta out
        lda #>$0801
        sta out+1
        lda #$80
        sta bits
        jmp code
codesrc .logical $0340
code    .block
        ldy #0
tok     jsr getbit
        bcs match
        jsr gamma           ; literals
-       jsr byte
        sta (out),y
        jsr adv
        bne -
match   jsr gamma           ; offset high + 1, 256 = done
        lda len+1
        bne done
        lda len
        pha
        jsr byte
        eor #$ff            ; from = out - (hi-1)*256 - lo - 1
        clc
        adc out
        sta from
        pla
        eor #$ff            ; = -hi-1;  +2 -1 for the borrow handled through carry
        adc out+1
        clc
        adc #1
        sta from+1
        jsr gamma
        inc len
        bne +
        inc len+1
+
-       lda (from),y
        sta (out),y
        inc from
        bne +
        inc from+1
+       jsr adv
        bne -
        beq tok
done    lda #$37
        sta $01
        cli
        jmp $080d
adv     inc out             ; next output byte, count down; Z when finished
        bne +
        inc out+1
+       lda len
        bne +
        dec len+1
+       dec len
        lda len
        ora len+1
        rts
byte    lda (in),y
        inc in
        bne +
        inc in+1
+       rts
getbit  asl bits
        bne +
        jsr byte
        sec
        rol
        sta bits
+       rts
gamma   lda #1
        sta len
        sty len+1
-       jsr getbit
        bcc +
        jsr getbit
        rol len
        rol len+1
        jmp -
+       rts
        .bend
        .here
zdata   .binary "z"
        .cerror size(code) > 190, "unpacker too long"
        .cerror start != $080d
