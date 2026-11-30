import numpy as np, glob, os, sys, collections
def rd(p): return np.fromfile(p,np.uint8).reshape(320,240,3)
CHIP=np.zeros((320,240),bool); CHIP[79:211,54:186]=1   # LOGbot square bot face+frame (LV_CB_BOT 54..185, 79..210)
PANEL=np.zeros((320,240),bool); PANEL[220:291,45:197]=1
out=[]
def P(*a):
    s=' '.join(str(x) for x in a); print(s); out.append(s)
# A: new fw vs ceae9db (non-radar screens), vs 52b232e (radar screens)
agg=collections.defaultdict(lambda:[0,0,0]); boxes=collections.defaultdict(set)
for f in sorted(glob.glob('A_new/*.rgb')):
    n=os.path.basename(f)[:-4]; t=int(n[1:3]); k=n.split('_',1)[1]
    a=rd(f); ref='A_rad' if k.startswith('rs') else 'A_ceae'
    b=rd(f'{ref}/{n}.rgb'); d=(a!=b).any(-1)
    g=agg[(k,ref)]
    if t==14: g[2]+=int(d.sum()); continue
    g[0]+=1; g[1]+=int(d.sum())
    if d.any():
        ys,xs=np.nonzero(d); boxes[(k,ref)].add((int(xs.min()),int(ys.min()),int(xs.max()),int(ys.max())))
P('GATE A: v1.2.33 fw-flag sim vs base, 35-theme script (630 dumps). Theme 14 (removed) excluded from the count, its diff listed separately.')
P('screen ref themes_compared diff_px theme14_diff_px bbox_union')
for (k,ref),g in sorted(agg.items()):
    bb=boxes[(k,ref)]
    u=(min(b[0] for b in bb),min(b[1] for b in bb),max(b[2] for b in bb),max(b[3] for b in bb)) if bb else '-'
    P(k,'52b232e' if ref=='A_rad' else 'ceae9db',g[0],g[1],g[2],u)
# B: mogo vs 989b337 mock (sample build)
P(''); P('GATE B: MOGOTCHIbot v1.2.33 (LV_MG_SAMPLE=1) vs 989b337 mock sim, 35 themes')
for tag,new,ref in [('S still (page entry)','mgSn','mgSr'),('F awake (after tap+pin)','mgN','mgRF'),('S after left-pin Back','mgN','mgRS')]:
    tot=0; mx=0; bb=[]; nn=0
    pat='*_mgS.rgb' if new=='mgSn' else ('*_mgF.rgb' if 'F' in tag else '*_mgS2.rgb')
    for f in sorted(glob.glob(f'{new}/{pat}')):
        n=os.path.basename(f); a=rd(f); b=rd(f'{ref}/{n}'); d=(a!=b).any(-1); nn+=1; tot+=int(d.sum())
        if d.any(): ys,xs=np.nonzero(d); bb.append((int(xs.min()),int(ys.min()),int(xs.max()),int(ys.max())))
    u=(min(b[0] for b in bb),min(b[1] for b in bb),max(b[2] for b in bb),max(b[3] for b in bb)) if bb else '-'
    P(tag,'frames',nn,'diff_px',tot,'bbox_union',u)
open(sys.argv[1],'w').write('\n'.join(out)+'\n')
