#!/usr/bin/env python3
"""rev6.5 MOCK (not firmware): on top of the rev6.4 rollout (4f05025). For the 6 pager home bots, the real face art = the 110x110 pager face rect
(65,88)-(174,197) (LV_PG_FX_X0/Y0, LV_PG_FX_S 110) is scaled uniformly nearest-neighbor 148/110 = 1.345455 to fill the 148px face window x86-233 y46-193.
MOGOTCHIbot HUN/HS HUD labels: text-free art (real sim, LV_CB_NOTEXT) scaled, labels pasted back 1:1 at the scaled anchor. CONTROLbot EXT + all INT = rollout copies."""
import os, json, hashlib, shutil
import numpy as np
from PIL import Image, ImageDraw, ImageFont
H = os.path.dirname(os.path.abspath(__file__)) + '/..'
RO = H + '/../rev6_4_rollout'
FONT = '/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf'; FONTB = '/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf'
def font(sz, b=False): return ImageFont.truetype(FONTB if b else FONT, sz)
def load(p): return np.array(Image.open(p).convert('RGB'))
def sha(p): return hashlib.sha256(open(p, 'rb').read()).hexdigest()
BOTS = [('p0_LOGbot', 'LOGbot', 0), ('p1_BOTpheus', 'BOTpheus', 1), ('p2_GIBSONbot', 'GIBSONbot', 2), ('p3_CONTROLbot', 'CONTROLbot', 3),
        ('p4_TERMINALbot', 'TERMINALbot', 4), ('p5_HACKbot', 'HACKbot', 5), ('p6_MOGOTCHIbot', 'MOGOTCHIbot', 6)]
ART = (65, 88, 110)                 # portrait x, y, size of the pager face art rect
WIN = (86, 46, 148)                 # EXT face window x, y, size
AX, AY, AS = ART; WX, WY, WS = WIN
S = WS / AS
bnd = [int(round(i * S)) for i in range(AS + 1)]
PLATE = (107, 117, 132); BEZEL = (90, 97, 107)

def scale_art(A):
    out = np.zeros((WS, WS, 3), np.uint8)
    for j in range(AS):
        for i in range(AS):
            out[bnd[j]:bnd[j + 1], bnd[i]:bnd[i + 1]] = A[j, i]
    return out

def bands(mask):
    rows = np.nonzero(mask.any(1))[0]; runs = []; s = p = rows[0]
    for r in rows[1:]:
        if r != p + 1: runs.append((s, p)); s = r
        p = r
    runs.append((s, p)); return runs

def main():
    rep = {'scale': {'factor': S, 'ratio': f'{WS}/{AS} = {S:.6f}', 'both_axes': True, 'filter': 'nearest, source-index boundaries round(i*148/110)'}, 'bots': {}}
    rim = None
    out_ext = {}; out_int = {}
    for key, name, pg in BOTS:
        old = load(f'{RO}/ext_1x/{name}_rev6_4_rollout_marquee2_EXT320x240.png')
        full = load(f'{RO}/assets/dumps/{key}_full.png').astype(int); nt = load(f'{RO}/assets/dumps/{key}_notext.png').astype(int)
        R = {'page': pg, 'gates': {}}; G = R['gates']
        if name == 'CONTROLbot':
            out_ext[name] = old.copy(); R['changed'] = False
            R['gates']['ext_byte_identical_to_rollout'] = True
        else:
            A = full[AY:AY + AS, AX:AX + AS].astype(np.uint8); Ant = nt[AY:AY + AS, AX:AX + AS].astype(np.uint8)
            # the art rect must be surrounded by black inside the portrait face window (nothing of the art outside the rect, nothing of the frame inside)
            fw = full[78:213, 53:188]; lx, ly = AX - 53, AY - 78
            ring = np.ones((135, 135), bool); ring[ly:ly + AS, lx:lx + AS] = False
            ring[0] = False; ring[:, 0] = False; ring[-2:] = False; ring[:, -2:] = False   # outer rim rows/cols of LV_CB_FACE (plate/bezel)
            G['portrait_black_gutter_around_art_rect_nonblack_px'] = int((fw != 0).any(2)[ring].sum()); assert G['portrait_black_gutter_around_art_rect_nonblack_px'] == 0
            fd = scale_art(Ant if name == 'MOGOTCHIbot' else A)
            labels = []
            dm = (A.astype(int) != Ant.astype(int)).any(2)
            if dm.any():
                for (y0, y1) in bands(dm):
                    cols = np.nonzero(dm[y0:y1 + 1].any(0))[0]; x0, x1 = cols.min(), cols.max()
                    mk = dm[y0:y1 + 1, x0:x1 + 1]; src = A[y0:y1 + 1, x0:x1 + 1]; h, w = mk.shape
                    dx = bnd[x0]; dy = int(round((y0 + h / 2.0) * S - h / 2.0))
                    reg = fd[dy:dy + h, dx:dx + w]; reg[mk] = src[mk]
                    ok = np.array_equal(fd[dy:dy + h, dx:dx + w][mk], src[mk]); assert ok
                    labels.append({'src_art_xy': [int(x0), int(y0)], 'size': [w, h], 'dst_window_xy': [dx, dy], 'dst_ext_xy': [WX + dx, WY + dy], 'glyph_px': int(mk.sum()), 'matches_source_px_for_px': bool(ok)})
                assert len(labels) == 2
            R['face_labels_1to1'] = labels
            c = old.copy()
            c[WY:WY + WS, WX:WX + WS] = fd
            out_ext[name] = c
            # gates
            keep = np.ones((240, 320), bool); keep[WY:WY + WS, WX:WX + WS] = False
            G['ext_outside_face_window_byte_identical_to_rollout'] = bool(np.array_equal(c[keep], old[keep])); assert G['ext_outside_face_window_byte_identical_to_rollout']
            ref = scale_art(A)
            win = c[WY:WY + WS, WX:WX + WS]
            dd = (win != ref).any(2)
            if not labels:
                G['face_window_equals_nearest_scale_of_real_art_crop_110'] = bool(not dd.any()); assert not dd.any()
            else:
                lb = np.zeros((WS, WS), bool)
                for L in labels:
                    x, y = L['dst_window_xy']; w, h = L['size']; sx, sy = L['src_art_xy']
                    lb[y - 1:y + h + 1, x - 1:x + w + 1] = True                                   # 1:1 pasted label box
                    lb[bnd[sy] - 1:bnd[sy + h] + 1, bnd[sx] - 1:bnd[sx + w] + 1] = True            # scaled source label box
                G['face_window_diff_vs_nearest_scale_of_real_art_px'] = int(dd.sum())
                G['face_window_diff_confined_to_1to1_label_boxes'] = bool(not (dd & ~lb).any()); assert G['face_window_diff_confined_to_1to1_label_boxes']
            # window corners / edges: does the scaled art cover the rim (plate/bezel) pixels that sit inside the 148 window in the rollout?
            ow = old[WY:WY + WS, WX:WX + WS]
            rimm = np.zeros((WS, WS), bool)
            for col in (PLATE, BEZEL): rimm |= (ow == np.array(col)).all(2)
            # rim = border strips only (exclude plate-coloured content); restrict to outer 3 px of window
            edge = np.zeros((WS, WS), bool); edge[:2] = True; edge[-2:] = True; edge[:, :2] = True; edge[:, -2:] = True
            rimm &= edge
            G['rim_px_inside_window_in_rollout'] = int(rimm.sum())
            G['rim_px_overwritten_by_scaled_art'] = int((rimm & (win != ow).any(2)).sum())
            R['changed'] = True
        # INT: unchanged copy of rollout
        src_int = f'{RO}/int_1x/{name}_rev6_4_rollout_INT240x135.png'; dst_int = f'{H}/int_1x/{name}_rev6_5_INT240x135.png'
        shutil.copy2(src_int, dst_int); assert sha(src_int) == sha(dst_int)
        out_int[name] = load(dst_int)
        G['int_byte_identical_to_rollout'] = True
        rep['bots'][name] = R
    for key, name, pg in BOTS:
        Image.fromarray(out_ext[name]).save(f'{H}/ext_1x/{name}_rev6_5_marquee2_EXT320x240.png')
        if name == 'CONTROLbot':
            assert sha(f'{H}/ext_1x/{name}_rev6_5_marquee2_EXT320x240.png') == sha(f'{RO}/ext_1x/{name}_rev6_4_rollout_marquee2_EXT320x240.png')
    # labeled frames for changed bots
    for key, name, pg in BOTS:
        if name == 'CONTROLbot': continue
        c, ii = out_ext[name], out_int[name]
        W, Hh = 40 + 640 + 40 + 480 + 40, 78 + 480 + 56
        im = Image.new('RGB', (W, Hh), (20, 21, 24)); d = ImageDraw.Draw(im)
        d.text((40, 12), f'BOTcyd on Adv, landscape rev6.5  |  {name} (home page {pg} of 7)  |  marquee position 2 of 3', font=font(20, True), fill=(235, 238, 245))
        d.text((40, 40), f'MOCK ONLY, not firmware. EXT: real 110px face art scaled x{S:.4f} (uniform, nearest) to fill the 148px face window. Everything else = rev6.4 rollout. INT unchanged.', font=font(12), fill=(150, 156, 166))
        d.text((40, 56), 'EXT 320x240 (main) | face art 110x110 -> 148x148 at x86-233 y46-193', font=font(12, True), fill=(220, 224, 232))
        d.text((720, 56), 'INT 240x135  |  unchanged from rev6.4 rollout', font=font(12, True), fill=(220, 224, 232))
        im.paste(Image.fromarray(c).resize((640, 480), Image.NEAREST), (40, 80)); im.paste(Image.fromarray(ii).resize((480, 270), Image.NEAREST), (720, 80))
        d.rectangle([39, 79, 40 + 640, 80 + 480], outline=(90, 94, 102)); d.rectangle([719, 79, 720 + 480, 80 + 270], outline=(90, 94, 102))
        im.save(f'{H}/frames/{name}_rev6_5_marquee2_labeled.png')
    # contact sheet
    cw, chh = 330, 24 + 240 + 6 + 135 + 10
    sheet = Image.new('RGB', (4 * cw + 10, 2 * chh + 54), (20, 21, 24)); d = ImageDraw.Draw(sheet)
    d.text((10, 8), 'BOTcyd v1.2.37 on Adv, landscape, rev6.5: all 7 home pages (EXT 320x240 over INT 240x135, 1x)   MOCK ONLY, not firmware', font=font(16, True), fill=(235, 238, 245))
    d.text((10, 30), f'EXT: 6 pager bots have their real 110px face art scaled x{S:.4f} to fill the 148px face window; CONTROLbot unchanged.  INT: unchanged from rev6.4 rollout.', font=font(11), fill=(150, 156, 166))
    for n, (key, name, pg) in enumerate(BOTS):
        x = 10 + (n % 4) * cw; y = 54 + (n // 4) * chh
        d.text((x, y), f'{pg}  {name}' + ('  (unchanged)' if name == 'CONTROLbot' else f'  (face art x{S:.3f})'), font=font(14, True), fill=(235, 238, 245))
        sheet.paste(Image.fromarray(out_ext[name]), (x, y + 22)); sheet.paste(Image.fromarray(out_int[name]), (x + 40, y + 22 + 240 + 6))
    sheet.save(f'{H}/frames/contact_sheet_rev6_5.png')
    json.dump(rep, open(f'{H}/report_rev6_5.json', 'w'), indent=1, default=int)
    print(json.dumps(rep, indent=1, default=int))
main()
