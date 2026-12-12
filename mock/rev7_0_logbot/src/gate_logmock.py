#!/usr/bin/env python3
"""rev7.0 LOGbot gates. usage: gate_logmock.py <outdir (run_logmock.py output)> <ref EXT png dir for slot 0 LOGbot home (rev6.8 locked)>
 1. EXT mock A vs the locked LOGbot home EXT (same theme): 0 px outside the art box x99-219 y57-177, every state, 3 themes
 2. EXT mock A slot 0 home render vs the locked rev6.8 reference PNG (f00_p0): 0 px (RGB565-quantised, as gate68)
 3. fidelity (parsed from run_log.json): CYD-parameter copy of the log window / strip drawers == the sim frame, 0 px, every state"""
import sys, json, numpy as np
from PIL import Image
O, REF = sys.argv[1:3]
rd = lambda p, h, w: np.fromfile(p, np.uint8).reshape(h, w, 3)
BX0, BY0, BS = 99, 57, 121
ST = ['all', 'wifi', 'ble', 'sys', 'pause', 'clear', 'save_ok', 'save_empty', 'save_sderr']
rep = {'A_outside_art_box_vs_home': {}, 'A_home_vs_locked_ref_slot0': None, 'fidelity': {}, 'B_vs_home_outside_nothing': 'n/a (full-width readout replaces the EXT frame)'}; ok = True
E5 = np.array([(l << 3) | (l >> 2) for l in range(32)]); E6 = np.array([(l << 2) | (l >> 4) for l in range(64)])
def q565(a):
    o = a.copy()
    for ch, E in ((0, E5), (1, E6), (2, E5)): o[..., ch] = E[np.abs(E[None, :] - a[..., ch].reshape(-1, 1)).argmin(1)].reshape(a.shape[:2])
    return o
for k in (0, 27, 38):
    home = rd(f'{O}/s{k:02d}_home_extA.rgb', 240, 320)
    for s in ST:
        A = rd(f'{O}/s{k:02d}_{s}_extA.rgb', 240, 320)
        d = (A != home).any(2); inside = int(d[BY0:BY0 + BS, BX0:BX0 + BS].sum()); d[BY0:BY0 + BS, BX0:BX0 + BS] = False
        rep['A_outside_art_box_vs_home'][f's{k:02d}_{s}'] = {'outside_px': int(d.sum()), 'changed_inside_box_px': inside}; ok &= int(d.sum()) == 0 and inside > 0
h0 = rd(f'{O}/s00_home_extA.rgb', 240, 320).astype(int); ref = np.array(Image.open(f'{REF}/f00_p0_EXT320x240.png').convert('RGB')).astype(int)
n = int((h0 != q565(ref)).any(2).sum()); rep['A_home_vs_locked_ref_slot0'] = n; ok &= n == 0
for tag, L in json.load(open(f'{O}/run_log.json')).items():
    f = [l for l in L if 'fidelity' in l]
    if f:
        import re
        m = re.search(r'win_px_diff=(\d+) strip_px_diff=(\d+)', f[0]); rep['fidelity'][tag] = [int(m.group(1)), int(m.group(2))]; ok &= m.group(1) == '0' and m.group(2) == '0'
rep['ALL_PASS'] = bool(ok); json.dump(rep, open(f'{O}/gate_logmock.json', 'w'), indent=1)
print('A outside-box px (max over 27 frames):', max(v['outside_px'] for v in rep['A_outside_art_box_vs_home'].values()), '| min changed inside box:', min(v['changed_inside_box_px'] for v in rep['A_outside_art_box_vs_home'].values()))
print('A home slot0 vs locked ref px:', n, '| fidelity frames:', len(rep['fidelity']), 'max diff:', max(max(v) for v in rep['fidelity'].values()), '| ALL_PASS', ok)
