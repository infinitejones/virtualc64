#!/usr/bin/env python3
"""Quantise the fitted splats and unroll the C64 splatter. Transform, view-dependent brightness,
splatting, dithering all happen live on the 6510; only the model (splats.npz) was trained offline."""
import sys, os, numpy as np
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'common'))
from bluenoise import void_and_cluster
Z = np.load('splats.npz'); pos, cl, sh = Z['pos'], Z['cl'], np.maximum(Z['sh'], 0)
SIG = [.60, .95, 1.40, 1.90]; WD = [3, 5, 7, 9]; HALF = .95; YO = .04; PXW = 20/HALF
SW, SH, MX, MY = 48, 48, 4, 4                       # buffer with a 4 cell margin
FULL = 150.0                                        # accumulator value for white
order = np.argsort(cl, kind='stable'); pos, cl, sh = pos[order], cl[order], sh[order]; NS = len(cl)
qp = np.clip(np.round(pos*np.array([1, 1, 1])*PXW*4*128/127), -127, 127).astype(int)   # quarter pixels
# sixteen brightness steps, zero plus geometric
AMP = np.concatenate([[0], np.geomspace(.03, max(.35, np.quantile(sh, .999)), 15)])
qa = np.argmin(np.abs(sh[..., None]-AMP), -1)       # [splat][32 azimuth bins]
LEV = []; PROF = []; KT = []
for c in range(4):
    w = WD[c]; nl = min(32, 256//w); s = SIG[c]; r = w//2
    lev = np.concatenate([[0], np.geomspace(.012, AMP[-1], nl-1)]); LEV.append(lev)
    PROF.append([[int(round(FULL*lev[l]*np.exp(-.5*((i-r-.5*sx)/s)**2))) for l in range(nl) for i in range(w)] for sx in (0, 1)])
    KT.append([[int(np.argmin(np.abs(lev-AMP[a]*np.exp(-.5*((i-r-.5*sy)/s)**2))))*w for sy in (0, 1) for a in range(16)] for i in range(w)])
def bias(v, m): return v + 4*(20+m)
def simulate(azi, eli):
    """bit-level model of the 6502 renderer; azi 0..127, eli = signed table index"""
    buf = np.zeros((SH, SW), int); ca, sa, ce, se = trig(azi, eli)
    mul = lambda a, b: ((a+b)**2//4//128)-((a-b)**2//4//128)
    b = azi >> 2; odd = azi & 2; drawn = 0; cyc = 0
    for k in range(NS):
        a = (qa[k, b]+qa[k, (b+1) & 31])//2 if odd else qa[k, b]
        if a == 0: continue
        x, y, z = qp[k]; xx = mul(x, ca)+mul(z, sa); zz = mul(z, ca)-mul(x, sa); yy = mul(y, ce)-mul(zz, se)
        c = cl[k]; w = WD[c]; r = w//2
        X = (bias(xx, MX)) >> 1; Y = (4*(20+MY) - yy - int(round(YO*PXW*4))) >> 1
        ix, iy = (X >> 1)-r, (Y >> 1)-r; drawn += 1; cyc += 330+w*(11+13*w)
        for i in range(w):
            t = KT[c][i][(Y & 1)*16+a]
            for j in range(w): buf[iy+i, ix+j] += PROF[c][X & 1][t+j]
    return buf, drawn, cyc
def trig(azi, eli):
    a = azi*2*np.pi/128; e = eli*2*np.pi/256
    f = lambda v: int(round(127*v)); return f(np.cos(a)), f(np.sin(a)), f(np.cos(e)), f(np.sin(e))
if __name__ == "__main__" and len(sys.argv) > 1 and sys.argv[1] == 'sim':
    from PIL import Image
    ims = []
    for i in range(8):
        b, d, cy = simulate(i*16, 0 if i % 2 else 8); print(i, 'drawn', d, 'cycles', cy, 'max', b.max()); ims.append(np.clip(b[4:44, 4:44]/FULL, 0, 1))
    a = np.concatenate([np.concatenate(ims[:4], 1), np.concatenate(ims[4:], 1)])
    Image.fromarray((a*255).astype(np.uint8)).resize((a.shape[1]*8, a.shape[0]*8), 0).save('/tmp/sim.png'); sys.exit()
# ---------------------------------------------------------------- emit assembler data and code
o = []; A = o.append
rowbytes = lambda w: 2+9*w
A("clear ldx #0\n txa")
A("cl1"); [A(f" sta buf+{i*128},x") for i in range(SW*SH//128)]; A(" inx\n bpl cl1\n rts")
# two bitmaps: a cell is 4x4 hires pixels = 2x4 multicolour; a 2x2 block of cells fills one character
for bank, base in (('0', 0x4000),):
    A(f"blit{bank}\n lda #0\n sta zx\nb{bank}")
    for cy in range(20):
        P, Q = (MY+cy*2)*SW+MX, (MY+cy*2+1)*SW+MX; F = f"$4000+{(cy//10)*256+(cy%10)*20}"
        A(f" ldy zx\n ldx col2,y\n lda buf+{P},x\n ora buf+{P+1},x\n ora buf+{Q},x\n ora buf+{Q+1},x\n bne f{bank}{cy}")
        A(f"fa{cy} lda {F},y\n beq z{bank}{cy}\n lda #0\nfb{cy} sta {F},y\n ldy #0\n sty zp0\n beq g{bank}{cy}")   # empty now: blank it once
        A(f"f{bank}{cy} sta {F},y")
        for d, z in ((P, 'zp0'), (Q, None)):
            A(f" ldy buf+{d+1},x\n lda lo,y\n ldy buf+{d},x\n ora hi,y\n " + (f"sta {z}" if z else "tay"))
        A(f"g{bank}{cy} ldx zx\n lda col8,x\n tax")
        for l in range(4, 8): A(f" lda dit{l},y\nW{cy}_{l} sta {base+(cy+2)*320+80+l},x")
        A(" ldy zp0")
        for l in range(4): A(f" lda dit{l},y\nW{cy}_{l} sta {base+(cy+2)*320+80+l},x")
        A(f"z{bank}{cy}")
    A(f" inc zx\n lda zx\n cmp #20\n beq e{bank}\n jmp b{bank}\ne{bank} rts")
    sites = [f"{lb}+2" for cy in range(20) for lb in [f"W{cy}_{l}" for l in range(8)]+[f"fa{cy}", f"fb{cy}", f"f0{cy}"]]
    A(f"flipbank ldx #{len(sites)-1}\n ldy #0\nfl1 lda siteL,x\n sta p1\n lda siteH,x\n sta p1+1\n lda (p1),y\n eor #$20\n sta (p1),y\n dex\n cpx #$ff\n bne fl1")
    SITES = sites
    A(" rts")
A('siteL .byte '+','.join('<('+x+')' for x in SITES)); A('siteH .byte '+','.join('>('+x+')' for x in SITES))
open('code.inc', 'w').write("\n".join(o)+"\n")
o = []; A = o.append
B = lambda n, v: A(f"{n} .byte " + "\n .byte ".join(",".join(str(int(x) & 255) for x in v[i:i+64]) for i in range(0, len(v), 64)))
A(".align 256")
for c in range(4):
    for sx in (0, 1): B(f"prof{c}{sx}", (PROF[c][sx]+[0]*256)[:256])
lv = [min(15, max(0, int(16*(v-3)/(FULL*.97)))) for v in range(256)]
lv = [0 if v < 6 else min(15, int(round(15*((v-4)/(FULL-4))**1.0))) for v in range(256)]
B("lo", lv); B("hi", [x << 4 for x in lv])
bn = void_and_cluster(4, 8, aspect=2.0, sigma=1.4)
lum = [0, .30, .64, 1.0]
def shade(l, y, x):
    v = l/15; i = 0
    while i < 2 and v >= lum[i+1]: i += 1
    return min(3, i+int((v-lum[i])/(lum[i+1]-lum[i]) > bn[y, x]))
for l in range(8):
    B(f"dit{l}", [shade(p >> 4, l, 0) << 6 | shade(p >> 4, l, 1) << 4 | shade(p & 15, l, 2) << 2 | shade(p & 15, l, 3) for p in range(256)])
n8 = lambda n: ((n-256)**2//4)//128
B("PX", qp[:, 0]+128); B("PY", qp[:, 1]+128); B("PZ", qp[:, 2]+128)
B("sin", [int(round(127*np.sin(i*2*np.pi/256)))+128 for i in range(256)])
addr = 0xe000+32*NS
for c in range(4):
    for sx in (0, 1):
        for y in (0,): A(f"ROW{c}{sx} = {hex(addr)[2:].join(['$', ''])}")
        A(f"ra{c}{sx}L .byte " + ",".join(f"<(ROW{c}{sx}+{y*rowbytes(WD[c])})" for y in range(SH+1)))
        A(f"ra{c}{sx}H .byte " + ",".join(f">(ROW{c}{sx}+{y*rowbytes(WD[c])})" for y in range(SH+1)))
        addr += SH*rowbytes(WD[c])+1
        if c == 0 and sx == 0: assert addr < 0xfff0; addr = 0x8000
        assert addr < 0xd000
B("col2", [2*i for i in range(20)]); B("col8", [8*i for i in range(20)])
A(f"NS = {NS}\nBX = {4*(20+MX)}\nBY = {4*(20+MY)-int(round(YO*PXW*4))-6}")
A("cend .byte " + ",".join(str(int((cl <= c).sum())) for c in range(4)))
for c in range(4): A(f"CEND{c} = {int((cl <= c).sum())}\nWID{c} = {WD[c]}\nRB{c} = {rowbytes(WD[c])}")
A("wtL .byte "+",".join(str((0xe000+b*NS) & 255) for b in range(32))); A("wtH .byte "+",".join(str((0xe000+b*NS) >> 8) for b in range(32)))
A("wt0 = $e000")
hi = []; A2 = []
A2.append("mv1 .logical $0200"); o2 = o; o = A2; A = o.append
B("sqF", [min(255, n8(i)) for i in range(512)])
for c in range(4):
    for i in range(WD[c]): B(f"kt{c}_{i}", KT[c][i])
A(".endlogical\nmv2")
B("wtdata", [v for b in range(32) for v in qa[:, b]])
A("mvend"); open('moved.inc', 'w').write("\n".join(o)+"\n"); o = o2
open('data.inc', 'w').write("\n".join(o)+"\n")
