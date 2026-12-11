import sys, numpy as np, json
sys.path.insert(0, '/tmp/r67/src')
from gate67 import *
from PIL import Image
G = '/tmp/r67/gate67c'; OUT = '/tmp/r67/out_vapor48'
P = np.fromfile('/tmp/r67/ptr/p3_00.rgb', np.uint8).reshape(320, 240, 3)
T888 = bt.build(P, bt.lead_ink_vapor()); T565 = bt.to565(T888)
os.makedirs(OUT, exist_ok=True); T565.tofile(f'{OUT}/tpl_vapor.bin')
shade_mask = (bt.expand(T565) != T888).any(2)
print('not565 template px', int(shade_mask.sum()))
res = {}
for slot in (None, 0):
    R = frames(G, slot, range(7), OUT, f'v{slot}', f'{OUT}/tpl_vapor.bin')
    tot = 0
    for pg, (ext, itn) in R.items():
        ext = ext.copy(); ext[shade_mask] = T888[shade_mask]
        me = np.array(Image.open(f'{MOCK}/rev6_6/ext_1x/{BOTS[pg]}_rev6_6_marquee2_EXT320x240.png').convert('RGB'))
        mi = np.array(Image.open(f'{MOCK}/rev6_6/int_1x/{BOTS[pg]}_rev6_6_INT240x135.png').convert('RGB'))
        de = int((ext != me).any(2).sum()); di = int((itn != mi).any(2).sum())
        print(slot, pg, BOTS[pg], 'EXT diff', de, 'INT diff', di); tot += de + di
    print('slot', slot, 'TOTAL', tot)
