#!/usr/bin/env python3
"""Tables for the shared ray-march engine and the C64 display. No image data is precomputed."""
import sys, os
from math import *
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'common'))
from bluenoise import void_and_cluster
R, K = 26, 28
sqf = [min(255, int(((i & 127)-64)**2/16+.5)) for i in range(256)]           # squared distance, folded: endless repetition
dist = [max(0, int(sqrt(16*i)-R+.5)) for i in range(256)]
sm = [int(K/4*(1-i/K)**2+.5) if i < K else 0 for i in range(96)]              # polynomial smooth minimum
LG = lambda v: 0 if v <= 0 else max(1, min(127, int(round(18*log2(v)))))
ex = [min(65535, int(round(2**(i/18)*4*.85))) if i > 1 else 0 for i in range(256)]
lumB = [int(1+13*(i/24)**1.7+.5) for i in range(25)]; lumD = [int(6*(i/24)**1.5+.5) for i in range(25)]
B = lambda n, v: f"{n} .byte " + ",".join(str(int(x) & 255) for x in v) + "\n"
s = B("sm", sm)+B("lg", [LG(i) for i in range(41)])+B("lumt", lumB+lumD)
open('small.inc', 'w').write(s)
open('big.inc', 'w').write(B("sqf", sqf)+B("dist", dist)+B("exlo", [e & 255 for e in ex])+B("exhi", [e >> 8 for e in ex]))
# the drive has 2 KB in total: overlap the zeros of `sm` with the zeros of `exhi`, use the tails for code
assert all(v == 0 for v in sm[28:]) and all(e < 256 for e in ex[:68])
open('drv1.inc', 'w').write(B("lg", [LG(i) for i in range(41)])+B("lumt", lumB+lumD))
open('drv2.inc', 'w').write(B("sm", sm[:28])+B("exhi", [e >> 8 for e in ex[:217]]))
open('drv3.inc', 'w').write(B("exlo", [e & 255 for e in ex[:217]]))
open('drv4.inc', 'w').write(B("sqf", sqf)+B("dist", dist))
HOR = 13
rows = [(r-HOR)*1.6 for r in range(50)]
c = B("rowlv", [LG(v) if v > 0 else 0 for v in rows])
c += B("skyl", [int(2.4*(r/HOR)**2+.3) for r in range(HOR+1)])
c += B("lgdir", [LG(i) for i in range(129)])
c += B("sint", [int(round(127*sin(i*2*pi/256))) for i in range(256)])
c += B("bounce", [int(32+22*abs(sin(i*pi/128))) for i in range(256)])
c += B("col40", [(c_*2-39) for c_ in range(40)])
bn = void_and_cluster(4, 8, aspect=2.0, sigma=1.4); lum = [0, .30, .62, 1.0]; LV = 15
ch = []
for a in range(LV):
    for b in range(LV):
        for y in range(8):
            v = (a if y < 4 else b)/(LV-1); i = 0; byte = 0
            while i < 2 and v >= lum[i+1]: i += 1
            f = (v-lum[i])/(lum[i+1]-lum[i])
            for x in range(4): byte = byte << 2 | min(3, i+int(f > bn[y, x]))
            ch.append(byte)
ch += [0]*(2048-len(ch)); open('charset.bin', 'wb').write(bytes(ch))
c += B("mul15", [min(255, i*15) for i in range(16)])
open('c64tab.inc', 'w').write(c)
