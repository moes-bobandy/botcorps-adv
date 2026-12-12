#!/usr/bin/env python3
"""rev7.1b banner fidelity: the landscape pet banner (EXT, rows 4-20, 318 px) vs the firmware's own portrait pet banner (the real sim frame, rows 1-23, 238 px) at the SAME sim tick,
captured in the 'hold' phase of the 2.1 s loop (firmware phase, no override). Compared as ink masks (pixels darker than the LCD well), shifted by the layout offsets:
 left block (HUN + hearts): portrait (x, y) -> (x, y+3); right block (DIS + bar): portrait (x, y) -> (x+80, y+3); message: portrait (x, y) -> (x+40, y) (the 14 px text sits on rows 5-18 in both).
Pass = identical bitmaps (0 px)."""
import numpy as np, subprocess, os, sys, json
G, O = sys.argv[1:3]; os.makedirs(O, exist_ok=True)
BASE = "tick 80\nmotion 0\ncontrolbot {s}\npage 6\ntick 60\ntap 120 145\n"
ST = {'awake': "tick 20\n", 'scanning': "tick 20\ntap 83 239\ntick 10\n", 'hungry': "skip 189510\ntick 3\n", 'dead': "skip 399510\ntick 3\n"}
def ink_mask(img, rows, cols):
    r = img[rows[0]:rows[1], cols[0]:cols[1]].astype(int); return r.sum(2) < 250   # LCD well is light grey-green (sum > 400); ink / border are dark
rep = {}; ok = True
for s in (0, 27, 38):
    for n, body in ST.items():
        t = f'f{s:02d}_{n}'; p = f'{O}/{t}.txt'; open(p, 'w').write(BASE.format(s=s) + body + f'dump {t}_pf\n')
        r1 = subprocess.run([G, 'banner', p, O, t], capture_output=True, text=True)
        r2 = subprocess.run([G, 'compose', p, O, t, f'{O}/{t}_banner.bin'], capture_output=True, text=True); assert r2.returncode == 0
        pf = np.fromfile(f'{O}/{t}_pf.rgb', np.uint8).reshape(320, 240, 3); ex = np.fromfile(f'{O}/{t}_ext.rgb', np.uint8).reshape(240, 320, 3)
        res = {}
        # left block: HUN text + hearts, portrait rows 4..15 (y0+3 .. y0+14), x 2..30
        a = ink_mask(pf, (4, 16), (2, 31)); b = ink_mask(ex, (7, 19), (2, 31)); res['left'] = [int((a != b).sum()), int(a.sum())]
        # right block: DIS + bar, portrait x 192..236
        a = ink_mask(pf, (4, 16), (190, 237)); b = ink_mask(ex, (7, 19), (270, 317)); res['right'] = [int((a != b).sum()), int(a.sum())]
        # message: inside the portrait clip window x 31..188, rows 3..21; bbox-aligned
        a = ink_mask(pf, (3, 22), (31, 189)); ys, xs = np.nonzero(a)
        if len(xs):
            y0, y1, x0, x1 = ys.min(), ys.max(), xs.min(), xs.max(); pa = a[y0:y1 + 1, x0:x1 + 1]
            bm = ink_mask(ex, (4, 21), (31, 269)); ys2, xs2 = np.nonzero(bm)
            # same-size crop at the landscape position the layout predicts: x + 40, y + 2
            cx, cy = 31 + x0 + 40, 3 + y0
            pb = ink_mask(ex, (cy, cy + pa.shape[0]), (cx, cx + pa.shape[1]))
            res['message'] = [int((pa != pb).sum()), int(pa.sum()), [int(31 + x0), int(3 + y0), int(pa.shape[1]), int(pa.shape[0])]]
            res['message_rows_portrait_vs_land'] = [int(3 + y0), int(3 + y1), int(4 + ys2.min()), int(4 + ys2.max())]
        else: res['message'] = [0, 0, None]
        res['pass'] = res['left'][0] == 0 and res['right'][0] == 0 and res['message'][0] == 0 and res['left'][1] > 0 and res['right'][1] > 0
        ok &= res['pass']; rep[t] = res; print(t, res)
rep['ALL_PASS'] = bool(ok); json.dump(rep, open(f'{O}/gate_fidelity71b.json', 'w'), indent=1); print('ALL_PASS', ok)
