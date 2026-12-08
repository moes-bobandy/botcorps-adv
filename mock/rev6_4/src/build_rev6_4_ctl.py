#!/usr/bin/env python3
"""rev6.4 MOCK (not firmware): rev6.3 (3c5e975c) with the 20 face leads put back at their rev6.2 (9f2bd9c4) positions/size/ink;
the rev6.3 lead spots are filled with plate colour (107,117,132). Everything else = rev6.3."""
import os, json, shutil, hashlib
import numpy as np
from PIL import Image, ImageDraw, ImageFont
H = os.path.dirname(os.path.abspath(__file__)) + '/..'
R62, R63 = H + '/../rev6_2', H + '/../rev6_3'
FONT = '/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf'; FONTB = '/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf'
def font(sz, b=False): return ImageFont.truetype(FONTB if b else FONT, sz)
def sha(p): return hashlib.sha256(open(p, 'rb').read()).hexdigest()
def load(p): return np.array(Image.open(p).convert('RGB'))
PLATE = (107, 117, 132)
PX0, PX1, PY0, PY1 = 69, 250, 29, 210            # plate region (rev6.3)
L62 = [['T', 0, 109, 40, 2, 5], ['B', 0, 109, 195, 2, 5], ['L', 0, 80, 69, 5, 2], ['R', 0, 235, 69, 5, 2], ['T', 1, 134, 40, 2, 5], ['B', 1, 134, 195, 2, 5], ['L', 1, 80, 94, 5, 2], ['R', 1, 235, 94, 5, 2], ['T', 2, 159, 40, 2, 5], ['B', 2, 159, 195, 2, 5], ['L', 2, 80, 119, 5, 2], ['R', 2, 235, 119, 5, 2], ['T', 3, 184, 40, 2, 5], ['B', 3, 184, 195, 2, 5], ['L', 3, 80, 144, 5, 2], ['R', 3, 235, 144, 5, 2], ['T', 4, 209, 40, 2, 5], ['B', 4, 209, 195, 2, 5], ['L', 4, 80, 169, 5, 2], ['R', 4, 235, 169, 5, 2]]
def bbox(p):
    s, i, x, y, w, h = p; return x, y, x + w - 1, y + h - 1
def lead_px(img, p):
    x0, y0, x1, y1 = bbox(p); return img[y0:y1 + 1, x0:x1 + 1]

def main():
    r63 = json.load(open(R63 + '/report_rev6_3.json'))['leads']
    L63 = []
    for d in r63:
        xs = d['bbox'].split(); x0, x1 = map(int, xs[0][1:].split('-')); y0, y1 = map(int, xs[1][1:].split('-'))
        L63.append((d['side'], d['i'], x0, y0, x1 - x0 + 1, y1 - y0 + 1))
    assert len(L62) == 20 and len(L63) == 20
    rep = {'gates': {}}
    dst = f'{H}/int_1x/CONTROLbot_rev6_4_INT240x135.png'; shutil.copy2(f'{R63}/int_1x/CONTROLbot_rev6_3_INT240x135.png', dst)
    for k in (1, 2, 3):
        a62 = load(f'{R62}/ext_1x/CONTROLbot_rev6_2_marquee{k}_EXT320x240.png')
        a63 = load(f'{R63}/ext_1x/CONTROLbot_rev6_3_marquee{k}_EXT320x240.png')
        c = a63.copy()
        # 1. clear rev6.3 lead spots -> plate colour (only pixels that are the lead ink)
        cleared = 0
        for p in L63:
            x0, y0, x1, y1 = bbox(p); blk = c[y0:y1 + 1, x0:x1 + 1]
            ink = (blk != np.array(PLATE)).all(2); cleared += int(ink.sum()); blk[ink] = PLATE
        # 2. paste rev6.2 lead pixels at rev6.2 positions
        for p in L62:
            x0, y0, x1, y1 = bbox(p); c[y0:y1 + 1, x0:x1 + 1] = a62[y0:y1 + 1, x0:x1 + 1]
        # ---- tweak: lengthen each lead outward by EXT px (same ink), 1px darker shade of the same ink on one long edge (right edge for T/B, bottom edge for L/R)
        EXT = 3
        for p in L62:
            sd, i, x, y, w, h = p
            ink = tuple(int(v) for v in a62[y, x]); dark = tuple(int(round(v * 0.62)) for v in ink)
            if sd == 'T':   c[y - EXT:y, x:x + w] = ink; c[y - EXT:y + h, x + w] = dark
            elif sd == 'B': c[y + h:y + h + EXT, x:x + w] = ink; c[y:y + h + EXT, x + w] = dark
            elif sd == 'L': c[y:y + h, x - EXT:x] = ink; c[y + h, x - EXT:x + w] = dark
            elif sd == 'R': c[y:y + h, x + w:x + w + EXT] = ink; c[y + h, x:x + w + EXT] = dark
        # ---- gates
        lead_ok = all(np.array_equal(lead_px(c, p), lead_px(a62, p)) for p in L62)
        assert lead_ok
        # tweak geometry checks
        tw = []
        for p in L62:
            sd, i, x, y, w, h = p
            ink = tuple(int(v) for v in a62[y, x]); dark = tuple(int(round(v * 0.62)) for v in ink)
            if sd == 'T':
                ext = c[y - 3:y, x:x + w]; sh = c[y - 3:y + h, x + w]; inner_touch = tuple(c[y + h, x]) == (90, 97, 107); outer_end = y - 3; edge_gap = outer_end - PY0
            elif sd == 'B':
                ext = c[y + h:y + h + 3, x:x + w]; sh = c[y:y + h + 3, x + w]; inner_touch = tuple(c[y - 1, x]) == (90, 97, 107); outer_end = y + h + 2; edge_gap = PY1 - outer_end
            elif sd == 'L':
                ext = c[y:y + h, x - 3:x]; sh = c[y + h, x - 3:x + w]; inner_touch = tuple(c[y, x + w]) == (90, 97, 107); outer_end = x - 3; edge_gap = outer_end - PX0
            else:
                ext = c[y:y + h, x + w:x + w + 3]; sh = c[y + h, x:x + w + 3]; inner_touch = tuple(c[y, x - 1]) == (90, 97, 107); outer_end = x + w + 2; edge_gap = PX1 - outer_end
            tw.append(dict(side=sd, i=i, ink=ink, dark=dark, ext_ok=bool((ext == np.array(ink)).all()), shade_ok=bool((sh == np.array(dark)).all()), inner_touches_bezel=bool(inner_touch), gap_outer_end_to_plate_edge=int(edge_gap)))
        assert all(t['ext_ok'] and t['shade_ok'] and t['inner_touches_bezel'] and t['gap_outer_end_to_plate_edge'] >= 1 for t in tw)
        rep.setdefault('tweak', tw)
        # rev6.3 spots now plate colour
        spots_plate = all((lead_px(c, p) == np.array(PLATE)).all() for p in L63)
        assert spots_plate
        # no other lead-ink pixels left in band: every pixel differing from rev6.3 lies inside union of rev6.2 + rev6.3 lead boxes
        union = np.zeros((240, 320), bool)
        for p in L62 + L63:
            x0, y0, x1, y1 = bbox(p); union[y0 - 4:y1 + 5, x0 - 4:x1 + 5] = True   # includes 3px extension and 1px shade
        d63 = (c != a63).any(2)
        assert not (d63 & ~union).any()
        plate_region = np.zeros((240, 320), bool); plate_region[PY0:PY1 + 1, PX0:PX1 + 1] = True
        # (rev6.3 lead boxes padded may cross the plate edge; irrelevant)
        outside_ok = np.array_equal(c[~plate_region], a63[~plate_region])
        assert outside_ok
        rep['gates'][f'marquee{k}'] = {'lead_pixels_match_rev6_2_20of20': bool(lead_ok), 'rev6_3_lead_spots_filled_plate': bool(spots_plate), 'rev6_3_lead_px_cleared': cleared,
                                       'diff_vs_rev6_3_only_in_lead_boxes': True, 'outside_plate_region_byte_identical_to_rev6_3': bool(outside_ok), 'px_changed_vs_rev6_3': int(d63.sum())}
        path = f'{H}/ext_1x/CONTROLbot_rev6_4_marquee{k}_EXT320x240.png'; Image.fromarray(c.astype(np.uint8)).save(path)
        if k == 2:
            int_im = Image.open(dst).convert('RGB')
            W, Hh = 40 + 640 + 40 + 480 + 40, 78 + 480 + 56
            im = Image.new('RGB', (W, Hh), (20, 21, 24)); d = ImageDraw.Draw(im)
            d.text((40, 12), 'BOTcyd on Adv, landscape rev6.4  |  CONTROLbot (boot page)  |  marquee position 2 of 3', font=font(20, True), fill=(235, 238, 245))
            d.text((40, 40), 'MOCK ONLY, not firmware. 16 px plate band kept from rev6.3; leads at rev6.2 positions next to the face, lengthened 3 px outward, 1 px darker UI-ink shade on one edge.', font=font(12), fill=(150, 156, 166))
            d.text((40, 56), f'EXT 320x240 (main) | plate x{PX0}-{PX1} y{PY0}-{PY1} (182x182), face x86-233 y46-193', font=font(12, True), fill=(220, 224, 232))
            d.text((720, 56), 'INT 240x135  |  unchanged', font=font(12, True), fill=(220, 224, 232))
            im.paste(Image.fromarray(c.astype(np.uint8)).resize((640, 480), Image.NEAREST), (40, 80)); im.paste(int_im.resize((480, 270), Image.NEAREST), (720, 80))
            d.rectangle([39, 79, 40 + 640, 80 + 480], outline=(90, 94, 102)); d.rectangle([719, 79, 720 + 480, 80 + 270], outline=(90, 94, 102))
            im.save(f'{H}/frames/CONTROLbot_rev6_4_marquee2.png')
            zy0, zy1, zx0, zx1 = 22, 229, 55, 265
            w_, h_ = (zx1 - zx0) * 3, (zy1 - zy0) * 3
            z = Image.new('RGB', (3 * w_ + 80, h_ + 40), (30, 30, 34)); dz = ImageDraw.Draw(z)
            for j, (img, lab) in enumerate(((a62, 'rev6.2  band 8 px, leads next to face'), (a63, 'rev6.3  band 16 px, leads at plate edge'), (c, 'rev6.4  band 16 px, leads +3 px, shade'))):
                x = 10 + j * (w_ + 30)
                z.paste(Image.fromarray(img[zy0:zy1, zx0:zx1].astype(np.uint8)).resize((w_, h_), Image.NEAREST), (x, 34))
                dz.text((x, 8), lab, font=font(18, True), fill=(235, 238, 245))
            z.save(f'{H}/frames/CONTROLbot_rev6_4_plate_zoom3x_rev6_2_rev6_3_rev6_4.png')
    json.dump(rep, open(f'{H}/report_rev6_4.json', 'w'), indent=1); print(json.dumps(rep, indent=1))
main()
