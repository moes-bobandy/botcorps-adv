#!/usr/bin/env python3
"""Measure the empty eye squares of the rev6.9b text-art face: largest all-black axis-aligned rectangles fully inside the head
body (x243-313, y91-161), and check W == H and mirror symmetry about the head centre x = 278."""
import sys, json, numpy as np
def load(p): return np.fromfile(p, np.uint8).reshape(240, 320, 3).astype(int) if p.endswith('.rgb') else np.array(__import__('PIL.Image').Image.open(p).convert('RGB')).astype(int)
def max_black_rects(black, x0, y0, x1, y1, minarea=60):
    H = y1 - y0 + 1; W = x1 - x0 + 1; B = black[y0:y1 + 1, x0:x1 + 1]
    rects = []
    for a in range(H):
        col = np.ones(W, bool)
        for b in range(a, H):
            col &= B[b]
            c = 0
            for i in range(W + 1):
                if i < W and col[i]: c += 1
                else:
                    if c and (b - a + 1) * c >= minarea: rects.append((x0 + i - c, y0 + a, x0 + i - 1, y0 + b))
                    c = 0
    # keep maximal rectangles (not contained in another)
    out = []
    for r in rects:
        if not any(o != r and o[0] <= r[0] and o[1] <= r[1] and o[2] >= r[2] and o[3] >= r[3] for o in rects): out.append(r)
    return sorted(set(out))
res = {}
for p in sys.argv[1:]:
    a = load(p); black = (a.sum(2) < 30)
    rs = [r for r in max_black_rects(black, 243, 91, 313, 161) if r[2] - r[0] + 1 >= 8 and r[3] - r[1] + 1 >= 8]
    eyes = []
    for x0, y0, x1, y1 in rs:
        w, h = x1 - x0 + 1, y1 - y0 + 1
        eyes.append({'x0': x0, 'y0': y0, 'x1': x1, 'y1': y1, 'W': w, 'H': h, 'W_eq_H': w == h})
    sym = None
    if len(eyes) == 2:
        L, R = eyes
        sym = {'face_centre_x2': 242 + 314, 'mirror_left_x0_is': 556 - L['x1'], 'right_x0': R['x0'], 'mirror_left_x1_is': 556 - L['x0'], 'right_x1': R['x1'],
               'same_rows': L['y0'] == R['y0'] and L['y1'] == R['y1'], 'same_size': (L['W'], L['H']) == (R['W'], R['H'])}
        sym['mirror_ok'] = sym['mirror_left_x0_is'] == R['x0'] and sym['mirror_left_x1_is'] == R['x1'] and sym['same_rows'] and sym['same_size']
        sym['left_margin'] = L['x0'] - 242; sym['right_margin'] = 314 - R['x1']; sym['gap'] = R['x0'] - L['x1'] - 1; sym['top_margin'] = L['y0'] - 90
    res[p] = {'eyes': eyes, 'symmetry': sym}
    print(p.split('/')[-1], json.dumps(res[p]))
