import numpy as np, sys, os, glob, collections
A,B=sys.argv[1],sys.argv[2]
BB=np.zeros((320,240),bool); BB[1:24,1:239]=1   # LV_R_TICK {1,1,238,23}
agg=collections.OrderedDict(); worst={}
for f in sorted(glob.glob(A+'/*.rgb')):
    n=os.path.basename(f)[:-4]; kind=n.split('_',1)[1]
    a=np.fromfile(f,np.uint8).reshape(320,240,3); b=np.fromfile(B+'/'+n+'.rgb',np.uint8).reshape(320,240,3)
    d=(a!=b).any(-1); o=d&~BB
    g=agg.setdefault(kind,[0,0,0,0]); g[0]+=1; g[1]+=int(d.sum()); g[2]+=int((d&BB).sum()); g[3]+=int(o.sum())
    if o.any():
        ys,xs=np.nonzero(o); worst.setdefault(kind,[]).append((n,int(xs.min()),int(ys.min()),int(xs.max()),int(ys.max()),int(o.sum())))
print('screen files diff_px in_banner(1,1..238,23) OUTSIDE_banner')
T=[0]*4
for k,g in agg.items(): print(k,*g); T=[x+y for x,y in zip(T,g)]
print('TOTAL',*T)
for k,v in worst.items(): print('OUTSIDE',k,len(v),'files, first',v[0])
