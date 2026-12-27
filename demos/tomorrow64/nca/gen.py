#!/usr/bin/env python3
"""Turn the trained rule into 6502 tables and unrolled code. Nothing about the picture is stored
except inside the rule: the C64 starts from a 3x3 patch of tokens."""
import numpy as np
Z = np.load('rule.npz'); T, b, E = Z['T'].astype(int), Z['b'], Z['E'].astype(int)     # T[9][256][8] in -13..13
H, W = E.shape; cy, cx = 11, 14; ST = 32                 # state array: 32 bytes per row, one cell of border
B = lambda n, v: f"{n} .byte " + "\n .byte ".join(",".join(str(int(x) & 255) for x in v[i:i+64]) for i in range(0, len(v), 64)) + "\n"
o = [];
for k in range(9):
    for q in range(8):
        o.append(B(f"t{k}{q}", T[k, :, q]+13))
open('rule.inc', 'w').write("".join(o))
# sum of 9 biased entries > threshold  <=>  sum(T) + b > 0
thr = [int(np.floor(9*13-b[q]+1e-6))+1 for q in range(8)]; assert all(0 < t < 256 for t in thr), thr
offs = [(dy*ST+dx) for dy in (-1, 0, 1) for dx in (-1, 0, 1)]
c = ["cell"]                                             # Y = column, row bases patched by the caller
for k in range(9):
    c.append(f"n{k} lda state,y")
    for q in range(8): c.append(f" sta v{k}{q}+1")
c.append(" lda #0\n sta res")
for q in range(7, -1, -1):
    c.append(f" clc\nv0{q} lda t0{q}")
    for k in range(1, 9): c.append(f"v{k}{q} adc t{k}{q}")
    c.append(f" cmp #{thr[q]}\n rol res")
c.append(" lda res\n rts")
open('cell.inc', 'w').write("\n".join(c)+"\n")
seed = [(y, x, E[y, x]) for y in range(cy-1, cy+2) for x in range(cx-1, cx+2)]
s = f"GH = {H}\nGW = {W}\n" + B("seedo", [(y-(cy-1))*ST+(x-(cx-1)) for y, x, _ in seed]) + B("seedt", [t for *_, t in seed]) + f"SEEDPOS = {(cy-1+1)*ST+cx-1+1}\n"
# glyphs: 16 textures chosen by hidden bits so the invisible channels can be seen as cell structure
import random; random.seed(4)
g = [0]*8
for h in range(16):
    blob = [0x3c, 0x7e, 0xff, 0xff, 0xff, 0xff, 0x7e, 0x3c]
    nx, ny = 2+(h & 3), 2+(h >> 2)
    for y in range(2):
        blob[ny+y-0] &= ~(0xc0 >> nx) & 255
    g += blob
s += B("glyphs", g)
s += B("tokcol", [[0, 14, 8, 7][t & 3] for t in range(256)]) + B("tokchr", [0 if t == 0 else 1+((t >> 2) & 15) for t in range(256)])
open('data.inc', 'w').write(s)
bits = lambda s: ((s[..., None] >> np.arange(8)) & 1)
def step(s):
    p = np.pad(s, 1); r = np.zeros((H, W, 8), int)
    for k, (dy, dx) in enumerate([(dy, dx) for dy in (-1, 0, 1) for dx in (-1, 0, 1)]): r += T[k][p[1+dy:1+dy+H, 1+dx:1+dx+W]]+13
    live = sum(p[1+dy:1+dy+H, 1+dx:1+dx+W] > 0 for dy in (-1, 0, 1) for dx in (-1, 0, 1)) > 0
    return (((r >= np.array(thr)) << np.arange(8)).sum(-1))*live
if __name__ == "__main__":
    s = np.zeros((H, W), int); s[cy-1:cy+2, cx-1:cx+2] = E[cy-1:cy+2, cx-1:cx+2]; tr = []; ref = []
    for t in range(60):
        s = step(s); ref.append(s.copy()); tr.append(int(((s & 3) != (E & 3)).sum()))
    print('wrong pixels per step', tr); np.save('/tmp/ncaref.npy', np.stack(ref))
