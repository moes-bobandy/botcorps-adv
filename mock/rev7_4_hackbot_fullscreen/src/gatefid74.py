#!/usr/bin/env python3
"""rev7.4 portrait gate: LV_DL_FID harness (band widened, spread 1.0, every element where the firmware has it) EXT centre 240 cols x rows 0-239
 vs the PRISTINE v1.2.37 sim glass (no LAND macros) at the same tour end. Usage: gatefid74.py FIDRM PRISTINE_SIM OUT [slots]"""
import subprocess, sys, os, re, importlib.util, numpy as np
FID, PR, OUT = sys.argv[1:4]; slots = [int(x) for x in sys.argv[4].split(',')] if len(sys.argv) > 4 else [0, 27, 38]
os.makedirs(OUT, exist_ok=True)
src = open('/tmp/r74/run74.py').read(); S = eval(src[src.index('S = ['):src.index(']\nonly')+1].split('=',1)[1], {'FT': None, **{}}) if False else None
# reuse the state list by exec'ing run74's definitions without running it
ns = {}; code = src[:src.index('only = os.environ')]; code = code.replace('RM = sys.argv[1]; OUT = sys.argv[2]; slots = [int(x) for x in sys.argv[3].split(\',\')] if len(sys.argv) > 3 else [0, 27, 38]\nos.makedirs(OUT, exist_ok=True)', '')
exec(code, ns); S = ns['S']; BASE = ns['BASE']
from concurrent.futures import ThreadPoolExecutor
def one(a):
    slot, name, body = a; tag = 's%02d_%s' % (slot, name); tour = f'{OUT}/{tag}.txt'
    open(tour, 'w').write(BASE.format(slot=slot) + body)
    open(tour + '.pr', 'w').write(BASE.format(slot=slot) + body + 'dump pr_%s\n' % tag)
    r1 = subprocess.run([FID, tour, OUT, tag], capture_output=True, text=True)
    r2 = subprocess.run([PR, tour + '.pr', OUT, 'x'], capture_output=True, text=True)
    p = np.fromfile(f'{OUT}/pr_{tag}.rgb', np.uint8).reshape(320, 240, 3)[:240]
    e = np.fromfile(f'{OUT}/{tag}_ext.rgb', np.uint8).reshape(240, 320, 3)[:, 40:280]
    d = int((p != e).any(2).sum()); os.remove(f'{OUT}/pr_{tag}.rgb')
    f = [l for l in r1.stdout.splitlines() if 'fidelity' in l]
    return tag, d, r1.returncode, r2.returncode, f[0].split('diff=')[1] if f else None
jobs = [(s, n, b) for s in slots for n, b in S]
tot = 0; bad = []
with ThreadPoolExecutor(6) as ex:
    for tag, d, rc1, rc2, f in ex.map(one, jobs):
        tot += d
        if d or rc1 or rc2 or f != '0': bad.append((tag, d, rc1, rc2, f))
print('frames', len(jobs), 'total differing px vs pristine firmware portrait', tot, 'bad', bad)
