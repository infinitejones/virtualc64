"""Differentiable-rendering fit of N isotropic 3D Gaussians to the training views
(3D Gaussian Splatting, Kerbl et al. 2023; each splat's brightness depends on the viewing direction, here as 32 azimuth samples instead of
spherical harmonics, because the C64 can index a table far faster than it can evaluate harmonics)."""
import numpy as np, torch, os, sys, time
from skull import render
N = int(os.environ.get('N', 190)); IT = int(os.environ.get('IT', 700)); n = 40; HALF = .95; YO = .04
SIG = torch.tensor([.60, .95, 1.40, 1.90])*2*HALF/n      # the four footprints the C64 has tables for
RADC = [1, 2, 3, 4]
torch.manual_seed(1); torch.set_num_threads(2)
AZ = np.arange(48)*2*np.pi/48; EL = (-.35, 0, .35)
if not os.path.exists('/tmp/views.npy'):
    np.save('/tmp/views.npy', np.stack([render(a, e, n, 3, HALF) for a in AZ for e in EL]))
V = torch.tensor(np.load('/tmp/views.npy'), dtype=torch.float32)**.85
# spend the splats where people look: high-contrast detail and the views that show the face
blur = torch.nn.functional.avg_pool2d(V[:, None], 5, 1, 2, count_include_pad=True)[:, 0]
WT = 1+6*(V-blur).abs()
az = torch.tensor(np.repeat(AZ, len(EL)), dtype=torch.float32); el = torch.tensor(np.tile(EL, len(AZ)), dtype=torch.float32)
WT = WT*(1+1.6*torch.clamp(torch.cos(az), 0, 1))[:, None, None]; WT = WT/WT.mean()
g = (torch.arange(n)+.5)/n*2-1; GX = g*HALF; GY = -g*HALF-YO
ca, sa, ce, se = torch.cos(az), torch.sin(az), torch.cos(el), torch.sin(el)
pos = torch.randn(N, 3)*torch.tensor([.3, .4, .35]); pos.requires_grad_()
ls = torch.log(torch.full((N,), .07)); ls.requires_grad_()
NB = 32; sh = torch.full((N, NB), .12); sh.requires_grad_()
b0 = (az/(2*np.pi)*NB); i0 = b0.long() % NB; fr = (b0-b0.floor())[:, None]
def weight(): return (torch.relu(sh[:, i0]).T*(1-fr)+torch.relu(sh[:, (i0+1) % NB]).T*fr)
def project(p):
    x = p[:, 0]*ca[:, None]+p[:, 2]*sa[:, None]; z = -p[:, 0]*sa[:, None]+p[:, 2]*ca[:, None]
    return x, p[:, 1]*ce[:, None]-z*se[:, None]
def draw(sig, trunc=None):
    x, y = project(pos); w = weight()
    dx = GX-x[..., None]; dy = GY-y[..., None]; s = sig[:, None]
    return torch.einsum('vk,vkx,vky->vyx', w, torch.exp(-.5*(dx/s)**2), torch.exp(-.5*(dy/s)**2))
opt = torch.optim.Adam([dict(params=[pos], lr=.01), dict(params=[ls], lr=.02), dict(params=[sh], lr=.01)])
cl = None; t0 = time.time()
for it in range(IT):
    if it == IT*6//10:                                   # snap sizes to the four classes, keep refining
        cl = torch.argmin((ls.detach()[:, None]-torch.log(SIG)).abs(), 1)
    f = .5*(1+np.cos(np.pi*it/IT))+.02
    for gr, b in zip(opt.param_groups, (.012, .02, .012)): gr['lr'] = b*f
    sig = torch.exp(ls).clamp(SIG[0], SIG[3]) if cl is None else SIG[cl]
    I = draw(sig); D = I-V; L = (WT*D**2).mean()+.7*((D[:, 1:]-D[:, :-1])**2).mean()+.7*((D[:, :, 1:]-D[:, :, :-1])**2).mean()+1e-4*((sh-sh.roll(1, 1))**2).mean()+2e-5*torch.relu(sh).mean()+.3*(torch.relu(I-1.0)**2).mean()
    mse = (D**2).mean()
    opt.zero_grad(); L.backward(); opt.step()
    if it % 100 == 99 and it < IT//2:                    # adaptive density control: recycle the idle splats
        with torch.no_grad():
            x, y = project(pos); w = weight().mean(0)*sig**2
            bad = torch.argsort(w)[:N//12]; E = (V-I)*WT; gradn = torch.zeros(N)
            for k in range(N):
                xi = ((x[:, k]/HALF+1)*n/2).long().clamp(0, n-1); yi = ((-(y[:, k]+YO)/HALF+1)*n/2).long().clamp(0, n-1)
                gradn[k] = E[torch.arange(len(V)), yi, xi].abs().mean()
            src = torch.argsort(-gradn)[:len(bad)]
            pos[bad] = pos[src]+torch.randn(len(bad), 3)*sig[src][:, None]; ls[bad] = ls[src]-.4; ls[src] -= .3; sh[bad] = sh[src]*.6; sh[src] *= .7
    if it % 250 == 0 or it == IT-1: print(it, 'rmse', mse.item()**.5, 'max', I.max().item(), round(time.time()-t0), flush=True)
np.savez('splats.npz', pos=pos.detach().numpy(), cl=cl.numpy(), sh=sh.detach().numpy())
from PIL import Image
k = [i*len(EL)+j for j in range(3) for i in range(0, 48, 6)]
a = np.concatenate([np.concatenate([X[k[r*8+c]].detach().numpy() for c in range(8)], 1) for X in (V, I) for r in (0, 1)])
Image.fromarray((np.clip(a, 0, 1)*255).astype(np.uint8)).resize((a.shape[1]*5, a.shape[0]*5), 0).save('/tmp/fit.png'); print('drawn per view', (weight()>.02).float().sum(1).mean().item(), 'classes', np.bincount(cl.numpy()))
