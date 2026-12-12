#!/usr/bin/env python3
"""rev7.1b vs rev7.1: 27 awake frames (9 states x slots 0 / 27 / 38). Only the banner interior (x1-318, y4-20) may change.
Checks: EXT outside the interior 0 px (stripes y1-3 / y21-23 and everything else), INT 0 px, and that the interior really changed."""
import numpy as np, json, sys
A, B, O = sys.argv[1:4]   # A = rev7.1 dir (o1), B = rev7.1b dir (o2)
N = ['01_awake','02_stats','03_scanning','04_scanned','05_fed','06_hungry','07_dead','08_dead_stats','09_rehatched']
rep = {}; ok = True
for k in (0, 27, 38):
    for n in N:
        t = f's{k:02d}_{n}'
        a = np.fromfile(f'{A}/{t}_ext.rgb', np.uint8).reshape(240, 320, 3); b = np.fromfile(f'{B}/{t}_ext.rgb', np.uint8).reshape(240, 320, 3)
        m = np.ones((240, 320), bool); m[4:21, 1:319] = False
        out = int(((a != b).any(2) & m).sum()); inn = int(((a != b).any(2) & ~m).sum())
        ia = np.fromfile(f'{A}/{t}_int.rgb', np.uint8); ib = np.fromfile(f'{B}/{t}_int.rgb', np.uint8); di = int((ia != ib).sum())
        rep[t] = {'ext_outside_banner_interior_px': out, 'int_bytes': di, 'interior_px_changed': inn}
        ok &= (out == 0 and di == 0 and inn > 0)
        print(f'{t:22s} EXT outside interior: {out} px   INT: {di}   interior changed: {inn} px')
rep['ALL_PASS'] = bool(ok); json.dump(rep, open(O, 'w'), indent=1); print('ALL_PASS', ok)
