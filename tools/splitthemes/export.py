# export the sim dumps to @3x PNGs (exact nearest-neighbour) + seam check
import numpy as np, json, sys
from PIL import Image
R, O = sys.argv[1], sys.argv[2]
SPLIT = [(29, 'pink_blue_split'), (30, 'purple_lime_split'), (31, 'orange_dark_blue_split'), (32, 'teal_coral_split'), (33, 'gold_violet_split'), (34, 'magenta_mint_split')]
GREY = [(14, 'nv_white_phosphor'), (17, 'ir_white_hot')]
def ld(t, k): return np.fromfile(f'{R}/t{t}_{k}.rgb', np.uint8).reshape(320, 240, 3)
def save(a, p):
    b = np.repeat(np.repeat(a, 3, 0), 3, 1); Image.fromarray(b).save(p)
    c = np.array(Image.open(p).convert('RGB')); assert c.shape == (960, 720, 3) and (c[::3, ::3] == a).all() and (c == b).all()
out = {}
# white seam: count pure-white columns inside the face square (x 65..174, y 88..197) on the CONTROLbot page
def seam(a):
    f = a[88:198, 65:175].astype(int); w = (f >= 250).all(-1)
    cols = [65 + int(x) for x in np.nonzero(w.mean(0) > 0.5)[0]]
    return cols
out['police_siren_t20_face_white_columns'] = seam(ld(20, 'ctl'))
for i, (t, n) in enumerate(SPLIT, 1):
    for k, nm in (('ctl', 'controlbot'), ('home', 'home_board')):
        save(ld(t, k), f'{O}/{i:02d}_{n}_{nm}@3x.png')
    out[f'{n}_t{t}_face_white_columns'] = seam(ld(t, 'ctl'))
for t, n in GREY:
    save(ld(t, 'home'), f'{O}/grey_t{t}_{n}_home_board@3x.png')
print(json.dumps(out))
json.dump(out, open(f'{O}/seam_check.json', 'w'), indent=1)
