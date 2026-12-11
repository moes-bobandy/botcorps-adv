import sys, subprocess, numpy as np, os
sys.path.insert(0, '/tmp/r67/fw68/tools/adv_land68')
from PIL import Image
G='/tmp/r67/gate68fw'; O='/tmp/r67/g68_mid'; os.makedirs(O, exist_ok=True)
MOCK='/tmp/mock/mock'
T=open(f'{MOCK}/rev6_4_rollout/src/tour_settled.txt').read().split('\n')
E5 = np.array([(l << 3) | (l >> 2) for l in range(32)]); E6 = np.array([(l << 2) | (l >> 4) for l in range(64)])
def q565(a):
    o = a.copy()
    for ch, E in ((0, E5), (1, E6), (2, E5)): o[..., ch] = E[np.abs(E[None, :] - a[..., ch].reshape(-1, 1)).argmin(1)].reshape(a.shape[:2])
    return o
i3=next(i for i,l in enumerate(T) if l.strip()=='dump p3_CONTROLbot')
ok=True
for (a,b,pg,ref) in [(0,22,3,'out_after68b'),(41,7,3,'out_after68b'),(12,47,2,'out_gib68b'),(33,1,2,'out_gib68b'),(5,0,3,'out_after68b')]:
    pre=[]
    for l in T[:i3-2]:
        pre.append(l)
        if l.strip()=='motion 0': pre.append(f'controlbot {a}')
    pre += ['page 3','tick 400',f'controlbot {b}','tick 400']
    if pg==2: pre += ['page 2','tick 400']
    pre += ['page 3' if pg==3 else 'page 2','tick 400',f'dump x']
    tag=f'm{a}_{b}_p{pg}'; tp=f'{O}/{tag}.txt'; open(tp,'w').write('\n'.join(pre)+'\n')
    # banner from the reference theme's banner tour
    bl=[]
    for l in open(f'{MOCK}/rev6_4_rollout/src/banner_tours/t_{pg}.txt').read().split('\n'):
        bl.append(l)
        if l.strip()=='motion 0': bl.append(f'controlbot {b}')
    open(f'{O}/{tag}_bt.txt','w').write('\n'.join(bl))
    r1=subprocess.run([G,'banner',f'{O}/{tag}_bt.txt',O,tag],capture_output=True,text=True)
    r2=subprocess.run([G,'live',tp,O,tag,f'{O}/{tag}_banner.bin'],capture_output=True,text=True); assert r1.returncode==0 and r2.returncode==0, r2.stderr[-300:]
    ext=np.fromfile(f'{O}/{tag}_ext.rgb',np.uint8).reshape(240,320,3).astype(int); itn=np.fromfile(f'{O}/{tag}_int.rgb',np.uint8).reshape(135,240,3).astype(int)
    me=np.array(Image.open(f'{ref}/f{b:02d}_p{pg}_EXT320x240.png').convert('RGB')).astype(int); mi=np.array(Image.open(f'{ref}/f{b:02d}_p{pg}_INT240x135.png').convert('RGB')).astype(int)
    d=(ext!=q565(me)).any(2); di=(itn!=mi).any(2)
    w=d.copy(); w[46:194,86:234]=False; print(tag,'EXT565',int(d.sum()),'outside_face_window',int(w.sum()),'INT',int(di.sum())); ok &= not w.any() and not di.any()
print('MID_ALL_PASS',ok)
