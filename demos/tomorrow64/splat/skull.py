"""Training views: a procedural skull (signed distance field) rendered from many cameras."""
import numpy as np
def L(p): return np.sqrt((p*p).sum(-1))
def smin(a, b, k): h = np.clip(0.5+0.5*(b-a)/k, 0, 1); return b*(1-h)+a*h-k*h*(1-h)
def smax(a, b, k): return -smin(-a, -b, k)
def ell(p, c, r):
    r = np.array(r); q = (p-np.array(c)); k0 = L(q/r); k1 = L(q/(r*r)); return k0*(k0-1)/np.maximum(k1, 1e-6)
def box(p, c, b, r):
    q = np.abs(p-np.array(c))-np.array(b)+r; return L(np.maximum(q, 0))+np.minimum(q.max(-1), 0)-r
def sdf(p):                                          # +y up, +z is the face
    s = p.copy(); s[..., 0] = np.abs(s[..., 0])
    d = ell(p, (0, .26, -.12), (.60, .56, .70))                      # cranium
    d = smin(d, ell(p, (0, .16, .24), (.46, .42, .36)), .12)          # brow / forehead
    d = smin(d, ell(s, (.33, -.10, .34), (.17, .12, .17)), .08)       # cheekbones
    d = smin(d, box(p, (0, -.32, .32), (.22, .20, .20), .10), .10)    # upper jaw
    jaw = smin(box(p, (0, -.68, .30), (.23, .10, .19), .09), ell(s, (.31, -.42, .06), (.085, .36, .16)), .12)
    d = smin(d, jaw, .03)
    d = smax(d, -ell(s, (.215, .03, .56), (.155, .15, .30)), .04)     # eye sockets
    nose = ell(s, (.045, -.17, .60), (.055, .12, .22)); d = smax(d, -nose, .03)
    gap = box(p, (0, -.535, .45), (.30, .022, .40), .01); d = smax(d, -gap, .02)
    t = np.abs(((p[..., 0]+.045) % .09)-.045)
    groove = np.maximum(np.maximum(.012-t+0*t, 0)*0 + (t-.010), np.maximum(np.abs(p[..., 1]+.50)-.11, .40-p[..., 2]))
    d = smax(d, -groove, .015)
    return d
def render(az, el, n=40, ss=3, half=.95):
    m = n*ss; g = (np.arange(m)+.5)/m*2-1
    X, Y = np.meshgrid(g*half, -g*half-.04)
    ca, sa, ce, se = np.cos(az), np.sin(az), np.cos(el), np.sin(el)
    def w(v):                                         # camera -> model (inverse of model rotation)
        x, y, z = v[..., 0], v[..., 1], v[..., 2]
        y, z = y*ce+z*se, -y*se+z*ce
        return np.stack([x*ca-z*sa, y, x*sa+z*ca], -1)
    o = np.stack([X, Y, np.full_like(X, 1.6)], -1); dr = np.array([0, 0, -1.])
    t = np.zeros_like(X); act = np.ones_like(X, bool)
    for _ in range(60):
        d = sdf(w(o[act]+dr*t[act][:, None])); ta = t[act]+d*.85; t[act] = ta
        ii = np.nonzero(act); done = (d < .002) | (ta > 3.2); act[ii[0][done], ii[1][done]] = False
        if not act.any(): break
    hit = t < 3.1; p = (o+dr*t[..., None])[hit]
    e = .004; nrm = np.stack([sdf(w(p+np.eye(3)[i]*e))-sdf(w(p-np.eye(3)[i]*e)) for i in range(3)], -1); nrm /= L(nrm)[:, None]+1e-9
    l = np.array([-.55, .55, .63]); l /= np.sqrt((l*l).sum())
    ao = np.ones(len(p))
    for h in (.06, .14, .28): ao -= .9*np.maximum(h-sdf(w(p+nrm*h)), 0)/h*.45
    sh = np.ones(len(p)); tt = np.full(len(p), .05)
    for _ in range(14):
        d = sdf(w(p+l*tt[:, None])); sh = np.minimum(sh, np.clip(9*d/tt, 0, 1)); tt += np.clip(d, .03, .2)
    c = np.clip(ao, 0.05, 1)*(.16+.74*np.maximum(nrm@l, 0)*(.25+.75*sh)+.12*np.maximum(nrm[:, 2], 0))
    im = np.zeros_like(X); im[hit] = np.clip(c, 0.04, 1)
    return im.reshape(n, ss, n, ss).mean((1, 3))
if __name__ == "__main__":
    from PIL import Image
    a = np.concatenate([np.concatenate([render(2*np.pi*i/8, e, 40, 2) for i in range(8)], 1) for e in (-.3, 0, .3)])
    Image.fromarray((a**.8*255).astype(np.uint8)).resize((a.shape[1]*5, a.shape[0]*5), 0).save('/tmp/skull.png')
