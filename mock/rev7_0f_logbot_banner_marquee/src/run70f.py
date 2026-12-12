#!/usr/bin/env python3
"""rev7.0 LOGbot subscreen mock runner. usage: run_logmock.py <logmock bin> <gate66 bin> <mock dir (/tmp/mock/mock)> <outdir>"""
import sys, os, subprocess, json, shutil
G, G66, MOCK, O = sys.argv[1:5]
os.environ['LF70F'] = '1'
os.makedirs(O, exist_ok=True)
TOUR = open(f'{MOCK}/rev6_4_rollout/src/tour_settled.txt').read().split('\n')
i0 = next(i for i, l in enumerate(TOUR) if l.strip() == 'dump p0_LOGbot')
def with_theme(lines, slot):
    out = []
    for l in lines:
        out.append(l)
        if l.strip() == 'motion 0': out.append(f'controlbot {slot}')
    return [l for l in out if l.strip()]
ENTER = ['tap 120 150', 'tick 900']
# state -> (extra tour lines after entering, env)   chip taps are the portrait chip centres of LV_LSB_F / LV_LSB_A
STATES = {
    'home':       ([], {}),                       # LOGbot home (no subscreen): the locked chrome reference
    'all':        (ENTER, {}),
    'wifi':       (ENTER + ['tap 105 238', 'tick 30'], {}),
    'ble':        (ENTER + ['tap 140 238', 'tick 30'], {}),
    'sys':        (ENTER + ['tap 177 238', 'tick 30'], {}),
    'pause':      (ENTER + ['tap 70 270', 'tick 300'], {}),
    'clear':      (ENTER + ['tap 120 270', 'tick 30'], {}),
    'save_ok':    (ENTER + ['tap 170 270', 'tick 10'], {}),
    'save_empty': (ENTER + ['tap 120 270', 'tick 10', 'tap 170 270', 'tick 10'], {}),
    'save_sderr': (ENTER + ['tap 170 270', 'tick 10'], {'LS_NOSD': '1'}),
}
SLOTS = [0, 27, 38]
rep = {}
for k in SLOTS:
    bt = f'{O}/s{k:02d}_bt.txt'; open(bt, 'w').write('\n'.join(with_theme(open(f'{MOCK}/rev6_4_rollout/src/banner_tours/t_0.txt').read().split('\n'), k)) + '\n')
    assert subprocess.run([G66, 'banner', bt, O, f's{k:02d}'], capture_output=True).returncode == 0
    for st, (extra, env) in STATES.items():
        tag = f's{k:02d}_{st}'; tour = f'{O}/{tag}.txt'
        open(tour, 'w').write('\n'.join(with_theme(TOUR[:i0 + 1], k) + extra) + '\n')
        tmp = f'{O}/tmp_{tag}'; shutil.rmtree(tmp, ignore_errors=True); os.makedirs(tmp)
        r = subprocess.run([G, tour, tmp, O, tag, f'{O}/s{k:02d}_banner.bin'], capture_output=True, text=True, env={**os.environ, **env})
        assert r.returncode == 0, (tag, r.stdout[-400:], r.stderr[-300:])
        shutil.rmtree(tmp, ignore_errors=True)
        rep[tag] = [l for l in r.stdout.split('\n') if l.startswith('LOGMOCK')]
        print(tag, *rep[tag][:2], sep='\n   ')
json.dump(rep, open(f'{O}/run_log.json', 'w'), indent=1)
