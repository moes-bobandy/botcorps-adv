#!/usr/bin/env python3
"""rev7.0b INT gap measurement. usage: gaps.py <outdir> <out json>
Chip label ink = bright, pixels (max channel >= 110) inside the chip cell, away from its border. The lit chip's cross-bloom halo
counts as ink. Border thickness = run of border-coloured pixels inward from each cell edge along the edge middle.
gap = empty px between the label ink bbox and the inner edge of the border (0 = touching).
Strip: rect x34..205, y5..40 (172x36, the CYD strip 1:1, centred). Text ink = pixels != fill (24,24,24), divider columns excluded."""
import sys, json, re, numpy as np
O, OJ = sys.argv[1:3]
rd = lambda p, h, w: np.fromfile(p, np.uint8).reshape(h, w, 3).astype(int)
s = open('/tmp/r67/tree70/src/live/lv_land66_data.h').read()
def arr(n): return [int(v) for v in re.search(n + r'\[\d+\] = \{(.*?)\};', s, re.S).group(1).replace('\n', ' ').split(',') if v.strip()]
M135, M240 = arr('L66_I135'), arr('L66_I240')
def span(m, a, b):
    ys = [i for i, v in enumerate(m) if a <= v <= b]; return min(ys), max(ys)
FX = [(49, 82), (86, 119), (123, 156), (160, 193)]; AX = [(49, 94), (98, 143), (147, 192)]
ST = ['all', 'wifi', 'ble', 'sys', 'pause', 'clear', 'save_ok', 'save_empty', 'save_sderr']
FILL = np.array([24, 24, 24])
def thick(cell):
    h, w = cell.shape[:2]
    def walk(seq):
        t = 0
        while t < len(seq) and (seq[t] == seq[0]).all(): t += 1
        return t
    my, mx = h // 2, w // 2
    return {'top': walk([cell[i, mx] for i in range(h)]), 'bottom': walk([cell[h - 1 - i, mx] for i in range(h)]),
            'left': walk([cell[my, i] for i in range(w)]), 'right': walk([cell[my, w - 1 - i] for i in range(w)])}
rep = {}; gmin = 10**6; topmin = 10**6; smin = 10**6
for k in (0, 27, 38):
    for s_ in ST:
        tag = f's{k:02d}_{s_}'; N = rd(f'{O}/{tag}_int.rgb', 135, 240); R = {'chips': []}
        for i, (x0, x1) in enumerate(FX + AX):
            pr = (24, 41) if i < 4 else (45, 65)
            cx0, cx1 = span(M240, x0 - 45, x1 - 45); cy0, cy1 = span(M135, pr[0], pr[1])
            cell = N[cy0:cy1 + 1, cx0:cx1 + 1]; h, w = cell.shape[:2]
            b = thick(cell)
            m = cell.max(2) >= 110
            m[:3, :] = False; m[-3:, :] = False; m[:, :3] = False; m[:, -3:] = False   # exclude the border (lit borders are bright too)
            ys, xs = np.nonzero(m)
            g = {'top': int(ys.min() - b['top']), 'bottom': int((h - 1 - b['bottom']) - ys.max()), 'left': int(xs.min() - b['left']), 'right': int((w - 1 - b['right']) - xs.max())}
            R['chips'].append({'chip': i, 'cell': [int(cx0), int(cy0), int(cx1), int(cy1)], 'border_px': b, 'label_ink_bbox_in_cell': [int(xs.min()), int(ys.min()), int(xs.max()), int(ys.max())], 'gap': g})
            gmin = min(gmin, *g.values()); topmin = min(topmin, g['top'])
        sx0, sy0, sx1, sy1 = 34, 5, 205, 40
        S = N[sy0:sy1 + 1, sx0:sx1 + 1]; ink = (S != FILL).any(2)
        ink[:, ink.mean(0) > 0.6] = False
        iy, ix = np.nonzero(ink)
        st = {'strip_rect': [sx0, sy0, sx1, sy1], 'text_ink_bbox': [int(ix.min() + sx0), int(iy.min() + sy0), int(ix.max() + sx0), int(iy.max() + sy0)],
              'gap_text_to_strip_top': int(iy.min()), 'gap_text_to_strip_bottom': int(S.shape[0] - 1 - iy.max()),
              'gap_text_to_strip_left': int(ix.min()), 'gap_text_to_strip_right': int(S.shape[1] - 1 - ix.max()),
              'gap_strip_top_to_frame_inner_edge': int(sy0 - 4), 'gap_strip_bottom_to_filter_chip_top': int(46 - 1 - sy1),
              'gap_strip_left_to_frame_inner_edge': int(sx0 - 3), 'gap_strip_right_to_frame_inner_edge': int(236 - sx1)}
        # text to nearest divider / cell boundary: dividers at columns 43-1, 86-1, 129-1 within strip (cells 43 wide)
        R['strip'] = st
        smin = min(smin, st['gap_text_to_strip_top'], st['gap_text_to_strip_bottom'], st['gap_text_to_strip_left'], st['gap_text_to_strip_right'])
        rep[tag] = R
rep['min_chip_label_gap_any_side_px'] = int(gmin); rep['min_chip_label_gap_top_px'] = int(topmin); rep['min_strip_text_gap_to_strip_edge_px'] = int(smin)
json.dump(rep, open(OJ, 'w'), indent=1)
print('min chip label gap any side', gmin, '| top', topmin, '| min strip text gap to strip edge', smin)
for t in ('s00_all', 's27_all', 's38_all', 's00_save_sderr', 's27_pause'):
    print(t, rep[t]['strip'])
    for c in rep[t]['chips']: print('  ', c['chip'], c['cell'], c['border_px'], c['label_ink_bbox_in_cell'], c['gap'])
