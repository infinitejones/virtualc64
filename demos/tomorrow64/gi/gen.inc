WALLCH = 225
LAMPCH = 255
NLEV = 4
RSH = 1984
SSH = 3600
RSV = 1808
SSV = 3880
mergeR
 clc
 ldx #24
lR4
 ldy SR+3175,x
 lda tab7,y
 ldy SR+3200,x
 adc tab7,y
 lsr
 clc
 sta HA+1328,x
 ldy SR+3200,x
 lda tab8,y
 ldy SR+3225,x
 adc tab8,y
 lsr
 clc
 sta HA+1369,x
 ldy SR+3225,x
 lda tab9,y
 ldy SR+3250,x
 adc tab9,y
 lsr
 clc
 sta HA+1410,x
 ldy SR+3250,x
 lda tab10,y
 ldy SR+3275,x
 adc tab10,y
 lsr
 clc
 sta HA+1451,x
 ldy SR+3275,x
 lda tab11,y
 ldy SR+3300,x
 adc tab11,y
 lsr
 clc
 sta HA+1492,x
 ldy SR+3300,x
 lda tab12,y
 ldy SR+3325,x
 adc tab12,y
 lsr
 clc
 sta HA+1533,x
 ldy SR+3325,x
 lda tab13,y
 ldy SR+3350,x
 adc tab13,y
 lsr
 clc
 sta HA+1574,x
 ldy SR+3350,x
 lda tab14,y
 ldy SR+3375,x
 adc tab14,y
 lsr
 clc
 sta HA+1615,x
 ldy SR+3375,x
 lda tab14,y
 ldy SR+3400,x
 adc tab14,y
 lsr
 clc
 sta HA+1656,x
 ldy SR+3400,x
 lda tab13,y
 ldy SR+3425,x
 adc tab13,y
 lsr
 clc
 sta HA+1697,x
 ldy SR+3425,x
 lda tab12,y
 ldy SR+3450,x
 adc tab12,y
 lsr
 clc
 sta HA+1738,x
 ldy SR+3450,x
 lda tab11,y
 ldy SR+3475,x
 adc tab11,y
 lsr
 clc
 sta HA+1779,x
 ldy SR+3475,x
 lda tab10,y
 ldy SR+3500,x
 adc tab10,y
 lsr
 clc
 sta HA+1820,x
 ldy SR+3500,x
 lda tab9,y
 ldy SR+3525,x
 adc tab9,y
 lsr
 clc
 sta HA+1861,x
 ldy SR+3525,x
 lda tab8,y
 ldy SR+3550,x
 adc tab8,y
 lsr
 clc
 sta HA+1902,x
 ldy SR+3550,x
 lda tab7,y
 ldy SR+3575,x
 adc tab7,y
 lsr
 clc
 sta HA+1943,x
 ldy SR+2750,x
 beq c33
 lda tab7,y
 bcc d33
c33 lda HA+1328+(-16),x
d33
 ldy SR+2775,x
 beq c34
 adc tab7,y
 bcc d34
c34 adc HA+1328+(-14),x
d34
 lsr
 clc
 sta HA+672,x
 ldy SR+2775,x
 beq c35
 lda tab8,y
 bcc d35
c35 lda HA+1369+(-14),x
d35
 ldy SR+2800,x
 beq c36
 adc tab8,y
 bcc d36
c36 adc HA+1369+(-12),x
d36
 lsr
 clc
 sta HA+713,x
 ldy SR+2800,x
 beq c37
 lda tab9,y
 bcc d37
c37 lda HA+1410+(-12),x
d37
 ldy SR+2825,x
 beq c38
 adc tab9,y
 bcc d38
c38 adc HA+1410+(-10),x
d38
 lsr
 clc
 sta HA+754,x
 ldy SR+2825,x
 beq c39
 lda tab10,y
 bcc d39
c39 lda HA+1451+(-10),x
d39
 ldy SR+2850,x
 beq c40
 adc tab10,y
 bcc d40
c40 adc HA+1451+(-8),x
d40
 lsr
 clc
 sta HA+795,x
 ldy SR+2850,x
 beq c41
 lda tab11,y
 bcc d41
c41 lda HA+1492+(-8),x
d41
 ldy SR+2875,x
 beq c42
 adc tab11,y
 bcc d42
c42 adc HA+1492+(-6),x
d42
 lsr
 clc
 sta HA+836,x
 ldy SR+2875,x
 beq c43
 lda tab12,y
 bcc d43
c43 lda HA+1533+(-6),x
d43
 ldy SR+2900,x
 beq c44
 adc tab12,y
 bcc d44
c44 adc HA+1533+(-4),x
d44
 lsr
 clc
 sta HA+877,x
 ldy SR+2900,x
 beq c45
 lda tab13,y
 bcc d45
c45 lda HA+1574+(-4),x
d45
 ldy SR+2925,x
 beq c46
 adc tab13,y
 bcc d46
c46 adc HA+1574+(-2),x
d46
 lsr
 clc
 sta HA+918,x
 ldy SR+2925,x
 beq c47
 lda tab14,y
 bcc d47
c47 lda HA+1615+(-2),x
d47
 ldy SR+2950,x
 beq c48
 adc tab14,y
 bcc d48
c48 adc HA+1615+(0),x
d48
 lsr
 clc
 sta HA+959,x
 ldy SR+2950,x
 beq c49
 lda tab14,y
 bcc d49
c49 lda HA+1656+(0),x
d49
 ldy SR+2975,x
 beq c50
 adc tab14,y
 bcc d50
c50 adc HA+1656+(2),x
d50
 lsr
 clc
 sta HA+1000,x
 ldy SR+2975,x
 beq c51
 lda tab13,y
 bcc d51
c51 lda HA+1697+(2),x
d51
 ldy SR+3000,x
 beq c52
 adc tab13,y
 bcc d52
c52 adc HA+1697+(4),x
d52
 lsr
 clc
 sta HA+1041,x
 ldy SR+3000,x
 beq c53
 lda tab12,y
 bcc d53
c53 lda HA+1738+(4),x
d53
 ldy SR+3025,x
 beq c54
 adc tab12,y
 bcc d54
c54 adc HA+1738+(6),x
d54
 lsr
 clc
 sta HA+1082,x
 ldy SR+3025,x
 beq c55
 lda tab11,y
 bcc d55
c55 lda HA+1779+(6),x
d55
 ldy SR+3050,x
 beq c56
 adc tab11,y
 bcc d56
c56 adc HA+1779+(8),x
d56
 lsr
 clc
 sta HA+1123,x
 ldy SR+3050,x
 beq c57
 lda tab10,y
 bcc d57
c57 lda HA+1820+(8),x
d57
 ldy SR+3075,x
 beq c58
 adc tab10,y
 bcc d58
c58 adc HA+1820+(10),x
d58
 lsr
 clc
 sta HA+1164,x
 ldy SR+3075,x
 beq c59
 lda tab9,y
 bcc d59
c59 lda HA+1861+(10),x
d59
 ldy SR+3100,x
 beq c60
 adc tab9,y
 bcc d60
c60 adc HA+1861+(12),x
d60
 lsr
 clc
 sta HA+1205,x
 ldy SR+3100,x
 beq c61
 lda tab8,y
 bcc d61
c61 lda HA+1902+(12),x
d61
 ldy SR+3125,x
 beq c62
 adc tab8,y
 bcc d62
c62 adc HA+1902+(14),x
d62
 lsr
 clc
 sta HA+1246,x
 ldy SR+3125,x
 beq c63
 lda tab7,y
 bcc d63
c63 lda HA+1943+(14),x
d63
 ldy SR+3150,x
 beq c64
 adc tab7,y
 bcc d64
c64 adc HA+1943+(16),x
d64
 lsr
 clc
 sta HA+1287,x
 ldy SR+2325,x
 beq c65
 lda tab7,y
 bcc d65
c65 lda HA+672+(-16),x
d65
 ldy SR+2350,x
 beq c66
 adc tab7,y
 bcc d66
c66 adc HA+672+(-14),x
d66
 lsr
 clc
 sta HA+16,x
 ldy SR+2350,x
 beq c67
 lda tab8,y
 bcc d67
c67 lda HA+713+(-14),x
d67
 ldy SR+2375,x
 beq c68
 adc tab8,y
 bcc d68
c68 adc HA+713+(-12),x
d68
 lsr
 clc
 sta HA+57,x
 ldy SR+2375,x
 beq c69
 lda tab9,y
 bcc d69
c69 lda HA+754+(-12),x
d69
 ldy SR+2400,x
 beq c70
 adc tab9,y
 bcc d70
c70 adc HA+754+(-10),x
d70
 lsr
 clc
 sta HA+98,x
 ldy SR+2400,x
 beq c71
 lda tab10,y
 bcc d71
c71 lda HA+795+(-10),x
d71
 ldy SR+2425,x
 beq c72
 adc tab10,y
 bcc d72
c72 adc HA+795+(-8),x
d72
 lsr
 clc
 sta HA+139,x
 ldy SR+2425,x
 beq c73
 lda tab11,y
 bcc d73
c73 lda HA+836+(-8),x
d73
 ldy SR+2450,x
 beq c74
 adc tab11,y
 bcc d74
c74 adc HA+836+(-6),x
d74
 lsr
 clc
 sta HA+180,x
 ldy SR+2450,x
 beq c75
 lda tab12,y
 bcc d75
c75 lda HA+877+(-6),x
d75
 ldy SR+2475,x
 beq c76
 adc tab12,y
 bcc d76
c76 adc HA+877+(-4),x
d76
 lsr
 clc
 sta HA+221,x
 ldy SR+2475,x
 beq c77
 lda tab13,y
 bcc d77
c77 lda HA+918+(-4),x
d77
 ldy SR+2500,x
 beq c78
 adc tab13,y
 bcc d78
c78 adc HA+918+(-2),x
d78
 lsr
 clc
 sta HA+262,x
 ldy SR+2500,x
 beq c79
 lda tab14,y
 bcc d79
c79 lda HA+959+(-2),x
d79
 ldy SR+2525,x
 beq c80
 adc tab14,y
 bcc d80
c80 adc HA+959+(0),x
d80
 lsr
 clc
 sta HA+303,x
 ldy SR+2525,x
 beq c81
 lda tab14,y
 bcc d81
c81 lda HA+1000+(0),x
d81
 ldy SR+2550,x
 beq c82
 adc tab14,y
 bcc d82
c82 adc HA+1000+(2),x
d82
 lsr
 clc
 sta HA+344,x
 ldy SR+2550,x
 beq c83
 lda tab13,y
 bcc d83
c83 lda HA+1041+(2),x
d83
 ldy SR+2575,x
 beq c84
 adc tab13,y
 bcc d84
c84 adc HA+1041+(4),x
d84
 lsr
 clc
 sta HA+385,x
 ldy SR+2575,x
 beq c85
 lda tab12,y
 bcc d85
c85 lda HA+1082+(4),x
d85
 ldy SR+2600,x
 beq c86
 adc tab12,y
 bcc d86
c86 adc HA+1082+(6),x
d86
 lsr
 clc
 sta HA+426,x
 ldy SR+2600,x
 beq c87
 lda tab11,y
 bcc d87
c87 lda HA+1123+(6),x
d87
 ldy SR+2625,x
 beq c88
 adc tab11,y
 bcc d88
c88 adc HA+1123+(8),x
d88
 lsr
 clc
 sta HA+467,x
 ldy SR+2625,x
 beq c89
 lda tab10,y
 bcc d89
c89 lda HA+1164+(8),x
d89
 ldy SR+2650,x
 beq c90
 adc tab10,y
 bcc d90
c90 adc HA+1164+(10),x
d90
 lsr
 clc
 sta HA+508,x
 ldy SR+2650,x
 beq c91
 lda tab9,y
 bcc d91
c91 lda HA+1205+(10),x
d91
 ldy SR+2675,x
 beq c92
 adc tab9,y
 bcc d92
c92 adc HA+1205+(12),x
d92
 lsr
 clc
 sta HA+549,x
 ldy SR+2675,x
 beq c93
 lda tab8,y
 bcc d93
c93 lda HA+1246+(12),x
d93
 ldy SR+2700,x
 beq c94
 adc tab8,y
 bcc d94
c94 adc HA+1246+(14),x
d94
 lsr
 clc
 sta HA+590,x
 ldy SR+2700,x
 beq c95
 lda tab7,y
 bcc d95
c95 lda HA+1287+(14),x
d95
 ldy SR+2725,x
 beq c96
 adc tab7,y
 bcc d96
c96 adc HA+1287+(16),x
d96
 lsr
 clc
 sta HA+631,x
 dex
 bmi xR4
 jmp lR4
xR4
 clc
 ldx #24
lR3
 lda HA+1328,x
 adc HA+1369,x
 sta HB+1328,x
 lda HA+1410,x
 adc HA+1451,x
 sta HB+1369,x
 lda HA+1492,x
 adc HA+1533,x
 sta HB+1410,x
 lda HA+1574,x
 adc HA+1615,x
 sta HB+1451,x
 lda HA+1656,x
 adc HA+1697,x
 sta HB+1492,x
 lda HA+1738,x
 adc HA+1779,x
 sta HB+1533,x
 lda HA+1820,x
 adc HA+1861,x
 sta HB+1574,x
 lda HA+1902,x
 adc HA+1943,x
 sta HB+1615,x
 ldy SR+2100,x
 beq c97
 lda tab7,y
 bcc d97
c97 lda HA+1328+(-8),x
d97
 ldy SR+2125,x
 beq c98
 adc tab8,y
 bcc d98
c98 adc HA+1369+(-6),x
d98
 sta HB+1000,x
 ldy SR+2125,x
 beq c99
 lda tab9,y
 bcc d99
c99 lda HA+1410+(-6),x
d99
 ldy SR+2150,x
 beq c100
 adc tab10,y
 bcc d100
c100 adc HA+1451+(-4),x
d100
 sta HB+1041,x
 ldy SR+2150,x
 beq c101
 lda tab11,y
 bcc d101
c101 lda HA+1492+(-4),x
d101
 ldy SR+2175,x
 beq c102
 adc tab12,y
 bcc d102
c102 adc HA+1533+(-2),x
d102
 sta HB+1082,x
 ldy SR+2175,x
 beq c103
 lda tab13,y
 bcc d103
c103 lda HA+1574+(-2),x
d103
 ldy SR+2200,x
 beq c104
 adc tab14,y
 bcc d104
c104 adc HA+1615+(0),x
d104
 sta HB+1123,x
 ldy SR+2200,x
 beq c105
 lda tab14,y
 bcc d105
c105 lda HA+1656+(0),x
d105
 ldy SR+2225,x
 beq c106
 adc tab13,y
 bcc d106
c106 adc HA+1697+(2),x
d106
 sta HB+1164,x
 ldy SR+2225,x
 beq c107
 lda tab12,y
 bcc d107
c107 lda HA+1738+(2),x
d107
 ldy SR+2250,x
 beq c108
 adc tab11,y
 bcc d108
c108 adc HA+1779+(4),x
d108
 sta HB+1205,x
 ldy SR+2250,x
 beq c109
 lda tab10,y
 bcc d109
c109 lda HA+1820+(4),x
d109
 ldy SR+2275,x
 beq c110
 adc tab9,y
 bcc d110
c110 adc HA+1861+(6),x
d110
 sta HB+1246,x
 ldy SR+2275,x
 beq c111
 lda tab8,y
 bcc d111
c111 lda HA+1902+(6),x
d111
 ldy SR+2300,x
 beq c112
 adc tab7,y
 bcc d112
c112 adc HA+1943+(8),x
d112
 sta HB+1287,x
 lda HA+672,x
 adc HA+713,x
 sta HB+672,x
 lda HA+754,x
 adc HA+795,x
 sta HB+713,x
 lda HA+836,x
 adc HA+877,x
 sta HB+754,x
 lda HA+918,x
 adc HA+959,x
 sta HB+795,x
 lda HA+1000,x
 adc HA+1041,x
 sta HB+836,x
 lda HA+1082,x
 adc HA+1123,x
 sta HB+877,x
 lda HA+1164,x
 adc HA+1205,x
 sta HB+918,x
 lda HA+1246,x
 adc HA+1287,x
 sta HB+959,x
 ldy SR+1875,x
 beq c113
 lda tab7,y
 bcc d113
c113 lda HA+672+(-8),x
d113
 ldy SR+1900,x
 beq c114
 adc tab8,y
 bcc d114
c114 adc HA+713+(-6),x
d114
 sta HB+344,x
 ldy SR+1900,x
 beq c115
 lda tab9,y
 bcc d115
c115 lda HA+754+(-6),x
d115
 ldy SR+1925,x
 beq c116
 adc tab10,y
 bcc d116
c116 adc HA+795+(-4),x
d116
 sta HB+385,x
 ldy SR+1925,x
 beq c117
 lda tab11,y
 bcc d117
c117 lda HA+836+(-4),x
d117
 ldy SR+1950,x
 beq c118
 adc tab12,y
 bcc d118
c118 adc HA+877+(-2),x
d118
 sta HB+426,x
 ldy SR+1950,x
 beq c119
 lda tab13,y
 bcc d119
c119 lda HA+918+(-2),x
d119
 ldy SR+1975,x
 beq c120
 adc tab14,y
 bcc d120
c120 adc HA+959+(0),x
d120
 sta HB+467,x
 ldy SR+1975,x
 beq c121
 lda tab14,y
 bcc d121
c121 lda HA+1000+(0),x
d121
 ldy SR+2000,x
 beq c122
 adc tab13,y
 bcc d122
c122 adc HA+1041+(2),x
d122
 sta HB+508,x
 ldy SR+2000,x
 beq c123
 lda tab12,y
 bcc d123
c123 lda HA+1082+(2),x
d123
 ldy SR+2025,x
 beq c124
 adc tab11,y
 bcc d124
c124 adc HA+1123+(4),x
d124
 sta HB+549,x
 ldy SR+2025,x
 beq c125
 lda tab10,y
 bcc d125
c125 lda HA+1164+(4),x
d125
 ldy SR+2050,x
 beq c126
 adc tab9,y
 bcc d126
c126 adc HA+1205+(6),x
d126
 sta HB+590,x
 ldy SR+2050,x
 beq c127
 lda tab8,y
 bcc d127
c127 lda HA+1246+(6),x
d127
 ldy SR+2075,x
 beq c128
 adc tab7,y
 bcc d128
c128 adc HA+1287+(8),x
d128
 sta HB+631,x
 lda HA+16,x
 adc HA+57,x
 sta HB+16,x
 lda HA+98,x
 adc HA+139,x
 sta HB+57,x
 lda HA+180,x
 adc HA+221,x
 sta HB+98,x
 lda HA+262,x
 adc HA+303,x
 sta HB+139,x
 lda HA+344,x
 adc HA+385,x
 sta HB+180,x
 lda HA+426,x
 adc HA+467,x
 sta HB+221,x
 lda HA+508,x
 adc HA+549,x
 sta HB+262,x
 lda HA+590,x
 adc HA+631,x
 sta HB+303,x
 dex
 bmi xR3
 jmp lR3
xR3
 clc
 ldx #24
lR2
 ldy SR+1750,x
 lda tab3,y
 ldy SR+1775,x
 adc tab4,y
 sta HA+1492,x
 ldy SR+1775,x
 lda tab5,y
 ldy SR+1800,x
 adc tab6,y
 sta HA+1533,x
 ldy SR+1800,x
 lda tab6,y
 ldy SR+1825,x
 adc tab5,y
 sta HA+1574,x
 ldy SR+1825,x
 lda tab4,y
 ldy SR+1850,x
 adc tab3,y
 sta HA+1615,x
 lda HB+1328,x
 adc HB+1369,x
 sta HA+1328,x
 lda HB+1410,x
 adc HB+1451,x
 sta HA+1369,x
 lda HB+1492,x
 adc HB+1533,x
 sta HA+1410,x
 lda HB+1574,x
 adc HB+1615,x
 sta HA+1451,x
 ldy SR+1625,x
 beq c137
 lda tab3,y
 bcc d137
c137 lda HB+1328+(-4),x
d137
 ldy SR+1650,x
 beq c138
 adc tab4,y
 bcc d138
c138 adc HB+1369+(-2),x
d138
 sta HA+1164,x
 ldy SR+1650,x
 beq c139
 lda tab5,y
 bcc d139
c139 lda HB+1410+(-2),x
d139
 ldy SR+1675,x
 beq c140
 adc tab6,y
 bcc d140
c140 adc HB+1451+(0),x
d140
 sta HA+1205,x
 ldy SR+1675,x
 beq c141
 lda tab6,y
 bcc d141
c141 lda HB+1492+(0),x
d141
 ldy SR+1700,x
 beq c142
 adc tab5,y
 bcc d142
c142 adc HB+1533+(2),x
d142
 sta HA+1246,x
 ldy SR+1700,x
 beq c143
 lda tab4,y
 bcc d143
c143 lda HB+1574+(2),x
d143
 ldy SR+1725,x
 beq c144
 adc tab3,y
 bcc d144
c144 adc HB+1615+(4),x
d144
 sta HA+1287,x
 lda HB+1000,x
 adc HB+1041,x
 sta HA+1000,x
 lda HB+1082,x
 adc HB+1123,x
 sta HA+1041,x
 lda HB+1164,x
 adc HB+1205,x
 sta HA+1082,x
 lda HB+1246,x
 adc HB+1287,x
 sta HA+1123,x
 ldy SR+1500,x
 beq c145
 lda tab3,y
 bcc d145
c145 lda HB+1000+(-4),x
d145
 ldy SR+1525,x
 beq c146
 adc tab4,y
 bcc d146
c146 adc HB+1041+(-2),x
d146
 sta HA+836,x
 ldy SR+1525,x
 beq c147
 lda tab5,y
 bcc d147
c147 lda HB+1082+(-2),x
d147
 ldy SR+1550,x
 beq c148
 adc tab6,y
 bcc d148
c148 adc HB+1123+(0),x
d148
 sta HA+877,x
 ldy SR+1550,x
 beq c149
 lda tab6,y
 bcc d149
c149 lda HB+1164+(0),x
d149
 ldy SR+1575,x
 beq c150
 adc tab5,y
 bcc d150
c150 adc HB+1205+(2),x
d150
 sta HA+918,x
 ldy SR+1575,x
 beq c151
 lda tab4,y
 bcc d151
c151 lda HB+1246+(2),x
d151
 ldy SR+1600,x
 beq c152
 adc tab3,y
 bcc d152
c152 adc HB+1287+(4),x
d152
 sta HA+959,x
 lda HB+672,x
 adc HB+713,x
 sta HA+672,x
 lda HB+754,x
 adc HB+795,x
 sta HA+713,x
 lda HB+836,x
 adc HB+877,x
 sta HA+754,x
 lda HB+918,x
 adc HB+959,x
 sta HA+795,x
 ldy SR+1375,x
 beq c153
 lda tab3,y
 bcc d153
c153 lda HB+672+(-4),x
d153
 ldy SR+1400,x
 beq c154
 adc tab4,y
 bcc d154
c154 adc HB+713+(-2),x
d154
 sta HA+508,x
 ldy SR+1400,x
 beq c155
 lda tab5,y
 bcc d155
c155 lda HB+754+(-2),x
d155
 ldy SR+1425,x
 beq c156
 adc tab6,y
 bcc d156
c156 adc HB+795+(0),x
d156
 sta HA+549,x
 ldy SR+1425,x
 beq c157
 lda tab6,y
 bcc d157
c157 lda HB+836+(0),x
d157
 ldy SR+1450,x
 beq c158
 adc tab5,y
 bcc d158
c158 adc HB+877+(2),x
d158
 sta HA+590,x
 ldy SR+1450,x
 beq c159
 lda tab4,y
 bcc d159
c159 lda HB+918+(2),x
d159
 ldy SR+1475,x
 beq c160
 adc tab3,y
 bcc d160
c160 adc HB+959+(4),x
d160
 sta HA+631,x
 lda HB+344,x
 adc HB+385,x
 sta HA+344,x
 lda HB+426,x
 adc HB+467,x
 sta HA+385,x
 lda HB+508,x
 adc HB+549,x
 sta HA+426,x
 lda HB+590,x
 adc HB+631,x
 sta HA+467,x
 ldy SR+1250,x
 beq c161
 lda tab3,y
 bcc d161
c161 lda HB+344+(-4),x
d161
 ldy SR+1275,x
 beq c162
 adc tab4,y
 bcc d162
c162 adc HB+385+(-2),x
d162
 sta HA+180,x
 ldy SR+1275,x
 beq c163
 lda tab5,y
 bcc d163
c163 lda HB+426+(-2),x
d163
 ldy SR+1300,x
 beq c164
 adc tab6,y
 bcc d164
c164 adc HB+467+(0),x
d164
 sta HA+221,x
 ldy SR+1300,x
 beq c165
 lda tab6,y
 bcc d165
c165 lda HB+508+(0),x
d165
 ldy SR+1325,x
 beq c166
 adc tab5,y
 bcc d166
c166 adc HB+549+(2),x
d166
 sta HA+262,x
 ldy SR+1325,x
 beq c167
 lda tab4,y
 bcc d167
c167 lda HB+590+(2),x
d167
 ldy SR+1350,x
 beq c168
 adc tab3,y
 bcc d168
c168 adc HB+631+(4),x
d168
 sta HA+303,x
 lda HB+16,x
 adc HB+57,x
 sta HA+16,x
 lda HB+98,x
 adc HB+139,x
 sta HA+57,x
 lda HB+180,x
 adc HB+221,x
 sta HA+98,x
 lda HB+262,x
 adc HB+303,x
 sta HA+139,x
 dex
 bmi xR2
 jmp lR2
xR2
 clc
 ldx #24
lR1
 ldy SR+1175,x
 lda tab1,y
 ldy SR+1200,x
 adc tab2,y
 sta HB+1574,x
 ldy SR+1200,x
 lda tab2,y
 ldy SR+1225,x
 adc tab1,y
 sta HB+1615,x
 lda HA+1492,x
 adc HA+1533,x
 sta HB+1492,x
 lda HA+1574,x
 adc HA+1615,x
 sta HB+1533,x
 ldy SR+1100,x
 beq c173
 lda tab1,y
 bcc d173
c173 lda HA+1492+(-2),x
d173
 ldy SR+1125,x
 beq c174
 adc tab2,y
 bcc d174
c174 adc HA+1533+(0),x
d174
 sta HB+1410,x
 ldy SR+1125,x
 beq c175
 lda tab2,y
 bcc d175
c175 lda HA+1574+(0),x
d175
 ldy SR+1150,x
 beq c176
 adc tab1,y
 bcc d176
c176 adc HA+1615+(2),x
d176
 sta HB+1451,x
 lda HA+1328,x
 adc HA+1369,x
 sta HB+1328,x
 lda HA+1410,x
 adc HA+1451,x
 sta HB+1369,x
 ldy SR+1025,x
 beq c177
 lda tab1,y
 bcc d177
c177 lda HA+1328+(-2),x
d177
 ldy SR+1050,x
 beq c178
 adc tab2,y
 bcc d178
c178 adc HA+1369+(0),x
d178
 sta HB+1246,x
 ldy SR+1050,x
 beq c179
 lda tab2,y
 bcc d179
c179 lda HA+1410+(0),x
d179
 ldy SR+1075,x
 beq c180
 adc tab1,y
 bcc d180
c180 adc HA+1451+(2),x
d180
 sta HB+1287,x
 lda HA+1164,x
 adc HA+1205,x
 sta HB+1164,x
 lda HA+1246,x
 adc HA+1287,x
 sta HB+1205,x
 ldy SR+950,x
 beq c181
 lda tab1,y
 bcc d181
c181 lda HA+1164+(-2),x
d181
 ldy SR+975,x
 beq c182
 adc tab2,y
 bcc d182
c182 adc HA+1205+(0),x
d182
 sta HB+1082,x
 ldy SR+975,x
 beq c183
 lda tab2,y
 bcc d183
c183 lda HA+1246+(0),x
d183
 ldy SR+1000,x
 beq c184
 adc tab1,y
 bcc d184
c184 adc HA+1287+(2),x
d184
 sta HB+1123,x
 lda HA+1000,x
 adc HA+1041,x
 sta HB+1000,x
 lda HA+1082,x
 adc HA+1123,x
 sta HB+1041,x
 ldy SR+875,x
 beq c185
 lda tab1,y
 bcc d185
c185 lda HA+1000+(-2),x
d185
 ldy SR+900,x
 beq c186
 adc tab2,y
 bcc d186
c186 adc HA+1041+(0),x
d186
 sta HB+918,x
 ldy SR+900,x
 beq c187
 lda tab2,y
 bcc d187
c187 lda HA+1082+(0),x
d187
 ldy SR+925,x
 beq c188
 adc tab1,y
 bcc d188
c188 adc HA+1123+(2),x
d188
 sta HB+959,x
 lda HA+836,x
 adc HA+877,x
 sta HB+836,x
 lda HA+918,x
 adc HA+959,x
 sta HB+877,x
 ldy SR+800,x
 beq c189
 lda tab1,y
 bcc d189
c189 lda HA+836+(-2),x
d189
 ldy SR+825,x
 beq c190
 adc tab2,y
 bcc d190
c190 adc HA+877+(0),x
d190
 sta HB+754,x
 ldy SR+825,x
 beq c191
 lda tab2,y
 bcc d191
c191 lda HA+918+(0),x
d191
 ldy SR+850,x
 beq c192
 adc tab1,y
 bcc d192
c192 adc HA+959+(2),x
d192
 sta HB+795,x
 lda HA+672,x
 adc HA+713,x
 sta HB+672,x
 lda HA+754,x
 adc HA+795,x
 sta HB+713,x
 ldy SR+725,x
 beq c193
 lda tab1,y
 bcc d193
c193 lda HA+672+(-2),x
d193
 ldy SR+750,x
 beq c194
 adc tab2,y
 bcc d194
c194 adc HA+713+(0),x
d194
 sta HB+590,x
 ldy SR+750,x
 beq c195
 lda tab2,y
 bcc d195
c195 lda HA+754+(0),x
d195
 ldy SR+775,x
 beq c196
 adc tab1,y
 bcc d196
c196 adc HA+795+(2),x
d196
 sta HB+631,x
 lda HA+508,x
 adc HA+549,x
 sta HB+508,x
 lda HA+590,x
 adc HA+631,x
 sta HB+549,x
 ldy SR+650,x
 beq c197
 lda tab1,y
 bcc d197
c197 lda HA+508+(-2),x
d197
 ldy SR+675,x
 beq c198
 adc tab2,y
 bcc d198
c198 adc HA+549+(0),x
d198
 sta HB+426,x
 ldy SR+675,x
 beq c199
 lda tab2,y
 bcc d199
c199 lda HA+590+(0),x
d199
 ldy SR+700,x
 beq c200
 adc tab1,y
 bcc d200
c200 adc HA+631+(2),x
d200
 sta HB+467,x
 lda HA+344,x
 adc HA+385,x
 sta HB+344,x
 lda HA+426,x
 adc HA+467,x
 sta HB+385,x
 ldy SR+575,x
 beq c201
 lda tab1,y
 bcc d201
c201 lda HA+344+(-2),x
d201
 ldy SR+600,x
 beq c202
 adc tab2,y
 bcc d202
c202 adc HA+385+(0),x
d202
 sta HB+262,x
 ldy SR+600,x
 beq c203
 lda tab2,y
 bcc d203
c203 lda HA+426+(0),x
d203
 ldy SR+625,x
 beq c204
 adc tab1,y
 bcc d204
c204 adc HA+467+(2),x
d204
 sta HB+303,x
 lda HA+180,x
 adc HA+221,x
 sta HB+180,x
 lda HA+262,x
 adc HA+303,x
 sta HB+221,x
 ldy SR+500,x
 beq c205
 lda tab1,y
 bcc d205
c205 lda HA+180+(-2),x
d205
 ldy SR+525,x
 beq c206
 adc tab2,y
 bcc d206
c206 adc HA+221+(0),x
d206
 sta HB+98,x
 ldy SR+525,x
 beq c207
 lda tab2,y
 bcc d207
c207 lda HA+262+(0),x
d207
 ldy SR+550,x
 beq c208
 adc tab1,y
 bcc d208
c208 adc HA+303+(2),x
d208
 sta HB+139,x
 lda HA+16,x
 adc HA+57,x
 sta HB+16,x
 lda HA+98,x
 adc HA+139,x
 sta HB+57,x
 dex
 bmi xR1
 jmp lR1
xR1
 clc
 ldx #24
lR0
 ldy SR+475,x
 lda tab0,y
 ldy SR+475,x
 adc tab0,y
 sta HA+1615,x
 lda HB+1574,x
 adc HB+1615,x
 sta HA+1574,x
 ldy SR+450,x
 beq c211
 lda tab0,y
 bcc d211
c211 lda HB+1574+(-1),x
d211
 ldy SR+450,x
 beq c212
 adc tab0,y
 bcc d212
c212 adc HB+1615+(1),x
d212
 sta HA+1533,x
 lda HB+1492,x
 adc HB+1533,x
 sta HA+1492,x
 ldy SR+425,x
 beq c213
 lda tab0,y
 bcc d213
c213 lda HB+1492+(-1),x
d213
 ldy SR+425,x
 beq c214
 adc tab0,y
 bcc d214
c214 adc HB+1533+(1),x
d214
 sta HA+1451,x
 lda HB+1410,x
 adc HB+1451,x
 sta HA+1410,x
 ldy SR+400,x
 beq c215
 lda tab0,y
 bcc d215
c215 lda HB+1410+(-1),x
d215
 ldy SR+400,x
 beq c216
 adc tab0,y
 bcc d216
c216 adc HB+1451+(1),x
d216
 sta HA+1369,x
 lda HB+1328,x
 adc HB+1369,x
 sta HA+1328,x
 ldy SR+375,x
 beq c217
 lda tab0,y
 bcc d217
c217 lda HB+1328+(-1),x
d217
 ldy SR+375,x
 beq c218
 adc tab0,y
 bcc d218
c218 adc HB+1369+(1),x
d218
 sta HA+1287,x
 lda HB+1246,x
 adc HB+1287,x
 sta HA+1246,x
 ldy SR+350,x
 beq c219
 lda tab0,y
 bcc d219
c219 lda HB+1246+(-1),x
d219
 ldy SR+350,x
 beq c220
 adc tab0,y
 bcc d220
c220 adc HB+1287+(1),x
d220
 sta HA+1205,x
 lda HB+1164,x
 adc HB+1205,x
 sta HA+1164,x
 ldy SR+325,x
 beq c221
 lda tab0,y
 bcc d221
c221 lda HB+1164+(-1),x
d221
 ldy SR+325,x
 beq c222
 adc tab0,y
 bcc d222
c222 adc HB+1205+(1),x
d222
 sta HA+1123,x
 lda HB+1082,x
 adc HB+1123,x
 sta HA+1082,x
 ldy SR+300,x
 beq c223
 lda tab0,y
 bcc d223
c223 lda HB+1082+(-1),x
d223
 ldy SR+300,x
 beq c224
 adc tab0,y
 bcc d224
c224 adc HB+1123+(1),x
d224
 sta HA+1041,x
 lda HB+1000,x
 adc HB+1041,x
 sta HA+1000,x
 ldy SR+275,x
 beq c225
 lda tab0,y
 bcc d225
c225 lda HB+1000+(-1),x
d225
 ldy SR+275,x
 beq c226
 adc tab0,y
 bcc d226
c226 adc HB+1041+(1),x
d226
 sta HA+959,x
 lda HB+918,x
 adc HB+959,x
 sta HA+918,x
 ldy SR+250,x
 beq c227
 lda tab0,y
 bcc d227
c227 lda HB+918+(-1),x
d227
 ldy SR+250,x
 beq c228
 adc tab0,y
 bcc d228
c228 adc HB+959+(1),x
d228
 sta HA+877,x
 lda HB+836,x
 adc HB+877,x
 sta HA+836,x
 ldy SR+225,x
 beq c229
 lda tab0,y
 bcc d229
c229 lda HB+836+(-1),x
d229
 ldy SR+225,x
 beq c230
 adc tab0,y
 bcc d230
c230 adc HB+877+(1),x
d230
 sta HA+795,x
 lda HB+754,x
 adc HB+795,x
 sta HA+754,x
 ldy SR+200,x
 beq c231
 lda tab0,y
 bcc d231
c231 lda HB+754+(-1),x
d231
 ldy SR+200,x
 beq c232
 adc tab0,y
 bcc d232
c232 adc HB+795+(1),x
d232
 sta HA+713,x
 lda HB+672,x
 adc HB+713,x
 sta HA+672,x
 ldy SR+175,x
 beq c233
 lda tab0,y
 bcc d233
c233 lda HB+672+(-1),x
d233
 ldy SR+175,x
 beq c234
 adc tab0,y
 bcc d234
c234 adc HB+713+(1),x
d234
 sta HA+631,x
 lda HB+590,x
 adc HB+631,x
 sta HA+590,x
 ldy SR+150,x
 beq c235
 lda tab0,y
 bcc d235
c235 lda HB+590+(-1),x
d235
 ldy SR+150,x
 beq c236
 adc tab0,y
 bcc d236
c236 adc HB+631+(1),x
d236
 sta HA+549,x
 lda HB+508,x
 adc HB+549,x
 sta HA+508,x
 ldy SR+125,x
 beq c237
 lda tab0,y
 bcc d237
c237 lda HB+508+(-1),x
d237
 ldy SR+125,x
 beq c238
 adc tab0,y
 bcc d238
c238 adc HB+549+(1),x
d238
 sta HA+467,x
 lda HB+426,x
 adc HB+467,x
 sta HA+426,x
 ldy SR+100,x
 beq c239
 lda tab0,y
 bcc d239
c239 lda HB+426+(-1),x
d239
 ldy SR+100,x
 beq c240
 adc tab0,y
 bcc d240
c240 adc HB+467+(1),x
d240
 sta HA+385,x
 lda HB+344,x
 adc HB+385,x
 sta HA+344,x
 ldy SR+75,x
 beq c241
 lda tab0,y
 bcc d241
c241 lda HB+344+(-1),x
d241
 ldy SR+75,x
 beq c242
 adc tab0,y
 bcc d242
c242 adc HB+385+(1),x
d242
 sta HA+303,x
 lda HB+262,x
 adc HB+303,x
 sta HA+262,x
 ldy SR+50,x
 beq c243
 lda tab0,y
 bcc d243
c243 lda HB+262+(-1),x
d243
 ldy SR+50,x
 beq c244
 adc tab0,y
 bcc d244
c244 adc HB+303+(1),x
d244
 sta HA+221,x
 lda HB+180,x
 adc HB+221,x
 sta HA+180,x
 ldy SR+25,x
 beq c245
 lda tab0,y
 bcc d245
c245 lda HB+180+(-1),x
d245
 ldy SR+25,x
 beq c246
 adc tab0,y
 bcc d246
c246 adc HB+221+(1),x
d246
 sta HA+139,x
 lda HB+98,x
 adc HB+139,x
 sta HA+98,x
 ldy SR+0,x
 beq c247
 lda tab0,y
 bcc d247
c247 lda HB+98+(-1),x
d247
 ldy SR+0,x
 beq c248
 adc tab0,y
 bcc d248
c248 adc HB+139+(1),x
d248
 sta HA+57,x
 lda HB+16,x
 adc HB+57,x
 sta HA+16,x
 dex
 bmi xR0
 jmp lR0
xR0
 ldx #39
rR
 txa
 tay
 lda hcolL,y
 sta zp1
 lda hcolH,y
 sta zp1+1
 lda hcolL+1,y
 sta zp2
 lda hcolH+1,y
 sta zp2+1
 ldy #0
 clc
 lda (zp1),y
 adc (zp2),y
 ror
 sta FR+0,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FR+40,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FR+80,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FR+120,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FR+160,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FR+200,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FR+240,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FR+280,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FR+320,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FR+360,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FR+400,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FR+440,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FR+480,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FR+520,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FR+560,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FR+600,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FR+640,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FR+680,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FR+720,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FR+760,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FR+800,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FR+840,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FR+880,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FR+920,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FR+960,x
 clc
 dex
 bmi eR
 jmp rR
eR rts
mergeL
 clc
 ldx #24
lL4
 ldy SL+3175,x
 lda tab7,y
 ldy SL+3200,x
 adc tab7,y
 lsr
 clc
 sta HA+1328,x
 ldy SL+3200,x
 lda tab8,y
 ldy SL+3225,x
 adc tab8,y
 lsr
 clc
 sta HA+1369,x
 ldy SL+3225,x
 lda tab9,y
 ldy SL+3250,x
 adc tab9,y
 lsr
 clc
 sta HA+1410,x
 ldy SL+3250,x
 lda tab10,y
 ldy SL+3275,x
 adc tab10,y
 lsr
 clc
 sta HA+1451,x
 ldy SL+3275,x
 lda tab11,y
 ldy SL+3300,x
 adc tab11,y
 lsr
 clc
 sta HA+1492,x
 ldy SL+3300,x
 lda tab12,y
 ldy SL+3325,x
 adc tab12,y
 lsr
 clc
 sta HA+1533,x
 ldy SL+3325,x
 lda tab13,y
 ldy SL+3350,x
 adc tab13,y
 lsr
 clc
 sta HA+1574,x
 ldy SL+3350,x
 lda tab14,y
 ldy SL+3375,x
 adc tab14,y
 lsr
 clc
 sta HA+1615,x
 ldy SL+3375,x
 lda tab14,y
 ldy SL+3400,x
 adc tab14,y
 lsr
 clc
 sta HA+1656,x
 ldy SL+3400,x
 lda tab13,y
 ldy SL+3425,x
 adc tab13,y
 lsr
 clc
 sta HA+1697,x
 ldy SL+3425,x
 lda tab12,y
 ldy SL+3450,x
 adc tab12,y
 lsr
 clc
 sta HA+1738,x
 ldy SL+3450,x
 lda tab11,y
 ldy SL+3475,x
 adc tab11,y
 lsr
 clc
 sta HA+1779,x
 ldy SL+3475,x
 lda tab10,y
 ldy SL+3500,x
 adc tab10,y
 lsr
 clc
 sta HA+1820,x
 ldy SL+3500,x
 lda tab9,y
 ldy SL+3525,x
 adc tab9,y
 lsr
 clc
 sta HA+1861,x
 ldy SL+3525,x
 lda tab8,y
 ldy SL+3550,x
 adc tab8,y
 lsr
 clc
 sta HA+1902,x
 ldy SL+3550,x
 lda tab7,y
 ldy SL+3575,x
 adc tab7,y
 lsr
 clc
 sta HA+1943,x
 ldy SL+2750,x
 beq c281
 lda tab7,y
 bcc d281
c281 lda HA+1328+(-16),x
d281
 ldy SL+2775,x
 beq c282
 adc tab7,y
 bcc d282
c282 adc HA+1328+(-14),x
d282
 lsr
 clc
 sta HA+672,x
 ldy SL+2775,x
 beq c283
 lda tab8,y
 bcc d283
c283 lda HA+1369+(-14),x
d283
 ldy SL+2800,x
 beq c284
 adc tab8,y
 bcc d284
c284 adc HA+1369+(-12),x
d284
 lsr
 clc
 sta HA+713,x
 ldy SL+2800,x
 beq c285
 lda tab9,y
 bcc d285
c285 lda HA+1410+(-12),x
d285
 ldy SL+2825,x
 beq c286
 adc tab9,y
 bcc d286
c286 adc HA+1410+(-10),x
d286
 lsr
 clc
 sta HA+754,x
 ldy SL+2825,x
 beq c287
 lda tab10,y
 bcc d287
c287 lda HA+1451+(-10),x
d287
 ldy SL+2850,x
 beq c288
 adc tab10,y
 bcc d288
c288 adc HA+1451+(-8),x
d288
 lsr
 clc
 sta HA+795,x
 ldy SL+2850,x
 beq c289
 lda tab11,y
 bcc d289
c289 lda HA+1492+(-8),x
d289
 ldy SL+2875,x
 beq c290
 adc tab11,y
 bcc d290
c290 adc HA+1492+(-6),x
d290
 lsr
 clc
 sta HA+836,x
 ldy SL+2875,x
 beq c291
 lda tab12,y
 bcc d291
c291 lda HA+1533+(-6),x
d291
 ldy SL+2900,x
 beq c292
 adc tab12,y
 bcc d292
c292 adc HA+1533+(-4),x
d292
 lsr
 clc
 sta HA+877,x
 ldy SL+2900,x
 beq c293
 lda tab13,y
 bcc d293
c293 lda HA+1574+(-4),x
d293
 ldy SL+2925,x
 beq c294
 adc tab13,y
 bcc d294
c294 adc HA+1574+(-2),x
d294
 lsr
 clc
 sta HA+918,x
 ldy SL+2925,x
 beq c295
 lda tab14,y
 bcc d295
c295 lda HA+1615+(-2),x
d295
 ldy SL+2950,x
 beq c296
 adc tab14,y
 bcc d296
c296 adc HA+1615+(0),x
d296
 lsr
 clc
 sta HA+959,x
 ldy SL+2950,x
 beq c297
 lda tab14,y
 bcc d297
c297 lda HA+1656+(0),x
d297
 ldy SL+2975,x
 beq c298
 adc tab14,y
 bcc d298
c298 adc HA+1656+(2),x
d298
 lsr
 clc
 sta HA+1000,x
 ldy SL+2975,x
 beq c299
 lda tab13,y
 bcc d299
c299 lda HA+1697+(2),x
d299
 ldy SL+3000,x
 beq c300
 adc tab13,y
 bcc d300
c300 adc HA+1697+(4),x
d300
 lsr
 clc
 sta HA+1041,x
 ldy SL+3000,x
 beq c301
 lda tab12,y
 bcc d301
c301 lda HA+1738+(4),x
d301
 ldy SL+3025,x
 beq c302
 adc tab12,y
 bcc d302
c302 adc HA+1738+(6),x
d302
 lsr
 clc
 sta HA+1082,x
 ldy SL+3025,x
 beq c303
 lda tab11,y
 bcc d303
c303 lda HA+1779+(6),x
d303
 ldy SL+3050,x
 beq c304
 adc tab11,y
 bcc d304
c304 adc HA+1779+(8),x
d304
 lsr
 clc
 sta HA+1123,x
 ldy SL+3050,x
 beq c305
 lda tab10,y
 bcc d305
c305 lda HA+1820+(8),x
d305
 ldy SL+3075,x
 beq c306
 adc tab10,y
 bcc d306
c306 adc HA+1820+(10),x
d306
 lsr
 clc
 sta HA+1164,x
 ldy SL+3075,x
 beq c307
 lda tab9,y
 bcc d307
c307 lda HA+1861+(10),x
d307
 ldy SL+3100,x
 beq c308
 adc tab9,y
 bcc d308
c308 adc HA+1861+(12),x
d308
 lsr
 clc
 sta HA+1205,x
 ldy SL+3100,x
 beq c309
 lda tab8,y
 bcc d309
c309 lda HA+1902+(12),x
d309
 ldy SL+3125,x
 beq c310
 adc tab8,y
 bcc d310
c310 adc HA+1902+(14),x
d310
 lsr
 clc
 sta HA+1246,x
 ldy SL+3125,x
 beq c311
 lda tab7,y
 bcc d311
c311 lda HA+1943+(14),x
d311
 ldy SL+3150,x
 beq c312
 adc tab7,y
 bcc d312
c312 adc HA+1943+(16),x
d312
 lsr
 clc
 sta HA+1287,x
 ldy SL+2325,x
 beq c313
 lda tab7,y
 bcc d313
c313 lda HA+672+(-16),x
d313
 ldy SL+2350,x
 beq c314
 adc tab7,y
 bcc d314
c314 adc HA+672+(-14),x
d314
 lsr
 clc
 sta HA+16,x
 ldy SL+2350,x
 beq c315
 lda tab8,y
 bcc d315
c315 lda HA+713+(-14),x
d315
 ldy SL+2375,x
 beq c316
 adc tab8,y
 bcc d316
c316 adc HA+713+(-12),x
d316
 lsr
 clc
 sta HA+57,x
 ldy SL+2375,x
 beq c317
 lda tab9,y
 bcc d317
c317 lda HA+754+(-12),x
d317
 ldy SL+2400,x
 beq c318
 adc tab9,y
 bcc d318
c318 adc HA+754+(-10),x
d318
 lsr
 clc
 sta HA+98,x
 ldy SL+2400,x
 beq c319
 lda tab10,y
 bcc d319
c319 lda HA+795+(-10),x
d319
 ldy SL+2425,x
 beq c320
 adc tab10,y
 bcc d320
c320 adc HA+795+(-8),x
d320
 lsr
 clc
 sta HA+139,x
 ldy SL+2425,x
 beq c321
 lda tab11,y
 bcc d321
c321 lda HA+836+(-8),x
d321
 ldy SL+2450,x
 beq c322
 adc tab11,y
 bcc d322
c322 adc HA+836+(-6),x
d322
 lsr
 clc
 sta HA+180,x
 ldy SL+2450,x
 beq c323
 lda tab12,y
 bcc d323
c323 lda HA+877+(-6),x
d323
 ldy SL+2475,x
 beq c324
 adc tab12,y
 bcc d324
c324 adc HA+877+(-4),x
d324
 lsr
 clc
 sta HA+221,x
 ldy SL+2475,x
 beq c325
 lda tab13,y
 bcc d325
c325 lda HA+918+(-4),x
d325
 ldy SL+2500,x
 beq c326
 adc tab13,y
 bcc d326
c326 adc HA+918+(-2),x
d326
 lsr
 clc
 sta HA+262,x
 ldy SL+2500,x
 beq c327
 lda tab14,y
 bcc d327
c327 lda HA+959+(-2),x
d327
 ldy SL+2525,x
 beq c328
 adc tab14,y
 bcc d328
c328 adc HA+959+(0),x
d328
 lsr
 clc
 sta HA+303,x
 ldy SL+2525,x
 beq c329
 lda tab14,y
 bcc d329
c329 lda HA+1000+(0),x
d329
 ldy SL+2550,x
 beq c330
 adc tab14,y
 bcc d330
c330 adc HA+1000+(2),x
d330
 lsr
 clc
 sta HA+344,x
 ldy SL+2550,x
 beq c331
 lda tab13,y
 bcc d331
c331 lda HA+1041+(2),x
d331
 ldy SL+2575,x
 beq c332
 adc tab13,y
 bcc d332
c332 adc HA+1041+(4),x
d332
 lsr
 clc
 sta HA+385,x
 ldy SL+2575,x
 beq c333
 lda tab12,y
 bcc d333
c333 lda HA+1082+(4),x
d333
 ldy SL+2600,x
 beq c334
 adc tab12,y
 bcc d334
c334 adc HA+1082+(6),x
d334
 lsr
 clc
 sta HA+426,x
 ldy SL+2600,x
 beq c335
 lda tab11,y
 bcc d335
c335 lda HA+1123+(6),x
d335
 ldy SL+2625,x
 beq c336
 adc tab11,y
 bcc d336
c336 adc HA+1123+(8),x
d336
 lsr
 clc
 sta HA+467,x
 ldy SL+2625,x
 beq c337
 lda tab10,y
 bcc d337
c337 lda HA+1164+(8),x
d337
 ldy SL+2650,x
 beq c338
 adc tab10,y
 bcc d338
c338 adc HA+1164+(10),x
d338
 lsr
 clc
 sta HA+508,x
 ldy SL+2650,x
 beq c339
 lda tab9,y
 bcc d339
c339 lda HA+1205+(10),x
d339
 ldy SL+2675,x
 beq c340
 adc tab9,y
 bcc d340
c340 adc HA+1205+(12),x
d340
 lsr
 clc
 sta HA+549,x
 ldy SL+2675,x
 beq c341
 lda tab8,y
 bcc d341
c341 lda HA+1246+(12),x
d341
 ldy SL+2700,x
 beq c342
 adc tab8,y
 bcc d342
c342 adc HA+1246+(14),x
d342
 lsr
 clc
 sta HA+590,x
 ldy SL+2700,x
 beq c343
 lda tab7,y
 bcc d343
c343 lda HA+1287+(14),x
d343
 ldy SL+2725,x
 beq c344
 adc tab7,y
 bcc d344
c344 adc HA+1287+(16),x
d344
 lsr
 clc
 sta HA+631,x
 dex
 bmi xL4
 jmp lL4
xL4
 clc
 ldx #24
lL3
 lda HA+1328,x
 adc HA+1369,x
 sta HB+1328,x
 lda HA+1410,x
 adc HA+1451,x
 sta HB+1369,x
 lda HA+1492,x
 adc HA+1533,x
 sta HB+1410,x
 lda HA+1574,x
 adc HA+1615,x
 sta HB+1451,x
 lda HA+1656,x
 adc HA+1697,x
 sta HB+1492,x
 lda HA+1738,x
 adc HA+1779,x
 sta HB+1533,x
 lda HA+1820,x
 adc HA+1861,x
 sta HB+1574,x
 lda HA+1902,x
 adc HA+1943,x
 sta HB+1615,x
 ldy SL+2100,x
 beq c345
 lda tab7,y
 bcc d345
c345 lda HA+1328+(-8),x
d345
 ldy SL+2125,x
 beq c346
 adc tab8,y
 bcc d346
c346 adc HA+1369+(-6),x
d346
 sta HB+1000,x
 ldy SL+2125,x
 beq c347
 lda tab9,y
 bcc d347
c347 lda HA+1410+(-6),x
d347
 ldy SL+2150,x
 beq c348
 adc tab10,y
 bcc d348
c348 adc HA+1451+(-4),x
d348
 sta HB+1041,x
 ldy SL+2150,x
 beq c349
 lda tab11,y
 bcc d349
c349 lda HA+1492+(-4),x
d349
 ldy SL+2175,x
 beq c350
 adc tab12,y
 bcc d350
c350 adc HA+1533+(-2),x
d350
 sta HB+1082,x
 ldy SL+2175,x
 beq c351
 lda tab13,y
 bcc d351
c351 lda HA+1574+(-2),x
d351
 ldy SL+2200,x
 beq c352
 adc tab14,y
 bcc d352
c352 adc HA+1615+(0),x
d352
 sta HB+1123,x
 ldy SL+2200,x
 beq c353
 lda tab14,y
 bcc d353
c353 lda HA+1656+(0),x
d353
 ldy SL+2225,x
 beq c354
 adc tab13,y
 bcc d354
c354 adc HA+1697+(2),x
d354
 sta HB+1164,x
 ldy SL+2225,x
 beq c355
 lda tab12,y
 bcc d355
c355 lda HA+1738+(2),x
d355
 ldy SL+2250,x
 beq c356
 adc tab11,y
 bcc d356
c356 adc HA+1779+(4),x
d356
 sta HB+1205,x
 ldy SL+2250,x
 beq c357
 lda tab10,y
 bcc d357
c357 lda HA+1820+(4),x
d357
 ldy SL+2275,x
 beq c358
 adc tab9,y
 bcc d358
c358 adc HA+1861+(6),x
d358
 sta HB+1246,x
 ldy SL+2275,x
 beq c359
 lda tab8,y
 bcc d359
c359 lda HA+1902+(6),x
d359
 ldy SL+2300,x
 beq c360
 adc tab7,y
 bcc d360
c360 adc HA+1943+(8),x
d360
 sta HB+1287,x
 lda HA+672,x
 adc HA+713,x
 sta HB+672,x
 lda HA+754,x
 adc HA+795,x
 sta HB+713,x
 lda HA+836,x
 adc HA+877,x
 sta HB+754,x
 lda HA+918,x
 adc HA+959,x
 sta HB+795,x
 lda HA+1000,x
 adc HA+1041,x
 sta HB+836,x
 lda HA+1082,x
 adc HA+1123,x
 sta HB+877,x
 lda HA+1164,x
 adc HA+1205,x
 sta HB+918,x
 lda HA+1246,x
 adc HA+1287,x
 sta HB+959,x
 ldy SL+1875,x
 beq c361
 lda tab7,y
 bcc d361
c361 lda HA+672+(-8),x
d361
 ldy SL+1900,x
 beq c362
 adc tab8,y
 bcc d362
c362 adc HA+713+(-6),x
d362
 sta HB+344,x
 ldy SL+1900,x
 beq c363
 lda tab9,y
 bcc d363
c363 lda HA+754+(-6),x
d363
 ldy SL+1925,x
 beq c364
 adc tab10,y
 bcc d364
c364 adc HA+795+(-4),x
d364
 sta HB+385,x
 ldy SL+1925,x
 beq c365
 lda tab11,y
 bcc d365
c365 lda HA+836+(-4),x
d365
 ldy SL+1950,x
 beq c366
 adc tab12,y
 bcc d366
c366 adc HA+877+(-2),x
d366
 sta HB+426,x
 ldy SL+1950,x
 beq c367
 lda tab13,y
 bcc d367
c367 lda HA+918+(-2),x
d367
 ldy SL+1975,x
 beq c368
 adc tab14,y
 bcc d368
c368 adc HA+959+(0),x
d368
 sta HB+467,x
 ldy SL+1975,x
 beq c369
 lda tab14,y
 bcc d369
c369 lda HA+1000+(0),x
d369
 ldy SL+2000,x
 beq c370
 adc tab13,y
 bcc d370
c370 adc HA+1041+(2),x
d370
 sta HB+508,x
 ldy SL+2000,x
 beq c371
 lda tab12,y
 bcc d371
c371 lda HA+1082+(2),x
d371
 ldy SL+2025,x
 beq c372
 adc tab11,y
 bcc d372
c372 adc HA+1123+(4),x
d372
 sta HB+549,x
 ldy SL+2025,x
 beq c373
 lda tab10,y
 bcc d373
c373 lda HA+1164+(4),x
d373
 ldy SL+2050,x
 beq c374
 adc tab9,y
 bcc d374
c374 adc HA+1205+(6),x
d374
 sta HB+590,x
 ldy SL+2050,x
 beq c375
 lda tab8,y
 bcc d375
c375 lda HA+1246+(6),x
d375
 ldy SL+2075,x
 beq c376
 adc tab7,y
 bcc d376
c376 adc HA+1287+(8),x
d376
 sta HB+631,x
 lda HA+16,x
 adc HA+57,x
 sta HB+16,x
 lda HA+98,x
 adc HA+139,x
 sta HB+57,x
 lda HA+180,x
 adc HA+221,x
 sta HB+98,x
 lda HA+262,x
 adc HA+303,x
 sta HB+139,x
 lda HA+344,x
 adc HA+385,x
 sta HB+180,x
 lda HA+426,x
 adc HA+467,x
 sta HB+221,x
 lda HA+508,x
 adc HA+549,x
 sta HB+262,x
 lda HA+590,x
 adc HA+631,x
 sta HB+303,x
 dex
 bmi xL3
 jmp lL3
xL3
 clc
 ldx #24
lL2
 ldy SL+1750,x
 lda tab3,y
 ldy SL+1775,x
 adc tab4,y
 sta HA+1492,x
 ldy SL+1775,x
 lda tab5,y
 ldy SL+1800,x
 adc tab6,y
 sta HA+1533,x
 ldy SL+1800,x
 lda tab6,y
 ldy SL+1825,x
 adc tab5,y
 sta HA+1574,x
 ldy SL+1825,x
 lda tab4,y
 ldy SL+1850,x
 adc tab3,y
 sta HA+1615,x
 lda HB+1328,x
 adc HB+1369,x
 sta HA+1328,x
 lda HB+1410,x
 adc HB+1451,x
 sta HA+1369,x
 lda HB+1492,x
 adc HB+1533,x
 sta HA+1410,x
 lda HB+1574,x
 adc HB+1615,x
 sta HA+1451,x
 ldy SL+1625,x
 beq c385
 lda tab3,y
 bcc d385
c385 lda HB+1328+(-4),x
d385
 ldy SL+1650,x
 beq c386
 adc tab4,y
 bcc d386
c386 adc HB+1369+(-2),x
d386
 sta HA+1164,x
 ldy SL+1650,x
 beq c387
 lda tab5,y
 bcc d387
c387 lda HB+1410+(-2),x
d387
 ldy SL+1675,x
 beq c388
 adc tab6,y
 bcc d388
c388 adc HB+1451+(0),x
d388
 sta HA+1205,x
 ldy SL+1675,x
 beq c389
 lda tab6,y
 bcc d389
c389 lda HB+1492+(0),x
d389
 ldy SL+1700,x
 beq c390
 adc tab5,y
 bcc d390
c390 adc HB+1533+(2),x
d390
 sta HA+1246,x
 ldy SL+1700,x
 beq c391
 lda tab4,y
 bcc d391
c391 lda HB+1574+(2),x
d391
 ldy SL+1725,x
 beq c392
 adc tab3,y
 bcc d392
c392 adc HB+1615+(4),x
d392
 sta HA+1287,x
 lda HB+1000,x
 adc HB+1041,x
 sta HA+1000,x
 lda HB+1082,x
 adc HB+1123,x
 sta HA+1041,x
 lda HB+1164,x
 adc HB+1205,x
 sta HA+1082,x
 lda HB+1246,x
 adc HB+1287,x
 sta HA+1123,x
 ldy SL+1500,x
 beq c393
 lda tab3,y
 bcc d393
c393 lda HB+1000+(-4),x
d393
 ldy SL+1525,x
 beq c394
 adc tab4,y
 bcc d394
c394 adc HB+1041+(-2),x
d394
 sta HA+836,x
 ldy SL+1525,x
 beq c395
 lda tab5,y
 bcc d395
c395 lda HB+1082+(-2),x
d395
 ldy SL+1550,x
 beq c396
 adc tab6,y
 bcc d396
c396 adc HB+1123+(0),x
d396
 sta HA+877,x
 ldy SL+1550,x
 beq c397
 lda tab6,y
 bcc d397
c397 lda HB+1164+(0),x
d397
 ldy SL+1575,x
 beq c398
 adc tab5,y
 bcc d398
c398 adc HB+1205+(2),x
d398
 sta HA+918,x
 ldy SL+1575,x
 beq c399
 lda tab4,y
 bcc d399
c399 lda HB+1246+(2),x
d399
 ldy SL+1600,x
 beq c400
 adc tab3,y
 bcc d400
c400 adc HB+1287+(4),x
d400
 sta HA+959,x
 lda HB+672,x
 adc HB+713,x
 sta HA+672,x
 lda HB+754,x
 adc HB+795,x
 sta HA+713,x
 lda HB+836,x
 adc HB+877,x
 sta HA+754,x
 lda HB+918,x
 adc HB+959,x
 sta HA+795,x
 ldy SL+1375,x
 beq c401
 lda tab3,y
 bcc d401
c401 lda HB+672+(-4),x
d401
 ldy SL+1400,x
 beq c402
 adc tab4,y
 bcc d402
c402 adc HB+713+(-2),x
d402
 sta HA+508,x
 ldy SL+1400,x
 beq c403
 lda tab5,y
 bcc d403
c403 lda HB+754+(-2),x
d403
 ldy SL+1425,x
 beq c404
 adc tab6,y
 bcc d404
c404 adc HB+795+(0),x
d404
 sta HA+549,x
 ldy SL+1425,x
 beq c405
 lda tab6,y
 bcc d405
c405 lda HB+836+(0),x
d405
 ldy SL+1450,x
 beq c406
 adc tab5,y
 bcc d406
c406 adc HB+877+(2),x
d406
 sta HA+590,x
 ldy SL+1450,x
 beq c407
 lda tab4,y
 bcc d407
c407 lda HB+918+(2),x
d407
 ldy SL+1475,x
 beq c408
 adc tab3,y
 bcc d408
c408 adc HB+959+(4),x
d408
 sta HA+631,x
 lda HB+344,x
 adc HB+385,x
 sta HA+344,x
 lda HB+426,x
 adc HB+467,x
 sta HA+385,x
 lda HB+508,x
 adc HB+549,x
 sta HA+426,x
 lda HB+590,x
 adc HB+631,x
 sta HA+467,x
 ldy SL+1250,x
 beq c409
 lda tab3,y
 bcc d409
c409 lda HB+344+(-4),x
d409
 ldy SL+1275,x
 beq c410
 adc tab4,y
 bcc d410
c410 adc HB+385+(-2),x
d410
 sta HA+180,x
 ldy SL+1275,x
 beq c411
 lda tab5,y
 bcc d411
c411 lda HB+426+(-2),x
d411
 ldy SL+1300,x
 beq c412
 adc tab6,y
 bcc d412
c412 adc HB+467+(0),x
d412
 sta HA+221,x
 ldy SL+1300,x
 beq c413
 lda tab6,y
 bcc d413
c413 lda HB+508+(0),x
d413
 ldy SL+1325,x
 beq c414
 adc tab5,y
 bcc d414
c414 adc HB+549+(2),x
d414
 sta HA+262,x
 ldy SL+1325,x
 beq c415
 lda tab4,y
 bcc d415
c415 lda HB+590+(2),x
d415
 ldy SL+1350,x
 beq c416
 adc tab3,y
 bcc d416
c416 adc HB+631+(4),x
d416
 sta HA+303,x
 lda HB+16,x
 adc HB+57,x
 sta HA+16,x
 lda HB+98,x
 adc HB+139,x
 sta HA+57,x
 lda HB+180,x
 adc HB+221,x
 sta HA+98,x
 lda HB+262,x
 adc HB+303,x
 sta HA+139,x
 dex
 bmi xL2
 jmp lL2
xL2
 clc
 ldx #24
lL1
 ldy SL+1175,x
 lda tab1,y
 ldy SL+1200,x
 adc tab2,y
 sta HB+1574,x
 ldy SL+1200,x
 lda tab2,y
 ldy SL+1225,x
 adc tab1,y
 sta HB+1615,x
 lda HA+1492,x
 adc HA+1533,x
 sta HB+1492,x
 lda HA+1574,x
 adc HA+1615,x
 sta HB+1533,x
 ldy SL+1100,x
 beq c421
 lda tab1,y
 bcc d421
c421 lda HA+1492+(-2),x
d421
 ldy SL+1125,x
 beq c422
 adc tab2,y
 bcc d422
c422 adc HA+1533+(0),x
d422
 sta HB+1410,x
 ldy SL+1125,x
 beq c423
 lda tab2,y
 bcc d423
c423 lda HA+1574+(0),x
d423
 ldy SL+1150,x
 beq c424
 adc tab1,y
 bcc d424
c424 adc HA+1615+(2),x
d424
 sta HB+1451,x
 lda HA+1328,x
 adc HA+1369,x
 sta HB+1328,x
 lda HA+1410,x
 adc HA+1451,x
 sta HB+1369,x
 ldy SL+1025,x
 beq c425
 lda tab1,y
 bcc d425
c425 lda HA+1328+(-2),x
d425
 ldy SL+1050,x
 beq c426
 adc tab2,y
 bcc d426
c426 adc HA+1369+(0),x
d426
 sta HB+1246,x
 ldy SL+1050,x
 beq c427
 lda tab2,y
 bcc d427
c427 lda HA+1410+(0),x
d427
 ldy SL+1075,x
 beq c428
 adc tab1,y
 bcc d428
c428 adc HA+1451+(2),x
d428
 sta HB+1287,x
 lda HA+1164,x
 adc HA+1205,x
 sta HB+1164,x
 lda HA+1246,x
 adc HA+1287,x
 sta HB+1205,x
 ldy SL+950,x
 beq c429
 lda tab1,y
 bcc d429
c429 lda HA+1164+(-2),x
d429
 ldy SL+975,x
 beq c430
 adc tab2,y
 bcc d430
c430 adc HA+1205+(0),x
d430
 sta HB+1082,x
 ldy SL+975,x
 beq c431
 lda tab2,y
 bcc d431
c431 lda HA+1246+(0),x
d431
 ldy SL+1000,x
 beq c432
 adc tab1,y
 bcc d432
c432 adc HA+1287+(2),x
d432
 sta HB+1123,x
 lda HA+1000,x
 adc HA+1041,x
 sta HB+1000,x
 lda HA+1082,x
 adc HA+1123,x
 sta HB+1041,x
 ldy SL+875,x
 beq c433
 lda tab1,y
 bcc d433
c433 lda HA+1000+(-2),x
d433
 ldy SL+900,x
 beq c434
 adc tab2,y
 bcc d434
c434 adc HA+1041+(0),x
d434
 sta HB+918,x
 ldy SL+900,x
 beq c435
 lda tab2,y
 bcc d435
c435 lda HA+1082+(0),x
d435
 ldy SL+925,x
 beq c436
 adc tab1,y
 bcc d436
c436 adc HA+1123+(2),x
d436
 sta HB+959,x
 lda HA+836,x
 adc HA+877,x
 sta HB+836,x
 lda HA+918,x
 adc HA+959,x
 sta HB+877,x
 ldy SL+800,x
 beq c437
 lda tab1,y
 bcc d437
c437 lda HA+836+(-2),x
d437
 ldy SL+825,x
 beq c438
 adc tab2,y
 bcc d438
c438 adc HA+877+(0),x
d438
 sta HB+754,x
 ldy SL+825,x
 beq c439
 lda tab2,y
 bcc d439
c439 lda HA+918+(0),x
d439
 ldy SL+850,x
 beq c440
 adc tab1,y
 bcc d440
c440 adc HA+959+(2),x
d440
 sta HB+795,x
 lda HA+672,x
 adc HA+713,x
 sta HB+672,x
 lda HA+754,x
 adc HA+795,x
 sta HB+713,x
 ldy SL+725,x
 beq c441
 lda tab1,y
 bcc d441
c441 lda HA+672+(-2),x
d441
 ldy SL+750,x
 beq c442
 adc tab2,y
 bcc d442
c442 adc HA+713+(0),x
d442
 sta HB+590,x
 ldy SL+750,x
 beq c443
 lda tab2,y
 bcc d443
c443 lda HA+754+(0),x
d443
 ldy SL+775,x
 beq c444
 adc tab1,y
 bcc d444
c444 adc HA+795+(2),x
d444
 sta HB+631,x
 lda HA+508,x
 adc HA+549,x
 sta HB+508,x
 lda HA+590,x
 adc HA+631,x
 sta HB+549,x
 ldy SL+650,x
 beq c445
 lda tab1,y
 bcc d445
c445 lda HA+508+(-2),x
d445
 ldy SL+675,x
 beq c446
 adc tab2,y
 bcc d446
c446 adc HA+549+(0),x
d446
 sta HB+426,x
 ldy SL+675,x
 beq c447
 lda tab2,y
 bcc d447
c447 lda HA+590+(0),x
d447
 ldy SL+700,x
 beq c448
 adc tab1,y
 bcc d448
c448 adc HA+631+(2),x
d448
 sta HB+467,x
 lda HA+344,x
 adc HA+385,x
 sta HB+344,x
 lda HA+426,x
 adc HA+467,x
 sta HB+385,x
 ldy SL+575,x
 beq c449
 lda tab1,y
 bcc d449
c449 lda HA+344+(-2),x
d449
 ldy SL+600,x
 beq c450
 adc tab2,y
 bcc d450
c450 adc HA+385+(0),x
d450
 sta HB+262,x
 ldy SL+600,x
 beq c451
 lda tab2,y
 bcc d451
c451 lda HA+426+(0),x
d451
 ldy SL+625,x
 beq c452
 adc tab1,y
 bcc d452
c452 adc HA+467+(2),x
d452
 sta HB+303,x
 lda HA+180,x
 adc HA+221,x
 sta HB+180,x
 lda HA+262,x
 adc HA+303,x
 sta HB+221,x
 ldy SL+500,x
 beq c453
 lda tab1,y
 bcc d453
c453 lda HA+180+(-2),x
d453
 ldy SL+525,x
 beq c454
 adc tab2,y
 bcc d454
c454 adc HA+221+(0),x
d454
 sta HB+98,x
 ldy SL+525,x
 beq c455
 lda tab2,y
 bcc d455
c455 lda HA+262+(0),x
d455
 ldy SL+550,x
 beq c456
 adc tab1,y
 bcc d456
c456 adc HA+303+(2),x
d456
 sta HB+139,x
 lda HA+16,x
 adc HA+57,x
 sta HB+16,x
 lda HA+98,x
 adc HA+139,x
 sta HB+57,x
 dex
 bmi xL1
 jmp lL1
xL1
 clc
 ldx #24
lL0
 ldy SL+475,x
 lda tab0,y
 ldy SL+475,x
 adc tab0,y
 sta HA+1615,x
 lda HB+1574,x
 adc HB+1615,x
 sta HA+1574,x
 ldy SL+450,x
 beq c459
 lda tab0,y
 bcc d459
c459 lda HB+1574+(-1),x
d459
 ldy SL+450,x
 beq c460
 adc tab0,y
 bcc d460
c460 adc HB+1615+(1),x
d460
 sta HA+1533,x
 lda HB+1492,x
 adc HB+1533,x
 sta HA+1492,x
 ldy SL+425,x
 beq c461
 lda tab0,y
 bcc d461
c461 lda HB+1492+(-1),x
d461
 ldy SL+425,x
 beq c462
 adc tab0,y
 bcc d462
c462 adc HB+1533+(1),x
d462
 sta HA+1451,x
 lda HB+1410,x
 adc HB+1451,x
 sta HA+1410,x
 ldy SL+400,x
 beq c463
 lda tab0,y
 bcc d463
c463 lda HB+1410+(-1),x
d463
 ldy SL+400,x
 beq c464
 adc tab0,y
 bcc d464
c464 adc HB+1451+(1),x
d464
 sta HA+1369,x
 lda HB+1328,x
 adc HB+1369,x
 sta HA+1328,x
 ldy SL+375,x
 beq c465
 lda tab0,y
 bcc d465
c465 lda HB+1328+(-1),x
d465
 ldy SL+375,x
 beq c466
 adc tab0,y
 bcc d466
c466 adc HB+1369+(1),x
d466
 sta HA+1287,x
 lda HB+1246,x
 adc HB+1287,x
 sta HA+1246,x
 ldy SL+350,x
 beq c467
 lda tab0,y
 bcc d467
c467 lda HB+1246+(-1),x
d467
 ldy SL+350,x
 beq c468
 adc tab0,y
 bcc d468
c468 adc HB+1287+(1),x
d468
 sta HA+1205,x
 lda HB+1164,x
 adc HB+1205,x
 sta HA+1164,x
 ldy SL+325,x
 beq c469
 lda tab0,y
 bcc d469
c469 lda HB+1164+(-1),x
d469
 ldy SL+325,x
 beq c470
 adc tab0,y
 bcc d470
c470 adc HB+1205+(1),x
d470
 sta HA+1123,x
 lda HB+1082,x
 adc HB+1123,x
 sta HA+1082,x
 ldy SL+300,x
 beq c471
 lda tab0,y
 bcc d471
c471 lda HB+1082+(-1),x
d471
 ldy SL+300,x
 beq c472
 adc tab0,y
 bcc d472
c472 adc HB+1123+(1),x
d472
 sta HA+1041,x
 lda HB+1000,x
 adc HB+1041,x
 sta HA+1000,x
 ldy SL+275,x
 beq c473
 lda tab0,y
 bcc d473
c473 lda HB+1000+(-1),x
d473
 ldy SL+275,x
 beq c474
 adc tab0,y
 bcc d474
c474 adc HB+1041+(1),x
d474
 sta HA+959,x
 lda HB+918,x
 adc HB+959,x
 sta HA+918,x
 ldy SL+250,x
 beq c475
 lda tab0,y
 bcc d475
c475 lda HB+918+(-1),x
d475
 ldy SL+250,x
 beq c476
 adc tab0,y
 bcc d476
c476 adc HB+959+(1),x
d476
 sta HA+877,x
 lda HB+836,x
 adc HB+877,x
 sta HA+836,x
 ldy SL+225,x
 beq c477
 lda tab0,y
 bcc d477
c477 lda HB+836+(-1),x
d477
 ldy SL+225,x
 beq c478
 adc tab0,y
 bcc d478
c478 adc HB+877+(1),x
d478
 sta HA+795,x
 lda HB+754,x
 adc HB+795,x
 sta HA+754,x
 ldy SL+200,x
 beq c479
 lda tab0,y
 bcc d479
c479 lda HB+754+(-1),x
d479
 ldy SL+200,x
 beq c480
 adc tab0,y
 bcc d480
c480 adc HB+795+(1),x
d480
 sta HA+713,x
 lda HB+672,x
 adc HB+713,x
 sta HA+672,x
 ldy SL+175,x
 beq c481
 lda tab0,y
 bcc d481
c481 lda HB+672+(-1),x
d481
 ldy SL+175,x
 beq c482
 adc tab0,y
 bcc d482
c482 adc HB+713+(1),x
d482
 sta HA+631,x
 lda HB+590,x
 adc HB+631,x
 sta HA+590,x
 ldy SL+150,x
 beq c483
 lda tab0,y
 bcc d483
c483 lda HB+590+(-1),x
d483
 ldy SL+150,x
 beq c484
 adc tab0,y
 bcc d484
c484 adc HB+631+(1),x
d484
 sta HA+549,x
 lda HB+508,x
 adc HB+549,x
 sta HA+508,x
 ldy SL+125,x
 beq c485
 lda tab0,y
 bcc d485
c485 lda HB+508+(-1),x
d485
 ldy SL+125,x
 beq c486
 adc tab0,y
 bcc d486
c486 adc HB+549+(1),x
d486
 sta HA+467,x
 lda HB+426,x
 adc HB+467,x
 sta HA+426,x
 ldy SL+100,x
 beq c487
 lda tab0,y
 bcc d487
c487 lda HB+426+(-1),x
d487
 ldy SL+100,x
 beq c488
 adc tab0,y
 bcc d488
c488 adc HB+467+(1),x
d488
 sta HA+385,x
 lda HB+344,x
 adc HB+385,x
 sta HA+344,x
 ldy SL+75,x
 beq c489
 lda tab0,y
 bcc d489
c489 lda HB+344+(-1),x
d489
 ldy SL+75,x
 beq c490
 adc tab0,y
 bcc d490
c490 adc HB+385+(1),x
d490
 sta HA+303,x
 lda HB+262,x
 adc HB+303,x
 sta HA+262,x
 ldy SL+50,x
 beq c491
 lda tab0,y
 bcc d491
c491 lda HB+262+(-1),x
d491
 ldy SL+50,x
 beq c492
 adc tab0,y
 bcc d492
c492 adc HB+303+(1),x
d492
 sta HA+221,x
 lda HB+180,x
 adc HB+221,x
 sta HA+180,x
 ldy SL+25,x
 beq c493
 lda tab0,y
 bcc d493
c493 lda HB+180+(-1),x
d493
 ldy SL+25,x
 beq c494
 adc tab0,y
 bcc d494
c494 adc HB+221+(1),x
d494
 sta HA+139,x
 lda HB+98,x
 adc HB+139,x
 sta HA+98,x
 ldy SL+0,x
 beq c495
 lda tab0,y
 bcc d495
c495 lda HB+98+(-1),x
d495
 ldy SL+0,x
 beq c496
 adc tab0,y
 bcc d496
c496 adc HB+139+(1),x
d496
 sta HA+57,x
 lda HB+16,x
 adc HB+57,x
 sta HA+16,x
 dex
 bmi xL0
 jmp lL0
xL0
 ldx #39
rL
 stx zt
 lda #39
 sec
 sbc zt
 tay
 lda hcolL,y
 sta zp1
 lda hcolH,y
 sta zp1+1
 lda hcolL+1,y
 sta zp2
 lda hcolH+1,y
 sta zp2+1
 ldy #0
 clc
 lda (zp1),y
 adc (zp2),y
 ror
 sta FL+0,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FL+40,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FL+80,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FL+120,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FL+160,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FL+200,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FL+240,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FL+280,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FL+320,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FL+360,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FL+400,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FL+440,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FL+480,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FL+520,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FL+560,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FL+600,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FL+640,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FL+680,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FL+720,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FL+760,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FL+800,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FL+840,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FL+880,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FL+920,x
 clc
 iny
 lda (zp1),y
 adc (zp2),y
 ror
 sta FL+960,x
 clc
 dex
 bmi eL
 jmp rL
eL rts
mergeD
 clc
 ldx #39
lD4
 ldy SD+3200,x
 lda tab7,y
 ldy SD+3240,x
 adc tab7,y
 lsr
 clc
 sta VA+912,x
 ldy SD+3240,x
 lda tab8,y
 ldy SD+3280,x
 adc tab8,y
 lsr
 clc
 sta VA+968,x
 ldy SD+3280,x
 lda tab9,y
 ldy SD+3320,x
 adc tab9,y
 lsr
 clc
 sta VA+1024,x
 ldy SD+3320,x
 lda tab10,y
 ldy SD+3360,x
 adc tab10,y
 lsr
 clc
 sta VA+1080,x
 ldy SD+3360,x
 lda tab11,y
 ldy SD+3400,x
 adc tab11,y
 lsr
 clc
 sta VA+1136,x
 ldy SD+3400,x
 lda tab12,y
 ldy SD+3440,x
 adc tab12,y
 lsr
 clc
 sta VA+1192,x
 ldy SD+3440,x
 lda tab13,y
 ldy SD+3480,x
 adc tab13,y
 lsr
 clc
 sta VA+1248,x
 ldy SD+3480,x
 lda tab14,y
 ldy SD+3520,x
 adc tab14,y
 lsr
 clc
 sta VA+1304,x
 ldy SD+3520,x
 lda tab14,y
 ldy SD+3560,x
 adc tab14,y
 lsr
 clc
 sta VA+1360,x
 ldy SD+3560,x
 lda tab13,y
 ldy SD+3600,x
 adc tab13,y
 lsr
 clc
 sta VA+1416,x
 ldy SD+3600,x
 lda tab12,y
 ldy SD+3640,x
 adc tab12,y
 lsr
 clc
 sta VA+1472,x
 ldy SD+3640,x
 lda tab11,y
 ldy SD+3680,x
 adc tab11,y
 lsr
 clc
 sta VA+1528,x
 ldy SD+3680,x
 lda tab10,y
 ldy SD+3720,x
 adc tab10,y
 lsr
 clc
 sta VA+1584,x
 ldy SD+3720,x
 lda tab9,y
 ldy SD+3760,x
 adc tab9,y
 lsr
 clc
 sta VA+1640,x
 ldy SD+3760,x
 lda tab8,y
 ldy SD+3800,x
 adc tab8,y
 lsr
 clc
 sta VA+1696,x
 ldy SD+3800,x
 lda tab7,y
 ldy SD+3840,x
 adc tab7,y
 lsr
 clc
 sta VA+1752,x
 ldy SD+2520,x
 beq c529
 lda tab7,y
 bcc d529
c529 lda VA+912+(-16),x
d529
 ldy SD+2560,x
 beq c530
 adc tab7,y
 bcc d530
c530 adc VA+912+(-14),x
d530
 lsr
 clc
 sta VA+16,x
 ldy SD+2560,x
 beq c531
 lda tab8,y
 bcc d531
c531 lda VA+968+(-14),x
d531
 ldy SD+2600,x
 beq c532
 adc tab8,y
 bcc d532
c532 adc VA+968+(-12),x
d532
 lsr
 clc
 sta VA+72,x
 ldy SD+2600,x
 beq c533
 lda tab9,y
 bcc d533
c533 lda VA+1024+(-12),x
d533
 ldy SD+2640,x
 beq c534
 adc tab9,y
 bcc d534
c534 adc VA+1024+(-10),x
d534
 lsr
 clc
 sta VA+128,x
 ldy SD+2640,x
 beq c535
 lda tab10,y
 bcc d535
c535 lda VA+1080+(-10),x
d535
 ldy SD+2680,x
 beq c536
 adc tab10,y
 bcc d536
c536 adc VA+1080+(-8),x
d536
 lsr
 clc
 sta VA+184,x
 ldy SD+2680,x
 beq c537
 lda tab11,y
 bcc d537
c537 lda VA+1136+(-8),x
d537
 ldy SD+2720,x
 beq c538
 adc tab11,y
 bcc d538
c538 adc VA+1136+(-6),x
d538
 lsr
 clc
 sta VA+240,x
 ldy SD+2720,x
 beq c539
 lda tab12,y
 bcc d539
c539 lda VA+1192+(-6),x
d539
 ldy SD+2760,x
 beq c540
 adc tab12,y
 bcc d540
c540 adc VA+1192+(-4),x
d540
 lsr
 clc
 sta VA+296,x
 ldy SD+2760,x
 beq c541
 lda tab13,y
 bcc d541
c541 lda VA+1248+(-4),x
d541
 ldy SD+2800,x
 beq c542
 adc tab13,y
 bcc d542
c542 adc VA+1248+(-2),x
d542
 lsr
 clc
 sta VA+352,x
 ldy SD+2800,x
 beq c543
 lda tab14,y
 bcc d543
c543 lda VA+1304+(-2),x
d543
 ldy SD+2840,x
 beq c544
 adc tab14,y
 bcc d544
c544 adc VA+1304+(0),x
d544
 lsr
 clc
 sta VA+408,x
 ldy SD+2840,x
 beq c545
 lda tab14,y
 bcc d545
c545 lda VA+1360+(0),x
d545
 ldy SD+2880,x
 beq c546
 adc tab14,y
 bcc d546
c546 adc VA+1360+(2),x
d546
 lsr
 clc
 sta VA+464,x
 ldy SD+2880,x
 beq c547
 lda tab13,y
 bcc d547
c547 lda VA+1416+(2),x
d547
 ldy SD+2920,x
 beq c548
 adc tab13,y
 bcc d548
c548 adc VA+1416+(4),x
d548
 lsr
 clc
 sta VA+520,x
 ldy SD+2920,x
 beq c549
 lda tab12,y
 bcc d549
c549 lda VA+1472+(4),x
d549
 ldy SD+2960,x
 beq c550
 adc tab12,y
 bcc d550
c550 adc VA+1472+(6),x
d550
 lsr
 clc
 sta VA+576,x
 ldy SD+2960,x
 beq c551
 lda tab11,y
 bcc d551
c551 lda VA+1528+(6),x
d551
 ldy SD+3000,x
 beq c552
 adc tab11,y
 bcc d552
c552 adc VA+1528+(8),x
d552
 lsr
 clc
 sta VA+632,x
 ldy SD+3000,x
 beq c553
 lda tab10,y
 bcc d553
c553 lda VA+1584+(8),x
d553
 ldy SD+3040,x
 beq c554
 adc tab10,y
 bcc d554
c554 adc VA+1584+(10),x
d554
 lsr
 clc
 sta VA+688,x
 ldy SD+3040,x
 beq c555
 lda tab9,y
 bcc d555
c555 lda VA+1640+(10),x
d555
 ldy SD+3080,x
 beq c556
 adc tab9,y
 bcc d556
c556 adc VA+1640+(12),x
d556
 lsr
 clc
 sta VA+744,x
 ldy SD+3080,x
 beq c557
 lda tab8,y
 bcc d557
c557 lda VA+1696+(12),x
d557
 ldy SD+3120,x
 beq c558
 adc tab8,y
 bcc d558
c558 adc VA+1696+(14),x
d558
 lsr
 clc
 sta VA+800,x
 ldy SD+3120,x
 beq c559
 lda tab7,y
 bcc d559
c559 lda VA+1752+(14),x
d559
 ldy SD+3160,x
 beq c560
 adc tab7,y
 bcc d560
c560 adc VA+1752+(16),x
d560
 lsr
 clc
 sta VA+856,x
 dex
 bmi xD4
 jmp lD4
xD4
 clc
 ldx #39
lD3
 ldy SD+2160,x
 lda tab7,y
 ldy SD+2200,x
 adc tab8,y
 sta VB+1360,x
 ldy SD+2200,x
 lda tab9,y
 ldy SD+2240,x
 adc tab10,y
 sta VB+1416,x
 ldy SD+2240,x
 lda tab11,y
 ldy SD+2280,x
 adc tab12,y
 sta VB+1472,x
 ldy SD+2280,x
 lda tab13,y
 ldy SD+2320,x
 adc tab14,y
 sta VB+1528,x
 ldy SD+2320,x
 lda tab14,y
 ldy SD+2360,x
 adc tab13,y
 sta VB+1584,x
 ldy SD+2360,x
 lda tab12,y
 ldy SD+2400,x
 adc tab11,y
 sta VB+1640,x
 ldy SD+2400,x
 lda tab10,y
 ldy SD+2440,x
 adc tab9,y
 sta VB+1696,x
 ldy SD+2440,x
 lda tab8,y
 ldy SD+2480,x
 adc tab7,y
 sta VB+1752,x
 lda VA+912,x
 adc VA+968,x
 sta VB+912,x
 lda VA+1024,x
 adc VA+1080,x
 sta VB+968,x
 lda VA+1136,x
 adc VA+1192,x
 sta VB+1024,x
 lda VA+1248,x
 adc VA+1304,x
 sta VB+1080,x
 lda VA+1360,x
 adc VA+1416,x
 sta VB+1136,x
 lda VA+1472,x
 adc VA+1528,x
 sta VB+1192,x
 lda VA+1584,x
 adc VA+1640,x
 sta VB+1248,x
 lda VA+1696,x
 adc VA+1752,x
 sta VB+1304,x
 ldy SD+1800,x
 beq c577
 lda tab7,y
 bcc d577
c577 lda VA+912+(-8),x
d577
 ldy SD+1840,x
 beq c578
 adc tab8,y
 bcc d578
c578 adc VA+968+(-6),x
d578
 sta VB+464,x
 ldy SD+1840,x
 beq c579
 lda tab9,y
 bcc d579
c579 lda VA+1024+(-6),x
d579
 ldy SD+1880,x
 beq c580
 adc tab10,y
 bcc d580
c580 adc VA+1080+(-4),x
d580
 sta VB+520,x
 ldy SD+1880,x
 beq c581
 lda tab11,y
 bcc d581
c581 lda VA+1136+(-4),x
d581
 ldy SD+1920,x
 beq c582
 adc tab12,y
 bcc d582
c582 adc VA+1192+(-2),x
d582
 sta VB+576,x
 ldy SD+1920,x
 beq c583
 lda tab13,y
 bcc d583
c583 lda VA+1248+(-2),x
d583
 ldy SD+1960,x
 beq c584
 adc tab14,y
 bcc d584
c584 adc VA+1304+(0),x
d584
 sta VB+632,x
 ldy SD+1960,x
 beq c585
 lda tab14,y
 bcc d585
c585 lda VA+1360+(0),x
d585
 ldy SD+2000,x
 beq c586
 adc tab13,y
 bcc d586
c586 adc VA+1416+(2),x
d586
 sta VB+688,x
 ldy SD+2000,x
 beq c587
 lda tab12,y
 bcc d587
c587 lda VA+1472+(2),x
d587
 ldy SD+2040,x
 beq c588
 adc tab11,y
 bcc d588
c588 adc VA+1528+(4),x
d588
 sta VB+744,x
 ldy SD+2040,x
 beq c589
 lda tab10,y
 bcc d589
c589 lda VA+1584+(4),x
d589
 ldy SD+2080,x
 beq c590
 adc tab9,y
 bcc d590
c590 adc VA+1640+(6),x
d590
 sta VB+800,x
 ldy SD+2080,x
 beq c591
 lda tab8,y
 bcc d591
c591 lda VA+1696+(6),x
d591
 ldy SD+2120,x
 beq c592
 adc tab7,y
 bcc d592
c592 adc VA+1752+(8),x
d592
 sta VB+856,x
 lda VA+16,x
 adc VA+72,x
 sta VB+16,x
 lda VA+128,x
 adc VA+184,x
 sta VB+72,x
 lda VA+240,x
 adc VA+296,x
 sta VB+128,x
 lda VA+352,x
 adc VA+408,x
 sta VB+184,x
 lda VA+464,x
 adc VA+520,x
 sta VB+240,x
 lda VA+576,x
 adc VA+632,x
 sta VB+296,x
 lda VA+688,x
 adc VA+744,x
 sta VB+352,x
 lda VA+800,x
 adc VA+856,x
 sta VB+408,x
 dex
 bmi xD3
 jmp lD3
xD3
 clc
 ldx #39
lD2
 lda VB+1360,x
 adc VB+1416,x
 sta VA+1360,x
 lda VB+1472,x
 adc VB+1528,x
 sta VA+1416,x
 lda VB+1584,x
 adc VB+1640,x
 sta VA+1472,x
 lda VB+1696,x
 adc VB+1752,x
 sta VA+1528,x
 ldy SD+1600,x
 beq c593
 lda tab3,y
 bcc d593
c593 lda VB+1360+(-4),x
d593
 ldy SD+1640,x
 beq c594
 adc tab4,y
 bcc d594
c594 adc VB+1416+(-2),x
d594
 sta VA+1136,x
 ldy SD+1640,x
 beq c595
 lda tab5,y
 bcc d595
c595 lda VB+1472+(-2),x
d595
 ldy SD+1680,x
 beq c596
 adc tab6,y
 bcc d596
c596 adc VB+1528+(0),x
d596
 sta VA+1192,x
 ldy SD+1680,x
 beq c597
 lda tab6,y
 bcc d597
c597 lda VB+1584+(0),x
d597
 ldy SD+1720,x
 beq c598
 adc tab5,y
 bcc d598
c598 adc VB+1640+(2),x
d598
 sta VA+1248,x
 ldy SD+1720,x
 beq c599
 lda tab4,y
 bcc d599
c599 lda VB+1696+(2),x
d599
 ldy SD+1760,x
 beq c600
 adc tab3,y
 bcc d600
c600 adc VB+1752+(4),x
d600
 sta VA+1304,x
 lda VB+912,x
 adc VB+968,x
 sta VA+912,x
 lda VB+1024,x
 adc VB+1080,x
 sta VA+968,x
 lda VB+1136,x
 adc VB+1192,x
 sta VA+1024,x
 lda VB+1248,x
 adc VB+1304,x
 sta VA+1080,x
 ldy SD+1400,x
 beq c601
 lda tab3,y
 bcc d601
c601 lda VB+912+(-4),x
d601
 ldy SD+1440,x
 beq c602
 adc tab4,y
 bcc d602
c602 adc VB+968+(-2),x
d602
 sta VA+688,x
 ldy SD+1440,x
 beq c603
 lda tab5,y
 bcc d603
c603 lda VB+1024+(-2),x
d603
 ldy SD+1480,x
 beq c604
 adc tab6,y
 bcc d604
c604 adc VB+1080+(0),x
d604
 sta VA+744,x
 ldy SD+1480,x
 beq c605
 lda tab6,y
 bcc d605
c605 lda VB+1136+(0),x
d605
 ldy SD+1520,x
 beq c606
 adc tab5,y
 bcc d606
c606 adc VB+1192+(2),x
d606
 sta VA+800,x
 ldy SD+1520,x
 beq c607
 lda tab4,y
 bcc d607
c607 lda VB+1248+(2),x
d607
 ldy SD+1560,x
 beq c608
 adc tab3,y
 bcc d608
c608 adc VB+1304+(4),x
d608
 sta VA+856,x
 lda VB+464,x
 adc VB+520,x
 sta VA+464,x
 lda VB+576,x
 adc VB+632,x
 sta VA+520,x
 lda VB+688,x
 adc VB+744,x
 sta VA+576,x
 lda VB+800,x
 adc VB+856,x
 sta VA+632,x
 ldy SD+1200,x
 beq c609
 lda tab3,y
 bcc d609
c609 lda VB+464+(-4),x
d609
 ldy SD+1240,x
 beq c610
 adc tab4,y
 bcc d610
c610 adc VB+520+(-2),x
d610
 sta VA+240,x
 ldy SD+1240,x
 beq c611
 lda tab5,y
 bcc d611
c611 lda VB+576+(-2),x
d611
 ldy SD+1280,x
 beq c612
 adc tab6,y
 bcc d612
c612 adc VB+632+(0),x
d612
 sta VA+296,x
 ldy SD+1280,x
 beq c613
 lda tab6,y
 bcc d613
c613 lda VB+688+(0),x
d613
 ldy SD+1320,x
 beq c614
 adc tab5,y
 bcc d614
c614 adc VB+744+(2),x
d614
 sta VA+352,x
 ldy SD+1320,x
 beq c615
 lda tab4,y
 bcc d615
c615 lda VB+800+(2),x
d615
 ldy SD+1360,x
 beq c616
 adc tab3,y
 bcc d616
c616 adc VB+856+(4),x
d616
 sta VA+408,x
 lda VB+16,x
 adc VB+72,x
 sta VA+16,x
 lda VB+128,x
 adc VB+184,x
 sta VA+72,x
 lda VB+240,x
 adc VB+296,x
 sta VA+128,x
 lda VB+352,x
 adc VB+408,x
 sta VA+184,x
 dex
 bmi xD2
 jmp lD2
xD2
 clc
 ldx #39
lD1
 lda VA+1360,x
 adc VA+1416,x
 sta VB+1360,x
 lda VA+1472,x
 adc VA+1528,x
 sta VB+1416,x
 ldy SD+1080,x
 beq c617
 lda tab1,y
 bcc d617
c617 lda VA+1360+(-2),x
d617
 ldy SD+1120,x
 beq c618
 adc tab2,y
 bcc d618
c618 adc VA+1416+(0),x
d618
 sta VB+1248,x
 ldy SD+1120,x
 beq c619
 lda tab2,y
 bcc d619
c619 lda VA+1472+(0),x
d619
 ldy SD+1160,x
 beq c620
 adc tab1,y
 bcc d620
c620 adc VA+1528+(2),x
d620
 sta VB+1304,x
 lda VA+1136,x
 adc VA+1192,x
 sta VB+1136,x
 lda VA+1248,x
 adc VA+1304,x
 sta VB+1192,x
 ldy SD+960,x
 beq c621
 lda tab1,y
 bcc d621
c621 lda VA+1136+(-2),x
d621
 ldy SD+1000,x
 beq c622
 adc tab2,y
 bcc d622
c622 adc VA+1192+(0),x
d622
 sta VB+1024,x
 ldy SD+1000,x
 beq c623
 lda tab2,y
 bcc d623
c623 lda VA+1248+(0),x
d623
 ldy SD+1040,x
 beq c624
 adc tab1,y
 bcc d624
c624 adc VA+1304+(2),x
d624
 sta VB+1080,x
 lda VA+912,x
 adc VA+968,x
 sta VB+912,x
 lda VA+1024,x
 adc VA+1080,x
 sta VB+968,x
 ldy SD+840,x
 beq c625
 lda tab1,y
 bcc d625
c625 lda VA+912+(-2),x
d625
 ldy SD+880,x
 beq c626
 adc tab2,y
 bcc d626
c626 adc VA+968+(0),x
d626
 sta VB+800,x
 ldy SD+880,x
 beq c627
 lda tab2,y
 bcc d627
c627 lda VA+1024+(0),x
d627
 ldy SD+920,x
 beq c628
 adc tab1,y
 bcc d628
c628 adc VA+1080+(2),x
d628
 sta VB+856,x
 lda VA+688,x
 adc VA+744,x
 sta VB+688,x
 lda VA+800,x
 adc VA+856,x
 sta VB+744,x
 ldy SD+720,x
 beq c629
 lda tab1,y
 bcc d629
c629 lda VA+688+(-2),x
d629
 ldy SD+760,x
 beq c630
 adc tab2,y
 bcc d630
c630 adc VA+744+(0),x
d630
 sta VB+576,x
 ldy SD+760,x
 beq c631
 lda tab2,y
 bcc d631
c631 lda VA+800+(0),x
d631
 ldy SD+800,x
 beq c632
 adc tab1,y
 bcc d632
c632 adc VA+856+(2),x
d632
 sta VB+632,x
 lda VA+464,x
 adc VA+520,x
 sta VB+464,x
 lda VA+576,x
 adc VA+632,x
 sta VB+520,x
 ldy SD+600,x
 beq c633
 lda tab1,y
 bcc d633
c633 lda VA+464+(-2),x
d633
 ldy SD+640,x
 beq c634
 adc tab2,y
 bcc d634
c634 adc VA+520+(0),x
d634
 sta VB+352,x
 ldy SD+640,x
 beq c635
 lda tab2,y
 bcc d635
c635 lda VA+576+(0),x
d635
 ldy SD+680,x
 beq c636
 adc tab1,y
 bcc d636
c636 adc VA+632+(2),x
d636
 sta VB+408,x
 lda VA+240,x
 adc VA+296,x
 sta VB+240,x
 lda VA+352,x
 adc VA+408,x
 sta VB+296,x
 ldy SD+480,x
 beq c637
 lda tab1,y
 bcc d637
c637 lda VA+240+(-2),x
d637
 ldy SD+520,x
 beq c638
 adc tab2,y
 bcc d638
c638 adc VA+296+(0),x
d638
 sta VB+128,x
 ldy SD+520,x
 beq c639
 lda tab2,y
 bcc d639
c639 lda VA+352+(0),x
d639
 ldy SD+560,x
 beq c640
 adc tab1,y
 bcc d640
c640 adc VA+408+(2),x
d640
 sta VB+184,x
 lda VA+16,x
 adc VA+72,x
 sta VB+16,x
 lda VA+128,x
 adc VA+184,x
 sta VB+72,x
 dex
 bmi xD1
 jmp lD1
xD1
 clc
 ldx #39
lD0
 lda VB+1360,x
 adc VB+1416,x
 sta VA+1360,x
 ldy SD+440,x
 beq c641
 lda tab0,y
 bcc d641
c641 lda VB+1360+(-1),x
d641
 ldy SD+440,x
 beq c642
 adc tab0,y
 bcc d642
c642 adc VB+1416+(1),x
d642
 sta VA+1304,x
 lda VB+1248,x
 adc VB+1304,x
 sta VA+1248,x
 ldy SD+400,x
 beq c643
 lda tab0,y
 bcc d643
c643 lda VB+1248+(-1),x
d643
 ldy SD+400,x
 beq c644
 adc tab0,y
 bcc d644
c644 adc VB+1304+(1),x
d644
 sta VA+1192,x
 lda VB+1136,x
 adc VB+1192,x
 sta VA+1136,x
 ldy SD+360,x
 beq c645
 lda tab0,y
 bcc d645
c645 lda VB+1136+(-1),x
d645
 ldy SD+360,x
 beq c646
 adc tab0,y
 bcc d646
c646 adc VB+1192+(1),x
d646
 sta VA+1080,x
 lda VB+1024,x
 adc VB+1080,x
 sta VA+1024,x
 ldy SD+320,x
 beq c647
 lda tab0,y
 bcc d647
c647 lda VB+1024+(-1),x
d647
 ldy SD+320,x
 beq c648
 adc tab0,y
 bcc d648
c648 adc VB+1080+(1),x
d648
 sta VA+968,x
 lda VB+912,x
 adc VB+968,x
 sta VA+912,x
 ldy SD+280,x
 beq c649
 lda tab0,y
 bcc d649
c649 lda VB+912+(-1),x
d649
 ldy SD+280,x
 beq c650
 adc tab0,y
 bcc d650
c650 adc VB+968+(1),x
d650
 sta VA+856,x
 lda VB+800,x
 adc VB+856,x
 sta VA+800,x
 ldy SD+240,x
 beq c651
 lda tab0,y
 bcc d651
c651 lda VB+800+(-1),x
d651
 ldy SD+240,x
 beq c652
 adc tab0,y
 bcc d652
c652 adc VB+856+(1),x
d652
 sta VA+744,x
 lda VB+688,x
 adc VB+744,x
 sta VA+688,x
 ldy SD+200,x
 beq c653
 lda tab0,y
 bcc d653
c653 lda VB+688+(-1),x
d653
 ldy SD+200,x
 beq c654
 adc tab0,y
 bcc d654
c654 adc VB+744+(1),x
d654
 sta VA+632,x
 lda VB+576,x
 adc VB+632,x
 sta VA+576,x
 ldy SD+160,x
 beq c655
 lda tab0,y
 bcc d655
c655 lda VB+576+(-1),x
d655
 ldy SD+160,x
 beq c656
 adc tab0,y
 bcc d656
c656 adc VB+632+(1),x
d656
 sta VA+520,x
 lda VB+464,x
 adc VB+520,x
 sta VA+464,x
 ldy SD+120,x
 beq c657
 lda tab0,y
 bcc d657
c657 lda VB+464+(-1),x
d657
 ldy SD+120,x
 beq c658
 adc tab0,y
 bcc d658
c658 adc VB+520+(1),x
d658
 sta VA+408,x
 lda VB+352,x
 adc VB+408,x
 sta VA+352,x
 ldy SD+80,x
 beq c659
 lda tab0,y
 bcc d659
c659 lda VB+352+(-1),x
d659
 ldy SD+80,x
 beq c660
 adc tab0,y
 bcc d660
c660 adc VB+408+(1),x
d660
 sta VA+296,x
 lda VB+240,x
 adc VB+296,x
 sta VA+240,x
 ldy SD+40,x
 beq c661
 lda tab0,y
 bcc d661
c661 lda VB+240+(-1),x
d661
 ldy SD+40,x
 beq c662
 adc tab0,y
 bcc d662
c662 adc VB+296+(1),x
d662
 sta VA+184,x
 lda VB+128,x
 adc VB+184,x
 sta VA+128,x
 ldy SD+0,x
 beq c663
 lda tab0,y
 bcc d663
c663 lda VB+128+(-1),x
d663
 ldy SD+0,x
 beq c664
 adc tab0,y
 bcc d664
c664 adc VB+184+(1),x
d664
 sta VA+72,x
 lda VB+16,x
 adc VB+72,x
 sta VA+16,x
 dex
 bmi xD0
 jmp lD0
xD0
 ldx #39
rD
 lda VA+16,x
 adc VA+72,x
 ror
 sta FD+0,x
 clc
 lda VA+72,x
 adc VA+128,x
 ror
 sta FD+40,x
 clc
 lda VA+128,x
 adc VA+184,x
 ror
 sta FD+80,x
 clc
 lda VA+184,x
 adc VA+240,x
 ror
 sta FD+120,x
 clc
 lda VA+240,x
 adc VA+296,x
 ror
 sta FD+160,x
 clc
 lda VA+296,x
 adc VA+352,x
 ror
 sta FD+200,x
 clc
 lda VA+352,x
 adc VA+408,x
 ror
 sta FD+240,x
 clc
 lda VA+408,x
 adc VA+464,x
 ror
 sta FD+280,x
 clc
 lda VA+464,x
 adc VA+520,x
 ror
 sta FD+320,x
 clc
 lda VA+520,x
 adc VA+576,x
 ror
 sta FD+360,x
 clc
 lda VA+576,x
 adc VA+632,x
 ror
 sta FD+400,x
 clc
 lda VA+632,x
 adc VA+688,x
 ror
 sta FD+440,x
 clc
 lda VA+688,x
 adc VA+744,x
 ror
 sta FD+480,x
 clc
 lda VA+744,x
 adc VA+800,x
 ror
 sta FD+520,x
 clc
 lda VA+800,x
 adc VA+856,x
 ror
 sta FD+560,x
 clc
 lda VA+856,x
 adc VA+912,x
 ror
 sta FD+600,x
 clc
 lda VA+912,x
 adc VA+968,x
 ror
 sta FD+640,x
 clc
 lda VA+968,x
 adc VA+1024,x
 ror
 sta FD+680,x
 clc
 lda VA+1024,x
 adc VA+1080,x
 ror
 sta FD+720,x
 clc
 lda VA+1080,x
 adc VA+1136,x
 ror
 sta FD+760,x
 clc
 lda VA+1136,x
 adc VA+1192,x
 ror
 sta FD+800,x
 clc
 lda VA+1192,x
 adc VA+1248,x
 ror
 sta FD+840,x
 clc
 lda VA+1248,x
 adc VA+1304,x
 ror
 sta FD+880,x
 clc
 lda VA+1304,x
 adc VA+1360,x
 ror
 sta FD+920,x
 clc
 lda VA+1360,x
 lsr
 sta FD+960,x
 clc
 dex
 bmi eD
 jmp rD
eD rts
mergeU
 clc
 ldx #39
lU4
 ldy SU+3200,x
 lda tab7,y
 ldy SU+3240,x
 adc tab7,y
 lsr
 clc
 sta VA+912,x
 ldy SU+3240,x
 lda tab8,y
 ldy SU+3280,x
 adc tab8,y
 lsr
 clc
 sta VA+968,x
 ldy SU+3280,x
 lda tab9,y
 ldy SU+3320,x
 adc tab9,y
 lsr
 clc
 sta VA+1024,x
 ldy SU+3320,x
 lda tab10,y
 ldy SU+3360,x
 adc tab10,y
 lsr
 clc
 sta VA+1080,x
 ldy SU+3360,x
 lda tab11,y
 ldy SU+3400,x
 adc tab11,y
 lsr
 clc
 sta VA+1136,x
 ldy SU+3400,x
 lda tab12,y
 ldy SU+3440,x
 adc tab12,y
 lsr
 clc
 sta VA+1192,x
 ldy SU+3440,x
 lda tab13,y
 ldy SU+3480,x
 adc tab13,y
 lsr
 clc
 sta VA+1248,x
 ldy SU+3480,x
 lda tab14,y
 ldy SU+3520,x
 adc tab14,y
 lsr
 clc
 sta VA+1304,x
 ldy SU+3520,x
 lda tab14,y
 ldy SU+3560,x
 adc tab14,y
 lsr
 clc
 sta VA+1360,x
 ldy SU+3560,x
 lda tab13,y
 ldy SU+3600,x
 adc tab13,y
 lsr
 clc
 sta VA+1416,x
 ldy SU+3600,x
 lda tab12,y
 ldy SU+3640,x
 adc tab12,y
 lsr
 clc
 sta VA+1472,x
 ldy SU+3640,x
 lda tab11,y
 ldy SU+3680,x
 adc tab11,y
 lsr
 clc
 sta VA+1528,x
 ldy SU+3680,x
 lda tab10,y
 ldy SU+3720,x
 adc tab10,y
 lsr
 clc
 sta VA+1584,x
 ldy SU+3720,x
 lda tab9,y
 ldy SU+3760,x
 adc tab9,y
 lsr
 clc
 sta VA+1640,x
 ldy SU+3760,x
 lda tab8,y
 ldy SU+3800,x
 adc tab8,y
 lsr
 clc
 sta VA+1696,x
 ldy SU+3800,x
 lda tab7,y
 ldy SU+3840,x
 adc tab7,y
 lsr
 clc
 sta VA+1752,x
 ldy SU+2520,x
 beq c697
 lda tab7,y
 bcc d697
c697 lda VA+912+(-16),x
d697
 ldy SU+2560,x
 beq c698
 adc tab7,y
 bcc d698
c698 adc VA+912+(-14),x
d698
 lsr
 clc
 sta VA+16,x
 ldy SU+2560,x
 beq c699
 lda tab8,y
 bcc d699
c699 lda VA+968+(-14),x
d699
 ldy SU+2600,x
 beq c700
 adc tab8,y
 bcc d700
c700 adc VA+968+(-12),x
d700
 lsr
 clc
 sta VA+72,x
 ldy SU+2600,x
 beq c701
 lda tab9,y
 bcc d701
c701 lda VA+1024+(-12),x
d701
 ldy SU+2640,x
 beq c702
 adc tab9,y
 bcc d702
c702 adc VA+1024+(-10),x
d702
 lsr
 clc
 sta VA+128,x
 ldy SU+2640,x
 beq c703
 lda tab10,y
 bcc d703
c703 lda VA+1080+(-10),x
d703
 ldy SU+2680,x
 beq c704
 adc tab10,y
 bcc d704
c704 adc VA+1080+(-8),x
d704
 lsr
 clc
 sta VA+184,x
 ldy SU+2680,x
 beq c705
 lda tab11,y
 bcc d705
c705 lda VA+1136+(-8),x
d705
 ldy SU+2720,x
 beq c706
 adc tab11,y
 bcc d706
c706 adc VA+1136+(-6),x
d706
 lsr
 clc
 sta VA+240,x
 ldy SU+2720,x
 beq c707
 lda tab12,y
 bcc d707
c707 lda VA+1192+(-6),x
d707
 ldy SU+2760,x
 beq c708
 adc tab12,y
 bcc d708
c708 adc VA+1192+(-4),x
d708
 lsr
 clc
 sta VA+296,x
 ldy SU+2760,x
 beq c709
 lda tab13,y
 bcc d709
c709 lda VA+1248+(-4),x
d709
 ldy SU+2800,x
 beq c710
 adc tab13,y
 bcc d710
c710 adc VA+1248+(-2),x
d710
 lsr
 clc
 sta VA+352,x
 ldy SU+2800,x
 beq c711
 lda tab14,y
 bcc d711
c711 lda VA+1304+(-2),x
d711
 ldy SU+2840,x
 beq c712
 adc tab14,y
 bcc d712
c712 adc VA+1304+(0),x
d712
 lsr
 clc
 sta VA+408,x
 ldy SU+2840,x
 beq c713
 lda tab14,y
 bcc d713
c713 lda VA+1360+(0),x
d713
 ldy SU+2880,x
 beq c714
 adc tab14,y
 bcc d714
c714 adc VA+1360+(2),x
d714
 lsr
 clc
 sta VA+464,x
 ldy SU+2880,x
 beq c715
 lda tab13,y
 bcc d715
c715 lda VA+1416+(2),x
d715
 ldy SU+2920,x
 beq c716
 adc tab13,y
 bcc d716
c716 adc VA+1416+(4),x
d716
 lsr
 clc
 sta VA+520,x
 ldy SU+2920,x
 beq c717
 lda tab12,y
 bcc d717
c717 lda VA+1472+(4),x
d717
 ldy SU+2960,x
 beq c718
 adc tab12,y
 bcc d718
c718 adc VA+1472+(6),x
d718
 lsr
 clc
 sta VA+576,x
 ldy SU+2960,x
 beq c719
 lda tab11,y
 bcc d719
c719 lda VA+1528+(6),x
d719
 ldy SU+3000,x
 beq c720
 adc tab11,y
 bcc d720
c720 adc VA+1528+(8),x
d720
 lsr
 clc
 sta VA+632,x
 ldy SU+3000,x
 beq c721
 lda tab10,y
 bcc d721
c721 lda VA+1584+(8),x
d721
 ldy SU+3040,x
 beq c722
 adc tab10,y
 bcc d722
c722 adc VA+1584+(10),x
d722
 lsr
 clc
 sta VA+688,x
 ldy SU+3040,x
 beq c723
 lda tab9,y
 bcc d723
c723 lda VA+1640+(10),x
d723
 ldy SU+3080,x
 beq c724
 adc tab9,y
 bcc d724
c724 adc VA+1640+(12),x
d724
 lsr
 clc
 sta VA+744,x
 ldy SU+3080,x
 beq c725
 lda tab8,y
 bcc d725
c725 lda VA+1696+(12),x
d725
 ldy SU+3120,x
 beq c726
 adc tab8,y
 bcc d726
c726 adc VA+1696+(14),x
d726
 lsr
 clc
 sta VA+800,x
 ldy SU+3120,x
 beq c727
 lda tab7,y
 bcc d727
c727 lda VA+1752+(14),x
d727
 ldy SU+3160,x
 beq c728
 adc tab7,y
 bcc d728
c728 adc VA+1752+(16),x
d728
 lsr
 clc
 sta VA+856,x
 dex
 bmi xU4
 jmp lU4
xU4
 clc
 ldx #39
lU3
 ldy SU+2160,x
 lda tab7,y
 ldy SU+2200,x
 adc tab8,y
 sta VB+1360,x
 ldy SU+2200,x
 lda tab9,y
 ldy SU+2240,x
 adc tab10,y
 sta VB+1416,x
 ldy SU+2240,x
 lda tab11,y
 ldy SU+2280,x
 adc tab12,y
 sta VB+1472,x
 ldy SU+2280,x
 lda tab13,y
 ldy SU+2320,x
 adc tab14,y
 sta VB+1528,x
 ldy SU+2320,x
 lda tab14,y
 ldy SU+2360,x
 adc tab13,y
 sta VB+1584,x
 ldy SU+2360,x
 lda tab12,y
 ldy SU+2400,x
 adc tab11,y
 sta VB+1640,x
 ldy SU+2400,x
 lda tab10,y
 ldy SU+2440,x
 adc tab9,y
 sta VB+1696,x
 ldy SU+2440,x
 lda tab8,y
 ldy SU+2480,x
 adc tab7,y
 sta VB+1752,x
 lda VA+912,x
 adc VA+968,x
 sta VB+912,x
 lda VA+1024,x
 adc VA+1080,x
 sta VB+968,x
 lda VA+1136,x
 adc VA+1192,x
 sta VB+1024,x
 lda VA+1248,x
 adc VA+1304,x
 sta VB+1080,x
 lda VA+1360,x
 adc VA+1416,x
 sta VB+1136,x
 lda VA+1472,x
 adc VA+1528,x
 sta VB+1192,x
 lda VA+1584,x
 adc VA+1640,x
 sta VB+1248,x
 lda VA+1696,x
 adc VA+1752,x
 sta VB+1304,x
 ldy SU+1800,x
 beq c745
 lda tab7,y
 bcc d745
c745 lda VA+912+(-8),x
d745
 ldy SU+1840,x
 beq c746
 adc tab8,y
 bcc d746
c746 adc VA+968+(-6),x
d746
 sta VB+464,x
 ldy SU+1840,x
 beq c747
 lda tab9,y
 bcc d747
c747 lda VA+1024+(-6),x
d747
 ldy SU+1880,x
 beq c748
 adc tab10,y
 bcc d748
c748 adc VA+1080+(-4),x
d748
 sta VB+520,x
 ldy SU+1880,x
 beq c749
 lda tab11,y
 bcc d749
c749 lda VA+1136+(-4),x
d749
 ldy SU+1920,x
 beq c750
 adc tab12,y
 bcc d750
c750 adc VA+1192+(-2),x
d750
 sta VB+576,x
 ldy SU+1920,x
 beq c751
 lda tab13,y
 bcc d751
c751 lda VA+1248+(-2),x
d751
 ldy SU+1960,x
 beq c752
 adc tab14,y
 bcc d752
c752 adc VA+1304+(0),x
d752
 sta VB+632,x
 ldy SU+1960,x
 beq c753
 lda tab14,y
 bcc d753
c753 lda VA+1360+(0),x
d753
 ldy SU+2000,x
 beq c754
 adc tab13,y
 bcc d754
c754 adc VA+1416+(2),x
d754
 sta VB+688,x
 ldy SU+2000,x
 beq c755
 lda tab12,y
 bcc d755
c755 lda VA+1472+(2),x
d755
 ldy SU+2040,x
 beq c756
 adc tab11,y
 bcc d756
c756 adc VA+1528+(4),x
d756
 sta VB+744,x
 ldy SU+2040,x
 beq c757
 lda tab10,y
 bcc d757
c757 lda VA+1584+(4),x
d757
 ldy SU+2080,x
 beq c758
 adc tab9,y
 bcc d758
c758 adc VA+1640+(6),x
d758
 sta VB+800,x
 ldy SU+2080,x
 beq c759
 lda tab8,y
 bcc d759
c759 lda VA+1696+(6),x
d759
 ldy SU+2120,x
 beq c760
 adc tab7,y
 bcc d760
c760 adc VA+1752+(8),x
d760
 sta VB+856,x
 lda VA+16,x
 adc VA+72,x
 sta VB+16,x
 lda VA+128,x
 adc VA+184,x
 sta VB+72,x
 lda VA+240,x
 adc VA+296,x
 sta VB+128,x
 lda VA+352,x
 adc VA+408,x
 sta VB+184,x
 lda VA+464,x
 adc VA+520,x
 sta VB+240,x
 lda VA+576,x
 adc VA+632,x
 sta VB+296,x
 lda VA+688,x
 adc VA+744,x
 sta VB+352,x
 lda VA+800,x
 adc VA+856,x
 sta VB+408,x
 dex
 bmi xU3
 jmp lU3
xU3
 clc
 ldx #39
lU2
 lda VB+1360,x
 adc VB+1416,x
 sta VA+1360,x
 lda VB+1472,x
 adc VB+1528,x
 sta VA+1416,x
 lda VB+1584,x
 adc VB+1640,x
 sta VA+1472,x
 lda VB+1696,x
 adc VB+1752,x
 sta VA+1528,x
 ldy SU+1600,x
 beq c761
 lda tab3,y
 bcc d761
c761 lda VB+1360+(-4),x
d761
 ldy SU+1640,x
 beq c762
 adc tab4,y
 bcc d762
c762 adc VB+1416+(-2),x
d762
 sta VA+1136,x
 ldy SU+1640,x
 beq c763
 lda tab5,y
 bcc d763
c763 lda VB+1472+(-2),x
d763
 ldy SU+1680,x
 beq c764
 adc tab6,y
 bcc d764
c764 adc VB+1528+(0),x
d764
 sta VA+1192,x
 ldy SU+1680,x
 beq c765
 lda tab6,y
 bcc d765
c765 lda VB+1584+(0),x
d765
 ldy SU+1720,x
 beq c766
 adc tab5,y
 bcc d766
c766 adc VB+1640+(2),x
d766
 sta VA+1248,x
 ldy SU+1720,x
 beq c767
 lda tab4,y
 bcc d767
c767 lda VB+1696+(2),x
d767
 ldy SU+1760,x
 beq c768
 adc tab3,y
 bcc d768
c768 adc VB+1752+(4),x
d768
 sta VA+1304,x
 lda VB+912,x
 adc VB+968,x
 sta VA+912,x
 lda VB+1024,x
 adc VB+1080,x
 sta VA+968,x
 lda VB+1136,x
 adc VB+1192,x
 sta VA+1024,x
 lda VB+1248,x
 adc VB+1304,x
 sta VA+1080,x
 ldy SU+1400,x
 beq c769
 lda tab3,y
 bcc d769
c769 lda VB+912+(-4),x
d769
 ldy SU+1440,x
 beq c770
 adc tab4,y
 bcc d770
c770 adc VB+968+(-2),x
d770
 sta VA+688,x
 ldy SU+1440,x
 beq c771
 lda tab5,y
 bcc d771
c771 lda VB+1024+(-2),x
d771
 ldy SU+1480,x
 beq c772
 adc tab6,y
 bcc d772
c772 adc VB+1080+(0),x
d772
 sta VA+744,x
 ldy SU+1480,x
 beq c773
 lda tab6,y
 bcc d773
c773 lda VB+1136+(0),x
d773
 ldy SU+1520,x
 beq c774
 adc tab5,y
 bcc d774
c774 adc VB+1192+(2),x
d774
 sta VA+800,x
 ldy SU+1520,x
 beq c775
 lda tab4,y
 bcc d775
c775 lda VB+1248+(2),x
d775
 ldy SU+1560,x
 beq c776
 adc tab3,y
 bcc d776
c776 adc VB+1304+(4),x
d776
 sta VA+856,x
 lda VB+464,x
 adc VB+520,x
 sta VA+464,x
 lda VB+576,x
 adc VB+632,x
 sta VA+520,x
 lda VB+688,x
 adc VB+744,x
 sta VA+576,x
 lda VB+800,x
 adc VB+856,x
 sta VA+632,x
 ldy SU+1200,x
 beq c777
 lda tab3,y
 bcc d777
c777 lda VB+464+(-4),x
d777
 ldy SU+1240,x
 beq c778
 adc tab4,y
 bcc d778
c778 adc VB+520+(-2),x
d778
 sta VA+240,x
 ldy SU+1240,x
 beq c779
 lda tab5,y
 bcc d779
c779 lda VB+576+(-2),x
d779
 ldy SU+1280,x
 beq c780
 adc tab6,y
 bcc d780
c780 adc VB+632+(0),x
d780
 sta VA+296,x
 ldy SU+1280,x
 beq c781
 lda tab6,y
 bcc d781
c781 lda VB+688+(0),x
d781
 ldy SU+1320,x
 beq c782
 adc tab5,y
 bcc d782
c782 adc VB+744+(2),x
d782
 sta VA+352,x
 ldy SU+1320,x
 beq c783
 lda tab4,y
 bcc d783
c783 lda VB+800+(2),x
d783
 ldy SU+1360,x
 beq c784
 adc tab3,y
 bcc d784
c784 adc VB+856+(4),x
d784
 sta VA+408,x
 lda VB+16,x
 adc VB+72,x
 sta VA+16,x
 lda VB+128,x
 adc VB+184,x
 sta VA+72,x
 lda VB+240,x
 adc VB+296,x
 sta VA+128,x
 lda VB+352,x
 adc VB+408,x
 sta VA+184,x
 dex
 bmi xU2
 jmp lU2
xU2
 clc
 ldx #39
lU1
 lda VA+1360,x
 adc VA+1416,x
 sta VB+1360,x
 lda VA+1472,x
 adc VA+1528,x
 sta VB+1416,x
 ldy SU+1080,x
 beq c785
 lda tab1,y
 bcc d785
c785 lda VA+1360+(-2),x
d785
 ldy SU+1120,x
 beq c786
 adc tab2,y
 bcc d786
c786 adc VA+1416+(0),x
d786
 sta VB+1248,x
 ldy SU+1120,x
 beq c787
 lda tab2,y
 bcc d787
c787 lda VA+1472+(0),x
d787
 ldy SU+1160,x
 beq c788
 adc tab1,y
 bcc d788
c788 adc VA+1528+(2),x
d788
 sta VB+1304,x
 lda VA+1136,x
 adc VA+1192,x
 sta VB+1136,x
 lda VA+1248,x
 adc VA+1304,x
 sta VB+1192,x
 ldy SU+960,x
 beq c789
 lda tab1,y
 bcc d789
c789 lda VA+1136+(-2),x
d789
 ldy SU+1000,x
 beq c790
 adc tab2,y
 bcc d790
c790 adc VA+1192+(0),x
d790
 sta VB+1024,x
 ldy SU+1000,x
 beq c791
 lda tab2,y
 bcc d791
c791 lda VA+1248+(0),x
d791
 ldy SU+1040,x
 beq c792
 adc tab1,y
 bcc d792
c792 adc VA+1304+(2),x
d792
 sta VB+1080,x
 lda VA+912,x
 adc VA+968,x
 sta VB+912,x
 lda VA+1024,x
 adc VA+1080,x
 sta VB+968,x
 ldy SU+840,x
 beq c793
 lda tab1,y
 bcc d793
c793 lda VA+912+(-2),x
d793
 ldy SU+880,x
 beq c794
 adc tab2,y
 bcc d794
c794 adc VA+968+(0),x
d794
 sta VB+800,x
 ldy SU+880,x
 beq c795
 lda tab2,y
 bcc d795
c795 lda VA+1024+(0),x
d795
 ldy SU+920,x
 beq c796
 adc tab1,y
 bcc d796
c796 adc VA+1080+(2),x
d796
 sta VB+856,x
 lda VA+688,x
 adc VA+744,x
 sta VB+688,x
 lda VA+800,x
 adc VA+856,x
 sta VB+744,x
 ldy SU+720,x
 beq c797
 lda tab1,y
 bcc d797
c797 lda VA+688+(-2),x
d797
 ldy SU+760,x
 beq c798
 adc tab2,y
 bcc d798
c798 adc VA+744+(0),x
d798
 sta VB+576,x
 ldy SU+760,x
 beq c799
 lda tab2,y
 bcc d799
c799 lda VA+800+(0),x
d799
 ldy SU+800,x
 beq c800
 adc tab1,y
 bcc d800
c800 adc VA+856+(2),x
d800
 sta VB+632,x
 lda VA+464,x
 adc VA+520,x
 sta VB+464,x
 lda VA+576,x
 adc VA+632,x
 sta VB+520,x
 ldy SU+600,x
 beq c801
 lda tab1,y
 bcc d801
c801 lda VA+464+(-2),x
d801
 ldy SU+640,x
 beq c802
 adc tab2,y
 bcc d802
c802 adc VA+520+(0),x
d802
 sta VB+352,x
 ldy SU+640,x
 beq c803
 lda tab2,y
 bcc d803
c803 lda VA+576+(0),x
d803
 ldy SU+680,x
 beq c804
 adc tab1,y
 bcc d804
c804 adc VA+632+(2),x
d804
 sta VB+408,x
 lda VA+240,x
 adc VA+296,x
 sta VB+240,x
 lda VA+352,x
 adc VA+408,x
 sta VB+296,x
 ldy SU+480,x
 beq c805
 lda tab1,y
 bcc d805
c805 lda VA+240+(-2),x
d805
 ldy SU+520,x
 beq c806
 adc tab2,y
 bcc d806
c806 adc VA+296+(0),x
d806
 sta VB+128,x
 ldy SU+520,x
 beq c807
 lda tab2,y
 bcc d807
c807 lda VA+352+(0),x
d807
 ldy SU+560,x
 beq c808
 adc tab1,y
 bcc d808
c808 adc VA+408+(2),x
d808
 sta VB+184,x
 lda VA+16,x
 adc VA+72,x
 sta VB+16,x
 lda VA+128,x
 adc VA+184,x
 sta VB+72,x
 dex
 bmi xU1
 jmp lU1
xU1
 clc
 ldx #39
lU0
 lda VB+1360,x
 adc VB+1416,x
 sta VA+1360,x
 ldy SU+440,x
 beq c809
 lda tab0,y
 bcc d809
c809 lda VB+1360+(-1),x
d809
 ldy SU+440,x
 beq c810
 adc tab0,y
 bcc d810
c810 adc VB+1416+(1),x
d810
 sta VA+1304,x
 lda VB+1248,x
 adc VB+1304,x
 sta VA+1248,x
 ldy SU+400,x
 beq c811
 lda tab0,y
 bcc d811
c811 lda VB+1248+(-1),x
d811
 ldy SU+400,x
 beq c812
 adc tab0,y
 bcc d812
c812 adc VB+1304+(1),x
d812
 sta VA+1192,x
 lda VB+1136,x
 adc VB+1192,x
 sta VA+1136,x
 ldy SU+360,x
 beq c813
 lda tab0,y
 bcc d813
c813 lda VB+1136+(-1),x
d813
 ldy SU+360,x
 beq c814
 adc tab0,y
 bcc d814
c814 adc VB+1192+(1),x
d814
 sta VA+1080,x
 lda VB+1024,x
 adc VB+1080,x
 sta VA+1024,x
 ldy SU+320,x
 beq c815
 lda tab0,y
 bcc d815
c815 lda VB+1024+(-1),x
d815
 ldy SU+320,x
 beq c816
 adc tab0,y
 bcc d816
c816 adc VB+1080+(1),x
d816
 sta VA+968,x
 lda VB+912,x
 adc VB+968,x
 sta VA+912,x
 ldy SU+280,x
 beq c817
 lda tab0,y
 bcc d817
c817 lda VB+912+(-1),x
d817
 ldy SU+280,x
 beq c818
 adc tab0,y
 bcc d818
c818 adc VB+968+(1),x
d818
 sta VA+856,x
 lda VB+800,x
 adc VB+856,x
 sta VA+800,x
 ldy SU+240,x
 beq c819
 lda tab0,y
 bcc d819
c819 lda VB+800+(-1),x
d819
 ldy SU+240,x
 beq c820
 adc tab0,y
 bcc d820
c820 adc VB+856+(1),x
d820
 sta VA+744,x
 lda VB+688,x
 adc VB+744,x
 sta VA+688,x
 ldy SU+200,x
 beq c821
 lda tab0,y
 bcc d821
c821 lda VB+688+(-1),x
d821
 ldy SU+200,x
 beq c822
 adc tab0,y
 bcc d822
c822 adc VB+744+(1),x
d822
 sta VA+632,x
 lda VB+576,x
 adc VB+632,x
 sta VA+576,x
 ldy SU+160,x
 beq c823
 lda tab0,y
 bcc d823
c823 lda VB+576+(-1),x
d823
 ldy SU+160,x
 beq c824
 adc tab0,y
 bcc d824
c824 adc VB+632+(1),x
d824
 sta VA+520,x
 lda VB+464,x
 adc VB+520,x
 sta VA+464,x
 ldy SU+120,x
 beq c825
 lda tab0,y
 bcc d825
c825 lda VB+464+(-1),x
d825
 ldy SU+120,x
 beq c826
 adc tab0,y
 bcc d826
c826 adc VB+520+(1),x
d826
 sta VA+408,x
 lda VB+352,x
 adc VB+408,x
 sta VA+352,x
 ldy SU+80,x
 beq c827
 lda tab0,y
 bcc d827
c827 lda VB+352+(-1),x
d827
 ldy SU+80,x
 beq c828
 adc tab0,y
 bcc d828
c828 adc VB+408+(1),x
d828
 sta VA+296,x
 lda VB+240,x
 adc VB+296,x
 sta VA+240,x
 ldy SU+40,x
 beq c829
 lda tab0,y
 bcc d829
c829 lda VB+240+(-1),x
d829
 ldy SU+40,x
 beq c830
 adc tab0,y
 bcc d830
c830 adc VB+296+(1),x
d830
 sta VA+184,x
 lda VB+128,x
 adc VB+184,x
 sta VA+128,x
 ldy SU+0,x
 beq c831
 lda tab0,y
 bcc d831
c831 lda VB+128+(-1),x
d831
 ldy SU+0,x
 beq c832
 adc tab0,y
 bcc d832
c832 adc VB+184+(1),x
d832
 sta VA+72,x
 lda VB+16,x
 adc VB+72,x
 sta VA+16,x
 dex
 bmi xU0
 jmp lU0
xU0
 ldx #39
rU
 lda VA+16,x
 adc VA+72,x
 ror
 sta FU+960,x
 clc
 lda VA+72,x
 adc VA+128,x
 ror
 sta FU+920,x
 clc
 lda VA+128,x
 adc VA+184,x
 ror
 sta FU+880,x
 clc
 lda VA+184,x
 adc VA+240,x
 ror
 sta FU+840,x
 clc
 lda VA+240,x
 adc VA+296,x
 ror
 sta FU+800,x
 clc
 lda VA+296,x
 adc VA+352,x
 ror
 sta FU+760,x
 clc
 lda VA+352,x
 adc VA+408,x
 ror
 sta FU+720,x
 clc
 lda VA+408,x
 adc VA+464,x
 ror
 sta FU+680,x
 clc
 lda VA+464,x
 adc VA+520,x
 ror
 sta FU+640,x
 clc
 lda VA+520,x
 adc VA+576,x
 ror
 sta FU+600,x
 clc
 lda VA+576,x
 adc VA+632,x
 ror
 sta FU+560,x
 clc
 lda VA+632,x
 adc VA+688,x
 ror
 sta FU+520,x
 clc
 lda VA+688,x
 adc VA+744,x
 ror
 sta FU+480,x
 clc
 lda VA+744,x
 adc VA+800,x
 ror
 sta FU+440,x
 clc
 lda VA+800,x
 adc VA+856,x
 ror
 sta FU+400,x
 clc
 lda VA+856,x
 adc VA+912,x
 ror
 sta FU+360,x
 clc
 lda VA+912,x
 adc VA+968,x
 ror
 sta FU+320,x
 clc
 lda VA+968,x
 adc VA+1024,x
 ror
 sta FU+280,x
 clc
 lda VA+1024,x
 adc VA+1080,x
 ror
 sta FU+240,x
 clc
 lda VA+1080,x
 adc VA+1136,x
 ror
 sta FU+200,x
 clc
 lda VA+1136,x
 adc VA+1192,x
 ror
 sta FU+160,x
 clc
 lda VA+1192,x
 adc VA+1248,x
 ror
 sta FU+120,x
 clc
 lda VA+1248,x
 adc VA+1304,x
 ror
 sta FU+80,x
 clc
 lda VA+1304,x
 adc VA+1360,x
 ror
 sta FU+40,x
 clc
 lda VA+1360,x
 lsr
 sta FU+0,x
 clc
 dex
 bmi eU
 jmp rU
eU rts
hcolL .byte <(HA+16),<(HA+57),<(HA+98),<(HA+139),<(HA+180),<(HA+221),<(HA+262),<(HA+303),<(HA+344),<(HA+385),<(HA+426),<(HA+467),<(HA+508),<(HA+549),<(HA+590),<(HA+631),<(HA+672),<(HA+713),<(HA+754),<(HA+795),<(HA+836),<(HA+877),<(HA+918),<(HA+959),<(HA+1000),<(HA+1041),<(HA+1082),<(HA+1123),<(HA+1164),<(HA+1205),<(HA+1246),<(HA+1287),<(HA+1328),<(HA+1369),<(HA+1410),<(HA+1451),<(HA+1492),<(HA+1533),<(HA+1574),<(HA+1615),<zeros
hcolH .byte >(HA+16),>(HA+57),>(HA+98),>(HA+139),>(HA+180),>(HA+221),>(HA+262),>(HA+303),>(HA+344),>(HA+385),>(HA+426),>(HA+467),>(HA+508),>(HA+549),>(HA+590),>(HA+631),>(HA+672),>(HA+713),>(HA+754),>(HA+795),>(HA+836),>(HA+877),>(HA+918),>(HA+959),>(HA+1000),>(HA+1041),>(HA+1082),>(HA+1123),>(HA+1164),>(HA+1205),>(HA+1246),>(HA+1287),>(HA+1328),>(HA+1369),>(HA+1410),>(HA+1451),>(HA+1492),>(HA+1533),>(HA+1574),>(HA+1615),>zeros
resolve
 ldx #39
 lda #0
 sta zt

 clc
 ldx #39
 ldy FR+39
 lda toneL,y
 sta zt
v0 lda FR+0,x
 adc FL+0,x
 bcs s0
 adc FD+0,x
 bcs s0
 adc FU+0,x
 bcs s0
t0 tay
 lda toneH,y
 adc zt
rw0 sta screen+$400+0,x
 lda toneL,y
 sta zt
 dex
 bpl v0
 bmi u0
s0 lda #255
 clc
 bcc t0
u0
 clc
 ldx #39
 ldy FR+79
 lda toneL,y
 sta zt
v1 lda FR+40,x
 adc FL+40,x
 bcs s1
 adc FD+40,x
 bcs s1
 adc FU+40,x
 bcs s1
t1 tay
 lda toneH,y
 adc zt
rw1 sta screen+$400+40,x
 lda toneL,y
 sta zt
 dex
 bpl v1
 bmi u1
s1 lda #255
 clc
 bcc t1
u1
 clc
 ldx #39
 ldy FR+119
 lda toneL,y
 sta zt
v2 lda FR+80,x
 adc FL+80,x
 bcs s2
 adc FD+80,x
 bcs s2
 adc FU+80,x
 bcs s2
t2 tay
 lda toneH,y
 adc zt
rw2 sta screen+$400+80,x
 lda toneL,y
 sta zt
 dex
 bpl v2
 bmi u2
s2 lda #255
 clc
 bcc t2
u2
 clc
 ldx #39
 ldy FR+159
 lda toneL,y
 sta zt
v3 lda FR+120,x
 adc FL+120,x
 bcs s3
 adc FD+120,x
 bcs s3
 adc FU+120,x
 bcs s3
t3 tay
 lda toneH,y
 adc zt
rw3 sta screen+$400+120,x
 lda toneL,y
 sta zt
 dex
 bpl v3
 bmi u3
s3 lda #255
 clc
 bcc t3
u3
 clc
 ldx #39
 ldy FR+199
 lda toneL,y
 sta zt
v4 lda FR+160,x
 adc FL+160,x
 bcs s4
 adc FD+160,x
 bcs s4
 adc FU+160,x
 bcs s4
t4 tay
 lda toneH,y
 adc zt
rw4 sta screen+$400+160,x
 lda toneL,y
 sta zt
 dex
 bpl v4
 bmi u4
s4 lda #255
 clc
 bcc t4
u4
 clc
 ldx #39
 ldy FR+239
 lda toneL,y
 sta zt
v5 lda FR+200,x
 adc FL+200,x
 bcs s5
 adc FD+200,x
 bcs s5
 adc FU+200,x
 bcs s5
t5 tay
 lda toneH,y
 adc zt
rw5 sta screen+$400+200,x
 lda toneL,y
 sta zt
 dex
 bpl v5
 bmi u5
s5 lda #255
 clc
 bcc t5
u5
 clc
 ldx #39
 ldy FR+279
 lda toneL,y
 sta zt
v6 lda FR+240,x
 adc FL+240,x
 bcs s6
 adc FD+240,x
 bcs s6
 adc FU+240,x
 bcs s6
t6 tay
 lda toneH,y
 adc zt
rw6 sta screen+$400+240,x
 lda toneL,y
 sta zt
 dex
 bpl v6
 bmi u6
s6 lda #255
 clc
 bcc t6
u6
 clc
 ldx #39
 ldy FR+319
 lda toneL,y
 sta zt
v7 lda FR+280,x
 adc FL+280,x
 bcs s7
 adc FD+280,x
 bcs s7
 adc FU+280,x
 bcs s7
t7 tay
 lda toneH,y
 adc zt
rw7 sta screen+$400+280,x
 lda toneL,y
 sta zt
 dex
 bpl v7
 bmi u7
s7 lda #255
 clc
 bcc t7
u7
 clc
 ldx #39
 ldy FR+359
 lda toneL,y
 sta zt
v8 lda FR+320,x
 adc FL+320,x
 bcs s8
 adc FD+320,x
 bcs s8
 adc FU+320,x
 bcs s8
t8 tay
 lda toneH,y
 adc zt
rw8 sta screen+$400+320,x
 lda toneL,y
 sta zt
 dex
 bpl v8
 bmi u8
s8 lda #255
 clc
 bcc t8
u8
 clc
 ldx #39
 ldy FR+399
 lda toneL,y
 sta zt
v9 lda FR+360,x
 adc FL+360,x
 bcs s9
 adc FD+360,x
 bcs s9
 adc FU+360,x
 bcs s9
t9 tay
 lda toneH,y
 adc zt
rw9 sta screen+$400+360,x
 lda toneL,y
 sta zt
 dex
 bpl v9
 bmi u9
s9 lda #255
 clc
 bcc t9
u9
 clc
 ldx #39
 ldy FR+439
 lda toneL,y
 sta zt
v10 lda FR+400,x
 adc FL+400,x
 bcs s10
 adc FD+400,x
 bcs s10
 adc FU+400,x
 bcs s10
t10 tay
 lda toneH,y
 adc zt
rw10 sta screen+$400+400,x
 lda toneL,y
 sta zt
 dex
 bpl v10
 bmi u10
s10 lda #255
 clc
 bcc t10
u10
 clc
 ldx #39
 ldy FR+479
 lda toneL,y
 sta zt
v11 lda FR+440,x
 adc FL+440,x
 bcs s11
 adc FD+440,x
 bcs s11
 adc FU+440,x
 bcs s11
t11 tay
 lda toneH,y
 adc zt
rw11 sta screen+$400+440,x
 lda toneL,y
 sta zt
 dex
 bpl v11
 bmi u11
s11 lda #255
 clc
 bcc t11
u11
 clc
 ldx #39
 ldy FR+519
 lda toneL,y
 sta zt
v12 lda FR+480,x
 adc FL+480,x
 bcs s12
 adc FD+480,x
 bcs s12
 adc FU+480,x
 bcs s12
t12 tay
 lda toneH,y
 adc zt
rw12 sta screen+$400+480,x
 lda toneL,y
 sta zt
 dex
 bpl v12
 bmi u12
s12 lda #255
 clc
 bcc t12
u12
 clc
 ldx #39
 ldy FR+559
 lda toneL,y
 sta zt
v13 lda FR+520,x
 adc FL+520,x
 bcs s13
 adc FD+520,x
 bcs s13
 adc FU+520,x
 bcs s13
t13 tay
 lda toneH,y
 adc zt
rw13 sta screen+$400+520,x
 lda toneL,y
 sta zt
 dex
 bpl v13
 bmi u13
s13 lda #255
 clc
 bcc t13
u13
 clc
 ldx #39
 ldy FR+599
 lda toneL,y
 sta zt
v14 lda FR+560,x
 adc FL+560,x
 bcs s14
 adc FD+560,x
 bcs s14
 adc FU+560,x
 bcs s14
t14 tay
 lda toneH,y
 adc zt
rw14 sta screen+$400+560,x
 lda toneL,y
 sta zt
 dex
 bpl v14
 bmi u14
s14 lda #255
 clc
 bcc t14
u14
 clc
 ldx #39
 ldy FR+639
 lda toneL,y
 sta zt
v15 lda FR+600,x
 adc FL+600,x
 bcs s15
 adc FD+600,x
 bcs s15
 adc FU+600,x
 bcs s15
t15 tay
 lda toneH,y
 adc zt
rw15 sta screen+$400+600,x
 lda toneL,y
 sta zt
 dex
 bpl v15
 bmi u15
s15 lda #255
 clc
 bcc t15
u15
 clc
 ldx #39
 ldy FR+679
 lda toneL,y
 sta zt
v16 lda FR+640,x
 adc FL+640,x
 bcs s16
 adc FD+640,x
 bcs s16
 adc FU+640,x
 bcs s16
t16 tay
 lda toneH,y
 adc zt
rw16 sta screen+$400+640,x
 lda toneL,y
 sta zt
 dex
 bpl v16
 bmi u16
s16 lda #255
 clc
 bcc t16
u16
 clc
 ldx #39
 ldy FR+719
 lda toneL,y
 sta zt
v17 lda FR+680,x
 adc FL+680,x
 bcs s17
 adc FD+680,x
 bcs s17
 adc FU+680,x
 bcs s17
t17 tay
 lda toneH,y
 adc zt
rw17 sta screen+$400+680,x
 lda toneL,y
 sta zt
 dex
 bpl v17
 bmi u17
s17 lda #255
 clc
 bcc t17
u17
 clc
 ldx #39
 ldy FR+759
 lda toneL,y
 sta zt
v18 lda FR+720,x
 adc FL+720,x
 bcs s18
 adc FD+720,x
 bcs s18
 adc FU+720,x
 bcs s18
t18 tay
 lda toneH,y
 adc zt
rw18 sta screen+$400+720,x
 lda toneL,y
 sta zt
 dex
 bpl v18
 bmi u18
s18 lda #255
 clc
 bcc t18
u18
 clc
 ldx #39
 ldy FR+799
 lda toneL,y
 sta zt
v19 lda FR+760,x
 adc FL+760,x
 bcs s19
 adc FD+760,x
 bcs s19
 adc FU+760,x
 bcs s19
t19 tay
 lda toneH,y
 adc zt
rw19 sta screen+$400+760,x
 lda toneL,y
 sta zt
 dex
 bpl v19
 bmi u19
s19 lda #255
 clc
 bcc t19
u19
 clc
 ldx #39
 ldy FR+839
 lda toneL,y
 sta zt
v20 lda FR+800,x
 adc FL+800,x
 bcs s20
 adc FD+800,x
 bcs s20
 adc FU+800,x
 bcs s20
t20 tay
 lda toneH,y
 adc zt
rw20 sta screen+$400+800,x
 lda toneL,y
 sta zt
 dex
 bpl v20
 bmi u20
s20 lda #255
 clc
 bcc t20
u20
 clc
 ldx #39
 ldy FR+879
 lda toneL,y
 sta zt
v21 lda FR+840,x
 adc FL+840,x
 bcs s21
 adc FD+840,x
 bcs s21
 adc FU+840,x
 bcs s21
t21 tay
 lda toneH,y
 adc zt
rw21 sta screen+$400+840,x
 lda toneL,y
 sta zt
 dex
 bpl v21
 bmi u21
s21 lda #255
 clc
 bcc t21
u21
 clc
 ldx #39
 ldy FR+919
 lda toneL,y
 sta zt
v22 lda FR+880,x
 adc FL+880,x
 bcs s22
 adc FD+880,x
 bcs s22
 adc FU+880,x
 bcs s22
t22 tay
 lda toneH,y
 adc zt
rw22 sta screen+$400+880,x
 lda toneL,y
 sta zt
 dex
 bpl v22
 bmi u22
s22 lda #255
 clc
 bcc t22
u22
 clc
 ldx #39
 ldy FR+959
 lda toneL,y
 sta zt
v23 lda FR+920,x
 adc FL+920,x
 bcs s23
 adc FD+920,x
 bcs s23
 adc FU+920,x
 bcs s23
t23 tay
 lda toneH,y
 adc zt
rw23 sta screen+$400+920,x
 lda toneL,y
 sta zt
 dex
 bpl v23
 bmi u23
s23 lda #255
 clc
 bcc t23
u23
 clc
 ldx #39
 ldy FR+999
 lda toneL,y
 sta zt
v24 lda FR+960,x
 adc FL+960,x
 bcs s24
 adc FD+960,x
 bcs s24
 adc FU+960,x
 bcs s24
t24 tay
 lda toneH,y
 adc zt
rw24 sta screen+$400+960,x
 lda toneL,y
 sta zt
 dex
 bpl v24
 bmi u24
s24 lda #255
 clc
 bcc t24
u24
 rts
rwL .byte <(rw0+2),<(rw1+2),<(rw2+2),<(rw3+2),<(rw4+2),<(rw5+2),<(rw6+2),<(rw7+2),<(rw8+2),<(rw9+2),<(rw10+2),<(rw11+2),<(rw12+2),<(rw13+2),<(rw14+2),<(rw15+2),<(rw16+2),<(rw17+2),<(rw18+2),<(rw19+2),<(rw20+2),<(rw21+2),<(rw22+2),<(rw23+2),<(rw24+2)
rwH .byte >(rw0+2),>(rw1+2),>(rw2+2),>(rw3+2),>(rw4+2),>(rw5+2),>(rw6+2),>(rw7+2),>(rw8+2),>(rw9+2),>(rw10+2),>(rw11+2),>(rw12+2),>(rw13+2),>(rw14+2),>(rw15+2),>(rw16+2),>(rw17+2),>(rw18+2),>(rw19+2),>(rw20+2),>(rw21+2),>(rw22+2),>(rw23+2),>(rw24+2)
.align 256
toneL .byte 0,0,0,0,0,1,1,1,1,1,2,2,2,2,2,2,2,2,3,3,3,3,3,3,3,3,3,3,4,4,4,4,4,4,4,4,4,4,4,4,4,5,5,5,5,5,5,5,5,5,5,5,5,5,5,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,13,13,13,13,13,13,13,13,13,13,13,13,13,13,13,13,13,13,13,13,13,13,13,13,13,14,14,14,14,14,14,14,14,14,14,14,14,14,14,14,14,14,14,14,14,14,14,14,14,14,14,14,14,14,14,14,14,14
toneH .byte 0,0,0,0,0,15,15,15,15,15,30,30,30,30,30,30,30,30,45,45,45,45,45,45,45,45,45,45,60,60,60,60,60,60,60,60,60,60,60,60,60,75,75,75,75,75,75,75,75,75,75,75,75,75,75,90,90,90,90,90,90,90,90,90,90,90,90,90,90,90,90,105,105,105,105,105,105,105,105,105,105,105,105,105,105,105,105,105,105,120,120,120,120,120,120,120,120,120,120,120,120,120,120,120,120,120,120,120,135,135,135,135,135,135,135,135,135,135,135,135,135,135,135,135,135,135,135,135,150,150,150,150,150,150,150,150,150,150,150,150,150,150,150,150,150,150,150,150,150,150,165,165,165,165,165,165,165,165,165,165,165,165,165,165,165,165,165,165,165,165,165,165,165,180,180,180,180,180,180,180,180,180,180,180,180,180,180,180,180,180,180,180,180,180,180,180,180,180,195,195,195,195,195,195,195,195,195,195,195,195,195,195,195,195,195,195,195,195,195,195,195,195,195,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210
bounce .byte 0,1,2,2,2,2,3,3,3,3,3,4,4,4,4,4,4,4,5,5,5,5,5,5,5,5,6,6,6,6,6,6,6,6,6,6,6,7,7,7,7,7,7,7,7,7,7,7,7,8,8,8,8,8,8,8,8,8,8,8,8,8,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,13,13,13,13,13,13,13,13,13,13,13,13,13,13,13,13,13,13,13,13,13,13,14,14,14,14,14,14,14,14,14,14,14,14,14,14,14,14,14,14,14,14,14,14,14,14,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,16,16,16,16,16,16,16,16,16,16,16,16,16,16,16,16,16,16,16,16,16,16,16,16,16,16,16,16,17,17,17,17,17,17,17,17,17,17,17,17,17,17,17,17,17,17,17,17,17,17
prod0 .byte 0,0,0,1,2,3,5,6,8,11,13,16,19,22,26,30,34,38,43,48,53,58,64,70,76,82,89,96,103,111,119,127
prod1 .byte 0,0,0,0,1,1,2,3,3,4,5,6,8,9,10,12,14,15,17,19,22,24,26,28,31,34,36,39,42,45,49,52
prod2 .byte 0,0,0,1,1,2,3,4,5,6,8,9,11,13,15,17,20,22,25,28,31,34,38,41,45,49,53,57,61,65,70,75
prod3 .byte 0,0,0,0,0,0,1,1,1,2,2,3,3,4,5,5,6,7,8,8,9,10,11,12,14,15,16,17,19,20,21,23
prod4 .byte 0,0,0,0,0,1,1,1,2,2,3,4,4,5,6,7,8,9,10,11,12,13,14,16,17,19,20,22,24,25,27,29
prod5 .byte 0,0,0,0,0,1,1,2,2,3,4,4,5,6,7,8,9,10,12,13,15,16,18,19,21,23,25,27,29,31,33,35
prod6 .byte 0,0,0,0,1,1,1,2,2,3,4,5,6,7,8,9,10,12,13,15,16,18,20,22,24,26,28,30,32,35,37,39
prod7 .byte 0,0,0,0,0,0,0,0,1,1,1,1,1,2,2,2,3,3,3,4,4,5,5,6,6,7,7,8,9,9,10,11
prod8 .byte 0,0,0,0,0,0,0,0,1,1,1,1,2,2,2,3,3,4,4,4,5,5,6,7,7,8,8,9,10,11,11,12
prod9 .byte 0,0,0,0,0,0,0,1,1,1,1,2,2,2,3,3,4,4,4,5,6,6,7,7,8,9,10,10,11,12,13,14
prod10 .byte 0,0,0,0,0,0,0,1,1,1,1,2,2,3,3,3,4,4,5,6,6,7,8,8,9,10,11,11,12,13,14,15
prod11 .byte 0,0,0,0,0,0,0,1,1,1,2,2,2,3,3,4,4,5,6,6,7,8,8,9,10,11,12,13,14,15,16,17
prod12 .byte 0,0,0,0,0,0,1,1,1,1,2,2,3,3,4,4,5,5,6,7,8,8,9,10,11,12,13,14,15,16,17,18
prod13 .byte 0,0,0,0,0,0,1,1,1,1,2,2,3,3,4,4,5,6,6,7,8,9,10,11,12,13,14,15,16,17,18,19
prod14 .byte 0,0,0,0,0,0,1,1,1,2,2,2,3,3,4,5,5,6,7,7,8,9,10,11,12,13,14,15,16,17,19,20
updtabs
 ldy #63
ut1 ldx radidx,y
 lda prod0,x
 sta tab0,y
 lda prod1,x
 sta tab1,y
 lda prod2,x
 sta tab2,y
 lda prod3,x
 sta tab3,y
 lda prod4,x
 sta tab4,y
 lda prod5,x
 sta tab5,y
 lda prod6,x
 sta tab6,y
 lda prod7,x
 sta tab7,y
 lda prod8,x
 sta tab8,y
 lda prod9,x
 sta tab9,y
 lda prod10,x
 sta tab10,y
 lda prod11,x
 sta tab11,y
 lda prod12,x
 sta tab12,y
 lda prod13,x
 sta tab13,y
 lda prod14,x
 sta tab14,y
 dey
 beq ut2
 jmp ut1
ut2 rts
room .byte 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
 .byte 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
 .byte 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
 .byte 0,0,0,0,0,0,0,3,15,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,6,24,24,24,25,25,25,21,0,0,0,0,0,0,0,0
 .byte 0,0,0,0,0,0,0,3,15,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,6,40,33,33,33,34,34,21,0,0,0,0,0,0,0,0
 .byte 0,0,0,0,0,0,0,3,15,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,6,19,0,0,0,0,0,0,0,0,0,0,0,0,0,0
 .byte 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,7,19,0,0,0,0,0,0,0,0,0,0,0,0,0,0
 .byte 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,7,19,0,0,0,0,0,0,0,0,0,0,0,0,0,0
 .byte 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,10,23,0,0,0
 .byte 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,10,23,0,0,0
 .byte 26,26,26,13,0,0,0,0,0,0,0,0,0,0,4,27,17,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,10,23,0,0,0
 .byte 35,35,35,13,0,0,0,0,0,0,0,0,0,0,4,40,17,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
 .byte 0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,36,17,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
 .byte 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,8,28,20,0,0,0,0,0,0,0,0,0,0,0,0,0
 .byte 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,8,40,20,0,0,0,0,0,0,0,0,0,0,0,0,0
 .byte 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,8,37,20,0,0,0,0,0,0,0,0,11,29,29,29,30
 .byte 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,12
 .byte 0,0,0,0,0,0,1,14,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,12
 .byte 0,0,0,0,0,0,1,14,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,9,22,0,0,0,0,0
 .byte 0,0,0,0,0,0,1,14,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,9,22,0,0,0,0,0
 .byte 0,0,0,0,0,0,2,40,31,31,31,32,16,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,9,22,0,0,0,0,0
 .byte 0,0,0,0,0,0,2,38,38,38,39,39,16,0,0,0,0,0,5,18,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
 .byte 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,5,18,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
 .byte 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,5,18,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
 .byte 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
NW = 40
smpL .byte 0,<(FR+685),<(FR+805),<(FR+126),<(FR+413),<(FR+857),<(FR+143),<(FR+263),<(FR+543),<(FR+752),<(FR+354),<(FR+634),<(FR+678),<(FR+404),<(FR+688),<(FR+129),<(FR+813),<(FR+417),<(FR+860),<(FR+226),<(FR+547),<(FR+152),<(FR+755),<(FR+357),<(FR+105),<(FR+108),<(FR+360),<(FR+375),<(FR+505),<(FR+596),<(FR+599),<(FR+768),<(FR+771),<(FR+226),<(FR+229),<(FR+480),<(FR+535),<(FR+665),<(FR+887),<(FR+890),<(FR+0)
smpH .byte 0,>(FR+685),>(FR+805),>(FR+126),>(FR+413),>(FR+857),>(FR+143),>(FR+263),>(FR+543),>(FR+752),>(FR+354),>(FR+634),>(FR+678),>(FR+404),>(FR+688),>(FR+129),>(FR+813),>(FR+417),>(FR+860),>(FR+226),>(FR+547),>(FR+152),>(FR+755),>(FR+357),>(FR+105),>(FR+108),>(FR+360),>(FR+375),>(FR+505),>(FR+596),>(FR+599),>(FR+768),>(FR+771),>(FR+226),>(FR+229),>(FR+480),>(FR+535),>(FR+665),>(FR+887),>(FR+890),>(FR+0)
faceR .byte 0,6,6,7,14,18,24,24,24,33,35,35,39,3,7,8,12,16,19,25,26,31,34,36,26,29,1,15,25,37,39,9,11,27,30,1,15,25,8,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
faceL .byte 0,33,33,32,25,21,15,15,15,6,4,4,0,36,32,31,27,23,20,14,13,8,5,3,13,10,38,24,14,2,0,30,28,12,10,38,24,14,31,28,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
faceD .byte 0,18,20,4,11,22,4,6,14,19,9,15,16,10,18,4,20,11,22,6,14,4,19,9,3,3,10,10,13,15,15,20,20,4,4,11,12,15,21,21,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
faceU .byte 0,6,4,20,13,2,20,18,10,5,15,9,8,14,6,20,4,13,2,18,10,20,5,15,21,21,14,14,11,9,9,4,4,20,20,13,12,9,3,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
NWC = 99
wcL .byte <(127),<(128),<(144),<(145),<(146),<(147),<(148),<(149),<(150),<(151),<(167),<(168),<(184),<(185),<(186),<(187),<(188),<(189),<(190),<(191),<(207),<(208),<(224),<(225),<(264),<(265),<(304),<(305),<(355),<(356),<(395),<(396),<(400),<(401),<(402),<(403),<(414),<(415),<(416),<(435),<(436),<(440),<(441),<(442),<(443),<(454),<(455),<(456),<(494),<(495),<(496),<(544),<(545),<(546),<(584),<(585),<(586),<(624),<(625),<(626),<(635),<(636),<(637),<(638),<(639),<(679),<(686),<(687),<(719),<(726),<(727),<(753),<(754),<(766),<(767),<(793),<(794),<(806),<(807),<(808),<(809),<(810),<(811),<(812),<(833),<(834),<(846),<(847),<(848),<(849),<(850),<(851),<(852),<(858),<(859),<(898),<(899),<(938),<(939)
wcH .byte >(127),>(128),>(144),>(145),>(146),>(147),>(148),>(149),>(150),>(151),>(167),>(168),>(184),>(185),>(186),>(187),>(188),>(189),>(190),>(191),>(207),>(208),>(224),>(225),>(264),>(265),>(304),>(305),>(355),>(356),>(395),>(396),>(400),>(401),>(402),>(403),>(414),>(415),>(416),>(435),>(436),>(440),>(441),>(442),>(443),>(454),>(455),>(456),>(494),>(495),>(496),>(544),>(545),>(546),>(584),>(585),>(586),>(624),>(625),>(626),>(635),>(636),>(637),>(638),>(639),>(679),>(686),>(687),>(719),>(726),>(727),>(753),>(754),>(766),>(767),>(793),>(794),>(806),>(807),>(808),>(809),>(810),>(811),>(812),>(833),>(834),>(846),>(847),>(848),>(849),>(850),>(851),>(852),>(858),>(859),>(898),>(899),>(938),>(939)
wcI .byte 3,15,6,24,24,24,25,25,25,21,3,15,6,40,33,33,33,34,34,21,3,15,6,19,7,19,7,19,10,23,10,23,26,26,26,13,4,27,17,10,23,35,35,35,13,4,40,17,4,36,17,8,28,20,8,40,20,8,37,20,11,29,29,29,30,12,1,14,12,1,14,9,22,1,14,9,22,2,40,31,31,31,32,16,9,22,2,38,38,38,39,39,16,5,18,5,18,5,18
ofs .byte 0,0,0,255,0,0,0,1,0,255,254,253,0,0,255,255,0,0,0,0,0,1,1,2,0,1,2,3,0,255,254,253,252,251,250,249,0,255,255,254,253,252,252,251,0,0,255,255,254,254,253,253,0,0,0,255,255,255,255,254,0,0,0,0,0,0,0,0,0,0,1,1,1,1,2,2,0,1,1,2,2,3,3,4,0,1,2,2,3,4,5,5,0,1,2,3,4,5,6,7,0,255,254,253,252,251,250,249,248,247,246,245,244,243,242,241,0,255,254,253,253,252,251,250,249,248,247,246,246,245,244,243,0,255,255,254,253,252,252,251,250,249,249,248,247,246,246,245,0,255,255,254,254,253,252,252,251,250,250,249,249,248,247,247,0,0,255,255,254,254,253,253,252,252,251,251,250,250,249,249,0,0,255,255,255,254,254,253,253,253,252,252,252,251,251,250,0,0,0,255,255,255,255,254,254,254,254,253,253,253,253,252,0,0,0,0,0,255,255,255,255,255,255,255,255,254,254,254,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,2,2,2,2,0,0,1,1,1,1,2,2,2,2,3,3,3,3,4,4,0,0,1,1,2,2,2,3,3,3,4,4,5,5,5,6,0,1,1,2,2,3,3,4,4,5,5,6,6,7,7,8,0,1,1,2,3,3,4,4,5,6,6,7,8,8,9,9,0,1,2,2,3,4,5,5,6,7,8,8,9,10,11,11,0,1,2,3,4,4,5,6,7,8,9,10,11,11,12,13,0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15
ofs0 = ofs+0
ofs1 = ofs+2
ofs2 = ofs+8
ofs3 = ofs+28
ofs4 = ofs+100
ofsL .byte <ofs0,<ofs1,<ofs2,<ofs3,<ofs4
ofsH .byte >ofs0,>ofs1,>ofs2,>ofs3,>ofs4
sbRL .byte <(SR+0),<(SR+500),<(SR+1250),<(SR+1875),<(SR+2325)
sbRH .byte >(SR+0),>(SR+500),>(SR+1250),>(SR+1875),>(SR+2325)
sbLL .byte <(SL+0),<(SL+500),<(SL+1250),<(SL+1875),<(SL+2325)
sbLH .byte >(SL+0),>(SL+500),>(SL+1250),>(SL+1875),>(SL+2325)
csH .byte 0,40,60,70,75
cbHL .byte 0,0,0,25,0,50,0,75,0,100,0,125,0,150,0,175,0,200,0,225,0,250,0,19,0,44,0,69,0,94,0,119,0,144,0,169,0,194,0,219,0,244,0,63,0,138,0,213,0,32,0,107,0,182,0,1,0,76,0,151,0,226,0,95,0,220,0,89,0,214,0,83,0,52,0,21,190,103
cbHH .byte 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,2,0,2,0,2,0,3,0,3,0,3,0,4,0,4,0,4,0,4,0,5,0,5,0,6,0,6,0,7,0,8,0,9,10,12
ncH .byte 40,20,10,5,3
sbDL .byte <(SD+0),<(SD+480),<(SD+1200),<(SD+1800),<(SD+2520)
sbDH .byte >(SD+0),>(SD+480),>(SD+1200),>(SD+1800),>(SD+2520)
sbUL .byte <(SU+0),<(SU+480),<(SU+1200),<(SU+1800),<(SU+2520)
sbUH .byte >(SU+0),>(SU+480),>(SU+1200),>(SU+1800),>(SU+2520)
csV .byte 0,25,38,45,49
cbVL .byte 0,0,0,40,0,80,0,120,0,160,0,200,0,240,0,24,0,64,0,104,0,144,0,184,0,0,224,0,88,0,208,0,72,0,192,0,56,0,0,176,0,120,0,64,0,0,8,0,112,216,128
cbVH .byte 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,1,0,1,0,1,0,0,1,0,2,0,2,0,3,0,3,0,4,0,0,4,0,5,0,6,0,0,7,0,8,9,12
ncV .byte 25,13,7,4,2
rowL .byte <(0),<(40),<(80),<(120),<(160),<(200),<(240),<(280),<(320),<(360),<(400),<(440),<(480),<(520),<(560),<(600),<(640),<(680),<(720),<(760),<(800),<(840),<(880),<(920),<(960)
rowH .byte >(0),>(40),>(80),>(120),>(160),>(200),>(240),>(280),>(320),>(360),>(400),>(440),>(480),>(520),>(560),>(600),>(640),>(680),>(720),>(760),>(800),>(840),>(880),>(920),>(960)
mapHL .byte <(mapbuf+16+0),<(mapbuf+16+64),<(mapbuf+16+128),<(mapbuf+16+192),<(mapbuf+16+256),<(mapbuf+16+320),<(mapbuf+16+384),<(mapbuf+16+448),<(mapbuf+16+512),<(mapbuf+16+576),<(mapbuf+16+640),<(mapbuf+16+704),<(mapbuf+16+768),<(mapbuf+16+832),<(mapbuf+16+896),<(mapbuf+16+960),<(mapbuf+16+1024),<(mapbuf+16+1088),<(mapbuf+16+1152),<(mapbuf+16+1216),<(mapbuf+16+1280),<(mapbuf+16+1344),<(mapbuf+16+1408),<(mapbuf+16+1472),<(mapbuf+16+1536),<(mapbuf+16+1600),<(mapbuf+16+1664),<(mapbuf+16+1728),<(mapbuf+16+1792),<(mapbuf+16+1856),<(mapbuf+16+1920),<(mapbuf+16+1984),<(mapbuf+16+2048),<(mapbuf+16+2112),<(mapbuf+16+2176),<(mapbuf+16+2240),<(mapbuf+16+2304),<(mapbuf+16+2368),<(mapbuf+16+2432),<(mapbuf+16+2496),<(mapbuf+16+2560),<(mapbuf+16+2624),<(mapbuf+16+2688),<(mapbuf+16+2752),<(mapbuf+16+2816),<(mapbuf+16+2880),<(mapbuf+16+2944),<(mapbuf+16+3008)
mapHH .byte >(mapbuf+16+0),>(mapbuf+16+64),>(mapbuf+16+128),>(mapbuf+16+192),>(mapbuf+16+256),>(mapbuf+16+320),>(mapbuf+16+384),>(mapbuf+16+448),>(mapbuf+16+512),>(mapbuf+16+576),>(mapbuf+16+640),>(mapbuf+16+704),>(mapbuf+16+768),>(mapbuf+16+832),>(mapbuf+16+896),>(mapbuf+16+960),>(mapbuf+16+1024),>(mapbuf+16+1088),>(mapbuf+16+1152),>(mapbuf+16+1216),>(mapbuf+16+1280),>(mapbuf+16+1344),>(mapbuf+16+1408),>(mapbuf+16+1472),>(mapbuf+16+1536),>(mapbuf+16+1600),>(mapbuf+16+1664),>(mapbuf+16+1728),>(mapbuf+16+1792),>(mapbuf+16+1856),>(mapbuf+16+1920),>(mapbuf+16+1984),>(mapbuf+16+2048),>(mapbuf+16+2112),>(mapbuf+16+2176),>(mapbuf+16+2240),>(mapbuf+16+2304),>(mapbuf+16+2368),>(mapbuf+16+2432),>(mapbuf+16+2496),>(mapbuf+16+2560),>(mapbuf+16+2624),>(mapbuf+16+2688),>(mapbuf+16+2752),>(mapbuf+16+2816),>(mapbuf+16+2880),>(mapbuf+16+2944),>(mapbuf+16+3008)
mapVL .byte <(mapbuf+16+0),<(mapbuf+16+72),<(mapbuf+16+144),<(mapbuf+16+216),<(mapbuf+16+288),<(mapbuf+16+360),<(mapbuf+16+432),<(mapbuf+16+504),<(mapbuf+16+576),<(mapbuf+16+648),<(mapbuf+16+720),<(mapbuf+16+792),<(mapbuf+16+864),<(mapbuf+16+936),<(mapbuf+16+1008),<(mapbuf+16+1080),<(mapbuf+16+1152),<(mapbuf+16+1224),<(mapbuf+16+1296),<(mapbuf+16+1368),<(mapbuf+16+1440),<(mapbuf+16+1512),<(mapbuf+16+1584),<(mapbuf+16+1656),<(mapbuf+16+1728),<(mapbuf+16+1800),<(mapbuf+16+1872),<(mapbuf+16+1944),<(mapbuf+16+2016),<(mapbuf+16+2088),<(mapbuf+16+2160),<(mapbuf+16+2232)
mapVH .byte >(mapbuf+16+0),>(mapbuf+16+72),>(mapbuf+16+144),>(mapbuf+16+216),>(mapbuf+16+288),>(mapbuf+16+360),>(mapbuf+16+432),>(mapbuf+16+504),>(mapbuf+16+576),>(mapbuf+16+648),>(mapbuf+16+720),>(mapbuf+16+792),>(mapbuf+16+864),>(mapbuf+16+936),>(mapbuf+16+1008),>(mapbuf+16+1080),>(mapbuf+16+1152),>(mapbuf+16+1224),>(mapbuf+16+1296),>(mapbuf+16+1368),>(mapbuf+16+1440),>(mapbuf+16+1512),>(mapbuf+16+1584),>(mapbuf+16+1656),>(mapbuf+16+1728),>(mapbuf+16+1800),>(mapbuf+16+1872),>(mapbuf+16+1944),>(mapbuf+16+2016),>(mapbuf+16+2088),>(mapbuf+16+2160),>(mapbuf+16+2232)
