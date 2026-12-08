#!/usr/bin/env python3
"""rev6.1 MOCK (not firmware): CONTROLbot EXT, chip board + face scaled together (uniform, nearest), face centered at y120 and x160.
Built on rev6 (ccbd9b0c). Only the scale and position of the board group change; 7 dots + line stay removed.
Everything else (banner, pin columns, bottom frame, INT) is a byte copy of rev6/rev5.
The face is a locked baked still in the real renderer (lv_controlbot_data.h, fixed 240x320), so there is no larger render; the real pixels are scaled nearest-neighbor."""
import os, json, hashlib, shutil
import numpy as np
from PIL import Image, ImageDraw, ImageFont
H = os.path.dirname(os.path.abspath(__file__)) + '/..'
REV5 = H + '/../rev5'
REV6 = H + '/../rev6'
FONT = '/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf'; FONTB = '/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf'
def font(sz, b=False): return ImageFont.truetype(FONTB if b else FONT, sz)
def sha(p): return hashlib.sha256(open(p, 'rb').read()).hexdigest()
def load(p): return np.array(Image.open(p).convert('RGB'))

INT_SHA5 = '825fb2d7b62f146b78dada81676ae9508bdb9e98e5202b53e72f914c8fb4783a'
P = load(H + '/../native_portrait/05_pager3_CONTROLbot.png')     # real renderer dump
# source group in rev5 EXT coordinates: plate block x71-248 y45-195 (incl. 1px fill row), gap, chip row y200-218
GX0, GY0, GW, GH = 71, 45, 178, 174
FACE_SRC = (93, 53, 135)            # x, y, size in rev5 EXT == portrait LV_CB_FACE 53,78 (135x135)
FKX, FKY = FACE_SRC[0] - GX0, FACE_SRC[1] - GY0    # face offset inside the group: 22, 8
BOT_MARGIN = 2                      # rows kept clear above the bottom frame (y230), same 2 px as the banner side in rev6
def _fit(fs):
    s = fs / 135.0; dy = 120 - fs // 2
    bottom = dy + fs + int(round((GH - FKY - 135) * s))
    top = dy - int(round(FKY * s))
    return top, bottom                 # bottom exclusive
FS = max(f for f in range(136, 200, 2) if _fit(f)[1] <= 230 - BOT_MARGIN and _fit(f)[0] >= 24 + 2)   # largest even face size, face centred at y120
S = FS / 135.0                      # uniform scale factor, both axes
FACE_DST_X = (320 - FS) // 2        # face columns symmetric about the screen centre line x=160
FACE_DST_Y = 120 - FS // 2          # face rows symmetric about y=120
# free interior: x31-288 (between pin columns), y24-229 (below banner, above bottom frame at y230)
INT_X0, INT_X1, INT_Y0, INT_Y1 = 31, 288, 24, 229
PIPS = (123, 26, 195, 31)           # 7 page dots (y26-30) + the line under them (y31): x123-195

def bounds(n, face_k, face_d):
    """dest boundary of source index k (0..n): anchored so the face spans exactly FS px; same scale S on both axes"""
    return [face_d + int(round((k - face_k) * S)) for k in range(n + 1)]

def scale_group(G):
    bx = bounds(GW, FKX, FACE_DST_X); by = bounds(GH, FKY, FACE_DST_Y)
    x0, x1, y0, y1 = bx[0], bx[-1], by[0], by[-1]
    out = np.zeros((y1 - y0, x1 - x0, 3), np.uint8)
    for j in range(GH):
        for i in range(GW):
            out[by[j] - y0:by[j + 1] - y0, bx[i] - x0:bx[i + 1] - x0] = G[j, i]
    return out, (x0, y0, x1, y1), bx, by

def main():
    rep = {'frames': {}, 'gates': {}}
    # INT: byte copy of rev5
    src = f'{REV5}/int_1x/CONTROLbot_rev5_INT240x135.png'; dst = f'{H}/int_1x/CONTROLbot_rev6_1_INT240x135.png'
    shutil.copy2(src, dst); assert sha(dst) == INT_SHA5; int_im = Image.open(dst).convert('RGB')
    rep['gates']['INT_byte_identical_to_rev5'] = INT_SHA5
    assert sha(f'{REV6}/int_1x/CONTROLbot_rev6_INT240x135.png') == INT_SHA5
    rep['gates']['labels_in_scaled_group'] = 'none: the plate/face/chip-row source has no GLCD text. Checked at build time against the rev5 text-free sim dump (LV_CB_NOTEXT): it differs from the baseline only inside the control panel (portrait x49-193 y224-280, 820 px), 0 px in group source rows 70-219 and 293-311. The pin-column labels are not scaled and stay byte-identical to rev5.'
    for k in (1, 2, 3):
        c5 = load(f'{REV5}/ext_1x/CONTROLbot_rev5_marquee{k}_EXT320x240.png'); assert c5.shape == (240, 320, 3)
        G = c5[GY0:GY0 + GH, GX0:GX0 + GW].copy()
        # G == real portrait crops (plate x31-208 y70-219 + fill row, black gap, chip row y293-311)
        assert np.array_equal(G[0:150], P[70:220, 31:209]) and np.array_equal(G[150], P[70, 31:209])
        assert (G[151:155] == 0).all() and np.array_equal(G[155:174], P[293:312, 31:209])
        assert np.array_equal(G[FKY:FKY + 135, FKX:FKX + 135], P[78:213, 53:188])      # face = LV_CB_FACE crop
        # before: interior non-black only = pips + group bbox
        nb = (c5 != 0).any(2); region = np.zeros_like(nb); region[INT_Y0:INT_Y1 + 1, INT_X0:INT_X1 + 1] = True
        grp = np.zeros_like(nb); grp[GY0:GY0 + GH, GX0:GX0 + GW] = True
        px0, py0, px1, py1 = PIPS; pipm = np.zeros_like(nb); pipm[py0:py1 + 1, px0:px1 + 1] = True
        assert not (nb & region & ~grp & ~pipm).any()
        npip = int((nb & pipm).sum()); assert npip == 185
        rows = sorted(set(np.where((nb & pipm).any(1))[0].tolist())); assert rows == [26, 27, 28, 29, 30, 31]
        # build rev6
        c = c5.copy()
        c[INT_Y0:INT_Y1 + 1, INT_X0:INT_X1 + 1] = 0           # interior back to black base (removes pips+line and the old group)
        assert not (c[py0:py1 + 1, px0:px1 + 1] != 0).any()   # pips + line cleared (the scaled board may later cover this area, it is not the old dots)
        Gs, (x0, y0, x1, y1), bx, by = scale_group(G)
        c[y0:y1, x0:x1] = Gs
        # ---- gates
        # uniform scale: face is square, same factor on both axes
        fx0, fx1 = bx[FKX], bx[FKX + 135]; fy0, fy1 = by[FKY], by[FKY + 135]
        assert fx1 - fx0 == FS and fy1 - fy0 == FS
        face_dst = c[fy0:fy1, fx0:fx1]
        # each dest face pixel = the source face pixel it maps to
        ref = np.zeros((FS, FS, 3), np.uint8)
        for j in range(135):
            for i in range(135):
                ref[by[FKY + j] - fy0:by[FKY + j + 1] - fy0, bx[FKX + i] - fx0:bx[FKX + i + 1] - fx0] = P[78 + j, 53 + i]
        assert np.array_equal(face_dst, ref)
        assert (fx0 + fx1 - 1) / 2.0 == 159.5 and (fy0 + fy1 - 1) / 2.0 == 119.5   # face centered on x=160 and y=120
        # fits: inside free interior with margin, no overlap with pin columns or banner
        assert x0 >= INT_X0 and x1 - 1 <= INT_X1 and y0 >= INT_Y0 and y1 - 1 <= INT_Y1
        # nothing outside the group in the interior
        nb6 = (c != 0).any(2); g6 = np.zeros_like(nb6); g6[y0:y1, x0:x1] = True
        assert not (nb6 & region & ~g6).any()
        # pips + line gone: the old pip pixels are not in the board source (G starts at y45), and nothing non-black is outside the board
        assert GY0 > py1
        # everything outside the free interior byte-identical to rev5 (banner y0-23, pin columns x0-30 / x289-319 incl. labels, bottom frame y230+)
        keep = ~region
        assert np.array_equal(c[keep], c5[keep])
        assert np.array_equal(c[0:24], c5[0:24]) and np.array_equal(c[:, 0:31], c5[:, 0:31]) and np.array_equal(c[:, 289:320], c5[:, 289:320]) and np.array_equal(c[230:240], c5[230:240])
        # byte-identical to rev6 everywhere outside the old (rev6) and new board boxes
        c6 = load(f'{REV6}/ext_1x/CONTROLbot_rev6_marquee{k}_EXT320x240.png')
        un = np.zeros((240, 320), bool); un[26:227, 57:262] = True; un[y0:y1, x0:x1] = True
        assert np.array_equal(c[~un], c6[~un])
        assert np.array_equal(c[0:24], c6[0:24]) and np.array_equal(c[:, 0:31], c6[:, 0:31]) and np.array_equal(c[:, 289:320], c6[:, 289:320]) and np.array_equal(c[230:240], c6[230:240])
        path = f'{H}/ext_1x/CONTROLbot_rev6_1_marquee{k}_EXT320x240.png'; Image.fromarray(c).save(path)
        # labeled combined frame
        W, Hh = 40 + 640 + 40 + 480 + 40, 78 + 480 + 56
        im = Image.new('RGB', (W, Hh), (20, 21, 24)); d = ImageDraw.Draw(im)
        d.text((40, 12), f'BOTcyd on Adv, landscape rev6.1  |  CONTROLbot (boot page)  |  marquee position {k} of 3', font=font(20, True), fill=(235, 238, 245))
        d.text((40, 40), f'MOCK ONLY, not firmware. Board + face scaled together x{S:.4f} (uniform, nearest). 7 dots + line above board removed. Banner, pins, INT = rev5. Face centered y120.', font=font(12), fill=(150, 156, 166))
        d.text((40, 56), f'EXT 320x240 (main) | board x{x0}-{x1-1} y{y0}-{y1-1} ({x1-x0}x{y1-y0}), face x{fx0}-{fx1-1} y{fy0}-{fy1-1}', font=font(12, True), fill=(220, 224, 232))
        d.text((720, 56), 'INT 240x135  |  unchanged from rev5', font=font(12, True), fill=(220, 224, 232))
        im.paste(Image.fromarray(c).resize((640, 480), Image.NEAREST), (40, 80)); im.paste(int_im.resize((480, 270), Image.NEAREST), (720, 80))
        d.rectangle([39, 79, 40 + 640, 80 + 480], outline=(90, 94, 102)); d.rectangle([719, 79, 720 + 480, 80 + 270], outline=(90, 94, 102))
        fp = f'{H}/frames/CONTROLbot_rev6_1_marquee{k}.png'; im.save(fp)
        rep['frames'][f'marquee{k}'] = {'ext': os.path.relpath(path, H + '/..'), 'frame': os.path.relpath(fp, H + '/..')}
    rep['scale'] = {'factor': S, 'ratio': f'{FS}/135 = {S:.6f}', 'filter': 'nearest, boundaries anchored on the face so it is exactly square', 'both_axes': True}
    rep['board_group_src'] = f'x{GX0}-{GX0+GW-1} y{GY0}-{GY0+GH-1} = {GW}x{GH} (plate+face+chip row)'
    rep['board_group_dst'] = f'x{x0}-{x1-1} y{y0}-{y1-1} = {x1-x0}x{y1-y0}'
    rep['face_dst'] = f'x{fx0}-{fx1-1} y{fy0}-{fy1-1} = {FS}x{FS}'
    rep['face_center_xy'] = [(fx0 + fx1) / 2, (fy0 + fy1) / 2]
    rep['removed'] = '7 page dots (y26-30) + line below (y31), x123-195, 185 non-black px, replaced by black'
    rep['free_interior'] = f'x{INT_X0}-{INT_X1} y{INT_Y0}-{INT_Y1}'
    json.dump(rep, open(f'{H}/report_rev6_1.json', 'w'), indent=1); print(json.dumps(rep, indent=1))
main()
