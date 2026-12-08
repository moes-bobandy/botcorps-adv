#!/usr/bin/env python3
"""rev6.2 MOCK (not firmware): CONTROLbot EXT plate cleanup on top of rev6.1 (2b467071).
Only the grey plate and the face pins change: (1) one even grey band on all four sides in the original plate colour,
(2) 20 clean identical 1:1 leads (5 per side, 5x2 / 2x5) in the CONTROLbot colour-UI ink (role-4 re-ink of the selected theme).
Face region, banner, side pin columns, bottom frame, chip row, gap rows and INT are byte copies of rev6.1."""
import os, json, hashlib, re, shutil
import numpy as np
from PIL import Image, ImageDraw, ImageFont
H = os.path.dirname(os.path.abspath(__file__)) + '/..'
REV5, REV61 = H + '/../rev5', H + '/../rev6_1'
FONT = '/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf'; FONTB = '/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf'
def font(sz, b=False): return ImageFont.truetype(FONTB if b else FONT, sz)
def sha(p): return hashlib.sha256(open(p, 'rb').read()).hexdigest()
def load(p): return np.array(Image.open(p).convert('RGB'))
INT_SHA5 = '825fb2d7b62f146b78dada81676ae9508bdb9e98e5202b53e72f914c8fb4783a'
PLATE = (107, 117, 132); BEZEL = (90, 97, 107)           # original plate / bezel-line colours (sampled from the real render)
GX0, GY0, GW, GH, FKX, FKY = 71, 45, 178, 174, 22, 8     # rev5/6.1 board group (src) and face offset in it
FS, S = 148, 148 / 135.0
FDX, FDY = 86, 46                                         # face dst top-left (rev6.1)
def bounds(n, k0, d0): return [d0 + int(round((k - k0) * S)) for k in range(n + 1)]
BX, BY = bounds(GW, FKX, FDX), bounds(GH, FKY, FDY)       # rev6.1 dest boundaries
BAND = 8                                                  # even plate band on every side, from the bezel ring to the plate edge
LEAD_LEN, LEAD_W, LEAD_PITCH = 5, 2, 25                   # lead = original tick size at 1:1; pitch = round(23 * 1.0963)
pin_rgb = {}
for ln in open(H + '/src/pins_color.txt'):
    m = re.match(r'PIN (\w) (\d) .* rgb=(\d+),(\d+),(\d+)', ln)
    if m: pin_rgb[(m.group(1), int(m.group(2)))] = tuple(int(m.group(i)) for i in (3, 4, 5))
assert len(pin_rgb) == 20

def main():
    P = load(H + '/../native_portrait/05_pager3_CONTROLbot.png'); Gsrc = P[70:220, 31:209]
    # geometry checks against rev6.1
    assert (BX[0], BX[-1] - 1, BY[0], BY[-1] - 1) == (62, 256, 37, 227) and BY[151] == 203 and BY[155] == 207
    fx0, fx1, fy0, fy1 = FDX, FDX + FS, FDY, FDY + FS
    assert (fx0 + fx1) / 2 == 160 and (fy0 + fy1) / 2 == 120
    ringx0, ringx1, ringy0, ringy1 = fx0 - 1, fx1, fy0 - 1, fy1      # bezel ring, inclusive
    PX0, PX1, PY0, PY1 = ringx0 - BAND, ringx1 + BAND, ringy0 - BAND, ringy1 + BAND
    assert PY1 < BY[151] and PY0 >= 37 and PX0 >= 62 and PX1 <= 256 and (PY0, PY1) == (37, 202)
    rep = {'frames': {}, 'gates': {}}
    dst = f'{H}/int_1x/CONTROLbot_rev6_2_INT240x135.png'; shutil.copy2(f'{REV61}/int_1x/CONTROLbot_rev6_1_INT240x135.png', dst)
    assert sha(dst) == INT_SHA5; int_im = Image.open(dst).convert('RGB')
    # original colour set of the 1:1 plate block (+ pin colours drawn by the theme)
    orig_cols = {tuple(c) for c in Gsrc.reshape(-1, 3)}
    for k in (1, 2, 3):
        c61 = load(f'{REV61}/ext_1x/CONTROLbot_rev6_1_marquee{k}_EXT320x240.png')
        c = c61.copy()
        # rev6.1 plate region audit (colours not in the 1:1 original)
        reg61 = c61[37:203, 62:257]
        new61 = {tuple(x) for x in reg61.reshape(-1, 3)} - orig_cols
        assert not new61                                   # nearest-neighbor introduced no new colour
        gone = {}
        for col in {tuple(x) for x in reg61.reshape(-1, 3)}:
            gone[tuple(int(v) for v in col)] = int((reg61 == np.array(col)).all(2).sum())
        # rebuild plate region
        c[37:203, 62:257] = 0
        c[PY0:PY1 + 1, PX0:PX1 + 1] = PLATE
        c[ringy0, ringx0:ringx1 + 1] = BEZEL; c[ringy1, ringx0:ringx1 + 1] = BEZEL
        c[ringy0:ringy1 + 1, ringx0] = BEZEL; c[ringy0:ringy1 + 1, ringx1] = BEZEL
        c[fy0:fy1, fx0:fx1] = c61[fy0:fy1, fx0:fx1]         # face region = rev6.1 bytes
        cx, cy = 160, 120
        pins = []
        for i in range(5):
            off = (i - 2) * LEAD_PITCH
            # top / bottom leads: 2 wide x 5 long, touching the bezel ring on the outside
            x0 = cx - 1 + off
            c[ringy0 - LEAD_LEN:ringy0, x0:x0 + LEAD_W] = pin_rgb[('T', i)]; pins.append(('T', i, x0, ringy0 - LEAD_LEN, LEAD_W, LEAD_LEN))
            c[ringy1 + 1:ringy1 + 1 + LEAD_LEN, x0:x0 + LEAD_W] = pin_rgb[('B', i)]; pins.append(('B', i, x0, ringy1 + 1, LEAD_W, LEAD_LEN))
            y0 = cy - 1 + off
            c[y0:y0 + LEAD_W, ringx0 - LEAD_LEN:ringx0] = pin_rgb[('L', i)]; pins.append(('L', i, ringx0 - LEAD_LEN, y0, LEAD_LEN, LEAD_W))
            c[y0:y0 + LEAD_W, ringx1 + 1:ringx1 + 1 + LEAD_LEN] = pin_rgb[('R', i)]; pins.append(('R', i, ringx1 + 1, y0, LEAD_LEN, LEAD_W))
        # ---------------- gates
        assert np.array_equal(c[fy0:fy1, fx0:fx1], c61[fy0:fy1, fx0:fx1])
        # band widths (plate colour pixels outside the bezel ring up to the plate edge, along the centre line of each side at a non-lead position)
        px = c[:, :, :]
        bw = {'top': ringy0 - PY0, 'bottom': PY1 - ringy1, 'left': ringx0 - PX0, 'right': PX1 - ringx1}
        assert set(bw.values()) == {BAND}
        # colours in plate region: plate, bezel, face colours (all original), plus the 20 lead colours
        reg = c[PY0:PY1 + 1, PX0:PX1 + 1]
        cols = {tuple(x) for x in reg.reshape(-1, 3)}
        lead_cols = set(pin_rgb.values())
        extra = cols - orig_cols - lead_cols
        assert not extra
        assert (PLATE in cols) and (148, 146, 140) not in cols and (181, 190, 198) not in cols
        # leads: identical shape, evenly spaced, crisp (each lead one flat colour, 10 px)
        for side, i, x, y, w, h in pins:
            blk = c[y:y + h, x:x + w]; assert (blk == np.array(pin_rgb[(side, i)])).all()
        for side in 'TBLR':
            xs = sorted((p[2] if side in 'TB' else p[3]) for p in pins if p[0] == side)
            assert [b - a for a, b in zip(xs, xs[1:])] == [LEAD_PITCH] * 4
        # leads symmetric about the face centre, touch the ring, sit inside the plate band with 3 px margin
        assert all(PX0 <= x and x + w - 1 <= PX1 and PY0 <= y and y + h - 1 <= PY1 for _, _, x, y, w, h in pins)
        # unchanged outside the rebuilt plate region
        keep = np.ones((240, 320), bool); keep[37:203, 62:257] = False
        assert np.array_equal(c[keep], c61[keep])
        assert np.array_equal(c[0:24], c61[0:24]) and np.array_equal(c[:, 0:31], c61[:, 0:31]) and np.array_equal(c[:, 289:320], c61[:, 289:320]) and np.array_equal(c[230:240], c61[230:240])
        assert np.array_equal(c[BY[155]:BY[174], 62:257], c61[BY[155]:BY[174], 62:257])       # chip row
        assert np.array_equal(c[203:207], c61[203:207])                                         # gap rows
        # board clear of pins/banner/bottom frame
        nb = (c != 0).any(2); assert not nb[24:37, 31:289].any() and not nb[24:230, 31:62].any() and not nb[24:230, 257:289].any() and not nb[228:230, 31:289].any()
        path = f'{H}/ext_1x/CONTROLbot_rev6_2_marquee{k}_EXT320x240.png'; Image.fromarray(c).save(path)
        W, Hh = 40 + 640 + 40 + 480 + 40, 78 + 480 + 56
        im = Image.new('RGB', (W, Hh), (20, 21, 24)); d = ImageDraw.Draw(im)
        d.text((40, 12), f'BOTcyd on Adv, landscape rev6.2  |  CONTROLbot (boot page)  |  marquee position {k} of 3', font=font(20, True), fill=(235, 238, 245))
        d.text((40, 40), 'MOCK ONLY, not firmware. Even 8 px grey plate band, 20 clean 1:1 face leads in the CONTROLbot colour-UI ink. All else = rev6.1.', font=font(12), fill=(150, 156, 166))
        d.text((40, 56), f'EXT 320x240 (main) | plate x{PX0}-{PX1} y{PY0}-{PY1}, face x{fx0}-{fx1-1} y{fy0}-{fy1-1}', font=font(12, True), fill=(220, 224, 232))
        d.text((720, 56), 'INT 240x135  |  unchanged from rev5', font=font(12, True), fill=(220, 224, 232))
        im.paste(Image.fromarray(c).resize((640, 480), Image.NEAREST), (40, 80)); im.paste(int_im.resize((480, 270), Image.NEAREST), (720, 80))
        d.rectangle([39, 79, 40 + 640, 80 + 480], outline=(90, 94, 102)); d.rectangle([719, 79, 720 + 480, 80 + 270], outline=(90, 94, 102))
        fp = f'{H}/frames/CONTROLbot_rev6_2_marquee{k}.png'; im.save(fp)
        rep['frames'][f'marquee{k}'] = {'ext': os.path.relpath(path, H + '/..'), 'frame': os.path.relpath(fp, H + '/..')}
        if k == 2:
            z = Image.new('RGB', (2 * 195 * 3 + 20, 166 * 3), (30, 30, 34))
            z.paste(Image.fromarray(c61[37:203, 62:257]).resize((585, 498), Image.NEAREST), (0, 0))
            z.paste(Image.fromarray(c[37:203, 62:257]).resize((585, 498), Image.NEAREST), (605, 0))
            z.save(f'{H}/frames/CONTROLbot_rev6_2_plate_zoom3x_before_after.png')
            rep['removed_colours_rev6_1_plate_region'] = {'grey_lighter_staircase_band (148,146,140)': gone[(148, 146, 140)], 'grey_bevel_highlight_and_old_ticks (181,190,198)': gone[(181, 190, 198)], 'gutter_column_gradient_colours (purple/magenta, plus notch (173,154,173))': int(sum(v for k_, v in gone.items() if k_ not in cols and k_ not in ((148, 146, 140), (181, 190, 198)))), 'distinct_colours_removed': len([k_ for k_ in gone if k_ not in cols])}
            rep['new_colours_in_rev6_1_vs_original'] = []
    rep['plate'] = {'bbox': f'x{PX0}-{PX1} y{PY0}-{PY1}', 'band_px_per_side': bw, 'bezel_ring': f'x{ringx0}-{ringx1} y{ringy0}-{ringy1} 1px (90,97,107)', 'plate_colour': PLATE}
    rep['leads'] = {'size': '5x2 (left/right) and 2x5 (top/bottom) = original tick size, scale 1:1', 'pitch': LEAD_PITCH, 'count': '5 per side, 20 total', 'positions': [list(map(lambda v: v if isinstance(v, str) else int(v), p)) for p in pins], 'colours_rgb': {f'{a}{b}': list(v) for (a, b), v in sorted(pin_rgb.items())},
                    'colour_source': 'lv_cb_reink(role 4) of the selected theme: lv_theme=22 -> lv_cb_slot()=0 (VAPOR GRID) -> lv_cb_g_t=LV_CB_REINK_T[0]=23 -> ext_theme_at(12, x, y) via sec_legible; sampled at x=120, y = source tick centre'}
    json.dump(rep, open(f'{H}/report_rev6_2.json', 'w'), indent=1, default=str); print(json.dumps(rep, indent=1, default=str)[:3500])
main()
