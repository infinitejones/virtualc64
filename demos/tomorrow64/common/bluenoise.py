"""Void-and-cluster threshold tile (Ulichney, 1993), toroidal, any w x h with pixel aspect."""
import numpy as np
def void_and_cluster(w, h, aspect=1.0, sigma=1.5, seed=1):
    n = w * h
    yy, xx = np.mgrid[0:h, 0:w]
    dx = np.minimum(xx, w - xx) * aspect
    dy = np.minimum(yy, h - yy)
    k = np.exp(-(dx * dx + dy * dy) / (2 * sigma * sigma))
    def energy(b):
        e = np.zeros((h, w))
        for y, x in zip(*np.nonzero(b)):
            e += np.roll(np.roll(k, y, 0), x, 1)
        return e
    rng = np.random.RandomState(seed)
    b = np.zeros(n, bool); b[rng.permutation(n)[:max(1, n // 10)]] = True
    b = b.reshape(h, w)
    while True:                                   # relax the initial pattern
        e = energy(b); c = np.unravel_index(np.argmax(np.where(b, e, -1)), (h, w)); b[c] = False
        e = energy(b); v = np.unravel_index(np.argmin(np.where(b, 1e9, e)), (h, w)); b[v] = True
        if v == c: break
    rank = np.zeros((h, w), int); ones = b.sum(); bb = b.copy()
    for r in range(ones - 1, -1, -1):
        e = energy(bb); c = np.unravel_index(np.argmax(np.where(bb, e, -1)), (h, w)); bb[c] = False; rank[c] = r
    bb = b.copy()
    for r in range(ones, n):
        e = energy(bb); v = np.unravel_index(np.argmin(np.where(bb, 1e9, e)), (h, w)); bb[v] = True; rank[v] = r
    return (rank + 0.5) / n
