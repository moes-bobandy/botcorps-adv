#!/usr/bin/env python3
"""Frame 12 check: key boxes, description text runs, gaps and clearances (pixel scan)."""
import sys
from PIL import Image
im = Image.open(sys.argv[1]).convert('RGB')
P = im.load()
def runs_in(y0, y1, x0, x1, pred):
    cols = [x for x in range(x0, x1) if any(pred(P[x, y]) for y in range(y0, y1))]
    runs = []
    for x in cols:
        if runs and x <= runs[-1][1] + 1: runs[-1][1] = x
        else: runs.append([x, x])
    return runs
white = lambda p: p[0] > 200 and p[1] > 200 and p[2] > 200
# panel borders
PL, PR = 23, 216
assert P[PL, 60] == P[PR, 60]
ok = True
print('panel borders x=%d and x=%d; screen 0..239' % (PL, PR))
for i in range(8):
    y = 22 + 15 + i * 10
    yb0, yb1 = y - 1, y + 8   # box rows
    # boxes: left/right vertical border columns = pixels whose colour is the box border colour on >= 7 of the 9 box rows
    def isborder(x):
        n = 0
        for y in range(yb0, yb1 + 1):
            c = P[x, y]
            if c == (0, 4, 8) or c == (2, 6, 10): continue
            if c[0] > 200 and c[1] > 200: continue          # description text
            if c[0] > 180 and c[2] < 80: continue           # key label (amber)
            if c[1] >= 24 and c[2] >= 80 and c[2] > c[0]: n += 1   # bluish border ink (theme gradient)
        return n >= 7
    bc = [x for x in range(PL + 1, PR) if isborder(x)]
    boxes = [(bc[k], bc[k + 1]) for k in range(0, len(bc) - 1, 2)]
    if len(boxes) != 2: print('row', i, 'box detect failed', bc); ok = False; continue
    # white description runs in the text rows
    wr = runs_in(y, y + 7, PL + 1, 240, white)
    # merge glyph runs of one description: split by column (left desc < first right box)
    rb = boxes[1][0] if len(boxes) > 1 else 999
    ld = [r for r in wr if r[0] < rb]
    rd = [r for r in wr if r[0] >= rb]
    lb = boxes[0]; rbb = boxes[1]
    lgap = (ld[0][0] - lb[1] - 1) if ld else None
    rgap = (rd[0][0] - rbb[1] - 1) if rd else None
    rend = rd[-1][1] if rd else None
    lend = ld[-1][1] if ld else None
    rclear = PR - rend - 1 if rend is not None else None
    lclear_box = rb - lend - 1 if lend is not None else None
    flags = []
    if lgap is None or lgap < 2: flags.append('left gap<2')
    if rgap is None or rgap < 2: flags.append('right gap<2')
    if rclear is None or rclear < 1: flags.append('right text <1px from panel border/off panel')
    if rend is not None and rend > 239: flags.append('off screen')
    if lclear_box is not None and lclear_box < 1: flags.append('left text touches right box')
    ok &= not flags
    print('row %d boxes L %s R %s | left desc x %s..%s gap_after_box=%s gap_before_right_box=%s | right desc x %s..%s gap_after_box=%s clearance_to_panel_border=%s | %s' % (
        i, lb, rbb, ld[0][0] if ld else None, lend, lgap, lclear_box, rd[0][0] if rd else None, rend, rgap, rclear, 'OK' if not flags else 'FAIL ' + ','.join(flags)))
# any non-background pixel right of panel border inside panel rows (text spill)
spill = [(x, y) for y in range(22, 118) for x in range(PR + 1, 240) if white(P[x, y])]
rain = [(x, y) for y in range(22, 118) for x in range(PR + 1, 240) if sum(P[x, y]) > 60 and not white(P[x, y])]
print('rain px right of panel (not text):', len(rain))
print('white text px right of panel right border (rows 22..117):', len(spill))
print('RESULT', 'PASS' if ok and not spill else 'FAIL')
