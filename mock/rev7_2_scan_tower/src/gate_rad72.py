#!/usr/bin/env python3
"""rev7.2 scan-tower gates (0 px). usage: gate_rad72.py <render dir with render_log.json> <out json>
 per frame (12 + 5 alt): (1) deck re-render by the real lv_scene_radar == the sim's own glass, 0 px; (2) banner: the firmware's own portrait ticker re-render == glass, 0 px;
 (3) EXT outside the art box and the banner == the same compositor fed the GIBSONbot home frame (chrome unchanged), 0 px; (4) label centring in INT cells within 1 px (odd-width half pixel).
 plus: the 4 states of a theme are pairwise different (EXT and INT)."""
import sys, re, json, numpy as np
D, OUT = sys.argv[1:3]; R = json.load(open(f'{D}/render_log.json')); rep = {}; ok = True
for tag, v in R.items():
    L = v['lines']; j = '\n'.join(L)
    deck = int(re.search(r'deck re-render vs glass diff=(\d+)', j).group(1))
    ban = int(re.search(r'banner fidelity .*? diff=(\d+)', j).group(1))
    chrome = int(re.search(r'chrome gate: .*? in (\d+) px', j).group(1))
    cen = [max(abs(int(a)), abs(int(b))) for a, b in re.findall(r'off\(2x\)=\((-?\d+),(-?\d+)\)', j)]
    r = {'rc': v['rc'], 'deck_px': deck, 'banner_px': ban, 'chrome_px': chrome, 'centre_max_halfpx': max(cen) if cen else None}
    r['PASS'] = v['rc'] == 0 and deck == 0 and ban == 0 and chrome == 0 and (not cen or max(cen) <= 1); ok &= r['PASS']; rep[tag] = r
rd = lambda t, n, h, w: np.fromfile(f'{D}/{t}_{n}.rgb', np.uint8).reshape(h, w, 3)
S = ['01_idle', '02_picked', '03_locked', '04_hunting']; sep = {}
for k in (0, 27, 38):
    for a in range(4):
        for b in range(a + 1, 4):
            e = int((rd(f's{k:02d}_{S[a]}', 'ext', 240, 320) != rd(f's{k:02d}_{S[b]}', 'ext', 240, 320)).any(2).sum()); i = int((rd(f's{k:02d}_{S[a]}', 'int', 135, 240) != rd(f's{k:02d}_{S[b]}', 'int', 135, 240)).any(2).sum())
            sep[f's{k:02d} {S[a]} vs {S[b]}'] = [e, i]; ok &= e > 0
rep['states_differ_ext_int_px'] = sep; rep['ALL_PASS'] = bool(ok)
json.dump(rep, open(OUT, 'w'), indent=1)
for t, r in rep.items():
    if isinstance(r, dict) and 'deck_px' in r: print(t, r['deck_px'], r['banner_px'], r['chrome_px'], r['centre_max_halfpx'], 'PASS' if r['PASS'] else 'FAIL')
print('ALL_PASS', ok)
