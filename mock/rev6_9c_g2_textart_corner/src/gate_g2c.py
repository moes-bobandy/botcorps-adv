#!/usr/bin/env python3
"""rev6.9c gates: art moved to the top-right corner. Compares new frames vs the plain G2 frame; measures corps / tab / art bboxes and gaps."""
import json, numpy as np
from PIL import Image
O = '/tmp/r67/g2c/out'; B = '/tmp/r67/g2b/out'
T = [18000, 18180, 18275, 18475, 18680, 18875, 19080, 19280, 19480, 19680, 19885, 20085, 24000]
OLD = (239, 83, 318, 164)     # rev6.9/6.9b declared art bbox (incl. cursor)
def bb(mask):
    ys, xs = np.nonzero(mask)
    return None if not len(xs) else [int(xs.min()), int(ys.min()), int(xs.max()), int(ys.max())]
def gap(a, b):
    """px gap between two bboxes (0 = touching, negative = overlap); euclidean-ish: max of axis separations"""
    dx = max(b[0] - a[2] - 1, a[0] - b[2] - 1, 0); dy = max(b[1] - a[3] - 1, a[1] - b[3] - 1, 0)
    return int(max(dx, dy)) if (dx or dy) else 0
rep = {}; ok = True; U = {}
for k in ['00', '27', '38']:
    R = []; Uk = np.zeros((240, 320), bool)
    for t in T:
        new = np.fromfile(f'{O}/c{k}_art_{t}.rgb', np.uint8).reshape(240, 320, 3)
        plain = np.fromfile(f'{O}/c{k}_plain_{t}.rgb', np.uint8).reshape(240, 320, 3)
        oldp = np.fromfile(f'{B}/b{k}_plain_{t}.rgb', np.uint8).reshape(240, 320, 3)
        Image.fromarray(new).save(f'{O}/B9c_s{k}_art_{t}_EXT320x240.png'); Image.fromarray(plain).save(f'{O}/plain_s{k}_{t}_EXT320x240.png')
        d = (new != plain).any(2); Uk |= d
        R.append({'t': t, 'plain_vs_rev69b_plain': int((plain != oldp).any(2).sum()), 'art_bbox': bb(d)})
    U[k] = bb(Uk)
    # reference bboxes from the plain frame
    p = np.fromfile(f'{O}/c{k}_plain_24000.rgb', np.uint8).reshape(240, 320, 3).astype(int); nz = p.sum(2) > 30
    corps_m = np.zeros_like(nz); corps_m[50:62, 150:200] = nz[50:62, 150:200]; corps = bb(corps_m)
    tab_m = np.zeros_like(nz); tab_m[0:14] = nz[0:14]; tab = bb(tab_m)
    title_m = np.zeros_like(nz); title_m[14:62] = nz[14:62]; title = bb(title_m)
    head = None
    fin = (np.fromfile(f'{O}/c{k}_art_24000.rgb', np.uint8).reshape(240, 320, 3) != np.fromfile(f'{O}/c{k}_plain_24000.rgb', np.uint8).reshape(240, 320, 3)).any(2)
    head = bb(fin)
    # new declared bbox = union over frames, padded by 2
    nb = U[k]; NEW = (nb[0] - 2, nb[1] - 2, nb[2] + 2, nb[3] + 2)
    for r, t in zip(R, T):
        new = np.fromfile(f'{O}/c{k}_art_{t}.rgb', np.uint8).reshape(240, 320, 3); plain = np.fromfile(f'{O}/c{k}_plain_{t}.rgb', np.uint8).reshape(240, 320, 3)
        d = (new != plain).any(2)
        for (x0, y0, x1, y1) in (OLD, NEW): d[y0:y1 + 1, x0:x1 + 1] = False
        r['outside_old_union_new_bbox'] = int(d.sum())
        # art pixels overlapping any plain pixel
        r['art_over_plain_px'] = int(((new != plain).any(2) & (plain.sum(2) > 30)).sum())
        ok &= r['outside_old_union_new_bbox'] == 0 and r['plain_vs_rev69b_plain'] == 0 and r['art_over_plain_px'] == 0
    # nearest plain pixel distances to the art union
    pm = nz.copy()
    art_union = Uk
    ay, ax = np.nonzero(art_union); pts = np.stack([ax, ay], 1)
    def mind(mask):
        yy, xx = np.nonzero(mask); q = np.stack([xx, yy], 1)
        # chebyshev distance
        best = 10 ** 6
        for i in range(0, len(q), 200):
            qq = q[i:i + 200]
            dd = np.maximum(np.abs(qq[:, None, 0] - pts[None, :, 0]), np.abs(qq[:, None, 1] - pts[None, :, 1])).min()
            best = min(best, int(dd))
        return best - 1   # gap px between
    corps_m2 = corps_m
    rep[k] = {'frames': R, 'art_union_bbox_all_frames': U[k], 'new_bbox_declared': list(NEW), 'final_head_bbox': head,
              'corps_bbox': corps, 'tab_row_bbox': tab, 'title_block_bbox_y14_61': title,
              'gap_art_to_corps_px': mind(corps_m2), 'gap_art_to_tab_row_px': mind(tab_m), 'gap_art_to_any_plain_px': mind(nz),
              'right_margin_to_x319': 319 - U[k][2], 'clipped_at_right': bool(Uk[:, 319].any())}
    ok &= rep[k]['gap_art_to_corps_px'] >= 2 and rep[k]['gap_art_to_tab_row_px'] >= 2
    print(k, json.dumps({x: rep[k][x] for x in rep[k] if x != 'frames'}))
    print('   outside old U new:', [r['outside_old_union_new_bbox'] for r in R], 'plain same as 6.9b:', [r['plain_vs_rev69b_plain'] for r in R], 'art over plain:', [r['art_over_plain_px'] for r in R])
rep['old_bbox'] = OLD; rep['ALL_PASS'] = bool(ok)
json.dump(rep, open('/tmp/r67/g2c/gate_rev69c.json', 'w'), indent=1); print('ALL_PASS', ok)
