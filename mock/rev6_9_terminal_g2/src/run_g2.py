#!/usr/bin/env python3
"""rev6.9 MOCK: TERMINALbot G2 subscreen on the landscape Adv. mock A (EXT face box + INT G2 controls), mock B (landscape typist + text-art bot)."""
import sys, os, subprocess, json, re, numpy as np
from PIL import Image
G2 = '/tmp/r67/g2/g2mock'; G66 = '/tmp/r67/g2/gate66'; O = '/tmp/r67/g2/out'; MOCK = '/tmp/mock/mock'
os.makedirs(O, exist_ok=True)
TOUR = open(f'{MOCK}/rev6_4_rollout/src/tour_settled.txt').read().split('\n')
def with_theme(lines, slot):
    out = []
    for l in lines:
        out.append(l)
        if l.strip() == 'motion 0': out.append(f'controlbot {slot}')
    return [l for l in out if l.strip()]
def rd(p, h, w): return np.fromfile(p, np.uint8).reshape(h, w, 3)
SLOTS_A = [0, 27, 38, 1]; SLOTS_B = [0, 27, 38]
i4 = next(i for i, l in enumerate(TOUR) if l.strip() == 'dump p4_TERMINALbot')
rep = {'A': {}, 'B': {}}
# ---- TERMINALbot home EXT/INT (rev6.8 compositor) per theme ----
def home(k):
    tag = f'h{k:02d}'
    pre = f'{O}/{tag}_settled.txt'; open(pre, 'w').write('\n'.join(with_theme(TOUR[:i4 + 1], k)) + '\n')
    bt = f'{O}/{tag}_bt.txt'; open(bt, 'w').write('\n'.join(with_theme(open(f'{MOCK}/rev6_4_rollout/src/banner_tours/t_4.txt').read().split('\n'), k)) + '\n')
    assert subprocess.run([G66, 'banner', bt, O, tag], capture_output=True).returncode == 0
    assert subprocess.run([G66, 'compose', pre, O, tag, f'{O}/{tag}_banner.bin'], capture_output=True).returncode == 0
    return rd(f'{O}/{tag}_ext.rgb', 240, 320), rd(f'{O}/{tag}_int.rgb', 135, 240)
def g2tour(k):
    p = f'{O}/g2_{k:02d}.txt'; open(p, 'w').write('\n'.join(with_theme(TOUR[:i4 + 1], k) + ['tap 120 140', 'tick 900']) + '\n'); return p
# ---- silver TERMINALbot face (lv_inside_faces.h ITW_TR_FACE, locked pixels) ----
s = open('/tmp/r67/fw68wt/src/live/lv_inside_faces.h').read()
v = np.array([int(x, 16) for x in re.findall(r'0x[0-9A-Fa-f]+', re.search(r'ITW_TR_FACE\[67\*79\] = \{(.*?)\};', s, re.S).group(1))], np.uint16).reshape(79, 67)
r_, g_, b_ = (v >> 11) & 31, (v >> 5) & 63, v & 31
TR = np.stack([(r_ << 3) | (r_ >> 2), (g_ << 2) | (g_ >> 4), (b_ << 3) | (b_ >> 2)], -1).astype(np.uint8)
CROP = TR[0:56, 5:63]                      # silver face + its black frame (x5..62, y0..55)
FACE = np.repeat(np.repeat(CROP, 2, 0), 2, 1)   # x2 nearest -> 116 x 112
BX0, BY0, BS = 99, 57, 121                 # EXT face box (121 px art box)
def face_box():
    box = np.zeros((BS, BS, 3), np.uint8); oy, ox = (BS - FACE.shape[0]) // 2, (BS - FACE.shape[1]) // 2
    box[oy:oy + FACE.shape[0], ox:ox + FACE.shape[1]] = FACE; return box
HOME = {}
for k in sorted(set(SLOTS_A + SLOTS_B)): HOME[k] = home(k)
# ---- mock A ----
for k in SLOTS_A:
    he, hi = HOME[k]
    ext = he.copy(); ext[BY0:BY0 + BS, BX0:BX0 + BS] = face_box()
    r = subprocess.run([G2, 'int', g2tour(k), O, f'a{k:02d}'], capture_output=True, text=True); assert r.returncode == 0, r.stderr[-300:]
    itn = rd(f'{O}/a{k:02d}_int.rgb', 135, 240)
    Image.fromarray(ext).save(f'{O}/A_s{k:02d}_EXT320x240.png'); Image.fromarray(itn).save(f'{O}/A_s{k:02d}_INT240x135.png')
    Image.fromarray(he).save(f'{O}/home_s{k:02d}_EXT320x240.png'); Image.fromarray(hi).save(f'{O}/home_s{k:02d}_INT240x135.png')
    d = (ext != he).any(2); out = d.copy(); out[BY0:BY0 + BS, BX0:BX0 + BS] = False
    rep['A'][k] = {'ext_px_outside_face_box_vs_home': int(out.sum()), 'ext_px_in_face_box_changed': int(d.sum()),
                   'sim': [l for l in r.stdout.split('\n') if l.startswith('G2')]}
# ---- mock B ----
T = [18000, 18180, 18275, 18475, 18680, 18875, 19080, 19280, 19480, 19680, 19885, 20085, 24000]
BB = (239, 83, 318, 164)   # declared art bbox incl. 1 px bloom (x0, y0, x1, y1 inclusive)
for k in SLOTS_B:
    r = subprocess.run([G2, 'land', g2tour(k), O, f'b{k:02d}', ','.join(map(str, T))], capture_output=True, text=True); assert r.returncode == 0, r.stdout[-500:]
    lines = [l for l in r.stdout.split('\n') if l.startswith('G2LAND t=')]
    R = {'frames': []}; U = np.zeros((240, 320), bool)
    for t, l in zip(T, lines):
        pl = rd(f'{O}/b{k:02d}_plain_{t}.rgb', 240, 320); ar = rd(f'{O}/b{k:02d}_art_{t}.rgb', 240, 320)
        d = (pl != ar).any(2); U |= d; o = d.copy(); o[BB[1]:BB[3] + 1, BB[0]:BB[2] + 1] = False
        rel = int(re.search(r'rel=(\d+)', l).group(1)); ty = int(re.search(r'typing_art=(\d)', l).group(1))
        R['frames'].append({'t': t, 'rel_ms': rel, 'typing': ty, 'px_outside_bbox_vs_plain': int(o.sum()), 'art_px': int(d.sum())})
        Image.fromarray(pl).save(f'{O}/B_s{k:02d}_plain_{t}_EXT320x240.png'); Image.fromarray(ar).save(f'{O}/B_s{k:02d}_art_{t}_EXT320x240.png')
        Image.fromarray(rd(f'{O}/b{k:02d}_cyd_{t}.rgb', 320, 240)).save(f'{O}/cyd_s{k:02d}_{t}_240x320.png')
    ys, xs = np.nonzero(U); R['art_bbox_actual'] = [int(xs.min()), int(ys.min()), int(xs.max()), int(ys.max())]
    # the readout part of the landscape frame vs the CYD original (x < 240, y < 240): same renderer, same instant
    cy = rd(f'{O}/b{k:02d}_cyd_24000.rgb', 320, 240); pl = rd(f'{O}/b{k:02d}_plain_24000.rgb', 240, 320)
    R['landscape_plain_vs_cyd_x0_239_y0_239_px'] = int((cy[:240] != pl[:, :240]).any(2).sum())
    R['landscape_plain_right_strip_x240_319_nonblack_px'] = int((pl[:, 240:] != 0).any(2).sum())
    R['cyd_rows_below_y240_nonblack_px'] = int((cy[240:] != 0).any(2).sum())
    rep['B'][k] = R
rep['B_bbox_declared'] = BB
json.dump(rep, open(f'{O}/g2_report.json', 'w'), indent=1)
for k, a in rep['A'].items(): print('A', k, a['ext_px_outside_face_box_vs_home'], a['ext_px_in_face_box_changed'])
for k, b in rep['B'].items(): print('B', k, b['art_bbox_actual'], [f['px_outside_bbox_vs_plain'] for f in b['frames']], [(f['rel_ms'], f['typing']) for f in b['frames']], b['landscape_plain_vs_cyd_x0_239_y0_239_px'], b['landscape_plain_right_strip_x240_319_nonblack_px'], b['cyd_rows_below_y240_nonblack_px'])
