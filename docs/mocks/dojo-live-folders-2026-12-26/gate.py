import sys,glob,os
from PIL import Image, ImageChops
A=[(90,66,238,121),(90,128,238,183),(90,190,238,245),(1,53,91,247),(8,250,236,261)]
TICK=(0,0,239,23)
def inside(x,y,R): return any(a<=x<=c and b<=y<=d for a,b,c,d in R)
for p in sorted(glob.glob('/tmp/dojo-live/n2/*.png')):
    if '@3x' in p: continue
    n=os.path.basename(p); r='/tmp/dojo-live/r2/'+n
    a=Image.open(p).convert('RGB'); b=Image.open(r).convert('RGB')
    pa=a.load(); pb=b.load(); tot=0; out=[]; tk=0
    for y in range(320):
        for x in range(240):
            if pa[x,y]!=pb[x,y]:
                tot+=1
                if inside(x,y,A): continue
                if inside(x,y,[TICK]): tk+=1; continue
                out.append((x,y))
    bb=(min(x for x,y in out),min(y for x,y in out),max(x for x,y in out),max(y for x,y in out)) if out else None
    print(n, 'diff',tot,'ticker',tk,'outside',len(out),bb)
