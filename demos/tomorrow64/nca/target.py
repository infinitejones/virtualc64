# butterfly, half drawn, mirrored. 0 empty 1 blue-ish outline 2 orange 3 yellow
import numpy as np
half="""
.............
.111.......1.
12221.....1..
1233221..1...
1233322111..1
.1232233211.1
.123322322111
..12332222311
..11223223211
...1112222111
....111222111
...1222221111
..12233221.11
..1233321..11
..1232321..11
..122321...1.
...1221......
...1221......
....11.......
.............
""".strip().split("\n")
h=np.array([[int(c.replace('.','0')) for c in r] for r in half])
full=np.concatenate([h,h[:,-2::-1]],1)
g=np.zeros((24,32),int); y=(24-h.shape[0])//2; x=(32-full.shape[1])//2
g[y:y+full.shape[0],x:x+full.shape[1]]=full
np.savetxt("target.txt",g,fmt="%d")
from PIL import Image
pal=np.array([[0,0,0],[80,80,220],[220,120,40],[240,230,110]],np.uint8)
Image.fromarray(pal[g]).resize((512,384),0).save("target.png")
