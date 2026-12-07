#!/usr/bin/env python3
"""rev4 MOCK (not firmware): CONTROLbot only.
EXT 320x240 = rev3 byte-identical (coil still off).
INT 240x135 = the real CYD CONTROLbot control panel (LV_CB 152x71) placed 1:1, unchanged, on an empty black background.
No scale, restyle, recolor, relabel, or button rearrange."""
import os, json, hashlib, shutil
import numpy as np
from PIL import Image, ImageDraw, ImageFont
H = os.path.dirname(os.path.abspath(__file__)) + '/..'
REV3 = H + '/../rev3'
FONT = '/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf'
FONTB = '/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf'
def font(sz, b=False): return ImageFont.truetype(FONTB if b else FONT, sz)
def sha(p): return hashlib.sha256(open(p, 'rb').read()).hexdigest()
# Official panel rect from src/live/controlbot/lv_controlbot_panel.h
PX0, PY0, PW, PH = 45, 220, 152, 71   # x45..196, y220..290 inclusive
INT_W, INT_H = 240, 135
# centered 1:1
IX = (INT_W - PW) // 2   # 44
IY = (INT_H - PH) // 2   # 32
REV3_SHA = {
    1: '2964f3ab420f4fa699bf93edc1953fb2e7ae27c68ab2bc6c6bdaa3032d9d0685',
    2: '7031552b6ec7fafb5abe470c328adb3dfd3a23c7aa44f714b7993cfd99dca87c',
    3: 'cc15209a6d81b5a57d2993995b73770cb2b84d46f6e2798daf6d041759af3f4d',
}
def main():
    port = np.array(Image.open(H + '/../native_portrait/05_pager3_CONTROLbot.png').convert('RGB'))
    assert port.shape == (320, 240, 3)
    panel = port[PY0:PY0+PH, PX0:PX0+PW].copy()
    assert panel.shape == (PH, PW, 3)
    # INT: empty black + unscaled panel
    intp = np.zeros((INT_H, INT_W, 3), np.uint8)
    intp[IY:IY+PH, IX:IX+PW] = panel
    assert np.array_equal(intp[IY:IY+PH, IX:IX+PW], panel)
    # empty region is black
    mask = np.ones((INT_H, INT_W), bool); mask[IY:IY+PH, IX:IX+PW] = False
    assert (intp[mask] == 0).all()
    Image.fromarray(intp).save(f'{H}/int_1x/CONTROLbot_rev4_INT240x135.png')
    int_im = Image.fromarray(intp)
    rep = {
        'panel_source': 'native_portrait/05_pager3_CONTROLbot.png, crop LV_CB_PX0/PY0/PW/PH from lv_controlbot_panel.h (v1.2.37 5049370)',
        'panel_bbox_portrait': f'x{PX0}-{PX0+PW-1} y{PY0}-{PY0+PH-1}',
        'panel_size_wxh': f'{PW}x{PH}',
        'int_size': f'{INT_W}x{INT_H}',
        'placement_offset_xy': [IX, IY],
        'placement_bbox_int': f'x{IX}-{IX+PW-1} y{IY}-{IY+PH-1}',
        'fits_1to1': PW <= INT_W and PH <= INT_H,
        'leftover_px': {'horizontal': INT_W-PW, 'vertical': INT_H-PH},
        'background': 'empty black (0,0,0); no new chrome, frame, or label on the INT pixels',
        'panel_unchanged_asserted': True,
        'ext_byte_identical_to_rev3': {},
        'frames': {},
    }
    assert rep['fits_1to1'] and IX == 44 and IY == 32
    for k in (1, 2, 3):
        src = f'{REV3}/ext_1x/CONTROLbot_rev3_marquee{k}_EXT320x240.png'
        dst = f'{H}/ext_1x/CONTROLbot_rev4_marquee{k}_EXT320x240.png'
        shutil.copy2(src, dst)
        h = sha(dst)
        assert h == REV3_SHA[k], (k, h, REV3_SHA[k])
        # also pixel-compare
        a = np.array(Image.open(src).convert('RGB')); b = np.array(Image.open(dst).convert('RGB'))
        assert a.shape == (240, 320, 3) and np.array_equal(a, b)
        rep['ext_byte_identical_to_rev3'][f'marquee{k}'] = h
        # labeled combined frame, same chrome as rev3
        W, Hh = 40 + 640 + 40 + 480 + 40, 78 + 480 + 56
        im = Image.new('RGB', (W, Hh), (20, 21, 24)); d = ImageDraw.Draw(im)
        d.text((40, 12), f'BOTcyd on Adv, landscape rev4  |  CONTROLbot (boot page)  |  marquee position {k} of 3', font=font(20, True), fill=(235, 238, 245))
        d.text((40, 44), 'MOCK ONLY, not firmware. EXT is byte-identical to rev3. INT is the real 152x71 CONTROLbot panel, unscaled, centered at (44,32) on empty black. Shown 2x nearest.', font=font(12), fill=(150, 156, 166))
        d.text((40, 62), 'EXT 320x240 (main)', font=font(12, True), fill=(220, 224, 232))
        d.text((720, 62), 'INT 240x135  |  panel 152x71 at x44,y32', font=font(12, True), fill=(220, 224, 232))
        im.paste(Image.fromarray(a).resize((640, 480), Image.NEAREST), (40, 80))
        im.paste(int_im.resize((480, 270), Image.NEAREST), (720, 80))
        d.rectangle([39, 79, 40 + 640, 80 + 480], outline=(90, 94, 102))
        d.rectangle([719, 79, 720 + 480, 80 + 270], outline=(90, 94, 102))
        path = f'{H}/frames/CONTROLbot_rev4_marquee{k}.png'
        im.save(path)
        rep['frames'][f'marquee{k}'] = path
    json.dump(rep, open(f'{H}/report_rev4.json', 'w'), indent=1)
    print(json.dumps(rep, indent=1))
main()
