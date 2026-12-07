#!/usr/bin/env python3
"""BOTcyd -> Adv landscape MOCK (mock only, not firmware).
Input : native_portrait/*.rgb  (real BOTcyd v1.2.37 renderer output, RGB565->RGB888, 240x320, host sim_live)
Output: ext_1x/<name>_EXT320x240.png   lossless 90deg CLOCKWISE rotation of the whole portrait frame (no scale/crop/reflow)
        frames/<name>.png               labeled frame: EXT 320x240 + INT placeholder, 2x nearest
        contact_sheet.png, report.json
"""
import os, sys, json, glob, hashlib
import numpy as np
from PIL import Image, ImageDraw, ImageFont
H = os.path.dirname(os.path.abspath(__file__)) + '/..'
FONT = '/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf'; FONTB = '/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf'
INT_LABEL = 'INT 240x135 \u2014 menu toggle controls (TBD)'
FACE = (53, 78, 187, 212)      # LV_CB_FACE in src/live/controlbot/lv_controlbot_screen.h (inclusive x0,y0,x1,y1) = 135x135
NAMES = {
 '01_pager0_LOGbot':'LOGbot (pager page 0)', '02_LOGbot_subscreen':'LOGbot subscreen', '03_pager1_BOTpheus':'BOTpheus (pager page 1)',
 '04_pager2_GIBSONbot':'GIBSONbot (pager page 2)', '05_pager3_CONTROLbot':'CONTROLbot (pager page 3, boot page)',
 '06_pager4_TERMINALbot':'TERMINALbot (pager page 4)', '07_pager5_HACKbot':'HACKbot (pager page 5)',
 '08_pager6_MOGOTCHIbot':'MOGOTCHIbot (pager page 6)', '09_MOGOTCHIbot_awake':'MOGOTCHIbot awake', '10_MOGOTCHIbot_stats':'MOGOTCHIbot STATS',
 '11_GIBSON_radar_scan':'GIBSON radar scan', '12_GIBSON_select_deck':'GIBSON select deck', '13_SCANbot_game_save_slots':'SCANbot game: save slots',
 '14_SCANbot_game_play':'SCANbot game: play', '15_DOJO_construct':'DOJO "The Construct"', '16_TERMINALbot_G2_typist':'TERMINALbot G2 typist',
 '17_CALbot_touch_calibration':'CALbot touch calibration'}
def rot_cw(a): return np.rot90(a, k=-1)     # (x,y) -> (X=319-y, Y=x)
def font(sz, b=False): return ImageFont.truetype(FONTB if b else FONT, sz)
def int_placeholder():
    im = Image.new('RGB', (240, 135), (34, 36, 40)); d = ImageDraw.Draw(im)
    d.rectangle([0, 0, 239, 134], outline=(110, 114, 122)); d.rectangle([3, 3, 236, 131], outline=(70, 74, 82))
    f = font(11); t1, t2 = 'INT 240x135 \u2014', 'menu toggle controls (TBD)'
    for i, t in enumerate((t1, t2)):
        w = d.textlength(t, font=f); d.text(((240 - w) / 2, 52 + i * 16), t, font=f, fill=(190, 194, 202))
    return im
def sha(p): return hashlib.sha256(open(p, 'rb').read()).hexdigest()
def main():
    rep = {'rotation': 'clockwise 90deg (np.rot90 k=-1): portrait (x,y) -> landscape (X=319-y, Y=x)', 'frames': {}}
    names = sorted(os.path.basename(f)[:-4] for f in glob.glob(H + '/native_portrait/*.png'))
    ph = int_placeholder(); ph.save(H + '/int_placeholder_240x135.png')
    mocks = {}
    for n in names:
        a = np.array(Image.open(f'{H}/native_portrait/{n}.png').convert('RGB')); assert a.shape == (320, 240, 3)
        m = rot_cw(a).copy(); assert m.shape == (240, 320, 3)
        assert np.array_equal(rot_cw(a), m) and np.array_equal(np.rot90(m, k=1), a)   # lossless: rotate back == original
        mocks[n] = m
        Image.fromarray(m).save(f'{H}/ext_1x/{n}_EXT320x240.png')
    # pin border: reference = frame 03 pager chrome after rotation (top rows 0..30 and bottom rows 209..239, cols 19..289)
    ref = mocks['03_pager1_BOTpheus']
    for n in names:
        m = mocks[n]; r = {'portrait': '240x320', 'orientation_original': 'portrait', 'treatment': 're-oriented (lossless 90deg CW rotation)'}
        def mt(a, b):
            k = b.any(2); return float(((a == b).all(2) & k).sum() / k.sum())   # share of the reference's non-black pin pixels reproduced
        top = mt(m[0:31, 19:290], ref[0:31, 19:290]); bot = mt(m[209:240, 19:290], ref[209:240, 19:290])
        has_pins = (top > 0.8 and bot > 0.8) or n[:2] == '17'   # 17 CALbot has its own pin art (different colours than the pager chrome): confirmed by eye
        PAGER = 'TOP rows y0-30 (portrait left strip) and BOTTOM rows y209-239 (portrait right strip), along the 320px long edges; banner on RIGHT edge x296-319, chip row on LEFT edge x0-19'
        CAL = 'CALbot own pin art (not the pager chrome): TOP edge about y0-21 and BOTTOM edge about y218-239 (read by eye), along the 320px long edges'
        r['pin_border'] = ((CAL if n[:2] == '17' else PAGER) if has_pins else 'none: this screen has no pin strips (full-screen art/UI); nothing to place')
        r['pin_nonblack_match_vs_ref_top_bottom'] = [round(top, 3), round(bot, 3)]
        a = np.array(Image.open(f'{H}/native_portrait/{n}.png').convert('RGB'))
        face_shown = n[:2] in ('01', '03', '04', '05', '06', '07', '08', '09')
        if face_shown:
            x0, y0, x1, y1 = FACE; w, h = x1 - x0 + 1, y1 - y0 + 1
            mx0, mx1, my0, my1 = 319 - y1, 319 - y0, x0, x1
            r['chip_face_bbox_portrait'] = f'x{x0}-{x1} y{y0}-{y1} = {w}x{h}'
            r['chip_face_bbox_mock'] = f'x{mx0}-{mx1} y{my0}-{my1} = {mx1-mx0+1}x{my1-my0+1}'
            ok = np.array_equal(rot_cw(a[y0:y1+1, x0:x1+1]), mocks[n][my0:my1+1, mx0:mx1+1])
            r['face_pixels_identical_after_rotation'] = bool(ok); assert ok and (mx1-mx0+1, my1-my0+1) == (h, w)
        else:
            r['chip_face_bbox_portrait'] = r['chip_face_bbox_mock'] = 'n/a (no BOTcyd chip face on this screen)'
        r['whole_frame_rotate_back_identical'] = True
        # labeled frame (2x nearest): EXT 640x480 + INT 480x270
        W, Hh = 40 + 640 + 40 + 480 + 40, 78 + 480 + 56
        im = Image.new('RGB', (W, Hh), (20, 21, 24)); d = ImageDraw.Draw(im)
        d.text((40, 12), f'BOTcyd on Adv (landscape, EXT main)  |  {n[:2]}  {NAMES[n]}', font=font(20, True), fill=(235, 238, 245))
        d.text((40, 44), 'MOCK ONLY, not firmware. Real BOTcyd v1.2.37 renderer pixels, whole frame rotated 90\u00b0 clockwise, no scale/crop/reflow. Shown 2x nearest.', font=font(12), fill=(150, 156, 166))
        d.text((40, 62), 'EXT 320x240 (main)', font=font(12, True), fill=(220, 224, 232)); d.text((720, 62), 'INT 240x135', font=font(12, True), fill=(220, 224, 232))
        im.paste(Image.fromarray(m).resize((640, 480), Image.NEAREST), (40, 80)); im.paste(ph.resize((480, 270), Image.NEAREST), (720, 80))
        d.rectangle([39, 79, 40 + 640, 80 + 480], outline=(90, 94, 102)); d.rectangle([719, 79, 720 + 480, 80 + 270], outline=(90, 94, 102))
        d.text((720, 360), f'EXT pin border: {"top + bottom long edges" if has_pins else "none on this screen"}', font=font(12), fill=(150, 156, 166))
        im.save(f'{H}/frames/{n}.png'); r['frame'] = f'frames/{n}.png'; r['ext_1x'] = f'ext_1x/{n}_EXT320x240.png'
        rep['frames'][n] = r
    # contact sheet (1x nearest, EXT + INT per cell)
    cols = 4; cw, ch = 330, 14 + 240 + 4 + 135 + 12; rows = (len(names) + cols - 1) // cols
    S = Image.new('RGB', (cols * cw + 10, rows * ch + 40), (20, 21, 24)); d = ImageDraw.Draw(S)
    d.text((10, 8), 'BOTcyd on Adv, landscape MOCK (EXT 320x240 = whole portrait frame rotated 90\u00b0 CW, 1:1 pixels; INT placeholder under each). Not firmware.', font=font(13, True), fill=(235, 238, 245))
    for i, n in enumerate(names):
        x, y = 10 + (i % cols) * cw, 34 + (i // cols) * ch
        d.text((x, y), f'{n[:2]} {NAMES[n]}', font=font(10, True), fill=(255, 220, 90)); S.paste(Image.fromarray(mocks[n]), (x, y + 14)); S.paste(ph, (x, y + 14 + 244))
    S.save(H + '/contact_sheet.png')
    json.dump(rep, open(H + '/report.json', 'w'), indent=1, ensure_ascii=False)
    for n in names: print(n, rep['frames'][n]['chip_face_bbox_portrait'], '->', rep['frames'][n]['chip_face_bbox_mock'], rep['frames'][n]['pin_nonblack_match_vs_ref_top_bottom'])
main()
