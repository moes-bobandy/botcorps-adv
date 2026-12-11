#!/usr/bin/env python3
"""rev6.7 MOCK: per-theme EXT chrome template (320x240), built from the REAL v1.2.37 renderer output for that theme.
 theme-dependent chrome = (a) portrait copies: pin columns, bottom frame, banner edge columns, chip row (chrome_map.src_map, verified 0 px vs rev6.6 at VAPOR)
                          (b) the 20 face leads + their 1 px 0.62 shade: ink = lv_cb_reink(role 4) of the selected theme (leadink probe)
 theme-independent (asserted over all themes): plate colour, bezel ring, face-window rim + black border, black base."""
import sys, re, numpy as np
from PIL import Image
sys.path.insert(0, '/tmp/r67/src')
from chrome_map import src_map
VAPOR_EXT = '/tmp/mock/mock/rev6_6/ext_1x/CONTROLbot_rev6_6_marquee2_EXT320x240.png'
SMP = src_map()
LEAD_BOXES = []   # (side, idx, x0, y0, x1, y1) inclusive
for i in range(5):
    o = 109 + 25 * i
    LEAD_BOXES.append(('T', i, o, 37, o + 1, 44)); LEAD_BOXES.append(('B', i, o, 195, o + 1, 202))
    y = 69 + 25 * i
    LEAD_BOXES.append(('L', i, 77, y, 84, y + 1)); LEAD_BOXES.append(('R', i, 235, y, 242, y + 1))
def shade(c): return tuple(int(round(v * 0.62)) for v in c)
def parse_leadink(line):
    d = {}
    for m in re.finditer(r'([TBS])(\d+):(\d+),(\d+),(\d+)', line): d[(m.group(1), int(m.group(2)))] = (int(m.group(3)), int(m.group(4)), int(m.group(5)))
    return {'T': [d[('T', 74)]] * 5, 'B': [d[('B', 215)]] * 5, 'L': [d[('S', 97 + 23 * i)] for i in range(5)], 'R': [d[('S', 97 + 23 * i)] for i in range(5)]}
def lead_ink_vapor():
    return parse_leadink('T74:156,138,239 B215:165,134,239 S97:189,121,231 S120:222,101,222 S143:255,40,206 S166:239,85,222 S189:206,109,231')
def build(P, ink, vapor=None):
    """P: 320x240x3 portrait CONTROLbot page under the theme; ink: dict side->5 rgb; returns 240x320x3 uint8 template (banner interior = vapor)"""
    V = np.array(Image.open(VAPOR_EXT).convert('RGB')) if vapor is None else vapor
    sy, sx = SMP; m = sy >= 0
    T = V.copy()
    T[m] = P[sy[m], sx[m]]
    # chip-row source pixels are overdrawn by the plate in x69-250 y207-210: those are plate constants, restore from vapor
    plate = np.zeros((240, 320), bool); plate[29:211, 69:251] = True
    T[plate] = V[plate]
    iv = lead_ink_vapor()
    for side, i, x0, y0, x1, y1 in LEAD_BOXES:
        a, b = iv[side][i], ink[side][i]
        blk = V[y0:y1 + 1, x0:x1 + 1]
        ma = (blk == np.array(a)).all(2); mb = (blk == np.array(shade(a))).all(2)
        assert (ma | mb).all(), (side, i)
        out = blk.copy(); out[ma] = b; out[mb] = shade(b)
        T[y0:y1 + 1, x0:x1 + 1] = out
    return T
E5 = np.array([(l << 3) | (l >> 2) for l in range(32)]); E6 = np.array([(l << 2) | (l >> 4) for l in range(64)])
def to565(T):
    """RGB888 -> uint16 RGB565; exact where the value round-trips, else the NEAREST 565 level (lead-shade pixels)"""
    near = lambda v, E: np.abs(E[None, :] - v.reshape(-1, 1)).argmin(1).reshape(v.shape)
    r, g, b = near(T[..., 0].astype(int), E5), near(T[..., 1].astype(int), E6), near(T[..., 2].astype(int), E5)
    return ((r << 11) | (g << 5) | b).astype(np.uint16)
def expand(u):
    r, g, b = (u >> 11) & 31, (u >> 5) & 63, u & 31
    return np.stack([(r << 3) | (r >> 2), (g << 2) | (g >> 4), (b << 3) | (b >> 2)], -1).astype(np.uint8)
if __name__ == '__main__':
    # self-test: VAPOR reproduces the rev6.6 EXT outside the banner interior
    P = np.fromfile('/tmp/r67/ptr/p3_00.rgb', np.uint8).reshape(320, 240, 3)
    T = build(P, lead_ink_vapor()); V = np.array(Image.open(VAPOR_EXT).convert('RGB'))
    d = (T != V).any(2); print('VAPOR template vs rev6.6 EXT diff px:', int(d.sum()))
