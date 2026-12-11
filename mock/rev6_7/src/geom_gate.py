import sys, numpy as np, json, os
sys.path.insert(0, '/tmp/r67/src')
from PIL import Image
import build_tpl as bt
OUT = '/tmp/r67/out_themes'
V = np.array(Image.open(bt.VAPOR_EXT).convert('RGB'))
chrome = np.ones((240, 320), bool); chrome[1:24, 1:319] = False; chrome[46:194, 86:234] = False
# template-level geometry gate: ink-vs-black structure + per-region class
vt = np.load('/tmp/r67/out_themes/tpl_00_888.npy') if os.path.exists('/tmp/r67/out_themes/tpl_00_888.npy') else None
res = {}
Vt = bt.build(np.fromfile('/tmp/r67/ptr/p3_00.rgb', np.uint8).reshape(320,240,3), bt.lead_ink_vapor())
for k in range(33):
    if k == 3: continue
    T = np.load(f'{OUT}/tpl_{k:02d}_888.npy')
    ch = (T != Vt).any(2)
    # geometry: non-black masks must match exactly except where a themed ink is itself black-ish (<12 per channel max)
    nb_v = Vt.max(2) >= 12; nb_t = T.max(2) >= 12
    mism = nb_v != nb_t
    # constants: pixels equal across ALL themes must be unchanged
    res[k] = dict(changed_px=int(ch.sum()), nonblack_mask_mismatch=int(mism.sum()))
cons = None
for k in range(33):
    if k == 3: continue
    T = np.load(f'{OUT}/tpl_{k:02d}_888.npy'); eq = (T == Vt).all(2)
    cons = eq if cons is None else cons & eq
print('px identical in ALL 32 themes (plate/bezel/rim/black):', int(cons.sum()), 'of', 240*320)
for k, v in res.items(): print(k, v)
json.dump(res, open('/tmp/r67/geom_gate.json', 'w'), indent=1)
