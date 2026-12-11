#!/usr/bin/env python3
"""rev6.8 snapshot gate: the FIRMWARE compositor (gate66 built from this tree's src/live) vs the rev6.7/rev6.8b mock renders (ca0fee9).
usage: gate68.py <gate66 bin> <mock render dir (f{kk}_p{pg}_{EXT320x240,INT240x135}.png)> <outdir> <compose|live> <slots> <pages>
EXT compared in RGB565 (mock face-lead 0.62 shades are RGB888-exact; fw = nearest 565); INT exact."""
import sys, os, subprocess, json, numpy as np
from PIL import Image
G, REF, O, MODE = sys.argv[1:5]
SLOTS = [int(v) for v in sys.argv[5].split(',')]; PAGES = [int(v) for v in sys.argv[6].split(',')]
MOCK = '/tmp/mock/mock'
BOTS = ['LOGbot', 'BOTpheus', 'GIBSONbot', 'CONTROLbot', 'TERMINALbot', 'HACKbot', 'MOGOTCHIbot']
TOUR = open(f'{MOCK}/rev6_4_rollout/src/tour_settled.txt').read().split('\n')
E5 = np.array([(l << 3) | (l >> 2) for l in range(32)]); E6 = np.array([(l << 2) | (l >> 4) for l in range(64)])
def q565(a):
    o = a.copy()
    for ch, E in ((0, E5), (1, E6), (2, E5)): o[..., ch] = E[np.abs(E[None, :] - a[..., ch].reshape(-1, 1)).argmin(1)].reshape(a.shape[:2])
    return o
def with_theme(lines, slot):
    out = []
    for l in lines:
        out.append(l)
        if l.strip() == 'motion 0': out.append(f'controlbot {slot}')
    return out
os.makedirs(O, exist_ok=True); rep = {}; ok = True
for k in SLOTS:
    for pg in PAGES:
        b = BOTS[pg]; tag = f'f{k:02d}_p{pg}'
        i = next(i for i, l in enumerate(TOUR) if l.strip() == f'dump p{pg}_{b}')
        pre = f'{O}/{tag}_settled.txt'; open(pre, 'w').write('\n'.join(with_theme(TOUR[:i + 1], k)) + '\n')
        bt_ = f'{O}/{tag}_bt.txt'; open(bt_, 'w').write('\n'.join(with_theme(open(f'{MOCK}/rev6_4_rollout/src/banner_tours/t_{pg}.txt').read().split('\n'), k)))
        r1 = subprocess.run([G, 'banner', bt_, O, tag], capture_output=True, text=True)
        r2 = subprocess.run([G, MODE, pre, O, tag, f'{O}/{tag}_banner.bin'], capture_output=True, text=True)
        assert r1.returncode == 0 and r2.returncode == 0, (k, pg, r2.stderr[-300:])
        ext = np.fromfile(f'{O}/{tag}_ext.rgb', np.uint8).reshape(240, 320, 3).astype(int)
        itn = np.fromfile(f'{O}/{tag}_int.rgb', np.uint8).reshape(135, 240, 3).astype(int)
        Image.fromarray(ext.astype(np.uint8)).save(f'{O}/{tag}_fw_EXT320x240.png'); Image.fromarray(itn.astype(np.uint8)).save(f'{O}/{tag}_fw_INT240x135.png')
        me = np.array(Image.open(f'{REF}/{tag}_EXT320x240.png').convert('RGB')).astype(int)
        mi = np.array(Image.open(f'{REF}/{tag}_INT240x135.png').convert('RGB')).astype(int)
        n565 = (q565(me) != me).any(2); de = (ext != me).any(2); de565 = (ext != q565(me)).any(2); di = (itn != mi).any(2)
        R = {'ext_diff565': int(de565.sum()), 'ext_raw888': int(de.sum()), 'mock_not565': int(n565.sum()),
             'raw_only_on_not565': bool(not (de & ~n565).any()), 'int_diff': int(di.sum())}
        R['PASS'] = R['ext_diff565'] == 0 and R['int_diff'] == 0 and R['raw_only_on_not565']
        ok &= R['PASS']; rep[tag] = R
        print(f"{tag} {b:12s} EXT565 {R['ext_diff565']:5d} raw {R['ext_raw888']:4d}/{R['mock_not565']:4d} INT {R['int_diff']:5d} {'PASS' if R['PASS'] else 'FAIL'}", flush=True)
rep['ALL_PASS'] = bool(ok); rep['mode'] = MODE
json.dump(rep, open(f'{O}/gate68_{MODE}.json', 'w'), indent=1); print('ALL_PASS', ok)
