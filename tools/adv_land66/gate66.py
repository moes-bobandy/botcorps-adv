#!/usr/bin/env python3
"""Pixel gate: firmware compositor (gate66 = sim_live + src/live/lv_land66.h) vs the LOCKED rev6.6 mock frames.
usage: gate66.py <gate66 bin> <mock_dir> <outdir>. EXT compared as RGB888 of the RGB565 glass; the mock's 160 face-lead shade px
(0.62 x ink in RGB888, not representable in RGB565) are compared after nearest-565 quantisation and reported separately."""
import sys, os, subprocess, json, numpy as np
from PIL import Image
G, M, O = sys.argv[1:4]
MODE = sys.argv[4] if len(sys.argv) > 4 else 'compose'   # compose | live
BOTS = ['LOGbot', 'BOTpheus', 'GIBSONbot', 'CONTROLbot', 'TERMINALbot', 'HACKbot', 'MOGOTCHIbot']
os.makedirs(O, exist_ok=True)
tour = open(f'{M}/rev6_4_rollout/src/tour_settled.txt').read().split('\n')
E5 = np.array([(l << 3) | (l >> 2) for l in range(32)]); E6 = np.array([(l << 2) | (l >> 4) for l in range(64)])
def q565(a):
    o = a.copy()
    for ch, E in ((0, E5), (1, E6), (2, E5)): o[..., ch] = E[np.abs(E[None, :] - a[..., ch].reshape(-1, 1)).argmin(1)].reshape(a.shape[:2])
    return o
rep = {}; ok_all = True
for pg, b in enumerate(BOTS):
    k = next(i for i, l in enumerate(tour) if l.strip() == f'dump p{pg}_{b}')
    pre = f'{O}/settled_p{pg}.txt'; open(pre, 'w').write('\n'.join(tour[:k + 1]) + '\n')
    r1 = subprocess.run([G, 'banner', f'{M}/rev6_4_rollout/src/banner_tours/t_{pg}.txt', O, f'p{pg}'], capture_output=True, text=True)
    r2 = subprocess.run([G, MODE, pre, O, f'p{pg}', f'{O}/p{pg}_banner.bin'], capture_output=True, text=True)
    g1 = [l for l in r1.stdout.split('\n') if l.startswith('GATE66')]; g2 = [l for l in r2.stdout.split('\n') if 'GATE66' in l or l.startswith('  ')]
    assert r1.returncode == 0 and r2.returncode == 0, (r1.returncode, r2.returncode, r2.stderr[-500:])
    ext = np.fromfile(f'{O}/p{pg}_ext.rgb', np.uint8).reshape(240, 320, 3).astype(int)
    itn = np.fromfile(f'{O}/p{pg}_int.rgb', np.uint8).reshape(135, 240, 3).astype(int)
    me = np.array(Image.open(f'{M}/rev6_6/ext_1x/{b}_rev6_6_marquee2_EXT320x240.png').convert('RGB')).astype(int)
    mi = np.array(Image.open(f'{M}/rev6_6/int_1x/{b}_rev6_6_INT240x135.png').convert('RGB')).astype(int)
    Image.fromarray(ext.astype(np.uint8)).save(f'{O}/{b}_fw_EXT320x240.png'); Image.fromarray(itn.astype(np.uint8)).save(f'{O}/{b}_fw_INT240x135.png')
    n565 = ((q565(me) != me).any(2))
    de = (ext != me).any(2); de565 = (ext != q565(me)).any(2)
    di = (itn != mi).any(2)
    R = {'ext_px_diff_raw888': int(de.sum()), 'ext_px_not_565_in_mock': int(n565.sum()), 'ext_px_diff_after_565': int(de565.sum()),
         'ext_raw_diff_only_on_not565_px': bool(not (de & ~n565).any()), 'int_px_diff': int(di.sum()),
         'banner_diff': int(de[1:24, 1:319].sum()), 'face_window_diff': int(de565[46:194, 86:234].sum()),
         'sim': g1 + g2}
    R['PASS'] = R['ext_px_diff_after_565'] == 0 and R['int_px_diff'] == 0 and R['ext_raw_diff_only_on_not565_px']
    if de565.any():
        ys, xs = np.nonzero(de565); R['ext_bbox'] = [int(xs.min()), int(ys.min()), int(xs.max()), int(ys.max())]
    if di.any():
        ys, xs = np.nonzero(di); R['int_bbox'] = [int(xs.min()), int(ys.min()), int(xs.max()), int(ys.max())]
    ok_all &= R['PASS']; rep[b] = R
    print(f"{pg} {b:12s} EXT diff565={R['ext_px_diff_after_565']:6d} (raw888 {R['ext_px_diff_raw888']}, not565 {R['ext_px_not_565_in_mock']})  INT diff={R['int_px_diff']:6d}  {'PASS' if R['PASS'] else 'FAIL'}")
rep['ALL_PASS'] = bool(ok_all)
rep['mode'] = MODE
json.dump(rep, open(f'{O}/gate66_report_{MODE}.json', 'w'), indent=1)
print('ALL_PASS', ok_all)
