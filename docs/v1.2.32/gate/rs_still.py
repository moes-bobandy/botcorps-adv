import numpy as np, subprocess, sys, os
from PIL import Image
sim, script, out = sys.argv[1], sys.argv[2], sys.argv[3]
os.makedirs(out, exist_ok=True)
subprocess.run([sim, script, out], capture_output=True, cwd='/workspace/cyd-v1232-wt')
L='/workspace/cyd-lock-store/LOCKED/ui_radarbot/stills/'
M=[('radarbot_1_main','rm_main',59),('radarbot_2_sweep','rm_sweep',60),('radarbot_2_sweep_acid','rm_acid',20),('radarbot_2_sweep_amber','rm_amber',20),('radarbot_2_sweep_prism','rm_prism',20),('radarbot_3_finder','rm_find',40),('radarbot_4_nearest','rm_list',30),('radarbot_5_track','rm_track',70)]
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
for nm,rec,i in M:
    a=np.fromfile(f'{out}/{rec}.rgb',np.uint8).reshape(-1,320,240,3)[i]
    Image.fromarray(a).save(f'{out}/{nm}@1x.png')
    ref=np.array(Image.open(L+nm+'@1x.png').convert('RGB'))
    m=(a!=ref).any(-1)
    print(nm,'diff_px',int(m.sum()),'boxes(x0,y0,x1,y1,px)',boxes(m))
