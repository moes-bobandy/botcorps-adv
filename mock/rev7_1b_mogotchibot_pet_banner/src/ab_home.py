#!/usr/bin/env python3
"""All 7 home pages x 3 themes (slots 0, 27, 38), compose + live: patched gate66 (rev7.1 tree) vs the locked rev7.0h gate66 (tree70), raw RGB, 0 px expected."""
import subprocess, os, sys, json, numpy as np
NEW, OLD, O = sys.argv[1:4]; os.makedirs(O, exist_ok=True)
MOCK = '/tmp/mock/mock'
TOUR = open(f'{MOCK}/rev6_4_rollout/src/tour_settled.txt').read().split('\n')
BOTS = ['LOGbot','BOTpheus','GIBSONbot','CONTROLbot','TERMINALbot','HACKbot','MOGOTCHIbot']
rep = {}; ok = True
for k in (0, 27, 38):
    for pg, b in enumerate(BOTS):
        i = next(i for i, l in enumerate(TOUR) if l.strip() == f'dump p{pg}_{b}')
        lines = []
        for l in TOUR[:i+1]:
            lines.append(l)
            if l.strip() == 'motion 0': lines.append(f'controlbot {k}')
        tour = f'{O}/t_{k:02d}_{pg}.txt'; open(tour, 'w').write('\n'.join(lines) + '\n')
        for mode in ('compose', 'live'):
            res = {}
            for nm, G in (('new', NEW), ('old', OLD)):
                d = f'{O}/{nm}'; os.makedirs(d, exist_ok=True)
                r = subprocess.run([G, 'banner', f'{MOCK}/rev6_4_rollout/src/banner_tours/t_{pg}.txt', d, f'b{k}_{pg}'], capture_output=True, text=True); assert r.returncode == 0
                r = subprocess.run([G, mode, tour, d, f'h{k}_{pg}_{mode}', f'{d}/b{k}_{pg}_banner.bin'], capture_output=True, text=True); assert r.returncode == 0, r.stdout[-200:]
                res[nm] = (np.fromfile(f'{d}/h{k}_{pg}_{mode}_ext.rgb', np.uint8), np.fromfile(f'{d}/h{k}_{pg}_{mode}_int.rgb', np.uint8))
            de = int((res['new'][0] != res['old'][0]).sum()); di = int((res['new'][1] != res['old'][1]).sum())
            rep[f's{k:02d}_p{pg}_{mode}'] = [de, di]; ok &= (de == 0 and di == 0)
            print(f's{k:02d} p{pg} {b:12s} {mode:7s} EXT bytes diff {de}  INT bytes diff {di}')
rep['ALL_PASS'] = bool(ok); json.dump(rep, open(f'{O}/ab_home.json', 'w'), indent=1); print('ALL_PASS', ok)
