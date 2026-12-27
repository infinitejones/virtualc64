#!/usr/bin/env python3
"""How well does a trained rule grow and heal? evalrule.py rule.npz ..."""
import numpy as np, sys
def load(f):
    Z = np.load(f); return Z['T'].astype(int), Z['b'], Z['E'].astype(int)
def step(s, T, b):
    n, H, W = s.shape; p = np.pad(s, ((0, 0), (1, 1), (1, 1))); r = np.zeros((n, H, W, 8)) + b; live = 0
    for k, (dy, dx) in enumerate([(dy, dx) for dy in (-1, 0, 1) for dx in (-1, 0, 1)]):
        q = p[:, 1+dy:1+dy+H, 1+dx:1+dx+W]; r += T[k][q]; live = live | q
    return (((r > 1e-6) << np.arange(8)).sum(-1))*(live > 0)
def cuts(E, n, seed=0):
    R = np.random.default_rng(seed); H, W = E.shape; yy, xx = np.mgrid[:H, :W]; out = np.stack([E]*n)
    for i in range(n):
        y, x = R.integers(2, H-2), R.integers(2, W-2)
        out[i][(abs(yy-y) <= 3) & (abs(xx-x) <= 3)] = 0
    return out
if __name__ == "__main__":
    for f in sys.argv[1:]:
        T, b, E = load(f); H, W = E.shape; s = np.zeros((1, H, W), int); s[0, 10:13, 13:16] = E[10:13, 13:16]; w = lambda s: ((s & 3) != (E & 3)).sum((1, 2)); g = []
        for t in range(120): s = step(s, T, b); g.append(int(w(s)[0]))
        c = cuts(s[0], 100)
        for t in range(80): c = step(c, T, b)
        h = np.sort(w(c)); print(f, 'grow@', g[15::15], '| wrong px after 100 random cuts: median', int(np.median(h)), '90%', h[90], 'max', h[-1])
