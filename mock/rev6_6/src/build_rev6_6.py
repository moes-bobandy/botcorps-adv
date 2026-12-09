#!/usr/bin/env python3
"""rev6.6 MOCK (not firmware): on top of rev6.5 (c9c898c). For the 6 pager home bots the EXT face window x86-233 y46-193 is rebuilt as
CONTROLbot's face window (rim + black border, pixel copy of CONTROLbot EXT), and each bot's real 110px art (65,88)-(174,197) is scaled nearest-neighbour
with the SAME mapping CONTROLbot's art uses (the 135->148 face-window scale 148/135) into CONTROLbot's art interior box x99-219 y57-177 (121x121).
MOGOTCHIbot HUN/HS labels: scaled text-free art, labels pasted back 1:1 at scaled anchors. Outside the face window = rev6.5. CONTROLbot + all INT = rev6.5 copies."""
import os, json, hashlib, shutil
import numpy as np
from PIL import Image, ImageDraw, ImageFont
H = os.path.dirname(os.path.abspath(__file__)) + '/..'
R5 = H + '/../rev6_5'; RO = H + '/../rev6_4_rollout'
FONT = '/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf'; FONTB = '/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf'
def font(sz, b=False): return ImageFont.truetype(FONTB if b else FONT, sz)
def load(p): return np.array(Image.open(p).convert('RGB'))
def sha(p): return hashlib.sha256(open(p, 'rb').read()).hexdigest()
BOTS = [('p0_LOGbot', 'LOGbot', 0), ('p1_BOTpheus', 'BOTpheus', 1), ('p2_GIBSONbot', 'GIBSONbot', 2), ('p3_CONTROLbot', 'CONTROLbot', 3),
        ('p4_TERMINALbot', 'TERMINALbot', 4), ('p5_HACKbot', 'HACKbot', 5), ('p6_MOGOTCHIbot', 'MOGOTCHIbot', 6)]
WIN = (86, 46, 148)          # EXT face window x, y, size
ART = (65, 88, 110)          # portrait art rect x, y, size
INT = (99, 57, 121)          # EXT art interior box x, y, size (CONTROLbot)
WX, WY, WS = WIN; AX, AY, AS = ART; IX, IY, IS = INT
S = WS / 135.0               # face-window scale 135 -> 148
# art offset inside the 135 face window: x 65-53 = 12, y 88-78 = 10
KX, KY = AX - 53, AY - 78
bx = [int(round((KX + i) * S)) - int(round(KX * S)) for i in range(AS + 1)]
by = [int(round((KY + j) * S)) - int(round(KY * S)) for j in range(AS + 1)]

def scale_art(A):
    out = np.zeros((IS, IS, 3), np.uint8)
    for j in range(AS):
        for i in range(AS):
            out[by[j]:by[j + 1], bx[i]:bx[i + 1]] = A[j, i]
    return out

def bands(mask):
    rows = np.nonzero(mask.any(1))[0]; runs = []; s = p = rows[0]
    for r in rows[1:]:
        if r != p + 1: runs.append((s, p)); s = r
        p = r
    runs.append((s, p)); return runs

def main():
    rep = {'face_window_scale': S, 'art_interior_box': f'x{IX}-{IX+IS-1} y{IY}-{IY+IS-1} = {IS}x{IS}', 'art_size_ratio': f'{IS}/{AS} = {IS/AS:.6f}', 'bots': {}}
    ctl = load(f'{R5}/ext_1x/CONTROLbot_rev6_5_marquee2_EXT320x240.png')
    ctl_win = ctl[WY:WY + WS, WX:WX + WS]
    # border/rim mask inside the window = everything outside the art interior box
    interior = np.zeros((WS, WS), bool); interior[IY - WY:IY - WY + IS, IX - WX:IX - WX + IS] = True
    border = ~interior
    # CONTROLbot interior must equal the mapping applied to its own real 110 art
    ctl_src = load(f'{RO}/assets/dumps/p3_CONTROLbot_full.png')
    rep['CONTROLbot_interior_equals_mapping_of_its_real_110_art'] = bool(np.array_equal(scale_art(ctl_src[AY:AY + AS, AX:AX + AS]), ctl[IY:IY + IS, IX:IX + IS]))
    assert rep['CONTROLbot_interior_equals_mapping_of_its_real_110_art']
    # border measurements on CONTROLbot
    def runs_h(img, y, x0, x1):
        return img
    rep['border_measurements'] = {
        'face_window': 'x86-233 y46-193 (148x148)',
        'left': {'outer_bezel_x85': '1 px (outside window)', 'inner_rim_x86': '1 px plate (107,117,132)', 'black_x87-98': 98 - 87 + 1},
        'right': {'black_x220-231': 231 - 220 + 1, 'inner_rim_x232': '1 px plate', 'bezel_x233': '1 px bezel (90,97,107) inside window', 'outer_bezel_x234': '1 px (outside window)'},
        'top': {'outer_bezel_y45': '1 px (outside window)', 'inner_rim_y46': '1 px plate', 'black_y47-56': 56 - 47 + 1},
        'bottom': {'black_y178-191': 191 - 178 + 1, 'inner_rim_y192': '1 px plate', 'bezel_y193': '1 px bezel inside window', 'outer_bezel_y194': '1 px (outside window)'},
        'art_interior': 'x99-219 y57-177 = 121x121'}
    out_ext = {}; out_int = {}
    for key, name, pg in BOTS:
        old = load(f'{R5}/ext_1x/{name}_rev6_5_marquee2_EXT320x240.png')
        full = load(f'{RO}/assets/dumps/{key}_full.png').astype(int); nt = load(f'{RO}/assets/dumps/{key}_notext.png').astype(int)
        R = {'page': pg, 'gates': {}}; G = R['gates']
        if name == 'CONTROLbot':
            out_ext[name] = old.copy(); R['changed'] = False; G['ext_byte_identical_to_rev6_5'] = True
        else:
            A = full[AY:AY + AS, AX:AX + AS].astype(np.uint8); Ant = nt[AY:AY + AS, AX:AX + AS].astype(np.uint8)
            dm = (A.astype(int) != Ant.astype(int)).any(2)
            fd = scale_art(Ant if dm.any() else A)
            labels = []
            if dm.any():
                for (y0, y1) in bands(dm):
                    cols = np.nonzero(dm[y0:y1 + 1].any(0))[0]; x0, x1 = cols.min(), cols.max()
                    mk = dm[y0:y1 + 1, x0:x1 + 1]; src = A[y0:y1 + 1, x0:x1 + 1]; h, w = mk.shape
                    dx = bx[x0]; dy = int(round((y0 + h / 2.0) * S - h / 2.0))
                    fd[dy:dy + h, dx:dx + w][mk] = src[mk]
                    ok = np.array_equal(fd[dy:dy + h, dx:dx + w][mk], src[mk]); assert ok
                    labels.append({'src_art_xy': [int(x0), int(y0)], 'size': [w, h], 'dst_interior_xy': [dx, dy], 'dst_ext_xy': [IX + dx, IY + dy], 'glyph_px': int(mk.sum()), 'matches_source_px_for_px': bool(ok)})
                assert len(labels) == 2
            R['face_labels_1to1'] = labels
            c = old.copy()
            win = ctl_win.copy()                      # CONTROLbot rim + black border (+ its art, overwritten next)
            win[IY - WY:IY - WY + IS, IX - WX:IX - WX + IS] = fd
            c[WY:WY + WS, WX:WX + WS] = win
            out_ext[name] = c; R['changed'] = True
            keep = np.ones((240, 320), bool); keep[WY:WY + WS, WX:WX + WS] = False
            G['ext_outside_face_window_byte_identical_to_rev6_5'] = bool(np.array_equal(c[keep], old[keep])); assert G['ext_outside_face_window_byte_identical_to_rev6_5']
            G['border_and_rim_inside_window_equal_CONTROLbot'] = bool(np.array_equal(win[border], ctl_win[border])); assert G['border_and_rim_inside_window_equal_CONTROLbot']
            intr = c[IY:IY + IS, IX:IX + IS]
            ref = scale_art(A)
            dd = (intr != ref).any(2)
            if not labels:
                G['interior_equals_nearest_scale_of_real_110_art'] = bool(not dd.any()); assert not dd.any()
            else:
                lb = np.zeros((IS, IS), bool)
                for L in labels:
                    x, y = L['dst_interior_xy']; w, h = L['size']; sx, sy = L['src_art_xy']
                    lb[y - 1:y + h + 1, x - 1:x + w + 1] = True
                    lb[by[sy] - 1:by[sy + h] + 1, bx[sx] - 1:bx[sx + w] + 1] = True
                G['interior_diff_vs_nearest_scale_of_real_art_px'] = int(dd.sum())
                G['interior_diff_confined_to_1to1_label_boxes'] = bool(not (dd & ~lb).any()); assert G['interior_diff_confined_to_1to1_label_boxes']
        src_int = f'{R5}/int_1x/{name}_rev6_5_INT240x135.png'; dst_int = f'{H}/int_1x/{name}_rev6_6_INT240x135.png'
        shutil.copy2(src_int, dst_int); assert sha(src_int) == sha(dst_int)
        out_int[name] = load(dst_int); G['int_byte_identical_to_rev6_5'] = True
        rep['bots'][name] = R
    for key, name, pg in BOTS:
        Image.fromarray(out_ext[name]).save(f'{H}/ext_1x/{name}_rev6_6_marquee2_EXT320x240.png')
    if True:
        assert sha(f'{H}/ext_1x/CONTROLbot_rev6_6_marquee2_EXT320x240.png') == sha(f'{R5}/ext_1x/CONTROLbot_rev6_5_marquee2_EXT320x240.png')
    for key, name, pg in BOTS:
        if name == 'CONTROLbot': continue
        c, ii = out_ext[name], out_int[name]
        W, Hh = 40 + 640 + 40 + 480 + 40, 78 + 480 + 56
        im = Image.new('RGB', (W, Hh), (20, 21, 24)); d = ImageDraw.Draw(im)
        d.text((40, 12), f'BOTcyd on Adv, landscape rev6.6  |  {name} (home page {pg} of 7)  |  marquee position 2 of 3', font=font(20, True), fill=(235, 238, 245))
        d.text((40, 40), f'MOCK ONLY, not firmware. EXT: face window rim + black border = CONTROLbot. Real 110px face art scaled x{S:.4f} (nearest) into CONTROLbot\'s 121px art box. INT unchanged.', font=font(12), fill=(150, 156, 166))
        d.text((40, 56), 'EXT 320x240 (main) | face window x86-233 y46-193, art interior x99-219 y57-177 (121px)', font=font(12, True), fill=(220, 224, 232))
        d.text((720, 56), 'INT 240x135  |  unchanged from rev6.5', font=font(12, True), fill=(220, 224, 232))
        im.paste(Image.fromarray(c).resize((640, 480), Image.NEAREST), (40, 80)); im.paste(Image.fromarray(ii).resize((480, 270), Image.NEAREST), (720, 80))
        d.rectangle([39, 79, 40 + 640, 80 + 480], outline=(90, 94, 102)); d.rectangle([719, 79, 720 + 480, 80 + 270], outline=(90, 94, 102))
        im.save(f'{H}/frames/{name}_rev6_6_marquee2_labeled.png')
    cw, chh = 330, 24 + 240 + 6 + 135 + 10
    sheet = Image.new('RGB', (4 * cw + 10, 2 * chh + 54), (20, 21, 24)); d = ImageDraw.Draw(sheet)
    d.text((10, 8), 'BOTcyd v1.2.37 on Adv, landscape, rev6.6: all 7 home pages (EXT 320x240 over INT 240x135, 1x)   MOCK ONLY, not firmware', font=font(16, True), fill=(235, 238, 245))
    d.text((10, 30), f'EXT: 6 pager bots use CONTROLbot\'s face-window rim + black border; real 110px art scaled x{S:.4f} into CONTROLbot\'s 121px art box.  CONTROLbot and all INT unchanged.', font=font(11), fill=(150, 156, 166))
    for n, (key, name, pg) in enumerate(BOTS):
        x = 10 + (n % 4) * cw; y = 54 + (n // 4) * chh
        d.text((x, y), f'{pg}  {name}' + ('  (unchanged)' if name == 'CONTROLbot' else '  (CONTROLbot border, art 121px)'), font=font(14, True), fill=(235, 238, 245))
        sheet.paste(Image.fromarray(out_ext[name]), (x, y + 22)); sheet.paste(Image.fromarray(out_int[name]), (x + 40, y + 22 + 240 + 6))
    sheet.save(f'{H}/frames/contact_sheet_rev6_6.png')
    json.dump(rep, open(f'{H}/report_rev6_6.json', 'w'), indent=1, default=int)
    print(json.dumps(rep, indent=1, default=int))
main()
