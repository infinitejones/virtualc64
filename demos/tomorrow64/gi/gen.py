#!/usr/bin/env python3
"""Generates gi.asm: Holographic Radiance Cascades (Freeman, Sannikov, Margel 2025) for a stock C64.
Everything about *light* is computed on the C64. This script only unrolls loops and builds
constant tables (cone weights, dither characters, tone curve) and the room layout."""
import sys, os
from math import atan, pi, floor
import numpy as np
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'common'))
from bluenoise import void_and_cluster
W, H, N = 40, 25, 4
LV = 15                                            # floor brightness levels
NID = 64
# ---------------------------------------------------------------- room
ROOM = """
........................................
........................................
........................................
.......##...............########........
.......##...............########........
.......##...............##..............
........................##..............
........................##..............
...................................##...
...................................##...
####..........###..................##...
####..........###.......................
..............###.......................
........................###.............
........................###.............
........................###........#####
.......................................#
......##...............................#
......##.........................##.....
......##.........................##.....
......#######....................##.....
......#######.....##....................
..................##....................
..................##....................
........................................
""".strip().split("\n")
wall = np.array([[c == '#' for c in r] for r in ROOM]); assert wall.shape == (H, W)
ids = np.zeros((H, W), int); sample = []            # id -> sample cell (y,x)
def assign():
    """Give each run of (up to 3) exposed wall cells on one face its own emitter id."""
    nid = 0
    for (dy, dx) in ((0, -1), (0, 1), (-1, 0), (1, 0)):
        for a in range(H if dx else W):
            pass
        cells = [(y, x) for y in range(H) for x in range(W)] if dy else [(y, x) for x in range(W) for y in range(H)]
        run = 0; last = None
        for (y, x) in cells:
            yy, xx = y + dy, x + dx
            ok = wall[y, x] and ids[y, x] == 0 and 0 <= yy < H and 0 <= xx < W and not wall[yy, xx]
            if not ok: last = None; continue
            step = (y, x - 1) if dy else (y - 1, x)
            if last != step or run == 3:
                nid += 1; sample.append((yy, xx)); run = 0
            run += 1; ids[y, x] = nid; last = (y, x)
    ids[wall & (ids == 0)] = nid + 1; sample.append((0, 0))
    return nid + 1
NW = assign(); assert NW <= 61, NW
LIGHT = (62, 63)
# ---------------------------------------------------------------- cones
def ang(n, j):
    L = 1 << n
    return (atan((2*j+2-L)/L) - atan((2*j-L)/L)) / (pi/2)
classes = {}
def cls(n, j):
    j = min(j, (1 << n) - 1 - j)
    return classes.setdefault((n, j), len(classes))
for n in range(1, N+1):
    for j in range(1 << (n-1)): cls(n, j)
NC = len(classes)
def off(n, k, j):
    L = 1 << n
    return floor(j*(2*k-L)/L + 0.5)
o = []; A = o.append
# orientations: X = length along the quadrant direction, M = transverse size
class Ori: pass
ori = {}
for nm, X, M in (('H', W, H), ('V', H, W)):
    q = Ori(); q.nm, q.X, q.M = nm, X, M; q.nc = [(X + (1 << n) - 1) >> n for n in range(N+1)]
    q.idx = {}; q.order = []; i = 0; q.start = []
    for n in range(N+1):
        q.start.append(i)
        for c in range(q.nc[n]):
            if n < N and not c & 1: continue
            for k in range((1 << n) + 1 if n else 1):
                q.idx[(n, c, k)] = i; q.order.append((n, c, k)); i += 1
    q.count = i; q.stride = M + 16
    q.rsize = max(q.nc[n] << n for n in range(N+1)) * q.stride + 16
    ori[nm] = q
QU = (('R', 'H'), ('L', 'H'), ('D', 'V'), ('U', 'V'))
def S(qn, q, n, c, k):
    if n == 0: k = 0
    return f"S{qn}+{q.idx[(n,c,k)]*q.M}"
def R(q, n, c, i):
    return f"{q.nm}{'AB'[n & 1]}+{16 + (c*(1<<n)+i)*q.stride}"
lab = 0
def half(first, s, tab, far):
    """one half-cone: either the ray hit something (emitter table) or continue in the coarser cascade"""
    global lab; lab += 1
    op = 'lda' if first else 'adc'
    A(f" ldy {s},x"); 
    if far:
        A(f" beq c{lab}"); A(f" {op} {tab},y"); A(f" bcc d{lab}"); A(f"c{lab} {op} {far},x"); A(f"d{lab}")
    else:                                         # outside the room: tab[0] is 0
        A(f" {op} {tab},y")
def merge(qn, q):
    A(f"merge{qn}")
    for n in range(N, -1, -1):
        L = 1 << n
        A(f" clc\n ldx #{q.M-1}\nl{qn}{n}")
        for c in range(q.nc[n]-1, -1, -1):
            for i in range(L):
                if n == N:
                    t = f"tab{cls(n,i)}"
                    f = [R(q, n, c+1, i) + f"+({2*(i+z)-L})" if c+1 < q.nc[n] else None for z in (0, 1)]
                    half(True, S(qn, q, n, c, i), t, f[0]); half(False, S(qn, q, n, c, i+1), t, f[1])
                    A(" lsr\n clc")
                elif c & 1:
                    cc = (c+1) >> 1
                    f = [R(q, n+1, cc, 2*i+z) + f"+({2*(i+z)-L})" if cc < q.nc[n+1] else None for z in (0, 1)]
                    for z in (0, 1): half(z == 0, S(qn, q, n, c, i+z), f"tab{cls(n+1,2*i+z)}", f[z])
                else:
                    A(f" lda {R(q,n+1,c>>1,2*i)},x"); A(f" adc {R(q,n+1,c>>1,2*i+1)},x")
                A(f" sta {R(q,n,c,i)},x")
        A(f" dex\n bmi x{qn}{n}\n jmp l{qn}{n}\nx{qn}{n}")
    # resolve level 0 into screen layout, averaging neighbouring probes
    if q.nm == 'V':
        A(f" ldx #{W-1}\nr{qn}")
        for a in range(H):
            y = a if qn == 'D' else H-1-a
            A(f" lda {R(q,0,a,0)},x")
            if a+1 < H: A(f" adc {R(q,0,a+1,0)},x\n ror")
            else: A(" lsr")
            A(f" sta F{qn}+{y*W},x\n clc" )
        A(f" dex\n bmi e{qn}\n jmp r{qn}\ne{qn} rts")
    else:
        A(f" ldx #{W-1}\nr{qn}")
        A((" stx zt\n lda #39\n sec\n sbc zt\n tay\n" if qn == 'L' else " txa\n tay\n") +
          " lda hcolL,y\n sta zp1\n lda hcolH,y\n sta zp1+1\n lda hcolL+1,y\n sta zp2\n lda hcolH+1,y\n sta zp2+1\n ldy #0\n clc")
        for y in range(H):
            A(f" lda (zp1),y\n adc (zp2),y\n ror\n sta F{qn}+{y*W},x\n clc" + ("\n iny" if y < H-1 else ""))
        A(f" dex\n bmi e{qn}\n jmp r{qn}\ne{qn} rts")
for qn, on in QU: merge(qn, ori[on])
hq = ori['H']
A("hcolL .byte " + ",".join(f"<({R(hq,0,c,0)})" for c in range(W)) + ",<zeros")
A("hcolH .byte " + ",".join(f">({R(hq,0,c,0)})" for c in range(W)) + ",>zeros")
# ---- resolve: sum quadrants, tone map, choose a gradient character
A("resolve\n ldx #39\n lda #0\n sta zt\n")
for y in range(H):
    b = y*W
    A(f" clc\n ldx #39\n ldy FR+{b+39}\n lda toneL,y\n sta zt")
    A(f"v{y} lda FR+{b},x\n adc FL+{b},x\n bcs s{y}\n adc FD+{b},x\n bcs s{y}\n adc FU+{b},x\n bcs s{y}")
    A(f"t{y} tay\n lda toneH,y\n adc zt\nrw{y} sta screen+$400+{b},x\n lda toneL,y\n sta zt\n dex\n bpl v{y}\n bmi u{y}")
    A(f"s{y} lda #255\n clc\n bcc t{y}\nu{y}")
A(" rts")
A("rwL .byte " + ",".join(f"<(rw{y}+2)" for y in range(H))); A("rwH .byte " + ",".join(f">(rw{y}+2)" for y in range(H)))
# ---- tables
A(".align 256")
tone = [min(LV-1, int(1.05*(LV-1)*(max(0, f-3)/252)**0.62 + 0.5)) for f in range(256)]
A("toneL .byte " + ",".join(map(str, tone))); A("toneH .byte " + ",".join(str(t*LV) for t in tone))
def bt(f): return min(30, int(31*(0.62*f/510)**0.5 + 0.5))      # rad index r means (r/31)^2
A("bounce .byte " + ",".join(str(bt(f)) for f in range(256)))
for (n, j), c in classes.items():
    A(f"prod{c} .byte " + ",".join(str(int(254*ang(n, j)*(r/31)**2 + 0.35)) for r in range(32)))
A("updtabs\n ldy #63\nut1 ldx radidx,y")
for c in range(NC): A(f" lda prod{c},x\n sta tab{c},y")
A(" dey\n beq ut2\n jmp ut1\nut2 rts")
A("room .byte " + "\n .byte ".join(",".join(map(str, r)) for r in ids))
A(f"NW = {NW}")
A("smpL .byte 0," + ",".join(f"<(FR+{y*W+x})" for y, x in sample)); A("smpH .byte 0," + ",".join(f">(FR+{y*W+x})" for y, x in sample))
# how far along each quadrant's axis every wall face lies (mean of its run): decides lamp-or-wall-first
def along(f):
    r = [0]*64
    for i in range(1, NW):
        ys_, xs_ = np.nonzero(ids == i); r[i] = int(round(float(np.mean(f(ys_, xs_)))))
    return ",".join(map(str, r))
A("faceR .byte " + along(lambda y, x: x)); A("faceL .byte " + along(lambda y, x: W-1-x))
A("faceD .byte " + along(lambda y, x: y)); A("faceU .byte " + along(lambda y, x: H-1-y))
wc = [(y, x) for y in range(H) for x in range(W) if wall[y, x]]
A(f"NWC = {len(wc)}"); assert len(wc) < 256
A("wcL .byte " + ",".join(f"<({y*W+x})" for y, x in wc)); A("wcH .byte " + ",".join(f">({y*W+x})" for y, x in wc))
A("wcI .byte " + ",".join(str(ids[y, x]) for y, x in wc))
# ray offset tables: for level n, direction k, step j
ot = []; ost = {}
for n in range(N+1):
    for k in range((1 << n) + 1):
        ost[(n, k)] = len(ot); ot += [off(n, k, j) & 255 for j in range(1 << n)]
A("ofs .byte " + ",".join(map(str, ot)))
for n in range(N+1): A(f"ofs{n} = ofs+{ost[(n,0)]}")
A("ofsL .byte " + ",".join(f"<ofs{n}" for n in range(N+1))); A("ofsH .byte " + ",".join(f">ofs{n}" for n in range(N+1)))
for nm, q in ori.items():
    for qn, on in QU:
        if on != nm: continue
        A(f"sb{qn}L .byte " + ",".join(f"<(S{qn}+{q.start[n]*q.M})" for n in range(N+1)))
        A(f"sb{qn}H .byte " + ",".join(f">(S{qn}+{q.start[n]*q.M})" for n in range(N+1)))
    cb = []; cs0 = []
    for n in range(N+1):
        cs0.append(len(cb))
        for c in range(q.nc[n]): cb.append(q.idx.get((n, c, 0), 0) * q.M)
    A(f"cs{nm} .byte " + ",".join(map(str, cs0)))
    A(f"cb{nm}L .byte " + ",".join(str(v & 255) for v in cb)); A(f"cb{nm}H .byte " + ",".join(str(v >> 8) for v in cb))
    A(f"nc{nm} .byte " + ",".join(map(str, q.nc)))
A("rowL .byte " + ",".join(f"<({y*W})" for y in range(H))); A("rowH .byte " + ",".join(f">({y*W})" for y in range(H)))
for nm, st, cnt in (('H', 64, 48), ('V', 72, 32)):
    A(f"map{nm}L .byte " + ",".join(f"<(mapbuf+16+{a*st})" for a in range(cnt))); A(f"map{nm}H .byte " + ",".join(f">(mapbuf+16+{a*st})" for a in range(cnt)))
code = "\n".join(o)
# ---------------------------------------------------------------- characters
bn = void_and_cluster(4, 8, aspect=2.0, sigma=1.4)
lum = [0.0, 0.33, 0.56, 1.0]                       # perceived steps black, brown, orange, yellow
def cell(fn):
    out = []
    for y in range(8):
        b = 0
        for x in range(4):
            v = fn(x, y); i = 0
            while i < 2 and v >= lum[i+1]: i += 1
            f = (v - lum[i])/(lum[i+1]-lum[i]); p = i + (f > bn[y, x])
            b = b << 2 | min(3, p)
        out.append(b)
    return out
cs = []
for a in range(LV):
    for b in range(LV):
        cs += cell(lambda x, y: (a + (b-a)*(x+0.5)/4)/(LV-1))
WL = 30
for l in range(WL):                                 # wall blocks: bevelled, lit by their own face radiance
    v = 0.05 + 0.95*(l/(WL-1))**1.2
    cs += cell(lambda x, y: v*(1.0 if y == 0 else 0.3 if (y == 7 or x == 3) else 0.75))
cs += [0xff]*8                                       # the lamp
assert len(cs) == 2048, len(cs)
A = None
open('charset.bin', 'wb').write(bytes(cs))
eq = [f"WALLCH = {LV*LV}", f"LAMPCH = {LV*LV+WL}", f"NLEV = {N}"]
for nm, q in ori.items(): eq += [f"RS{nm} = {q.rsize}", f"SS{nm} = {q.count*q.M}"]
open('gen.inc', 'w').write("\n".join(eq) + "\n" + code + "\n")
from math import sin
P = lambda f: ",".join(str(max(0, int(f(x)))) for x in range(256))
s_ = lambda x: sin(x*pi/128)
open('paths.inc', 'w').write("sinx .byte %s\nsiny .byte %s\nsinx2 .byte %s\nsiny2 .byte %s\n" % (
    P(lambda x: 19.5+17*s_(x)), P(lambda x: 11.8+9*s_(x)), P(lambda x: 19.5+14*s_(x)), P(lambda x: 11.8+10.5*s_(x))))
open('tabs.inc', 'w').write("\n".join(f"tab{c} .fill 64" for c in range(NC)) + "\n")
print("walls", NW, "classes", NC, {k: (q.count*q.M, q.rsize) for k, q in ori.items()})
