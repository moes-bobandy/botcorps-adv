#!/usr/bin/env python3
"""rev7.1 gates specific to the MOGOTCHIbot awake frames (3 themes, 9 states):
 (1) EXT outside the 148 px face window and the banner interior == the home page-6 EXT of the same theme (pins, frame, strips): 0 px
 (2) banner stripes (EXT y1-3, y21-23) == the stock home banner of the same tour with the pet left asleep, same sim time: 0 px (states 01 02 06 07 08)
 (3) the LOGbot subscreen marquee does not appear: stock banner text (stripes source) contains no 'SD OK' / 'HEAP'. (the interior is the pet banner; its content is checked in gate_fidelity71b.py)"""
import numpy as np, subprocess, os, sys, json
D, HOME, O = sys.argv[1:4]; os.makedirs(O, exist_ok=True)
R = json.load(open(f'{D}/render_log.json'))
rep = {}; ok = True
STILL = {'01_awake': 'tick 60\n', '02_stats': 'tick 60\ntick 40\n', '06_hungry': 'tick 60\nskip 190000\ntick 3\n', '07_dead': 'tick 60\nskip 400000\ntick 3\n', '08_dead_stats': 'tick 60\nskip 400000\ntick 3\ntick 40\n', '09_rehatched': None}
for k in (0, 27, 38):
    home = np.fromfile(f'{HOME}/h{k}_6_compose_ext.rgb', np.uint8).reshape(240, 320, 3)
    m = np.ones((240, 320), bool); m[46:194, 86:234] = False; m[1:24, 1:319] = False   # outside face window, outside banner interior
    for n in ['01_awake','02_stats','03_scanning','04_scanned','05_fed','06_hungry','07_dead','08_dead_stats','09_rehatched']:
        t = f's{k:02d}_{n}'
        e = np.fromfile(f'{D}/{t}_ext.rgb', np.uint8).reshape(240, 320, 3)
        d1 = int(((e != home).any(2) & m).sum())
        txt = R[t]['banner'][0]
        marq = ('SD OK' in txt) or ('HEAP' in txt)
        d2 = None
        if STILL.get(n) is not None:
            base = open(f'{D}/{t}.txt').read().split('tap 120 145')[0]   # tour up to the wake tap: pet asleep
            st = base + STILL[n]
            p = f'{O}/still_{t}.txt'; open(p, 'w').write(st)
            subprocess.run([sys.argv[4], 'banner', p, O, f'still_{t}'], capture_output=True)
            a = np.fromfile(f'{D}/{t}_banner.bin', np.uint16).reshape(23, 318); b = np.fromfile(f'{O}/still_{t}_banner.bin', np.uint16).reshape(23, 318)
            st_rows = [0, 1, 2, 20, 21, 22]   # EXT y1-3 and y21-23 (band starts at y1)
            d2 = int((a[st_rows] != b[st_rows]).sum())
        rep[t] = {'outside_window_vs_home_p6_px': d1, 'banner_vs_still_home_bytes': d2, 'marquee_text_in_banner': marq}
        ok &= (d1 == 0 and not d2 and not marq)
        print(f'{t:22s} outside-window vs home p6: {d1} px   stripes y1-3 / y21-23 vs stock banner: {d2}   LOG marquee text: {marq}')
rep['ALL_PASS'] = bool(ok); json.dump(rep, open(f'{O}/gate_awake.json', 'w'), indent=1); print('ALL_PASS', ok)
