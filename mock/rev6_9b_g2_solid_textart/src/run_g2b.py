#!/usr/bin/env python3
"""rev6.9b gate: new text-art (g2mock_b) vs rev6.9 (committed frames of 49b1f1e). Outside the art bbox: 0 px, every frame, 3 themes."""
import subprocess, json, numpy as np
from PIL import Image
NEW = '/tmp/r67/g2/g2mock_b'; O = '/tmp/r67/g2b/out'; OLD = '/tmp/r67/wt/mock/rev6_9_terminal_g2/frames'
T = [18000, 18180, 18275, 18475, 18680, 18875, 19080, 19280, 19480, 19680, 19885, 20085, 24000]
BB = (239, 83, 318, 164)
rep = {}; ok = True
for k in [0, 27, 38]:
    r = subprocess.run([NEW, 'land', f'/tmp/r67/g2/out/g2_{k:02d}.txt', O, f'b{k:02d}', ','.join(map(str, T))], capture_output=True, text=True)
    assert r.returncode == 0, r.stdout[-400:]
    R = []
    for t in T:
        new = np.fromfile(f'{O}/b{k:02d}_art_{t}.rgb', np.uint8).reshape(240, 320, 3)
        plain = np.fromfile(f'{O}/b{k:02d}_plain_{t}.rgb', np.uint8).reshape(240, 320, 3)
        Image.fromarray(new).save(f'{O}/B9b_s{k:02d}_art_{t}_EXT320x240.png')
        old = np.array(Image.open(f'{OLD}/B_s{k:02d}_art_{t}_EXT320x240.png').convert('RGB'))
        d = (new != old).any(2); o = d.copy(); o[BB[1]:BB[3] + 1, BB[0]:BB[2] + 1] = False
        dp = (plain != np.array(Image.open(f'{OLD}/B_s{k:02d}_plain_24000_EXT320x240.png').convert('RGB'))).any(2) if t == 24000 else None
        dn = (new != plain).any(2); on = dn.copy(); on[BB[1]:BB[3] + 1, BB[0]:BB[2] + 1] = False
        ys, xs = np.nonzero(dn)
        R.append({'t': t, 'outside_bbox_vs_rev69': int(o.sum()), 'changed_inside_bbox_vs_rev69': int(d.sum()),
                  'outside_bbox_vs_plain': int(on.sum()), 'plain_final_vs_rev69_plain': None if dp is None else int(dp.sum()),
                  'new_art_bbox': [int(xs.min()), int(ys.min()), int(xs.max()), int(ys.max())] if len(xs) else None})
        ok &= o.sum() == 0 and on.sum() == 0 and (dp is None or dp.sum() == 0)
    rep[k] = R
    print(k, 'outside vs rev6.9:', [f['outside_bbox_vs_rev69'] for f in R], 'outside vs plain:', [f['outside_bbox_vs_plain'] for f in R],
          'union bbox last:', R[-1]['new_art_bbox'], 'plain final vs rev69:', R[-1]['plain_final_vs_rev69_plain'])
rep['bbox'] = BB; rep['ALL_PASS'] = bool(ok)
json.dump(rep, open('/tmp/r67/g2b/gate_rev69b.json', 'w'), indent=1); print('ALL_PASS', ok)
