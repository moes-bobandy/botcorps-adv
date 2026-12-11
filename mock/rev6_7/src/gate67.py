#!/usr/bin/env python3
"""rev6.7 MOCK harness: themed EXT chrome + real compositor frames (gate66 harness with a per-theme template)."""
import sys, os, subprocess, json, numpy as np
from PIL import Image
sys.path.insert(0, '/tmp/r67/src')
import build_tpl as bt
MOCK = '/tmp/mock/mock'
BOTS = ['LOGbot', 'BOTpheus', 'GIBSONbot', 'CONTROLbot', 'TERMINALbot', 'HACKbot', 'MOGOTCHIbot']
TOUR = open(f'{MOCK}/rev6_4_rollout/src/tour_settled.txt').read().split('\n')
def with_theme(lines, slot):
    out = []
    for l in lines:
        out.append(l)
        if l.strip() == 'motion 0' and slot is not None: out.append(f'controlbot {slot}')
    return out
def leadinks(leadbin, slots):
    r = subprocess.run([leadbin, str(min(slots)), str(max(slots))], capture_output=True, text=True).stdout
    res = {}
    for l in r.split('\n'):
        if l.startswith('SLOT '):
            k = int(l.split()[1]); res[k] = bt.parse_leadink(l)
    return res
def portrait(sim, slot, outdir, tag):
    t = f'{outdir}/{tag}_pt.txt'; open(t, 'w').write(f'tick 80\nmotion 0\ncontrolbot {slot}\npage 3\ntick 400\ndump {tag}_p3\n')
    subprocess.run([sim, t, outdir], capture_output=True)
    return np.fromfile(f'{outdir}/{tag}_p3.rgb', np.uint8).reshape(320, 240, 3)
def frames(G, slot, pages, outdir, tag, tplbin=None):
    """run the real renderer + compositor for the given pages under theme slot; returns {page: (ext888, int888)}"""
    os.makedirs(outdir, exist_ok=True); env = dict(os.environ)
    if tplbin: env['G66_TPL'] = tplbin
    res = {}
    for pg in pages:
        b = BOTS[pg]
        k = next(i for i, l in enumerate(TOUR) if l.strip() == f'dump p{pg}_{b}')
        pre = f'{outdir}/{tag}_settled_p{pg}.txt'; open(pre, 'w').write('\n'.join(with_theme(TOUR[:k + 1], slot)) + '\n')
        bt_ = f'{outdir}/{tag}_bt_{pg}.txt'; open(bt_, 'w').write('\n'.join(with_theme(open(f'{MOCK}/rev6_4_rollout/src/banner_tours/t_{pg}.txt').read().split('\n'), slot)))
        pfx = f'{tag}_p{pg}'
        r1 = subprocess.run([G, 'banner', bt_, outdir, pfx], capture_output=True, text=True, env=env)
        r2 = subprocess.run([G, 'compose', pre, outdir, pfx, f'{outdir}/{pfx}_banner.bin'], capture_output=True, text=True, env=env)
        assert r1.returncode == 0 and r2.returncode == 0, (r1.returncode, r2.returncode, r2.stderr[-300:])
        ext = np.fromfile(f'{outdir}/{pfx}_ext.rgb', np.uint8).reshape(240, 320, 3)
        itn = np.fromfile(f'{outdir}/{pfx}_int.rgb', np.uint8).reshape(135, 240, 3)
        res[pg] = (ext, itn)
    return res
