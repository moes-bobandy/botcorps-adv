import sys, numpy as np, json, os
sys.path.insert(0, '/tmp/r67/src')
from gate67 import *
from PIL import Image
G = '/tmp/r67/gate67'; OUT = '/tmp/r67/out_themes'
os.makedirs(OUT, exist_ok=True)
slots = [k for k in range(33) if k != 3]
INK = leadinks('/tmp/r67/leadink', list(range(33)))
V888 = np.array(Image.open(bt.VAPOR_EXT).convert('RGB'))
chrome = np.ones((240, 320), bool); chrome[1:24, 1:319] = False; chrome[46:194, 86:234] = False
rep = {}
extra_pages = {1: (0, 2, 3, 6)}   # unused
GIB = [1, 5, 10, 18]               # GIBSONbot representative themes: HI-VIS BLUE, IR RAINBOW HEAT(5), PERIMETER GRID(10)? set below
for k in slots:
    P = np.fromfile(f'/tmp/r67/ptr/p3_{k:02d}.rgb', np.uint8).reshape(320, 240, 3)
    T888 = bt.build(P, INK[k]); T565 = bt.to565(T888); tp = f'{OUT}/tpl_{k:02d}.bin'; T565.tofile(tp)
    np.save(f'{OUT}/tpl_{k:02d}_888.npy', T888)
    sm = (bt.expand(T565) != T888).any(2)
    pages = [3] + ([2] if k in (1, 5, 12, 18, 22, 27) else [])
    R = frames(G, k, pages, OUT, f's{k:02d}', tp)
    for pg, (ext, itn) in R.items():
        ext = ext.copy(); ext[sm] = T888[sm]
        Image.fromarray(ext).save(f'{OUT}/s{k:02d}_{BOTS[pg]}_EXT320x240.png'); Image.fromarray(itn).save(f'{OUT}/s{k:02d}_{BOTS[pg]}_INT240x135.png')
    print('slot', k, 'done', flush=True)
