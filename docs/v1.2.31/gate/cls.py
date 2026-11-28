import numpy as np, sys, os, glob
A,B=sys.argv[1],sys.argv[2]
allowed=np.zeros((320,240),bool)
allowed[32:68,5:29]=1; allowed[32:68,211:235]=1   # retired arrow-chip boxes
allowed[148:157,160:176]=1                         # version digits (LOGbot sub)
files=0;frames=0;tot=0;out=0;outf=[];inbox=0
for f in sorted(glob.glob(A+'/*.rgb')):
    n=os.path.basename(f); a=np.fromfile(f,np.uint8).reshape(-1,320,240,3); b=np.fromfile(f'{B}/{n}',np.uint8).reshape(-1,320,240,3)
    d=(a!=b).any(-1); files+=1; frames+=len(a); tot+=int(d.sum()); o=d&~allowed
    out+=int(o.sum()); inbox+=int((d&allowed).sum())
    if o.any():
        ys,xs=np.nonzero(o.any(0)); outf.append((n,int(o.sum()),int(o.any((1,2)).sum()),(int(xs.min()),int(ys.min()),int(xs.max()),int(ys.max()))))
print('files',files,'frames',frames,'diff_px',tot,'inside allowed boxes',inbox,'OUTSIDE',out)
for x in outf: print(x)
