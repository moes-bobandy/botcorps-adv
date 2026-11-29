import numpy as np, subprocess, sys, os
from PIL import Image
sim, script, out = sys.argv[1], sys.argv[2], sys.argv[3]
os.makedirs(out, exist_ok=True)
L='/workspace/cyd-lock-store/LOCKED/ui_mogotchibot/stills/'
for st,nm in [('fed','mogotchibot_1_fed'),('hungry','mogotchibot_2_hungry'),('feed','mogotchibot_3_feeding'),('dead','mogotchibot_4_dead')]:
    d=out+'/'+st; os.makedirs(d,exist_ok=True)
    subprocess.run([sim, script, d], env=dict(os.environ, SIM_MOG_STATE=st), capture_output=True, cwd='/workspace/cyd-v1232-wt')
    a=np.fromfile(d+'/shot.rgb',np.uint8).reshape(320,240,3)
    np.save(d+'/shot.npy',a)
    ref=np.array(Image.open(L+nm+'@1x.png').convert('RGB'))
    m=(a!=ref).any(-1); ys,xs=np.nonzero(m)
    print(nm, 'diff_px', int(m.sum()), (int(xs.min()),int(ys.min()),int(xs.max()),int(ys.max())) if m.any() else '')
