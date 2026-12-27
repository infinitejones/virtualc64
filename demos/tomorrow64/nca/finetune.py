#!/usr/bin/env python3
"""finetune.py seed seconds in.npz out.npz - teach a grown rule to heal: train on its own states after random cuts."""
import torch, numpy as np, sys, time
import torch.nn.functional as F
from evalrule import load, step as istep
seed, TL, inp, out = int(sys.argv[1]), float(sys.argv[2]), sys.argv[3], sys.argv[4]
torch.manual_seed(seed); torch.set_num_threads(1); R = np.random.default_rng(seed)
T0, b0, E0 = load(inp); E = torch.tensor(E0); H, W = E.shape; kk = torch.arange(9); N = 48
T = torch.tensor(T0/2., dtype=torch.float32, requires_grad=True); b = torch.tensor(b0/2., dtype=torch.float32, requires_grad=True)
Eb = ((E[..., None] >> torch.arange(8)) & 1).float(); M = torch.ones(9, 256, 1); M[:, 0] = 0
P = lambda z: F.conv2d(z[:, None], torch.ones(1, 1, 3, 3), padding=1)[:, 0]
yy, xx = np.mgrid[:H, :W]
def Tq(): t = (T*2).clamp(-13, 13); return (t+(t.round()-t).detach())/2*M
def fresh(n):
    s = np.stack([E0]*n)
    for i in range(n):
        u = R.random()
        if u < .25: s[i] = 0; s[i, 10:13, 13:16] = E0[10:13, 13:16]
        else:
            for _ in range(1+(u > .85)):
                y, x = R.integers(0, H), R.integers(0, W); r = R.integers(2, 5); s[i][(abs(yy-y) <= r) & (abs(xx-x) <= r)] = 0
    return s
opt = torch.optim.Adam([T, b], lr=.01); t0 = time.time(); it = 0; best = 1e9; S = fresh(N); age = R.integers(0, 40, N); lim = 45
while time.time()-t0 < TL:
    it += 1; fr = (time.time()-t0)/TL; opt.param_groups[0]['lr'] = .012*(1-fr)+.0005
    s = torch.tensor(S); good = ((s == E) & (s > 0)).float(); nz = (s > 0).float(); any_, ok = P(nz), P(good)
    sure = (ok >= 2) & (ok >= any_*.6); weak = (any_ > 0) & ((ok <= 1) | (ok < any_*.4)); wt = (sure | weak).float(); tg = Eb*sure[..., None]
    p = F.pad(s, (1, 1, 1, 1)); nb = torch.stack([p[:, 1+dy:1+dy+H, 1+dx:1+dx+W] for dy in (-1, 0, 1) for dx in (-1, 0, 1)], -1)
    o = Tq()[kk, nb].sum(-2)+b; L = (F.softplus(-(2*tg-1)*o*2)*wt[..., None]).sum()/N
    opt.zero_grad(); L.backward(); opt.step()
    with torch.no_grad(): T.clamp_(-6.6, 6.6)
    S = ((o.detach() > 0).long() << torch.arange(8)).sum(-1).mul((any_ > 0).long()).numpy(); age += 1
    k = np.where(age > lim)[0]
    if len(k): S[k] = fresh(len(k)); age[k] = 0
    if it % 400 == 0:
        Ti, bi = (Tq()*2).detach().round().int().numpy(), (b*2).detach().numpy(); g = np.zeros((1, H, W), int); g[0, 10:13, 13:16] = E0[10:13, 13:16]
        for _ in range(60): g = istep(g, Ti, bi)
        q = np.random.default_rng(99); c = np.stack([E0]*64)
        for i in range(64): y, x = q.integers(2, H-2), q.integers(2, W-2); c[i][(abs(yy-y) <= 3) & (abs(xx-x) <= 3)] = 0
        for _ in range(60): c = istep(c, Ti, bi)
        w = np.sort(((c & 3) != (E0 & 3)).sum((1, 2))); gw = int(((g & 3) != (E0 & 3)).sum()); sc = gw*2+w.mean()
        if sc < best: best = sc; msg = f'it {it} grown {gw} healed mean {w.mean():.1f} 90% {w[57]} max {w[-1]}'; np.savez(out, T=Ti, b=bi, E=E0)
        print(it, round(L.item(), 2), gw, round(w.mean(), 1), w[-1], flush=True)
print(out, msg)
