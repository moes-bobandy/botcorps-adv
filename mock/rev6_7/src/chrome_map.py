"""EXT chrome source map for the rev6.6 CONTROLbot EXT (marquee 2). Returns (src_y, src_x) arrays (-1 = not a portrait copy)."""
import numpy as np
S = 148 / 135.0
GX0, GY0, GW, GH, FKX, FKY = 71, 45, 178, 174, 22, 8
FDX, FDY = 86, 46
def bounds(n, k0, d0): return [d0 + int(round((k - k0) * S)) for k in range(n + 1)]
BX, BY = bounds(GW, FKX, FDX), bounds(GH, FKY, FDY)
def src_map():
    sy = -np.ones((240, 320), int); sx = -np.ones((240, 320), int)
    def put(y0, y1, x0, x1, fy, fx):
        for y in range(y0, y1):
            for x in range(x0, x1):
                sy[y, x] = fy(y, x); sx[y, x] = fx(y, x)
    # chip row (group rows 155..173 = portrait rows 293..311, cols 0..177 = portrait x31..208), rev6.1 scaled
    for j in range(155, 174):
        for i in range(GW):
            for y in range(BY[j], BY[j + 1]):
                for x in range(BX[i], BX[i + 1]):
                    sy[y, x] = 293 + (j - 155); sx[y, x] = 31 + i
    # black gap + group rows 0..150 (plate/face) are rebuilt later (plate constants) -> leave -1 (set by plate overlay)
    # bottom frame between the strips: portrait col 40 rows 310..319
    put(230, 240, 31, 289, lambda y, x: y + 80, lambda y, x: 40)
    # banner side columns / row 0 (interior x1..318 y1..23 is the live ticker, not part of the template chrome)
    put(0, 1, 0, 320, lambda y, x: 0, lambda y, x: 0)
    put(1, 24, 0, 1, lambda y, x: y, lambda y, x: 0)
    put(1, 24, 319, 320, lambda y, x: y, lambda y, x: 239)
    # left strip x0..30
    put(24, 220, 0, 31, lambda y, x: y + 1, lambda y, x: x)
    put(220, 228, 0, 31, lambda y, x: 26, lambda y, x: x)
    put(228, 240, 0, 31, lambda y, x: y + 80, lambda y, x: x)
    put(24, 220, 289, 320, lambda y, x: y + 1, lambda y, x: x - 80)
    put(220, 228, 289, 320, lambda y, x: 26, lambda y, x: x - 80)
    put(228, 240, 289, 320, lambda y, x: y + 80, lambda y, x: x - 80)
    return sy, sx
