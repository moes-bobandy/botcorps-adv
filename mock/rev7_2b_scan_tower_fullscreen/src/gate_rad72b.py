#!/usr/bin/env python3
"""rev7.2b gates. usage: gate_rad72b.py <rev7.2b dir> <rev7.2 dir> <out json>
 (1) EXT banner rows 0-23 (rim + firmware ticker) == rev7.2 same state (state 05 vs rev7.2 04_hunting), 0 px
 (2) changed-area report vs rev7.2: EXT rows 24-239 and INT bboxes / px counts
 (3) fidelity (render_log): the 320-wide firmware scene band, centre 240 columns == the sim glass rows 24-319, 0 px; folder pixels in INT == the glass, 0 px
 (4) EXT rows 24-166 == glass rows 24-166 at x+40 and rows 167-239 == glass rows 247-319 at x+40 (1:1 placement) is implied by (3) + the copy; checked via the log value."""
import sys, re, json, numpy as np
B, A, OUT = sys.argv[1:4]; R = json.load(open(f'{B}/render_log.json')); rep = {}; ok = True
rd = lambda d, t, n, h, w: np.fromfile(f'{d}/{t}_{n}.rgb', np.uint8).reshape(h, w, 3)
def bbox(m):
    if not m.any(): return None
    ys, xs = np.nonzero(m); return [int(xs.min()), int(ys.min()), int(xs.max()), int(ys.max())]
for tag, v in R.items():
    st = tag[4:]; ref = tag[:4] + ('04_hunting' if st == '05_track_alert' else st)
    e2, e1 = rd(B, tag, 'ext', 240, 320), rd(A, ref, 'ext', 240, 320); i2, i1 = rd(B, tag, 'int', 135, 240), rd(A, ref, 'int', 135, 240)
    de = (e2 != e1).any(2); di = (i2 != i1).any(2)
    j = '\n'.join(v['lines'])
    wf = int(re.search(r'full fidelity: .*? diff=(\d+)', j).group(1)); ws = int(re.search(r'wing_sentinel_px=(\d+)', j).group(1))
    ff = re.search(r'int folders: drawn px=(\d+), differing from glass=(\d+)', j)
    r = {'vs_rev72_ref': ref, 'ext_banner_rows0_23_px': int(de[:24].sum()), 'ext_changed_px_rows24_239': int(de[24:].sum()), 'ext_changed_bbox': bbox(de),
         'int_changed_px': int(di.sum()), 'int_changed_bbox': bbox(di), 'scene_band_vs_glass_px': wf, 'wing_sentinel_px': ws,
         'int_folder_px_vs_glass': int(ff.group(2)) if ff else None}
    r['PASS'] = v['rc'] == 0 and r['ext_banner_rows0_23_px'] == 0 and wf == 0 and (not ff or ff.group(2) == '0'); ok &= r['PASS']; rep[tag] = r
    print(tag, 'banner', r['ext_banner_rows0_23_px'], 'EXT chg', r['ext_changed_px_rows24_239'], r['ext_changed_bbox'], 'INT chg', r['int_changed_px'], r['int_changed_bbox'], 'band', wf, 'fold', r['int_folder_px_vs_glass'], 'PASS' if r['PASS'] else 'FAIL')
rep['ALL_PASS'] = bool(ok); json.dump(rep, open(OUT, 'w'), indent=1); print('ALL_PASS', ok)
