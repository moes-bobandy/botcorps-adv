#!/usr/bin/env python3
import subprocess, os, shutil, json
O = 'frames'; os.makedirs(O, exist_ok=True)
S = ['all','wifi','ble','sys','pause','clear','save_ok','save_empty','save_sderr']
log = {}
def run(tour, tag, env, banner):
    shutil.rmtree('tt', ignore_errors=True); os.makedirs('tt')
    r = subprocess.run(['./logmock70g', tour, 'tt', O, tag, banner], env={**os.environ, 'LG70G': '1', **env}, capture_output=True, text=True)
    assert r.returncode == 0, (tag, r.returncode, r.stderr[-300:])
    log[tag] = [l for l in r.stdout.split('\n') if l.startswith('LOGMOCK')]
for k in ['00','27','38']:
    b = f'../ls70f/out/s{k}_banner.bin'
    for st in S + ['home']:
        for o in [0,160,330,500]:
            env = {'LG_MODE': 'clear', 'LG_OFF': str(o)}
            if st == 'save_sderr': env['LS_NOSD'] = '1'
            run(f'../ls70f/out/s{k}_{st}.txt', f'c{k}_{st}_o{o:03d}', env, b)
    for m in ['deauth','flock','drone','hack']:
        for o in [0,160,330,500]:
            run(f'../ls70f/out/s{k}_all.txt', f'a{k}_{m}_o{o:03d}', {'LG_MODE': m, 'LG_OFF': str(o)}, b)
            # home-screen reference: LOGbot home tour, same clock as the subscreen frame (now=41400)
            run('../ls70g/home_ref.txt' if k == '00' else f'../ls70g/home_ref_{k}.txt', f'h{k}_{m}_o{o:03d}', {'LG_MODE': 'homealert:' + m, 'LG_OFF': str(o), 'LG_NOW': '41400'}, b)
json.dump(log, open('render_log.json', 'w'), indent=1)
print('done', len(log))
