#!/usr/bin/env python3
"""Per-frame and sheet diff rev0.2 vs rev0.1."""
from PIL import Image
F1 = '../wt/mock/plasmaadv_rev0_1_virtual_table/frames/PLASMAadv_rev0.1_f%02d.png'
lines = []
for i in range(1, 13):
    a = Image.open(F1 % i).convert('RGB'); b = Image.open('out/f%02d.png' % i).convert('RGB')
    pts = [(x, y) for y in range(135) for x in range(240) if a.getpixel((x, y)) != b.getpixel((x, y))]
    bb = '-' if not pts else 'x %d..%d, y %d..%d' % (min(p[0] for p in pts), max(p[0] for p in pts), min(p[1] for p in pts), max(p[1] for p in pts))
    same = open(F1 % i, 'rb').read() == open('out/f%02d.png' % i, 'rb').read()
    lines.append('frame %02d  changed_px=%d  bbox=%s  png_bytes_identical=%s' % (i, len(pts), bb, same))
for sc, n in ((1, '1x'), (4, '4x')):
    A = Image.open('/workspace/PLASMAadv_rev0.1_virtual_table_sheet_%s.png' % n).convert('RGB')
    B = Image.open('/workspace/PLASMAadv_rev0.2_cut_trail_sheet_%s.png' % n).convert('RGB')
    assert A.size == B.size
    pts = [(x, y) for y in range(A.height) for x in range(A.width) if A.getpixel((x, y)) != B.getpixel((x, y))]
    lines.append('sheet %s changed px=%d bbox=%s' % (n, len(pts), (min(p[0] for p in pts), min(p[1] for p in pts), max(p[0] for p in pts), max(p[1] for p in pts))))
    pad = 8 * sc; lab = 12 * sc; title = 16 * sc
    bad = 0
    for (x, y) in pts:
        if y < title: continue
        ok = False
        for k in (9, 10):
            cx = pad + (k % 3) * (240 * sc + pad); cy = title + pad + (k // 3) * (lab + 135 * sc + pad) + lab
            if cx <= x < cx + 240 * sc and cy <= y < cy + 135 * sc: ok = True
        if not ok: bad += 1
    lines.append('sheet %s changed px outside title band + frames 10/11: %d' % (n, bad))
open('diff_vs_rev0.1.txt', 'w').write('\n'.join(lines) + '\n')
print('\n'.join(lines))
