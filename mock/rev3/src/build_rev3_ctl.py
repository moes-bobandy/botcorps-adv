#!/usr/bin/env python3
"""rev3 MOCK (not firmware): BOTcyd CONTROLbot (boot page) laid out NATIVELY at 320x240 for the Adv EXT screen.
Every pixel is a copy of the real v1.2.37 renderer output, rearranged (no rotation, no scaling, nothing redrawn):
  banner interior : real lv_scene_ticker_tint rendered at 318x23 (assets/banner318_*.rgb, via src/tick_band.cpp)
  everything else : crops of the real 240x320 CONTROLbot frame (assets/05_pager3_CONTROLbot.rgb, same state as native_portrait/05)
Fills (not real art), listed in README_rev3.md: black base, strip filler rows (copies of a pad-free strip row), 1px plate bottom edge (copy of the plate's own top-edge row)."""
import os, json, hashlib
import numpy as np
from PIL import Image, ImageDraw, ImageFont
H = os.path.dirname(os.path.abspath(__file__)) + '/..'
FONT = '/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf'; FONTB = '/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf'
def font(sz, b=False): return ImageFont.truetype(FONTB if b else FONT, sz)
P = np.frombuffer(open(f'{H}/assets/05_pager3_CONTROLbot.rgb', 'rb').read(), np.uint8).reshape(320, 240, 3)
# sanity: identical to the committed portrait dump
Q = np.array(Image.open(f'{H}/../native_portrait/05_pager3_CONTROLbot.png').convert('RGB')); assert np.array_equal(P, Q)
GOLD = P[0, 0]
FACE = (53, 78, 187, 212)  # LV_CB_FACE inclusive
def new_canvas():
    c = np.zeros((240, 320, 3), np.uint8)   # black base (real board background is black between pin strips and plate)
    c[0, :] = GOLD; c[239, :] = GOLD         # outer gold border rows: copies of portrait row 0 / 319
    c[:, 0] = GOLD[None, :]; c[:, 319] = GOLD[None, :]   # only used on the banner rows below; strips bring their own x0/x319
    return c
def build(k):
    ban = np.frombuffer(open(f'{H}/assets/banner318_{k}.rgb', 'rb').read(), np.uint8).reshape(23, 318, 3)
    c = np.zeros((240, 320, 3), np.uint8)
    # --- banner: y0 gold border row, y1..23 real ticker scene (x1..318), x0/x319 gold edge columns (copies of portrait x0 / x239)
    c[0, :] = GOLD
    c[1:24, 1:319] = ban
    c[0:24, 0] = P[0:24, 0]; c[0:24, 319] = P[0:24, 239]
    # --- pin strips on the VERTICAL edges: left = portrait x0..30, right = portrait x209..239 (31 cols each)
    def strip(px0, lx0):
        c[24:220, lx0:lx0 + 31] = P[25:221, px0:px0 + 31]       # banner->pads 0..13 (portrait rows 25..220, shifted up 1)
        c[220:228, lx0:lx0 + 31] = P[26:27, px0:px0 + 31]         # filler: 8 copies of a pad-free strip row (portrait row 26)
        c[228:240, lx0:lx0 + 31] = P[308:320, px0:px0 + 31]       # mounting-hole ring + bottom border (portrait rows 308..319)
    strip(0, 0); strip(209, 289)
    # --- bottom frame continues across the interior: copy of pad-free portrait columns, rows 310..319 (black, purple line y317, gold border y319)
    c[230:240, 31:289] = P[310:320, 40:41]
    # --- plate block (face, ticks, plate bevel): portrait x31..208, y70..219 -> centered so the face is dead center
    BX, BY = 71, 45
    c[BY:BY + 150, BX:BX + 178] = P[70:220, 31:209]
    c[BY + 150, BX:BX + 178] = P[70, 31:209]                      # FILL: 1px bottom edge = copy of the plate's own top-edge row (panel is not placed)
    # --- page pips (real dots under the banner) and the bottom chip row (real squares + pips line)
    c[26:32, 123:196] = P[25:31, 84:157]
    c[200:219, BX:BX + 178] = P[293:312, 31:209]
    return c
def int_placeholder():
    im = Image.new('RGB', (240, 135), (34, 36, 40)); d = ImageDraw.Draw(im)
    d.rectangle([0, 0, 239, 134], outline=(110, 114, 122)); d.rectangle([3, 3, 236, 131], outline=(70, 74, 82))
    f = font(11)
    for i, t in enumerate(('INT 240x135 \u2014', 'menu toggle controls (TBD)')):
        w = d.textlength(t, font=f); d.text(((240 - w) / 2, 52 + i * 16), t, font=f, fill=(190, 194, 202))
    return im
def main():
    ph = int_placeholder(); rep = {}
    x0, y0, x1, y1 = FACE
    FX, FY = BXY = (71 + (53 - 31), 45 + (78 - 70))     # face top-left in the landscape frame
    for k in range(3):
        c = build(k)
        face_ok = np.array_equal(c[FY:FY + 135, FX:FX + 135], P[y0:y1 + 1, x0:x1 + 1])
        assert face_ok and (FX, FY) == (93, 53)
        name = f'CONTROLbot_rev3_marquee{k+1}'
        Image.fromarray(c).save(f'{H}/ext_1x/{name}_EXT320x240.png')
        W, Hh = 40 + 640 + 40 + 480 + 40, 78 + 480 + 56
        im = Image.new('RGB', (W, Hh), (20, 21, 24)); d = ImageDraw.Draw(im)
        d.text((40, 12), f'BOTcyd on Adv, landscape rev3  |  CONTROLbot (boot page)  |  marquee position {k+1} of 3', font=font(20, True), fill=(235, 238, 245))
        d.text((40, 44), 'MOCK ONLY, not firmware. EXT laid out natively 320x240 from real v1.2.37 renderer pixels (rearranged, not rotated, not scaled). Shown 2x nearest.', font=font(12), fill=(150, 156, 166))
        d.text((40, 62), 'EXT 320x240 (main)', font=font(12, True), fill=(220, 224, 232)); d.text((720, 62), 'INT 240x135', font=font(12, True), fill=(220, 224, 232))
        im.paste(Image.fromarray(c).resize((640, 480), Image.NEAREST), (40, 80)); im.paste(ph.resize((480, 270), Image.NEAREST), (720, 80))
        d.rectangle([39, 79, 40 + 640, 80 + 480], outline=(90, 94, 102)); d.rectangle([719, 79, 720 + 480, 80 + 270], outline=(90, 94, 102))
        im.save(f'{H}/frames/{name}.png')
        rep[name] = {'face_bbox_ext': f'x{FX}-{FX+134} y{FY}-{FY+134} = 135x135', 'face_matches_portrait_LV_CB_FACE_pixel_for_pixel': bool(face_ok), 'face_center': [FX + 67, FY + 67]}
    json.dump(rep, open(f'{H}/report_rev3.json', 'w'), indent=1)
    print(json.dumps(rep, indent=1))
main()
