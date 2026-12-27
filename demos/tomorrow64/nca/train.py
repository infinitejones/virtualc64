"""Token NCA: every cell holds a K-bit token; the learned rule is a sum of neighbour embeddings."""
import torch, numpy as np, sys, time
torch.manual_seed(int(sys.argv[1])); torch.set_num_threads(1)
import os; GAIN=float(os.environ.get("GAIN","3")); LR=float(os.environ.get("LR",".02"))
K=int(sys.argv[2]); TL=float(sys.argv[3]); init=sys.argv[4]; out=sys.argv[5]
tgt=torch.tensor(np.loadtxt('target.txt',dtype=int))[1:23,2:30]; H,W=tgt.shape; cy,cx=11,14
yy,xx=torch.meshgrid(torch.arange(H),torch.arange(W),indexing='ij'); ins=tgt>0; V=2**(K-2)
if init=='rand': hid=torch.randint(0,V,(H,W))
else:
    hid=torch.zeros(H,W,dtype=torch.long)
    for c in range(K-2):
        f=torch.rand(3); hid|=((torch.sin((xx-cx)*(f[0]-.5)*2+(yy-cy)*(f[1]-.5)*2+f[2]*6)>0).long()<<c)
E=torch.where(ins,tgt+4*hid,0); bits=lambda s: ((s[...,None]>>torch.arange(K))&1).float()
T=torch.zeros(9,2**K,K,requires_grad=True); b=torch.full((K,),-1.,requires_grad=True)
def nb(s): p=torch.nn.functional.pad(s,(1,1,1,1)); return torch.stack([p[:,1+dy:1+dy+H,1+dx:1+dx+W] for dy in(-1,0,1) for dx in(-1,0,1)],-1)
kk=torch.arange(9)
MASK=torch.ones(9,2**K,1); MASK[:,0]=0
def Tq():                                                     # 8-bit safe: 9 entries of at most 13 in units of 1/2
    t=(T*2).clamp(-13,13); return (t+(t.round()-t).detach())/2
def step(s): return (Tq()*MASK)[kk,nb(s)].sum(-2)+b
opt=torch.optim.Adam([T,b],lr=.05); B=32; t0=time.time(); it=0; pool=None; best=1e9; Eb=bits(E)
while time.time()-t0<TL:
    it+=1; fr=(time.time()-t0)/TL; opt.param_groups[0]['lr']=LR*min(1,2*(1-fr))+.0005
    m=torch.ones(B,H,W,dtype=torch.long)
    for i in range(B//2):
        r=1.2+torch.rand(1)*15; D=torch.maximum((xx-cx).abs(),(yy-cy).abs()) if i%2 else ((xx-cx)**2+(yy-cy)**2).float().sqrt()
        m[i]=(D<=r).long()*(1-((D>r-1.5)&(torch.rand(H,W)<.25)&(r>2)).long())
    for i in range(B//2,B*3//4):
        for _ in range(int(torch.randint(0,3,(1,)))):
            y0,x0,r=torch.randint(0,H,(1,)),torch.randint(0,W,(1,)),2+torch.rand(1)*5; m[i][(yy-y0)**2+(xx-x0)**2<r*r]=0
    s=E[None]*m
    if pool is not None: s=torch.cat([s[:B*3//4],pool[torch.randint(0,len(pool),(B//4,))]])
    good=((s==E)&(s>0)).float(); nz=(s>0).float()
    P=lambda z: torch.nn.functional.conv2d(z[:,None],torch.ones(1,1,3,3),padding=1)[:,0]
    any_,ok=P(nz),P(good); sure=(ok>=2)&(ok>=any_*.6); weak=(ok<=1)|(ok<any_*.4); wt=(sure|weak).float(); tg=Eb[None]*sure[...,None]
    o=step(s); L=(torch.nn.functional.softplus(-(2*tg-1)*o*GAIN)*wt[...,None]).sum()/B
    opt.zero_grad(); L.backward(); opt.step()
    with torch.no_grad(): T.clamp_(-6.6,6.6)
    with torch.no_grad():
        ce=(((o>0).float()!=tg).float()*wt[...,None]).sum(-1).sum(0); cem=ce if it==1 else .97*cem+.03*ce
        if it%60==0 and fr<.65:                                   # codebook repair: re-tokenise around the worst cells
            q=cem.flatten().topk(6)
            for v,j in zip(q.values,q.indices):
                if v<.15: continue
                y0,x0=int(j)//W+int(torch.randint(-1,2,(1,))),int(j)%W+int(torch.randint(-1,2,(1,)))
                if 0<=y0<H and 0<=x0<W and ins[y0,x0]:
                    cand=int(tgt[y0,x0])+4*torch.arange(V); use=torch.bincount(E.flatten(),minlength=2**K)[cand]+torch.rand(V)*.5; E[y0,x0]=cand[use.argmin()]
            Eb=bits(E); pool=None
    if it%200==0:
        with torch.no_grad():
            ee=(((o>0).float()!=tg).float()*wt[...,None]).sum((1,2,3)); s=(E*((xx-cx).abs()<=1)*((yy-cy).abs()<=1))[None]; tr=[];P_=[]
            for t in range(60):
                if t==30: s=s*(((xx-7)**2+(yy-7)**2)>=25)
                s=((step(s)>0).long()<<torch.arange(K)).sum(-1); P_.append(s); tr.append(int(((s[0]&3)!=tgt).sum()))
            pool=torch.cat(P_); sc=tr[15]+2*tr[29]+2*tr[59]
            msg='%d front %.1f hole %.1f pool %.1f | wrong px t16 %d t30 %d healed %d'%(it,ee[:B//2].mean(),ee[B//2:B*3//4].mean(),ee[B*3//4:].mean(),tr[15],tr[29],tr[59])
            if sc<=best: best=sc; bm=msg; np.savez(out,T=(Tq()*2*MASK).round().int().numpy(),b=(b*2).numpy(),E=E.numpy(),tr=tr)
print(K,init,'last',msg,'\n   best',bm)
