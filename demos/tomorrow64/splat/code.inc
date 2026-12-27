clear ldx #0
 txa
cl1
 sta buf+0,x
 sta buf+128,x
 sta buf+256,x
 sta buf+384,x
 sta buf+512,x
 sta buf+640,x
 sta buf+768,x
 sta buf+896,x
 sta buf+1024,x
 sta buf+1152,x
 sta buf+1280,x
 sta buf+1408,x
 sta buf+1536,x
 sta buf+1664,x
 sta buf+1792,x
 sta buf+1920,x
 sta buf+2048,x
 sta buf+2176,x
 inx
 bpl cl1
 rts
blit0
 lda #0
 sta zx
b0
 ldy zx
 ldx col2,y
 lda buf+196,x
 ora buf+197,x
 ora buf+244,x
 ora buf+245,x
 bne f00
fa0 lda $4000+0,y
 beq z00
 lda #0
fb0 sta $4000+0,y
 ldy #0
 sty zp0
 beq g00
f00 sta $4000+0,y
 ldy buf+197,x
 lda lo,y
 ldy buf+196,x
 ora hi,y
 sta zp0
 ldy buf+245,x
 lda lo,y
 ldy buf+244,x
 ora hi,y
 tay
g00 ldx zx
 lda col8,x
 tax
 lda dit4,y
W0_4 sta 17108,x
 lda dit5,y
W0_5 sta 17109,x
 lda dit6,y
W0_6 sta 17110,x
 lda dit7,y
W0_7 sta 17111,x
 ldy zp0
 lda dit0,y
W0_0 sta 17104,x
 lda dit1,y
W0_1 sta 17105,x
 lda dit2,y
W0_2 sta 17106,x
 lda dit3,y
W0_3 sta 17107,x
z00
 ldy zx
 ldx col2,y
 lda buf+292,x
 ora buf+293,x
 ora buf+340,x
 ora buf+341,x
 bne f01
fa1 lda $4000+20,y
 beq z01
 lda #0
fb1 sta $4000+20,y
 ldy #0
 sty zp0
 beq g01
f01 sta $4000+20,y
 ldy buf+293,x
 lda lo,y
 ldy buf+292,x
 ora hi,y
 sta zp0
 ldy buf+341,x
 lda lo,y
 ldy buf+340,x
 ora hi,y
 tay
g01 ldx zx
 lda col8,x
 tax
 lda dit4,y
W1_4 sta 17428,x
 lda dit5,y
W1_5 sta 17429,x
 lda dit6,y
W1_6 sta 17430,x
 lda dit7,y
W1_7 sta 17431,x
 ldy zp0
 lda dit0,y
W1_0 sta 17424,x
 lda dit1,y
W1_1 sta 17425,x
 lda dit2,y
W1_2 sta 17426,x
 lda dit3,y
W1_3 sta 17427,x
z01
 ldy zx
 ldx col2,y
 lda buf+388,x
 ora buf+389,x
 ora buf+436,x
 ora buf+437,x
 bne f02
fa2 lda $4000+40,y
 beq z02
 lda #0
fb2 sta $4000+40,y
 ldy #0
 sty zp0
 beq g02
f02 sta $4000+40,y
 ldy buf+389,x
 lda lo,y
 ldy buf+388,x
 ora hi,y
 sta zp0
 ldy buf+437,x
 lda lo,y
 ldy buf+436,x
 ora hi,y
 tay
g02 ldx zx
 lda col8,x
 tax
 lda dit4,y
W2_4 sta 17748,x
 lda dit5,y
W2_5 sta 17749,x
 lda dit6,y
W2_6 sta 17750,x
 lda dit7,y
W2_7 sta 17751,x
 ldy zp0
 lda dit0,y
W2_0 sta 17744,x
 lda dit1,y
W2_1 sta 17745,x
 lda dit2,y
W2_2 sta 17746,x
 lda dit3,y
W2_3 sta 17747,x
z02
 ldy zx
 ldx col2,y
 lda buf+484,x
 ora buf+485,x
 ora buf+532,x
 ora buf+533,x
 bne f03
fa3 lda $4000+60,y
 beq z03
 lda #0
fb3 sta $4000+60,y
 ldy #0
 sty zp0
 beq g03
f03 sta $4000+60,y
 ldy buf+485,x
 lda lo,y
 ldy buf+484,x
 ora hi,y
 sta zp0
 ldy buf+533,x
 lda lo,y
 ldy buf+532,x
 ora hi,y
 tay
g03 ldx zx
 lda col8,x
 tax
 lda dit4,y
W3_4 sta 18068,x
 lda dit5,y
W3_5 sta 18069,x
 lda dit6,y
W3_6 sta 18070,x
 lda dit7,y
W3_7 sta 18071,x
 ldy zp0
 lda dit0,y
W3_0 sta 18064,x
 lda dit1,y
W3_1 sta 18065,x
 lda dit2,y
W3_2 sta 18066,x
 lda dit3,y
W3_3 sta 18067,x
z03
 ldy zx
 ldx col2,y
 lda buf+580,x
 ora buf+581,x
 ora buf+628,x
 ora buf+629,x
 bne f04
fa4 lda $4000+80,y
 beq z04
 lda #0
fb4 sta $4000+80,y
 ldy #0
 sty zp0
 beq g04
f04 sta $4000+80,y
 ldy buf+581,x
 lda lo,y
 ldy buf+580,x
 ora hi,y
 sta zp0
 ldy buf+629,x
 lda lo,y
 ldy buf+628,x
 ora hi,y
 tay
g04 ldx zx
 lda col8,x
 tax
 lda dit4,y
W4_4 sta 18388,x
 lda dit5,y
W4_5 sta 18389,x
 lda dit6,y
W4_6 sta 18390,x
 lda dit7,y
W4_7 sta 18391,x
 ldy zp0
 lda dit0,y
W4_0 sta 18384,x
 lda dit1,y
W4_1 sta 18385,x
 lda dit2,y
W4_2 sta 18386,x
 lda dit3,y
W4_3 sta 18387,x
z04
 ldy zx
 ldx col2,y
 lda buf+676,x
 ora buf+677,x
 ora buf+724,x
 ora buf+725,x
 bne f05
fa5 lda $4000+100,y
 beq z05
 lda #0
fb5 sta $4000+100,y
 ldy #0
 sty zp0
 beq g05
f05 sta $4000+100,y
 ldy buf+677,x
 lda lo,y
 ldy buf+676,x
 ora hi,y
 sta zp0
 ldy buf+725,x
 lda lo,y
 ldy buf+724,x
 ora hi,y
 tay
g05 ldx zx
 lda col8,x
 tax
 lda dit4,y
W5_4 sta 18708,x
 lda dit5,y
W5_5 sta 18709,x
 lda dit6,y
W5_6 sta 18710,x
 lda dit7,y
W5_7 sta 18711,x
 ldy zp0
 lda dit0,y
W5_0 sta 18704,x
 lda dit1,y
W5_1 sta 18705,x
 lda dit2,y
W5_2 sta 18706,x
 lda dit3,y
W5_3 sta 18707,x
z05
 ldy zx
 ldx col2,y
 lda buf+772,x
 ora buf+773,x
 ora buf+820,x
 ora buf+821,x
 bne f06
fa6 lda $4000+120,y
 beq z06
 lda #0
fb6 sta $4000+120,y
 ldy #0
 sty zp0
 beq g06
f06 sta $4000+120,y
 ldy buf+773,x
 lda lo,y
 ldy buf+772,x
 ora hi,y
 sta zp0
 ldy buf+821,x
 lda lo,y
 ldy buf+820,x
 ora hi,y
 tay
g06 ldx zx
 lda col8,x
 tax
 lda dit4,y
W6_4 sta 19028,x
 lda dit5,y
W6_5 sta 19029,x
 lda dit6,y
W6_6 sta 19030,x
 lda dit7,y
W6_7 sta 19031,x
 ldy zp0
 lda dit0,y
W6_0 sta 19024,x
 lda dit1,y
W6_1 sta 19025,x
 lda dit2,y
W6_2 sta 19026,x
 lda dit3,y
W6_3 sta 19027,x
z06
 ldy zx
 ldx col2,y
 lda buf+868,x
 ora buf+869,x
 ora buf+916,x
 ora buf+917,x
 bne f07
fa7 lda $4000+140,y
 beq z07
 lda #0
fb7 sta $4000+140,y
 ldy #0
 sty zp0
 beq g07
f07 sta $4000+140,y
 ldy buf+869,x
 lda lo,y
 ldy buf+868,x
 ora hi,y
 sta zp0
 ldy buf+917,x
 lda lo,y
 ldy buf+916,x
 ora hi,y
 tay
g07 ldx zx
 lda col8,x
 tax
 lda dit4,y
W7_4 sta 19348,x
 lda dit5,y
W7_5 sta 19349,x
 lda dit6,y
W7_6 sta 19350,x
 lda dit7,y
W7_7 sta 19351,x
 ldy zp0
 lda dit0,y
W7_0 sta 19344,x
 lda dit1,y
W7_1 sta 19345,x
 lda dit2,y
W7_2 sta 19346,x
 lda dit3,y
W7_3 sta 19347,x
z07
 ldy zx
 ldx col2,y
 lda buf+964,x
 ora buf+965,x
 ora buf+1012,x
 ora buf+1013,x
 bne f08
fa8 lda $4000+160,y
 beq z08
 lda #0
fb8 sta $4000+160,y
 ldy #0
 sty zp0
 beq g08
f08 sta $4000+160,y
 ldy buf+965,x
 lda lo,y
 ldy buf+964,x
 ora hi,y
 sta zp0
 ldy buf+1013,x
 lda lo,y
 ldy buf+1012,x
 ora hi,y
 tay
g08 ldx zx
 lda col8,x
 tax
 lda dit4,y
W8_4 sta 19668,x
 lda dit5,y
W8_5 sta 19669,x
 lda dit6,y
W8_6 sta 19670,x
 lda dit7,y
W8_7 sta 19671,x
 ldy zp0
 lda dit0,y
W8_0 sta 19664,x
 lda dit1,y
W8_1 sta 19665,x
 lda dit2,y
W8_2 sta 19666,x
 lda dit3,y
W8_3 sta 19667,x
z08
 ldy zx
 ldx col2,y
 lda buf+1060,x
 ora buf+1061,x
 ora buf+1108,x
 ora buf+1109,x
 bne f09
fa9 lda $4000+180,y
 beq z09
 lda #0
fb9 sta $4000+180,y
 ldy #0
 sty zp0
 beq g09
f09 sta $4000+180,y
 ldy buf+1061,x
 lda lo,y
 ldy buf+1060,x
 ora hi,y
 sta zp0
 ldy buf+1109,x
 lda lo,y
 ldy buf+1108,x
 ora hi,y
 tay
g09 ldx zx
 lda col8,x
 tax
 lda dit4,y
W9_4 sta 19988,x
 lda dit5,y
W9_5 sta 19989,x
 lda dit6,y
W9_6 sta 19990,x
 lda dit7,y
W9_7 sta 19991,x
 ldy zp0
 lda dit0,y
W9_0 sta 19984,x
 lda dit1,y
W9_1 sta 19985,x
 lda dit2,y
W9_2 sta 19986,x
 lda dit3,y
W9_3 sta 19987,x
z09
 ldy zx
 ldx col2,y
 lda buf+1156,x
 ora buf+1157,x
 ora buf+1204,x
 ora buf+1205,x
 bne f010
fa10 lda $4000+256,y
 beq z010
 lda #0
fb10 sta $4000+256,y
 ldy #0
 sty zp0
 beq g010
f010 sta $4000+256,y
 ldy buf+1157,x
 lda lo,y
 ldy buf+1156,x
 ora hi,y
 sta zp0
 ldy buf+1205,x
 lda lo,y
 ldy buf+1204,x
 ora hi,y
 tay
g010 ldx zx
 lda col8,x
 tax
 lda dit4,y
W10_4 sta 20308,x
 lda dit5,y
W10_5 sta 20309,x
 lda dit6,y
W10_6 sta 20310,x
 lda dit7,y
W10_7 sta 20311,x
 ldy zp0
 lda dit0,y
W10_0 sta 20304,x
 lda dit1,y
W10_1 sta 20305,x
 lda dit2,y
W10_2 sta 20306,x
 lda dit3,y
W10_3 sta 20307,x
z010
 ldy zx
 ldx col2,y
 lda buf+1252,x
 ora buf+1253,x
 ora buf+1300,x
 ora buf+1301,x
 bne f011
fa11 lda $4000+276,y
 beq z011
 lda #0
fb11 sta $4000+276,y
 ldy #0
 sty zp0
 beq g011
f011 sta $4000+276,y
 ldy buf+1253,x
 lda lo,y
 ldy buf+1252,x
 ora hi,y
 sta zp0
 ldy buf+1301,x
 lda lo,y
 ldy buf+1300,x
 ora hi,y
 tay
g011 ldx zx
 lda col8,x
 tax
 lda dit4,y
W11_4 sta 20628,x
 lda dit5,y
W11_5 sta 20629,x
 lda dit6,y
W11_6 sta 20630,x
 lda dit7,y
W11_7 sta 20631,x
 ldy zp0
 lda dit0,y
W11_0 sta 20624,x
 lda dit1,y
W11_1 sta 20625,x
 lda dit2,y
W11_2 sta 20626,x
 lda dit3,y
W11_3 sta 20627,x
z011
 ldy zx
 ldx col2,y
 lda buf+1348,x
 ora buf+1349,x
 ora buf+1396,x
 ora buf+1397,x
 bne f012
fa12 lda $4000+296,y
 beq z012
 lda #0
fb12 sta $4000+296,y
 ldy #0
 sty zp0
 beq g012
f012 sta $4000+296,y
 ldy buf+1349,x
 lda lo,y
 ldy buf+1348,x
 ora hi,y
 sta zp0
 ldy buf+1397,x
 lda lo,y
 ldy buf+1396,x
 ora hi,y
 tay
g012 ldx zx
 lda col8,x
 tax
 lda dit4,y
W12_4 sta 20948,x
 lda dit5,y
W12_5 sta 20949,x
 lda dit6,y
W12_6 sta 20950,x
 lda dit7,y
W12_7 sta 20951,x
 ldy zp0
 lda dit0,y
W12_0 sta 20944,x
 lda dit1,y
W12_1 sta 20945,x
 lda dit2,y
W12_2 sta 20946,x
 lda dit3,y
W12_3 sta 20947,x
z012
 ldy zx
 ldx col2,y
 lda buf+1444,x
 ora buf+1445,x
 ora buf+1492,x
 ora buf+1493,x
 bne f013
fa13 lda $4000+316,y
 beq z013
 lda #0
fb13 sta $4000+316,y
 ldy #0
 sty zp0
 beq g013
f013 sta $4000+316,y
 ldy buf+1445,x
 lda lo,y
 ldy buf+1444,x
 ora hi,y
 sta zp0
 ldy buf+1493,x
 lda lo,y
 ldy buf+1492,x
 ora hi,y
 tay
g013 ldx zx
 lda col8,x
 tax
 lda dit4,y
W13_4 sta 21268,x
 lda dit5,y
W13_5 sta 21269,x
 lda dit6,y
W13_6 sta 21270,x
 lda dit7,y
W13_7 sta 21271,x
 ldy zp0
 lda dit0,y
W13_0 sta 21264,x
 lda dit1,y
W13_1 sta 21265,x
 lda dit2,y
W13_2 sta 21266,x
 lda dit3,y
W13_3 sta 21267,x
z013
 ldy zx
 ldx col2,y
 lda buf+1540,x
 ora buf+1541,x
 ora buf+1588,x
 ora buf+1589,x
 bne f014
fa14 lda $4000+336,y
 beq z014
 lda #0
fb14 sta $4000+336,y
 ldy #0
 sty zp0
 beq g014
f014 sta $4000+336,y
 ldy buf+1541,x
 lda lo,y
 ldy buf+1540,x
 ora hi,y
 sta zp0
 ldy buf+1589,x
 lda lo,y
 ldy buf+1588,x
 ora hi,y
 tay
g014 ldx zx
 lda col8,x
 tax
 lda dit4,y
W14_4 sta 21588,x
 lda dit5,y
W14_5 sta 21589,x
 lda dit6,y
W14_6 sta 21590,x
 lda dit7,y
W14_7 sta 21591,x
 ldy zp0
 lda dit0,y
W14_0 sta 21584,x
 lda dit1,y
W14_1 sta 21585,x
 lda dit2,y
W14_2 sta 21586,x
 lda dit3,y
W14_3 sta 21587,x
z014
 ldy zx
 ldx col2,y
 lda buf+1636,x
 ora buf+1637,x
 ora buf+1684,x
 ora buf+1685,x
 bne f015
fa15 lda $4000+356,y
 beq z015
 lda #0
fb15 sta $4000+356,y
 ldy #0
 sty zp0
 beq g015
f015 sta $4000+356,y
 ldy buf+1637,x
 lda lo,y
 ldy buf+1636,x
 ora hi,y
 sta zp0
 ldy buf+1685,x
 lda lo,y
 ldy buf+1684,x
 ora hi,y
 tay
g015 ldx zx
 lda col8,x
 tax
 lda dit4,y
W15_4 sta 21908,x
 lda dit5,y
W15_5 sta 21909,x
 lda dit6,y
W15_6 sta 21910,x
 lda dit7,y
W15_7 sta 21911,x
 ldy zp0
 lda dit0,y
W15_0 sta 21904,x
 lda dit1,y
W15_1 sta 21905,x
 lda dit2,y
W15_2 sta 21906,x
 lda dit3,y
W15_3 sta 21907,x
z015
 ldy zx
 ldx col2,y
 lda buf+1732,x
 ora buf+1733,x
 ora buf+1780,x
 ora buf+1781,x
 bne f016
fa16 lda $4000+376,y
 beq z016
 lda #0
fb16 sta $4000+376,y
 ldy #0
 sty zp0
 beq g016
f016 sta $4000+376,y
 ldy buf+1733,x
 lda lo,y
 ldy buf+1732,x
 ora hi,y
 sta zp0
 ldy buf+1781,x
 lda lo,y
 ldy buf+1780,x
 ora hi,y
 tay
g016 ldx zx
 lda col8,x
 tax
 lda dit4,y
W16_4 sta 22228,x
 lda dit5,y
W16_5 sta 22229,x
 lda dit6,y
W16_6 sta 22230,x
 lda dit7,y
W16_7 sta 22231,x
 ldy zp0
 lda dit0,y
W16_0 sta 22224,x
 lda dit1,y
W16_1 sta 22225,x
 lda dit2,y
W16_2 sta 22226,x
 lda dit3,y
W16_3 sta 22227,x
z016
 ldy zx
 ldx col2,y
 lda buf+1828,x
 ora buf+1829,x
 ora buf+1876,x
 ora buf+1877,x
 bne f017
fa17 lda $4000+396,y
 beq z017
 lda #0
fb17 sta $4000+396,y
 ldy #0
 sty zp0
 beq g017
f017 sta $4000+396,y
 ldy buf+1829,x
 lda lo,y
 ldy buf+1828,x
 ora hi,y
 sta zp0
 ldy buf+1877,x
 lda lo,y
 ldy buf+1876,x
 ora hi,y
 tay
g017 ldx zx
 lda col8,x
 tax
 lda dit4,y
W17_4 sta 22548,x
 lda dit5,y
W17_5 sta 22549,x
 lda dit6,y
W17_6 sta 22550,x
 lda dit7,y
W17_7 sta 22551,x
 ldy zp0
 lda dit0,y
W17_0 sta 22544,x
 lda dit1,y
W17_1 sta 22545,x
 lda dit2,y
W17_2 sta 22546,x
 lda dit3,y
W17_3 sta 22547,x
z017
 ldy zx
 ldx col2,y
 lda buf+1924,x
 ora buf+1925,x
 ora buf+1972,x
 ora buf+1973,x
 bne f018
fa18 lda $4000+416,y
 beq z018
 lda #0
fb18 sta $4000+416,y
 ldy #0
 sty zp0
 beq g018
f018 sta $4000+416,y
 ldy buf+1925,x
 lda lo,y
 ldy buf+1924,x
 ora hi,y
 sta zp0
 ldy buf+1973,x
 lda lo,y
 ldy buf+1972,x
 ora hi,y
 tay
g018 ldx zx
 lda col8,x
 tax
 lda dit4,y
W18_4 sta 22868,x
 lda dit5,y
W18_5 sta 22869,x
 lda dit6,y
W18_6 sta 22870,x
 lda dit7,y
W18_7 sta 22871,x
 ldy zp0
 lda dit0,y
W18_0 sta 22864,x
 lda dit1,y
W18_1 sta 22865,x
 lda dit2,y
W18_2 sta 22866,x
 lda dit3,y
W18_3 sta 22867,x
z018
 ldy zx
 ldx col2,y
 lda buf+2020,x
 ora buf+2021,x
 ora buf+2068,x
 ora buf+2069,x
 bne f019
fa19 lda $4000+436,y
 beq z019
 lda #0
fb19 sta $4000+436,y
 ldy #0
 sty zp0
 beq g019
f019 sta $4000+436,y
 ldy buf+2021,x
 lda lo,y
 ldy buf+2020,x
 ora hi,y
 sta zp0
 ldy buf+2069,x
 lda lo,y
 ldy buf+2068,x
 ora hi,y
 tay
g019 ldx zx
 lda col8,x
 tax
 lda dit4,y
W19_4 sta 23188,x
 lda dit5,y
W19_5 sta 23189,x
 lda dit6,y
W19_6 sta 23190,x
 lda dit7,y
W19_7 sta 23191,x
 ldy zp0
 lda dit0,y
W19_0 sta 23184,x
 lda dit1,y
W19_1 sta 23185,x
 lda dit2,y
W19_2 sta 23186,x
 lda dit3,y
W19_3 sta 23187,x
z019
 inc zx
 lda zx
 cmp #20
 beq e0
 jmp b0
e0 rts
flipbank ldx #219
 ldy #0
fl1 lda siteL,x
 sta p1
 lda siteH,x
 sta p1+1
 lda (p1),y
 eor #$20
 sta (p1),y
 dex
 cpx #$ff
 bne fl1
 rts
siteL .byte <(W0_0+2),<(W0_1+2),<(W0_2+2),<(W0_3+2),<(W0_4+2),<(W0_5+2),<(W0_6+2),<(W0_7+2),<(fa0+2),<(fb0+2),<(f00+2),<(W1_0+2),<(W1_1+2),<(W1_2+2),<(W1_3+2),<(W1_4+2),<(W1_5+2),<(W1_6+2),<(W1_7+2),<(fa1+2),<(fb1+2),<(f01+2),<(W2_0+2),<(W2_1+2),<(W2_2+2),<(W2_3+2),<(W2_4+2),<(W2_5+2),<(W2_6+2),<(W2_7+2),<(fa2+2),<(fb2+2),<(f02+2),<(W3_0+2),<(W3_1+2),<(W3_2+2),<(W3_3+2),<(W3_4+2),<(W3_5+2),<(W3_6+2),<(W3_7+2),<(fa3+2),<(fb3+2),<(f03+2),<(W4_0+2),<(W4_1+2),<(W4_2+2),<(W4_3+2),<(W4_4+2),<(W4_5+2),<(W4_6+2),<(W4_7+2),<(fa4+2),<(fb4+2),<(f04+2),<(W5_0+2),<(W5_1+2),<(W5_2+2),<(W5_3+2),<(W5_4+2),<(W5_5+2),<(W5_6+2),<(W5_7+2),<(fa5+2),<(fb5+2),<(f05+2),<(W6_0+2),<(W6_1+2),<(W6_2+2),<(W6_3+2),<(W6_4+2),<(W6_5+2),<(W6_6+2),<(W6_7+2),<(fa6+2),<(fb6+2),<(f06+2),<(W7_0+2),<(W7_1+2),<(W7_2+2),<(W7_3+2),<(W7_4+2),<(W7_5+2),<(W7_6+2),<(W7_7+2),<(fa7+2),<(fb7+2),<(f07+2),<(W8_0+2),<(W8_1+2),<(W8_2+2),<(W8_3+2),<(W8_4+2),<(W8_5+2),<(W8_6+2),<(W8_7+2),<(fa8+2),<(fb8+2),<(f08+2),<(W9_0+2),<(W9_1+2),<(W9_2+2),<(W9_3+2),<(W9_4+2),<(W9_5+2),<(W9_6+2),<(W9_7+2),<(fa9+2),<(fb9+2),<(f09+2),<(W10_0+2),<(W10_1+2),<(W10_2+2),<(W10_3+2),<(W10_4+2),<(W10_5+2),<(W10_6+2),<(W10_7+2),<(fa10+2),<(fb10+2),<(f010+2),<(W11_0+2),<(W11_1+2),<(W11_2+2),<(W11_3+2),<(W11_4+2),<(W11_5+2),<(W11_6+2),<(W11_7+2),<(fa11+2),<(fb11+2),<(f011+2),<(W12_0+2),<(W12_1+2),<(W12_2+2),<(W12_3+2),<(W12_4+2),<(W12_5+2),<(W12_6+2),<(W12_7+2),<(fa12+2),<(fb12+2),<(f012+2),<(W13_0+2),<(W13_1+2),<(W13_2+2),<(W13_3+2),<(W13_4+2),<(W13_5+2),<(W13_6+2),<(W13_7+2),<(fa13+2),<(fb13+2),<(f013+2),<(W14_0+2),<(W14_1+2),<(W14_2+2),<(W14_3+2),<(W14_4+2),<(W14_5+2),<(W14_6+2),<(W14_7+2),<(fa14+2),<(fb14+2),<(f014+2),<(W15_0+2),<(W15_1+2),<(W15_2+2),<(W15_3+2),<(W15_4+2),<(W15_5+2),<(W15_6+2),<(W15_7+2),<(fa15+2),<(fb15+2),<(f015+2),<(W16_0+2),<(W16_1+2),<(W16_2+2),<(W16_3+2),<(W16_4+2),<(W16_5+2),<(W16_6+2),<(W16_7+2),<(fa16+2),<(fb16+2),<(f016+2),<(W17_0+2),<(W17_1+2),<(W17_2+2),<(W17_3+2),<(W17_4+2),<(W17_5+2),<(W17_6+2),<(W17_7+2),<(fa17+2),<(fb17+2),<(f017+2),<(W18_0+2),<(W18_1+2),<(W18_2+2),<(W18_3+2),<(W18_4+2),<(W18_5+2),<(W18_6+2),<(W18_7+2),<(fa18+2),<(fb18+2),<(f018+2),<(W19_0+2),<(W19_1+2),<(W19_2+2),<(W19_3+2),<(W19_4+2),<(W19_5+2),<(W19_6+2),<(W19_7+2),<(fa19+2),<(fb19+2),<(f019+2)
siteH .byte >(W0_0+2),>(W0_1+2),>(W0_2+2),>(W0_3+2),>(W0_4+2),>(W0_5+2),>(W0_6+2),>(W0_7+2),>(fa0+2),>(fb0+2),>(f00+2),>(W1_0+2),>(W1_1+2),>(W1_2+2),>(W1_3+2),>(W1_4+2),>(W1_5+2),>(W1_6+2),>(W1_7+2),>(fa1+2),>(fb1+2),>(f01+2),>(W2_0+2),>(W2_1+2),>(W2_2+2),>(W2_3+2),>(W2_4+2),>(W2_5+2),>(W2_6+2),>(W2_7+2),>(fa2+2),>(fb2+2),>(f02+2),>(W3_0+2),>(W3_1+2),>(W3_2+2),>(W3_3+2),>(W3_4+2),>(W3_5+2),>(W3_6+2),>(W3_7+2),>(fa3+2),>(fb3+2),>(f03+2),>(W4_0+2),>(W4_1+2),>(W4_2+2),>(W4_3+2),>(W4_4+2),>(W4_5+2),>(W4_6+2),>(W4_7+2),>(fa4+2),>(fb4+2),>(f04+2),>(W5_0+2),>(W5_1+2),>(W5_2+2),>(W5_3+2),>(W5_4+2),>(W5_5+2),>(W5_6+2),>(W5_7+2),>(fa5+2),>(fb5+2),>(f05+2),>(W6_0+2),>(W6_1+2),>(W6_2+2),>(W6_3+2),>(W6_4+2),>(W6_5+2),>(W6_6+2),>(W6_7+2),>(fa6+2),>(fb6+2),>(f06+2),>(W7_0+2),>(W7_1+2),>(W7_2+2),>(W7_3+2),>(W7_4+2),>(W7_5+2),>(W7_6+2),>(W7_7+2),>(fa7+2),>(fb7+2),>(f07+2),>(W8_0+2),>(W8_1+2),>(W8_2+2),>(W8_3+2),>(W8_4+2),>(W8_5+2),>(W8_6+2),>(W8_7+2),>(fa8+2),>(fb8+2),>(f08+2),>(W9_0+2),>(W9_1+2),>(W9_2+2),>(W9_3+2),>(W9_4+2),>(W9_5+2),>(W9_6+2),>(W9_7+2),>(fa9+2),>(fb9+2),>(f09+2),>(W10_0+2),>(W10_1+2),>(W10_2+2),>(W10_3+2),>(W10_4+2),>(W10_5+2),>(W10_6+2),>(W10_7+2),>(fa10+2),>(fb10+2),>(f010+2),>(W11_0+2),>(W11_1+2),>(W11_2+2),>(W11_3+2),>(W11_4+2),>(W11_5+2),>(W11_6+2),>(W11_7+2),>(fa11+2),>(fb11+2),>(f011+2),>(W12_0+2),>(W12_1+2),>(W12_2+2),>(W12_3+2),>(W12_4+2),>(W12_5+2),>(W12_6+2),>(W12_7+2),>(fa12+2),>(fb12+2),>(f012+2),>(W13_0+2),>(W13_1+2),>(W13_2+2),>(W13_3+2),>(W13_4+2),>(W13_5+2),>(W13_6+2),>(W13_7+2),>(fa13+2),>(fb13+2),>(f013+2),>(W14_0+2),>(W14_1+2),>(W14_2+2),>(W14_3+2),>(W14_4+2),>(W14_5+2),>(W14_6+2),>(W14_7+2),>(fa14+2),>(fb14+2),>(f014+2),>(W15_0+2),>(W15_1+2),>(W15_2+2),>(W15_3+2),>(W15_4+2),>(W15_5+2),>(W15_6+2),>(W15_7+2),>(fa15+2),>(fb15+2),>(f015+2),>(W16_0+2),>(W16_1+2),>(W16_2+2),>(W16_3+2),>(W16_4+2),>(W16_5+2),>(W16_6+2),>(W16_7+2),>(fa16+2),>(fb16+2),>(f016+2),>(W17_0+2),>(W17_1+2),>(W17_2+2),>(W17_3+2),>(W17_4+2),>(W17_5+2),>(W17_6+2),>(W17_7+2),>(fa17+2),>(fb17+2),>(f017+2),>(W18_0+2),>(W18_1+2),>(W18_2+2),>(W18_3+2),>(W18_4+2),>(W18_5+2),>(W18_6+2),>(W18_7+2),>(fa18+2),>(fb18+2),>(f018+2),>(W19_0+2),>(W19_1+2),>(W19_2+2),>(W19_3+2),>(W19_4+2),>(W19_5+2),>(W19_6+2),>(W19_7+2),>(fa19+2),>(fb19+2),>(f019+2)
