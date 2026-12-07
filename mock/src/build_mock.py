#!/usr/bin/env python3
"""BOTcyd -> Adv landscape MOCK (mock only, not firmware).
Input : native_portrait/*.png  (real BOTcyd v1.2.37 renderer output, 240x320, host sim_live)
Output: ext_1x/<name>_EXT320x240.png
        - frames 01-16: whole frame lossless 90deg CW; chip face (LV_CB_FACE) then 90deg CCW in place (upright = portrait source)
        - frame 17 CALbot: composed pager-style page (HACKbot chrome + upright HACKbot green face + CALbot corner chips)
        frames/<name>.png  labeled frame: EXT 320x240 + INT placeholder, 2x nearest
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
 '17_CALbot_pager':'CALbot (pager-style, corner hold targets)'}
CAL_NAME = '17_CALbot_pager'
# CALbot chip packages in the portrait CALbot frame (tight box: gold pins + body + "CAL n" label)
CAL_CHIPS = {
    'CAL1': (33, 30, 71, 83),     # top-left in portrait
    'CAL2': (168, 30, 206, 83),   # top-right
    'CAL3': (168, 201, 206, 254), # bottom-right
    'CAL4': (33, 201, 71, 254),   # bottom-left
}
# landscape paste positions, 2px gap from chrome; sprites are 39x54, unscaled (labels stay readable)
CAL_POS = {'CAL1': (22, 33), 'CAL2': (255, 33), 'CAL4': (22, 153), 'CAL3': (255, 153)}
# HACKbot terminal after CW of LV_CB panel (45,220)-(196,290); measured from the cyan border
CAL_TERM = (29, 45, 99, 196)
PLATE = (107, 117, 132)  # dominant real pager plate color, sampled from HACKbot pixels around the face bezel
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
def flood_keep(chip):
    """Keep chip pixels; flood dark background from the crop corners so interior eyes stay."""
    h, w = chip.shape[:2]
    dark = (chip[:,:,0] <= 16) & (chip[:,:,1] <= 16) & (chip[:,:,2] <= 16)
    seen = np.zeros((h, w), bool); stack = []
    for x, y in ((0, 0), (w-1, 0), (0, h-1), (w-1, h-1)):
        if dark[y, x]: stack.append((x, y)); seen[y, x] = True
    while stack:
        x, y = stack.pop()
        for dx, dy in ((1,0),(-1,0),(0,1),(0,-1)):
            nx, ny = x+dx, y+dy
            if 0 <= nx < w and 0 <= ny < h and dark[ny, nx] and not seen[ny, nx]:
                seen[ny, nx] = True; stack.append((nx, ny))
    return ~seen
def compose_calbot(hack_land, cal_port):
    """Pager-style CALbot: HACKbot landscape chrome + upright green face, CALbot corner chips, no HACKbot terminal or ticker text."""
    m = hack_land.copy()
    tx0, ty0, tx1, ty1 = CAL_TERM
    m[ty0:ty1+1, tx0:tx1+1] = PLATE
    # replace ticker glyphs with a tiled 10px period of this same banner's real stripes; keep the gold edge at y239
    tile = m[20:30, 296:320].copy()
    for y in range(87, 239):
        m[y, 296:320] = tile[(y - 20) % 10]
    cal_notes = []
    for name, (cx0, cy0, cx1, cy1) in CAL_CHIPS.items():
        chip = cal_port[cy0:cy1+1, cx0:cx1+1].copy()
        keep = flood_keep(chip)
        px, py = CAL_POS[name]
        assert chip.shape[0] == 54 and chip.shape[1] == 39
        # clear of the face box and of the pin/banner/chiprow chrome
        assert px + 38 < 107 or py + 53 < 53 or px > 241 or py > 187, name
        assert 20 <= px and px + 38 <= 295 and 31 <= py and py + 53 <= 208, name
        region = m[py:py+54, px:px+39]
        region[keep] = chip[keep]
        m[py:py+54, px:px+39] = region
        cal_notes.append(f'{name} 39x54 unscaled at x{px}-x{px+38} y{py}-y{py+53} (kept {int(keep.sum())}/2106 px, dark board keyed out)')
    return m, cal_notes
def main():
    rep = {'rotation': 'whole frame clockwise 90deg (np.rot90 k=-1): portrait (x,y) -> landscape (X=319-y, Y=x); chip face then 90deg CCW in place so it matches the portrait source pixel for pixel. Frame 17 is a composed pager-style CALbot page (see that entry).', 'frames': {}}
    names = sorted(os.path.basename(f)[:-4] for f in glob.glob(H + '/native_portrait/*.png') if not os.path.basename(f).startswith('17_'))
    ph = int_placeholder(); ph.save(H + '/int_placeholder_240x135.png')
    mocks = {}
    x0, y0, x1, y1 = FACE
    mx0, mx1, my0, my1 = 319 - y1, 319 - y0, x0, x1   # face box after whole-frame CW
    FACE_IDS = ('01', '03', '04', '05', '06', '07', '08', '09')
    for n in names:
        a = np.array(Image.open(f'{H}/native_portrait/{n}.png').convert('RGB')); assert a.shape == (320, 240, 3)
        m = rot_cw(a).copy(); assert m.shape == (240, 320, 3)
        assert np.array_equal(np.rot90(m, k=1), a)   # lossless whole-frame CW: rotate back == original
        if n[:2] in FACE_IDS:
            before = m.copy()
            m[my0:my1+1, mx0:mx1+1] = np.rot90(m[my0:my1+1, mx0:mx1+1], k=1)  # 90deg CCW in place
            mask = np.ones(m.shape[:2], bool); mask[my0:my1+1, mx0:mx1+1] = False
            assert np.array_equal(m[mask], before[mask])
            assert np.array_equal(m[my0:my1+1, mx0:mx1+1], a[y0:y1+1, x0:x1+1])
        mocks[n] = m
        Image.fromarray(m).save(f'{H}/ext_1x/{n}_EXT320x240.png')
    # --- frame 17: pager-style CALbot, composed from real pixels ---
    hack_n = '07_pager5_HACKbot'
    cal_port = np.array(Image.open(f'{H}/native_portrait/17_CALbot_touch_calibration.png').convert('RGB'))
    cal_m, cal_notes = compose_calbot(mocks[hack_n], cal_port)
    hack_port = np.array(Image.open(f'{H}/native_portrait/{hack_n}.png').convert('RGB'))
    assert np.array_equal(cal_m[my0:my1+1, mx0:mx1+1], hack_port[y0:y1+1, x0:x1+1])
    # pins (excluding the banner columns we cleaned) unchanged from HACKbot landscape
    assert np.array_equal(cal_m[0:31, 0:296], mocks[hack_n][0:31, 0:296])
    assert np.array_equal(cal_m[209:240, 0:296], mocks[hack_n][209:240, 0:296])
    assert np.array_equal(cal_m[:, 0:20], mocks[hack_n][:, 0:20])
    mocks[CAL_NAME] = cal_m
    Image.fromarray(cal_m).save(f'{H}/ext_1x/{CAL_NAME}_EXT320x240.png')
    names = names + [CAL_NAME]
    # drop leftover old CALbot output name if present
    for pat in ('frames/17_CALbot_touch_calibration.png', 'ext_1x/17_CALbot_touch_calibration_EXT320x240.png'):
        p = os.path.join(H, pat)
        if os.path.exists(p): os.remove(p)
    ref = mocks['03_pager1_BOTpheus']
    for n in names:
        m = mocks[n]; r = {'portrait': '240x320', 'orientation_original': 'portrait'}
        def mt(a, b):
            k = b.any(2); return float(((a == b).all(2) & k).sum() / k.sum())
        top = mt(m[0:31, 19:290], ref[0:31, 19:290]); bot = mt(m[209:240, 19:290], ref[209:240, 19:290])
        has_pins = top > 0.8 and bot > 0.8
        PAGER = 'TOP rows y0-30 (portrait left strip) and BOTTOM rows y209-239 (portrait right strip), along the 320px long edges; banner on RIGHT edge x296-319, chip row on LEFT edge x0-19'
        r['pin_border'] = (PAGER if has_pins else 'none: this screen has no pin strips (full-screen art/UI); nothing to place')
        r['pin_nonblack_match_vs_ref_top_bottom'] = [round(top, 3), round(bot, 3)]
        if n == CAL_NAME:
            r['treatment'] = 'composed pager-style CALbot: real HACKbot landscape chrome (pins, banner stripes, chip row, coil, plate) + HACKbot green face upright in the same 135x135 box + four real CALbot corner chips, unscaled, dark board keyed out. HACKbot terminal filled with real plate color (107,117,132). Banner ticker text replaced with a 10px tile of this banner\'s own stripes; gold edge at y239 kept. Chips not scaled (39x54 already fits the corner pockets; scaling would break the 3x5 labels).'
            r['sources'] = {
                'chrome_and_face': '07_pager5_HACKbot (real v1.2.37 renderer, same CW + face-CCW treatment as the other pager pages)',
                'face_green': 'HACKbot center face (LV_CB_FACE), lime green eyes + matrix rain, matches HACKbot portrait pixel for pixel',
                'corner_targets': '17_CALbot_touch_calibration portrait: CAL 1-4 chip packages (not a crosshair; CALbot\'s hold targets are these chips)',
                'plate_fill': 'real plate color (107,117,132) sampled from HACKbot pixels around the face bezel, used only to cover the HACKbot terminal',
            }
            r['cal_chips'] = cal_notes
            r['chip_face_bbox_portrait'] = f'HACKbot LV_CB_FACE x{x0}-{x1} y{y0}-{y1} = 135x135'
            r['chip_face_bbox_mock'] = f'x{mx0}-{mx1} y{my0}-{my1} = 135x135'
            ok = np.array_equal(m[my0:my1+1, mx0:mx1+1], hack_port[y0:y1+1, x0:x1+1])
            r['face_matches_portrait_source_pixel_for_pixel'] = bool(ok)
            r['face_treatment'] = 'same upright HACKbot face as frame 07; no further rotation'
            assert ok
        else:
            a = np.array(Image.open(f'{H}/native_portrait/{n}.png').convert('RGB'))
            face_shown = n[:2] in FACE_IDS
            if face_shown:
                w, h = x1 - x0 + 1, y1 - y0 + 1
                r['chip_face_bbox_portrait'] = f'x{x0}-{x1} y{y0}-{y1} = {w}x{h}'
                r['chip_face_bbox_mock'] = f'x{mx0}-{mx1} y{my0}-{my1} = {mx1-mx0+1}x{my1-my0+1}'
                ok = np.array_equal(mocks[n][my0:my1+1, mx0:mx1+1], a[y0:y1+1, x0:x1+1])
                r['face_matches_portrait_source_pixel_for_pixel'] = bool(ok)
                r['face_treatment'] = '90deg CCW in place after whole-frame CW, same 135x135 box'
                assert ok and (mx1-mx0+1, my1-my0+1) == (h, w) == (135, 135)
            else:
                r['chip_face_bbox_portrait'] = r['chip_face_bbox_mock'] = 'n/a (no BOTcyd chip face on this screen)'
            r['treatment'] = 'whole frame lossless 90deg CW; chip face (if present) then 90deg CCW in place'
        W, Hh = 40 + 640 + 40 + 480 + 40, 78 + 480 + 56
        im = Image.new('RGB', (W, Hh), (20, 21, 24)); d = ImageDraw.Draw(im)
        d.text((40, 12), f'BOTcyd on Adv (landscape, EXT main)  |  {n[:2]}  {NAMES[n]}', font=font(20, True), fill=(235, 238, 245))
        cap = 'MOCK ONLY, not firmware. Frame 17 is a composed pager-style CALbot page: real HACKbot chrome and upright green face, real CALbot corner chips, no invented controls. Shown 2x nearest.' if n == CAL_NAME else 'MOCK ONLY, not firmware. Real BOTcyd v1.2.37 renderer pixels, whole frame rotated 90\u00b0 clockwise; chip face (if present) then rotated 90\u00b0 CCW in place so it sits upright, matching the portrait source. Shown 2x nearest.'
        d.text((40, 44), cap, font=font(12), fill=(150, 156, 166))
        d.text((40, 62), 'EXT 320x240 (main)', font=font(12, True), fill=(220, 224, 232)); d.text((720, 62), 'INT 240x135', font=font(12, True), fill=(220, 224, 232))
        im.paste(Image.fromarray(m).resize((640, 480), Image.NEAREST), (40, 80)); im.paste(ph.resize((480, 270), Image.NEAREST), (720, 80))
        d.rectangle([39, 79, 40 + 640, 80 + 480], outline=(90, 94, 102)); d.rectangle([719, 79, 720 + 480, 80 + 270], outline=(90, 94, 102))
        d.text((720, 360), f'EXT pin border: {"top + bottom long edges" if has_pins else "none on this screen"}', font=font(12), fill=(150, 156, 166))
        im.save(f'{H}/frames/{n}.png'); r['frame'] = f'frames/{n}.png'; r['ext_1x'] = f'ext_1x/{n}_EXT320x240.png'
        rep['frames'][n] = r
    cols = 4; cw, ch = 330, 14 + 240 + 4 + 135 + 12; rows = (len(names) + cols - 1) // cols
    S = Image.new('RGB', (cols * cw + 10, rows * ch + 40), (20, 21, 24)); d = ImageDraw.Draw(S)
    d.text((10, 8), 'BOTcyd on Adv, landscape MOCK (EXT 320x240 = whole portrait frame 90\u00b0 CW; chip face then 90\u00b0 CCW in place, upright vs source; 17 CALbot is a composed pager-style page). Not firmware.', font=font(13, True), fill=(235, 238, 245))
    for i, n in enumerate(names):
        x, y = 10 + (i % cols) * cw, 34 + (i // cols) * ch
        d.text((x, y), f'{n[:2]} {NAMES[n]}', font=font(10, True), fill=(255, 220, 90)); S.paste(Image.fromarray(mocks[n]), (x, y + 14)); S.paste(ph, (x, y + 14 + 244))
    S.save(H + '/contact_sheet.png')
    json.dump(rep, open(H + '/report.json', 'w'), indent=1, ensure_ascii=False)
    for n in names: print(n, rep['frames'][n]['chip_face_bbox_portrait'], '->', rep['frames'][n]['chip_face_bbox_mock'], rep['frames'][n]['pin_nonblack_match_vs_ref_top_bottom'])
main()
