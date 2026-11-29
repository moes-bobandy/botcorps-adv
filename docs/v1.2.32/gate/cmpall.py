import numpy as np, sys, os, glob, re, collections
A,B=sys.argv[1],sys.argv[2]
def boxes(m):
    rows=np.nonzero(m.any(1))[0]
    if not len(rows): return []
    runs=[];s=p=rows[0]
    for r in rows[1:]:
        if r-p>3: runs.append((s,p)); s=r
        p=r
    runs.append((s,p)); out=[]
    for y0,y1 in runs:
        c=np.nonzero(m[y0:y1+1].any(0))[0]; out.append((int(c.min()),int(y0),int(c.max()),int(y1),int(m[y0:y1+1].sum())))
    return out
PIP=np.zeros((320,240),bool); PIP[25:30,85:156]=1
SLOT=np.zeros((320,240),bool); SLOT[0:24,0:33]=1
VER=np.zeros((320,240),bool); VER[148:157,160:176]=1
agg=collections.defaultdict(lambda:[0,0,0,0,0])  # files, diff, pip, slot, other
other=collections.defaultdict(list)
for f in sorted(glob.glob(A+'/*.rgb')):
    n=os.path.basename(f)[:-4]; kind=n.split('_',1)[1]
    a=np.fromfile(f,np.uint8).reshape(320,240,3); b=np.fromfile(B+'/'+n+'.rgb',np.uint8).reshape(320,240,3)
    d=(a!=b).any(-1)
    g=agg[kind]; g[0]+=1; g[1]+=int(d.sum()); g[2]+=int((d&PIP).sum()); g[3]+=int((d&SLOT).sum())
    o=d&~PIP&~SLOT; g[4]+=int(o.sum())
    if o.any(): other[kind].append((n,boxes(o)))
print('screen files diff_px in_pip_band(85..155,25..29) in_banner_slot(0..32,0..23) OTHER')
T=[0]*5
for k,g in agg.items():
    print(k,*g); T=[x+y for x,y in zip(T,g)]
print('TOTAL',*T)
for k,v in other.items():
    print('OTHER',k,len(v),'files; first:',v[0])
    allb=set(tuple(bb[:4]) for _,bl in v for bb in bl); print('   distinct boxes',sorted(allb)[:8])
