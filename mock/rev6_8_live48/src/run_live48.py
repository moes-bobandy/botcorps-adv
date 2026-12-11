import sys, numpy as np, os, json
sys.path.insert(0, '/tmp/r67/src')
from gate67 import *
from sheets import NAMES, FW
from PIL import Image
G = '/tmp/r67/gate67c'; OUT = '/tmp/r67/out_live48'; os.makedirs(OUT, exist_ok=True)
NAMES = NAMES + ["DAWN BREAK","TEST CARD","CHECKER POP","TIDE POOL","SUNBURST","NEBULA","TARTAN","CHEVRON FLASH","HALFTONE","TRI SPLIT","QUAD SPLIT","OIL SLICK","CANDY BANDS","FIRE ICE","CODE RAIN"]
INK = leadinks('/tmp/r67/leadink_c', list(range(48)))
Vt = bt.build(np.fromfile('/tmp/r67/ptr/p3_00.rgb', np.uint8).reshape(320, 240, 3), bt.lead_ink_vapor())
rep = {}
for k in range(48):
    if k == 3: continue
    P = portrait('/tmp/r67/sim_c', k, OUT, f'p{k}')
    T888 = bt.build(P, INK[k]); T565 = bt.to565(T888); tp = f'{OUT}/tpl_{k:02d}.bin'; T565.tofile(tp); np.save(f'{OUT}/tpl_{k:02d}_888.npy', T888)
    sm = (bt.expand(T565) != T888).any(2)
    ext, itn = frames(G, k, [3], OUT, f'f{k:02d}', tp)[3]; ext = ext.copy(); ext[sm] = T888[sm]
    Image.fromarray(ext).save(f'{OUT}/f{k:02d}_EXT320x240.png'); Image.fromarray(itn).save(f'{OUT}/f{k:02d}_INT240x135.png')
    chrome = np.ones((240, 320), bool); chrome[1:24, 1:319] = False; chrome[46:194, 86:234] = False
    r = dict(slot=k, name=NAMES[k], fw_theme=(FW[k] if k < 33 else k + 2), geom_nonblack_mask_mismatch=int(((Vt.max(2) >= 12) != (T888.max(2) >= 12)).sum()),
             changed_vs_vapor=int((T888 != Vt).any(2).sum()), frame_chrome_vs_template=int(((ext != T888).any(2) & chrome).sum()))
    if k < 33:   # regression vs the rev6.7 renders (same slot, 33-slot data)
        old = np.array(Image.open(f'/tmp/r67/out_themes/s{k:02d}_CONTROLbot_EXT320x240.png').convert('RGB')); oi = np.array(Image.open(f'/tmp/r67/out_themes/s{k:02d}_CONTROLbot_INT240x135.png').convert('RGB'))
        r['regress_vs_rev6_7_ext_px'] = int((old != ext).any(2).sum()); r['regress_vs_rev6_7_int_px'] = int((oi != itn).any(2).sum())
    rep[k] = r; print(k, r, flush=True)
json.dump(rep, open('/tmp/r67/live48_gate.json', 'w'), indent=1)
print('geom mismatch total', sum(v['geom_nonblack_mask_mismatch'] for v in rep.values()), 'frame-chrome diff total', sum(v['frame_chrome_vs_template'] for v in rep.values()),
      'regress total', sum(v.get('regress_vs_rev6_7_ext_px', 0) + v.get('regress_vs_rev6_7_int_px', 0) for v in rep.values()))
