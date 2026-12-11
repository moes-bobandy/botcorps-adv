import sys, numpy as np, os
sys.path.insert(0, '/tmp/r67/src')
from gate67 import *
from PIL import Image
G = '/tmp/r67/gate67c'; OUT = '/tmp/r67/out_cands'; os.makedirs(OUT, exist_ok=True)
INK = leadinks('/tmp/r67/leadink_c', list(range(33, 48)))
for k in range(33, 48):
    P = portrait('/tmp/r67/sim_c', k, OUT, f'c{k}')
    T888 = bt.build(P, INK[k]); T565 = bt.to565(T888); tp = f'{OUT}/tpl_{k:02d}.bin'; T565.tofile(tp); np.save(f'{OUT}/tpl_{k:02d}_888.npy', T888)
    sm = (bt.expand(T565) != T888).any(2)
    R = frames(G, k, [3], OUT, f'c{k:02d}', tp)
    ext, itn = R[3]; ext = ext.copy(); ext[sm] = T888[sm]
    Image.fromarray(ext).save(f'{OUT}/c{k:02d}_CONTROLbot_EXT320x240.png'); Image.fromarray(itn).save(f'{OUT}/c{k:02d}_CONTROLbot_INT240x135.png')
    Image.fromarray(P).save(f'{OUT}/c{k:02d}_portrait240x320.png')
    print(k, 'ok', flush=True)
