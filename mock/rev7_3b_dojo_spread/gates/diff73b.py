import numpy as np, glob, os, json, sys
A = sys.argv[1]; B = sys.argv[2]   # A = rev7.3b, B = rev7.3
L = lambda p, h, w: np.fromfile(p, np.uint8).reshape(h, w, 3).astype(int)
base = json.load(open('/tmp/r73b/base.json')); cur = json.load(open('/tmp/r73b/s_1.154.json')); old = json.load(open('/tmp/r73b/s_1.3333333.json'))
res = {}; bad_total = 0; intbad = 0
for f in sorted(glob.glob(B + '/s*_ext.rgb')):
    tag = os.path.basename(f)[:-8]
    a = L(f'{A}/{tag}_ext.rgb', 240, 320); b = L(f, 240, 320)
    ia = L(f'{A}/{tag}_int.rgb', 135, 240); ib = L(f.replace('_ext', '_int'), 135, 240)
    di = int((ia != ib).any(2).sum()); intbad += di
    d = (a != b).any(2)
    # pillar regions: union of boxes (with 3 px margin for shadow/outline) of rev7.3 and rev7.3b pillar extents, over the pillar's vertical span
    mask = np.zeros((240, 320), bool)
    for src in (old, cur):
        pass
    # vertical spans from geometry not stored; use full height rows 24..239 but restrict x to pillar boxes
    boxes = []
    for src in (old[tag], cur[tag]):
        for i, (lo, hi) in src.items():
            boxes.append((lo, hi))
    for lo, hi in boxes:
        mask[:, max(lo - 6, 0):min(hi + 7, 320)] = True
    # also include spread-1 boxes
    for i, (lo, hi) in base[tag].items():
        mask[:, max(lo - 6, 0):min(hi + 7, 320)] = True
    outside = d & ~mask
    ys, xs = np.where(d)
    bb = [int(xs.min()), int(ys.min()), int(xs.max()), int(ys.max())] if len(xs) else None
    banner = int(d[:24].sum())
    res[tag] = dict(changed_px=int(d.sum()), bbox_x0y0x1y1=bb, int_diff=di, banner_diff=banner, changed_outside_pillar_regions=int(outside.sum()))
    bad_total += int(outside.sum())
    if outside.any():
        oy, ox = np.where(outside); print('OUTSIDE', tag, ox.min(), ox.max(), oy.min(), oy.max(), int(outside.sum()))
json.dump(res, open(sys.argv[3], 'w'), indent=1)
for k, v in res.items(): print(k, v)
print('frames', len(res), 'INT diff total', intbad, 'outside pillar regions total', bad_total)
