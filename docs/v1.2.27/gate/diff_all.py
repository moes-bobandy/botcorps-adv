import numpy as np, os, sys
A,B=sys.argv[1],sys.argv[2]; tot=0; nf=0; bad=[]
for f in sorted(os.listdir(A)):
    if not f.endswith('.rgb'): continue
    a=np.fromfile(os.path.join(A,f),np.uint8); b=np.fromfile(os.path.join(B,f),np.uint8)
    if a.size!=b.size: bad.append((f,'size',a.size,b.size)); continue
    fr=a.size//(240*320*3); a=a.reshape(fr,320,240,3); b=b.reshape(fr,320,240,3)
    d=(a!=b).any(axis=3); n=int(d.sum()); nf+=fr; tot+=n
    if n:
        z,ys,xs=np.nonzero(d); bad.append((f,fr,n,f"frames {sorted(set(z.tolist()))[:5]} bbox ({xs.min()},{ys.min()})-({xs.max()},{ys.max()})"))
    print(f"{f:28s} frames={fr:3d} diff_px={n}")
print("FILES",len([f for f in os.listdir(A) if f.endswith('.rgb')]),"FRAMES",nf,"TOTAL_DIFF_PX",tot)
for x in bad: print("DIFF",x)
