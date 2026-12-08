#!/usr/bin/env python3
"""rev6.3 MOCK (not firmware): rev6.2 with the even grey plate band 8 -> 16 px on every side; the 20 face leads move out to the new plate edge.
Face (148 px, x86-233 y46-193), bezel, banner, side pin columns, chip row, INT: unchanged. Plate drawn over whatever it covers; overlaps are reported."""
import os, json, re, shutil
import numpy as np
from PIL import Image, ImageDraw, ImageFont
H = os.path.dirname(os.path.abspath(__file__)) + '/..'
R62 = H + '/../rev6_2'
FONT = '/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf'; FONTB = '/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf'
def font(sz, b=False): return ImageFont.truetype(FONTB if b else FONT, sz)
import hashlib
def sha(p): return hashlib.sha256(open(p, 'rb').read()).hexdigest()
def load(p): return np.array(Image.open(p).convert('RGB'))
PLATE = (107, 117, 132); BEZEL = (90, 97, 107)
FX0, FX1, FY0, FY1 = 86, 233, 46, 193                  # face inclusive (148 px)
RX0, RX1, RY0, RY1 = FX0 - 1, FX1 + 1, FY0 - 1, FY1 + 1  # bezel ring inclusive: x85-234 y45-194
BAND = 16
PX0, PX1, PY0, PY1 = RX0 - BAND, RX1 + BAND, RY0 - BAND, RY1 + BAND   # x69-250 y29-210
LEAD_LEN, LEAD_W, LEAD_PITCH, MARGIN = 5, 2, 25, 3     # same lead size / pitch as rev6.2; outer margin to plate edge 3 px (as rev6.2)
CHIP = (62, 207, 256, 227)                               # chip row inclusive (rev6.2)
BANNER_BOTTOM = 23
pin_rgb = {}
for ln in open(H + '/src/pins_color.txt'):
    m = re.match(r'PIN (\w) (\d) .* rgb=(\d+),(\d+),(\d+)', ln)
    if m: pin_rgb[(m.group(1), int(m.group(2)))] = tuple(int(m.group(i)) for i in (3, 4, 5))
assert len(pin_rgb) == 20

def main():
    assert (PX0, PX1, PY0, PY1) == (69, 250, 29, 210) and PX1 - PX0 + 1 == 182
    rep = {'plate': {'bbox': f'x{PX0}-{PX1} y{PY0}-{PY1}', 'size': f'{PX1-PX0+1}x{PY1-PY0+1}', 'band_px_per_side': {'top': RY0 - PY0, 'bottom': PY1 - RY1, 'left': RX0 - PX0, 'right': PX1 - RX1}}, 'frames': {}, 'gates': {}}
    dst = f'{H}/int_1x/CONTROLbot_rev6_3_INT240x135.png'; shutil.copy2(f'{R62}/int_1x/CONTROLbot_rev6_2_INT240x135.png', dst)
    rep['gates']['INT_byte_identical_to_rev6_2'] = sha(dst)
    for k in (1, 2, 3):
        b = load(f'{R62}/ext_1x/CONTROLbot_rev6_2_marquee{k}_EXT320x240.png')
        c = b.copy()
        # clear the OLD rev6.2 leads (they are inside the new band) back to plate colour: locate them by their ink
        # draw new plate over the new plate rect (covers old plate, black margins, and whatever overlaps)
        c[PY0:PY1 + 1, PX0:PX1 + 1] = PLATE
        # bezel ring + face: restore rev6.2 bytes
        c[RY0, RX0:RX1 + 1] = b[RY0, RX0:RX1 + 1]; c[RY1, RX0:RX1 + 1] = b[RY1, RX0:RX1 + 1]
        c[RY0:RY1 + 1, RX0] = b[RY0:RY1 + 1, RX0]; c[RY0:RY1 + 1, RX1] = b[RY0:RY1 + 1, RX1]
        c[FY0:FY1 + 1, FX0:FX1 + 1] = b[FY0:FY1 + 1, FX0:FX1 + 1]
        # leads: outer edge MARGIN px inside the plate edge
        cx, cy = 160, 120; pins = []
        for i in range(5):
            off = (i - 2) * LEAD_PITCH
            x0 = cx - 1 + off; y0 = cy - 1 + off
            t = PY0 + MARGIN; c[t:t + LEAD_LEN, x0:x0 + LEAD_W] = pin_rgb[('T', i)]; pins.append(('T', i, x0, t, LEAD_W, LEAD_LEN))
            bb = PY1 - MARGIN - LEAD_LEN + 1; c[bb:bb + LEAD_LEN, x0:x0 + LEAD_W] = pin_rgb[('B', i)]; pins.append(('B', i, x0, bb, LEAD_W, LEAD_LEN))
            l = PX0 + MARGIN; c[y0:y0 + LEAD_W, l:l + LEAD_LEN] = pin_rgb[('L', i)]; pins.append(('L', i, l, y0, LEAD_LEN, LEAD_W))
            r = PX1 - MARGIN - LEAD_LEN + 1; c[y0:y0 + LEAD_W, r:r + LEAD_LEN] = pin_rgb[('R', i)]; pins.append(('R', i, r, y0, LEAD_LEN, LEAD_W))
        # ---- gates
        assert np.array_equal(c[FY0:FY1 + 1, FX0:FX1 + 1], b[FY0:FY1 + 1, FX0:FX1 + 1])
        for arr in (c[RY0, RX0:RX1 + 1], c[RY1, RX0:RX1 + 1], c[RY0:RY1 + 1, RX0], c[RY0:RY1 + 1, RX1]):
            assert (arr == np.array(BEZEL)).all()
        bw = rep['plate']['band_px_per_side']; assert set(bw.values()) == {BAND}
        # plate colour check: pixels of new plate that are not face/bezel/lead are plate colour; no new grey
        leadmask = np.zeros((240, 320), bool)
        for s, i, x, y, w, h in pins:
            blk = c[y:y + h, x:x + w]; assert (blk == np.array(pin_rgb[(s, i)])).all(); leadmask[y:y + h, x:x + w] = True
            assert PX0 <= x and x + w - 1 <= PX1 and PY0 <= y and y + h - 1 <= PY1
        for s in 'TBLR':
            xs = sorted((p[2] if s in 'TB' else p[3]) for p in pins if p[0] == s)
            assert [q - p for p, q in zip(xs, xs[1:])] == [LEAD_PITCH] * 4
        region = np.zeros((240, 320), bool); region[PY0:PY1 + 1, PX0:PX1 + 1] = True
        inner = np.zeros_like(region); inner[RY0:RY1 + 1, RX0:RX1 + 1] = True      # bezel + face
        band = region & ~inner & ~leadmask
        assert (c[band] == np.array(PLATE)).all()
        # old leads gone: rev6.2 lead pixels outside new leads are plate colour
        # outside new plate region identical
        assert np.array_equal(c[~region], b[~region])
        # overlaps
        chip = np.zeros_like(region); chip[CHIP[1]:CHIP[3] + 1, CHIP[0]:CHIP[2] + 1] = True
        ov = region & chip
        ys, xs = np.where(ov)
        changed = (c != b).any(2)
        rep['gates'][f'marquee{k}'] = {
            'outside_new_plate_byte_identical_to_rev6_2': True,
            'face_byte_identical': True,
            'band_plate_colour_only': True,
            'overlap_plate_vs_chip_row_px': int(ov.sum()),
            'overlap_bbox': f'x{xs.min()}-{xs.max()} y{ys.min()}-{ys.max()}' if ov.sum() else None,
            'overlap_rows': sorted(set(map(int, ys))),
            'overlap_px_changed_from_rev6_2': int((ov & changed).sum()),
            'overlap_plate_vs_banner_px': int((region[:BANNER_BOTTOM + 1]).sum()),
        }
        path = f'{H}/ext_1x/CONTROLbot_rev6_3_marquee{k}_EXT320x240.png'; Image.fromarray(c.astype(np.uint8)).save(path)
        if k == 2:
            int_im = Image.open(dst).convert('RGB')
            W, Hh = 40 + 640 + 40 + 480 + 40, 78 + 480 + 56
            im = Image.new('RGB', (W, Hh), (20, 21, 24)); d = ImageDraw.Draw(im)
            d.text((40, 12), 'BOTcyd on Adv, landscape rev6.3  |  CONTROLbot (boot page)  |  marquee position 2 of 3', font=font(20, True), fill=(235, 238, 245))
            d.text((40, 40), 'MOCK ONLY, not firmware. Plate band 16 px on every side (was 8). Face 148 px centered (160,120). Leads moved out to the new plate edge. Plate bottom overlaps the chip row.', font=font(12), fill=(150, 156, 166))
            d.text((40, 56), f'EXT 320x240 (main) | plate x{PX0}-{PX1} y{PY0}-{PY1} ({PX1-PX0+1}x{PY1-PY0+1}), face x{FX0}-{FX1} y{FY0}-{FY1}', font=font(12, True), fill=(220, 224, 232))
            d.text((720, 56), 'INT 240x135  |  unchanged from rev6.2', font=font(12, True), fill=(220, 224, 232))
            im.paste(Image.fromarray(c.astype(np.uint8)).resize((640, 480), Image.NEAREST), (40, 80)); im.paste(int_im.resize((480, 270), Image.NEAREST), (720, 80))
            d.rectangle([39, 79, 40 + 640, 80 + 480], outline=(90, 94, 102)); d.rectangle([719, 79, 720 + 480, 80 + 270], outline=(90, 94, 102))
            im.save(f'{H}/frames/CONTROLbot_rev6_3_marquee2.png')
            # zoom 3x side by side
            zy0, zy1, zx0, zx1 = 22, 229, 55, 265
            w_, h_ = (zx1 - zx0) * 3, (zy1 - zy0) * 3
            z = Image.new('RGB', (2 * w_ + 60, h_ + 40), (30, 30, 34)); dz = ImageDraw.Draw(z)
            z.paste(Image.fromarray(b[zy0:zy1, zx0:zx1].astype(np.uint8)).resize((w_, h_), Image.NEAREST), (10, 34))
            z.paste(Image.fromarray(c[zy0:zy1, zx0:zx1].astype(np.uint8)).resize((w_, h_), Image.NEAREST), (w_ + 50, 34))
            dz.text((10, 8), 'rev6.2  plate band 8 px', font=font(18, True), fill=(235, 238, 245))
            dz.text((w_ + 50, 8), 'rev6.3  plate band 16 px', font=font(18, True), fill=(235, 238, 245))
            z.save(f'{H}/frames/CONTROLbot_rev6_3_plate_zoom3x_rev6_2_vs_rev6_3.png')
            rep['leads'] = [{'side': s, 'i': i, 'bbox': f'x{x}-{x+w-1} y{y}-{y+h-1}', 'rgb': list(pin_rgb[(s, i)])} for s, i, x, y, w, h in pins]
    json.dump(rep, open(f'{H}/report_rev6_3.json', 'w'), indent=1, default=str)
    print(json.dumps({k_: v for k_, v in rep.items() if k_ != 'leads'}, indent=1, default=str))
    print(json.dumps(rep['leads'][:6]))
main()
