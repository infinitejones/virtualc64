import numpy as np
from math import *
R=26;K=28
sqf=[min(255,int(((i&127)-64)**2/16+.5)) for i in range(256)]
dist=[int(sqrt(16*i)-R+.5) for i in range(256)]
S=[int(K/4*(1-i/K)**2+.5) if i<K else 0 for i in range(256)]
LG=lambda v: 0 if v<=0 else max(1,min(127,int(round(18*log2(v)))))      # log table, 18 steps per octave
lg=[LG(i) for i in range(128)]
ex=[int(round(2**(i/18)*4*.85)) if i>1 else 0 for i in range(256)]     # d*dir (dir 64=1.0) in 1/256 units *.85
ex=[min(65535,e) for e in ex]
LUM=[[int(1+13*(i/24)**1.7+.5) for i in range(25)],[int(6*(i/24)**1.5+.5) for i in range(25)]]
def frame(hs,cx,cz,yaw,cy=88,hor=6.5):
    im=np.zeros((50,40),int); steps=np.zeros((50,40),int); cnt=0
    c,s=cos(yaw),sin(yaw)
    def sdf(x,y,z):
        xh,yh,zh=x>>8&255,y>>8,z>>8&255
        a=sqf[xh]+sqf[zh]
        if a>255: d=38
        else:
            h=hs[(xh>>7)|(zh>>7)*2]; a+=sqf[(yh+64-h)&255]
            d=38 if a>255 else dist[a]
        q=d-yh
        return (d-S[min(255,-q)] if q<0 else yh-S[min(255,q)]),q<0
    for r in range(50):
        v=(r/2-hor)*3.2
        for px in range(40):
            if v<=0: im[r,px]=max(0,min(14,int(2+(r*.55)))) ;continue
            u=(px-19.5)*3.2; dx=int(c*u+s*64); dz=int(c*64-s*u)
            lx,lz,lv=lg[min(127,abs(dx))],lg[min(127,abs(dz))],LG(v)
            x,y,z=cx,cy<<8,cz; hit=False
            for n in range(22):
                d,b=sdf(x,y,z); cnt+=1
                if d<2: hit=True;break
                l=lg[d]; m=lambda ld:ex[min(255,l+ld)] if ld else 0
                x+=m(lx) if dx>0 else -m(lx); z+=m(lz) if dz>0 else -m(lz); y-=m(lv)
                if y<0:y=0
            steps[r,px]=n
            if not hit: im[r,px]=9; continue
            L=0
            for (ax,ay,az),mx,sh in (((-5,5,-3),8,0),((-10,11,-6),16,1),((-20,22,-12),32,2)):
                dd,_=sdf(x+ax*256,y+ay*256,z+az*256); cnt+=1; L+=max(0,min(mx,dd))>>sh
            dark=(not b) and ((x>>14)^(z>>14))&1
            lum=LUM[dark][L] if b or 1 else 0
            if n>=16: lum=9
            elif n>=12: lum=(lum+9)//2
            im[r,px]=max(0,min(14,int(lum+.5)))
    return im,cnt,steps
if __name__=="__main__":
    from PIL import Image
    a=[]
    for t in range(4):
        hs=[int(27+30*abs(sin(t*.7+i*1.3))) for i in range(4)]
        im,c,st=frame(hs,t*3000,t*9000,.35+t*.2); print(c,'evals',st.mean()); a.append(im)
    A=np.concatenate([np.concatenate(a[:2],1),np.concatenate(a[2:],1)]); A=np.kron(A,np.ones((1,2)))
    Image.fromarray((A/14*255).astype(np.uint8)).resize((160*8,100*8),0).save('/tmp/m.png')
