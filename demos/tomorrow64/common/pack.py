#!/usr/bin/env python3
"""pack.py in.prg out.prg - small LZ packer so parts load quickly from a real drive. Self-extracting, same entry point."""
import sys, subprocess, os, tempfile
from array import array
HERE = os.path.dirname(os.path.abspath(__file__))
glen = lambda n: 2*n.bit_length()-1
def pack(d):
    n = len(d); INF = 1 << 60; best = {}; last = {}; G = [0]+[glen(i) for i in range(1, n+2)]
    # longest match per useful offset, through 3-byte hash chains
    cand = [()]*n; prev = array('i', [-1])*n
    for i in range(n-2):
        k = d[i:i+3]; prev[i] = last.get(k, -1); last[k] = i
    for i in range(1, n-2):
        j, L, c, tries = prev[i], 2, [], 0
        while j >= 0 and tries < 48:
            tries += 1
            if i+L < n and d[j+L] == d[i+L]:
                m = 3; lim = min(n-i, 2000)
                while m < lim and d[j+m] == d[i+m]: m += 1
                if m > L: c.append((i-j, m)); L = m
                if m >= 300: break
            j = prev[j]
        cand[i] = c
    # shortest path backwards. A[i]: cost from i when anything may follow; B[i]: when a match must follow (after literals)
    A = [INF]*(n+1); B = [INF]*(n+1); A[n] = B[n] = 0; ca = [None]*(n+1); cb = [None]*(n+1)
    for i in range(n-1, -1, -1):
        b, w, p = INF, None, 0
        for off, m in cand[i]:
            oc = G[(off-1 >> 8)+1]+8
            for l in (range(p+1 if p else 2, m+1) if m < 64 else [m]):
                c = oc+G[l-1]+A[i+l]
                if c < b: b, w = c, (off, l)
            p = m if m < 64 else p
        B[i], cb[i] = b, w
        a, w = b+1, None
        for l in range(1, min(n-i, 160 if i else n)+1):
            c = 1+G[l]+8*l+B[i+l]
            if c < a: a, w = c, l
        A[i], ca[i] = a, w
    out = bytearray(); st = [0, 0]                       # bit reservoir position, bits used
    def bit(v):
        if st[1] == 0: st[0] = len(out); out.append(0); st[1] = 8
        st[1] -= 1; out[st[0]] |= v << st[1]
    def gam(v):                                          # interleaved: continue flag, then data bit
        k = v.bit_length()-1
        for q in range(k-1, -1, -1): bit(1); bit(v >> q & 1)
        bit(0)
    i, must = 0, False
    while i < n:
        if not must and ca[i]:
            l = ca[i]; bit(0); gam(l); out.extend(d[i:i+l]); i += l; must = True
        else:
            if not must: bit(1)
            off, l = cb[i]; gam((off-1 >> 8)+1); out.append((off-1) & 255); gam(l-1); i += l; must = False
    if not must: bit(1)
    gam(256)                                             # end mark
    return bytes(out)
def unpack(z):
    o = bytearray(); p = [0, 0, 0]
    def bit():
        if p[2] == 0: p[1] = z[p[0]]; p[0] += 1; p[2] = 8
        p[2] -= 1; return p[1] >> p[2] & 1
    def gam():
        v = 1
        while bit(): v = v*2+bit()
        return v
    while True:
        if not bit():
            l = gam(); o += z[p[0]:p[0]+l]; p[0] += l
        h = gam()
        if h == 256: return bytes(o)
        off = (h-1 << 8)+z[p[0]]+1; p[0] += 1; l = gam()+1
        for _ in range(l): o.append(o[-off])
if __name__ == "__main__":
    d = open(sys.argv[1], 'rb').read(); assert d[:2] == b"\x01\x08"; z = pack(d[2:]); assert unpack(z) == d[2:]
    assert 0xd000-len(z) > 0x801+len(d)
    with tempfile.TemporaryDirectory() as t:
        open(t+'/z', 'wb').write(z)
        subprocess.check_call(["64tass", "-q", "-a", "-B", "-I", t, "-D", f"ZLEN={len(z)}", HERE+"/unpack.asm", "-o", sys.argv[2]])
    print(os.path.basename(sys.argv[2]), len(d), '->', os.path.getsize(sys.argv[2]))
