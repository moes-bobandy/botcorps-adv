#!/usr/bin/env python3
"""rev7.0 regression gate: rev6.9c G2 (landscape typist + text-art bot) re-rendered from THIS tree vs the committed rev6.9c frames. 0 px expected.
usage: gate_g2_regress.py <g2mock bin> <mock dir> <outdir> <committed frames dir (mock/rev6_9c_g2_textart_corner/frames)>"""
import sys, os, subprocess, json, numpy as np
from PIL import Image
G2, MOCK, O, FR = sys.argv[1:5]; os.makedirs(O, exist_ok=True)
TOUR = open(f'{MOCK}/rev6_4_rollout/src/tour_settled.txt').read().split('\n')
i4 = next(i for i, l in enumerate(TOUR) if l.strip() == 'dump p4_TERMINALbot')
def with_theme(lines, slot):
    out = []
    for l in lines:
        out.append(l)
        if l.strip() == 'motion 0': out.append(f'controlbot {slot}')
    return [l for l in out if l.strip()]
T = [18000, 18180, 18275, 18475, 18680, 18875, 19080, 19280, 19480, 19680, 19885, 20085, 24000]
rep = {}; ok = True
for k in (0, 27, 38):
    tour = f'{O}/g2_{k:02d}.txt'; open(tour, 'w').write('\n'.join(with_theme(TOUR[:i4 + 1], k) + ['tap 120 140', 'tick 900']) + '\n')
    r = subprocess.run([G2, 'land', tour, O, f'c{k:02d}', ','.join(map(str, T))], capture_output=True, text=True); assert r.returncode == 0, r.stdout[-300:]
    R = []
    for t in T:
        new = np.fromfile(f'{O}/c{k:02d}_art_{t}.rgb', np.uint8).reshape(240, 320, 3)
        ref = np.array(Image.open(f'{FR}/B9c_s{k:02d}_art_{t}_EXT320x240.png').convert('RGB'))
        R.append(int((new != ref).any(2).sum()))
    rep[f's{k:02d}'] = R; ok &= not any(R)
    print(f's{k:02d} px diff per frame:', R)
rep['ALL_PASS'] = bool(ok); json.dump(rep, open(f'{O}/gate_g2_regress.json', 'w'), indent=1); print('ALL_PASS', ok)
