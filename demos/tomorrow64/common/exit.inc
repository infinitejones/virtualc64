; SPACE leaves a part. The menu parks a small loader in the bottom of the stack page; if it is there
; it reloads the menu, otherwise the machine is reset.
; (needs $dc00 = $7f, which also keeps joystick port 2 readable)
chkspc  lda $dc01
        and #$10
        beq leave
        rts
leave   sei
        lda #0
        sta $d011
        sta $d015
        sta $d01a
        lda $0110
        cmp #"t"
        bne _cold
        lda $0111
        cmp #"6"
        bne _cold
        jmp $0112
_cold   lda #$37
        sta $01
        jmp $fce2
