import numpy as np, sys, os, glob
A, Bd = sys.argv[1], sys.argv[2]
names = sorted(os.path.basename(f) for f in glob.glob(A + '/*.rgb'))
tot = {}
for n in names:
    a = np.fromfile(f'{A}/{n}', np.uint8); b = np.fromfile(f'{Bd}/{n}', np.uint8)
    if a.shape != b.shape: print(n, 'SIZE MISMATCH', a.size, b.size); continue
    a = a.reshape(-1, 320, 240, 3); b = b.reshape(-1, 320, 240, 3)
    d = (a != b).any(-1)  # frames,320,240
    nd = d.sum(); fr = int(d.any((1, 2)).sum())
    ys = np.nonzero(d.any(0))[0] if nd else np.array([])
    # row-band summary
    bands = {}
    for y in sorted(set(ys.tolist())):
        bands.setdefault(y // 8 * 8, [999, -1])
    boxes = []
    if nd:
        m = d.any(0)
        # connected-ish: group by rows runs
        rows = np.nonzero(m.any(1))[0]
        runs = []; s = rows[0]; p = rows[0]
        for r in rows[1:]:
            if r - p > 3: runs.append((s, p)); s = r
            p = r
        runs.append((s, p))
        for (y0, y1) in runs:
            cols = np.nonzero(m[y0:y1 + 1].any(0))[0]
            boxes.append((int(cols.min()), int(y0), int(cols.max()), int(y1), int(m[y0:y1 + 1].sum())))
    print(f'{n}: frames={a.shape[0]} diff_px_total={nd} frames_with_diff={fr} boxes(x0,y0,x1,y1,union_px)={boxes}')
