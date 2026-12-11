import sys, numpy as np, os, json
sys.path.insert(0, '/tmp/r67/src')
from gate67 import *
from PIL import Image
G = sys.argv[1]; OUT = sys.argv[2]; os.makedirs(OUT, exist_ok=True)
for k in range(48):
    if k == 3: continue
    T888 = np.load(f'/tmp/r67/out_live48/tpl_{k:02d}_888.npy')
    tp = f'/tmp/r67/out_live48/tpl_{k:02d}.bin'
    sm = (bt.expand(bt.to565(T888)) != T888).any(2)
    pages = list(range(7)) if k == 0 else [3]
    R = frames(G, k, pages, OUT, f'f{k:02d}', tp)
    for pg, (ext, itn) in R.items():
        ext = ext.copy(); ext[sm] = T888[sm]
        Image.fromarray(ext).save(f'{OUT}/f{k:02d}_p{pg}_EXT320x240.png'); Image.fromarray(itn).save(f'{OUT}/f{k:02d}_p{pg}_INT240x135.png')
print('done')
