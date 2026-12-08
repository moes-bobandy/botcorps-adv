#!/usr/bin/env python3
"""rev6.4 ROLLOUT MOCK (not firmware): rev6.4 CONTROLbot EXT layout (2b1a325) applied to every BOTcyd v1.2.37 home page, each with its own real content.
EXT = rev6.4 CONTROLbot marquee2 with (a) banner interior x1-318 y1-23 from the real lv_scene_ticker_tint of that page and
(b) the 148x148 face window x86-233 y46-193 = nearest scale (round(i*148/135)) of that page's real LV_CB_FACE crop P[78:213,53:188].
Everything else (side pin columns, plate, bezel, 20 rev6.4 face terminals in CONTROLbot UI ink, chip row) is the rev6.4 pixel set (identical on every page, proven by gate).
INT = that page's own terminal printout panel (152x71 at portrait 45,220): text-free panel (real sim, LV_CB_NOTEXT) nearest-stretched to 240x135,
text lines pasted back at 1:1 glyph pixels at their relative anchors. CONTROLbot keeps its rev6.4 control panel INT, other pages never show it."""
import os, json, hashlib
import numpy as np
from PIL import Image, ImageDraw, ImageFont
H = os.path.dirname(os.path.abspath(__file__)) + '/..'
M = H + '/..'
FONT = '/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf'; FONTB = '/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf'
def font(sz, b=False): return ImageFont.truetype(FONTB if b else FONT, sz)
def load(p): return np.array(Image.open(p).convert('RGB'))
def sha(p): return hashlib.sha256(open(p, 'rb').read()).hexdigest()
BOTS = [('p0_LOGbot', 'LOGbot', 0), ('p1_BOTpheus', 'BOTpheus', 1), ('p2_GIBSONbot', 'GIBSONbot', 2), ('p3_CONTROLbot', 'CONTROLbot', 3),
        ('p4_TERMINALbot', 'TERMINALbot', 4), ('p5_HACKbot', 'HACKbot', 5), ('p6_MOGOTCHIbot', 'MOGOTCHIbot', 6)]
FS = 148; S = FS / 135.0; FX0, FY0 = 86, 46
PANEL = (45, 220, 152, 71)        # portrait x, y, w, h
INT_W, INT_H = 240, 135
SX, SY = INT_W / PANEL[2], INT_H / PANEL[3]
bnd = [int(round(i * S)) for i in range(136)]

def scale_face(F):
    out = np.zeros((FS, FS, 3), np.uint8)
    for j in range(135):
        for i in range(135):
            out[bnd[j]:bnd[j + 1], bnd[i]:bnd[i + 1]] = F[j, i]
    return out

def bands(mask):
    rows = np.nonzero(mask.any(1))[0]; runs = []; s = p = rows[0]
    for r in rows[1:]:
        if r != p + 1: runs.append((s, p)); s = r
        p = r
    runs.append((s, p)); return runs

def main():
    base = load(f'{M}/rev6_4/ext_1x/CONTROLbot_rev6_4_marquee2_EXT320x240.png')
    r64_int = f'{M}/rev6_4/int_1x/CONTROLbot_rev6_4_INT240x135.png'
    cb_full = load(f'{H}/assets/dumps/p3_CONTROLbot_full.png')
    rep = {'bots': {}, 'scale': {'ext_face': f'{FS}/135 = {S:.6f} (rev6.4)', 'int': f'x {SX:.6f}, y {SY:.6f}'}}
    # shared-shell proof reference (settled CONTROLbot dump): faces differ, shell must not
    shell = np.ones((320, 240), bool); shell[78:213, 53:188] = False; shell[220:291, 45:197] = False; shell[:30] = False   # outside face, panel, and the banner + 7 page dots (y0-29: ticker animates, dots show the active page; both are removed/re-rendered in EXT)
    out_ext, out_int = {}, {}
    for key, name, pg in BOTS:
        full = load(f'{H}/assets/dumps/{key}_full.png').astype(int); nt = load(f'{H}/assets/dumps/{key}_notext.png').astype(int)
        R = {'page': pg}; G = {}
        # ---- shell gate: everything outside face window + panel is the same as CONTROLbot's real render (pins, coil, plate, chip row, bottom)
        d_shell = (full != cb_full.astype(int)).any(2) & shell
        G['shell_outside_face_and_panel_identical_to_CONTROLbot_real_render_px_diff'] = int(d_shell.sum()); assert d_shell.sum() == 0
        # ---- text-free sim diff must be confined to panel (+ MOGOTCHI face HUD labels)
        dm = (full != nt).any(2)
        outside = dm.copy(); outside[220:291, 45:197] = False
        # ---- EXT
        F = full[78:213, 53:188].astype(np.uint8); Fnt = nt[78:213, 53:188].astype(np.uint8)
        c = base.copy()
        ban = np.frombuffer(open(f'{H}/assets/banner/p{pg}_banner318_1.rgb', 'rb').read(), np.uint8).reshape(23, 318, 3)
        c[1:24, 1:319] = ban
        labels_face = []
        if outside.any():                                  # MOGOTCHIbot HUN/HS labels inside the face: text-free face, labels pasted back 1:1
            fm = outside[78:213, 53:188]; assert outside.sum() == fm.sum()
            fd = scale_face(Fnt); lab_ok = True
            for (y0, y1) in bands(fm):
                cols = np.nonzero(fm[y0:y1 + 1].any(0))[0]; x0, x1 = cols.min(), cols.max()
                mk = fm[y0:y1 + 1, x0:x1 + 1]; src = F[y0:y1 + 1, x0:x1 + 1]
                h, w = mk.shape
                dx = bnd[x0]; dy = int(round((y0 + h / 2.0) * S - h / 2.0))
                reg = fd[dy:dy + h, dx:dx + w]
                before = reg.copy(); reg[mk] = src[mk]
                ok = np.array_equal(reg[mk], src[mk]); lab_ok &= ok
                bgblack = bool((before[~mk] == 0).all()) if (~mk).any() else True
                labels_face.append({'src_face_xy': [int(x0), int(y0)], 'size': [w, h], 'dst_face_xy': [dx, dy], 'dst_ext_xy': [FX0 + dx, FY0 + dy], 'glyph_px': int(mk.sum()), 'matches_source_px_for_px': bool(ok),
                                    'bg_under_label_box_before_paste': 'black field' if bgblack else 'mixed'})
            assert lab_ok and len(labels_face) == 2
            fd_final = fd
        else:
            fd_final = scale_face(F)
        c[FY0:FY0 + FS, FX0:FX0 + FS] = fd_final
        # EXT gates
        keep = np.ones((240, 320), bool); keep[1:24, 1:319] = False; keep[FY0:FY0 + FS, FX0:FX0 + FS] = False
        G['ext_outside_banner_interior_and_face_window_byte_identical_to_rev6_4'] = bool(np.array_equal(c[keep], base[keep])); assert G['ext_outside_banner_interior_and_face_window_byte_identical_to_rev6_4']
        G['ext_banner_interior_equals_page_real_ticker_render'] = bool(np.array_equal(c[1:24, 1:319], ban)); assert G['ext_banner_interior_equals_page_real_ticker_render']
        if not labels_face:
            refc = scale_face(F); G['ext_face_equals_nearest_scale_of_real_LV_CB_FACE_crop'] = bool(np.array_equal(c[FY0:FY0 + FS, FX0:FX0 + FS], refc)); assert G['ext_face_equals_nearest_scale_of_real_LV_CB_FACE_crop']
        else:
            fz = scale_face(F); dd = (c[FY0:FY0 + FS, FX0:FX0 + FS] != fz).any(2)
            G['ext_face_equals_nearest_scale_of_real_face_except_1to1_labels_px'] = int(dd.sum())
            # outside the label boxes the face equals nearest scale of the real face
            lb = np.zeros((FS, FS), bool)
            for L in labels_face: x, y = L['dst_face_xy']; w, h = L['size']; lb[y - 1:y + h + 1, x - 14:x + w + 14] = True   # padded boxes (scaled text-free HUD bg + moved label)
            G['ext_face_diff_vs_plain_scale_confined_to_label_boxes'] = bool(not (dd & ~lb).any()); assert G['ext_face_diff_vs_plain_scale_confined_to_label_boxes']
        R['face_labels_1to1'] = labels_face
        out_ext[name] = c
        # ---- INT
        if name == 'CONTROLbot':
            ii = np.array(Image.open(r64_int).convert('RGB')); R['int'] = 'CONTROLbot rev6.4 control panel (unchanged copy)'
            out_int[name] = ii; R['gates'] = G; rep['bots'][name] = R; continue
        px, py, pw, ph = PANEL
        po = full[py:py + ph, px:px + pw]; pn = nt[py:py + ph, px:px + pw]
        pm = (po != pn).any(2)
        st = np.array(Image.fromarray(pn.astype(np.uint8)).resize((INT_W, INT_H), Image.NEAREST)).astype(int)
        out = st.copy()
        field = np.array([int(v) for v in np.bincount((st[8:-8, 8:-8, 0].astype(int) * 65536 + st[8:-8, 8:-8, 1] * 256 + st[8:-8, 8:-8, 2]).ravel()).argmax().__int__().to_bytes(3, 'big')])
        lab = []; pasted = np.zeros((INT_H, INT_W), bool)
        bl = bands(pm)
        assert len(bl) >= 4
        for (y0, y1) in bl:
            cols = np.nonzero(pm[y0:y1 + 1].any(0))[0]
            segs = [(cols.min(), cols.max(), 'left')]
            if name == 'LOGbot' and y0 + py < 232:       # tab strip: SCAN | SYS | EX.DATA are three separate cells
                segs = []
                for a, b in ((6, 6 + 4 * 6 - 1), (36, 36 + 3 * 6 - 1), (104, 104 + 7 * 6 - 1)):
                    cc = cols[(cols >= a - 1) & (cols <= b + 1)]; assert len(cc); segs.append((cc.min(), cc.max(), 'center'))
                assert sum(1 for _ in segs) == 3
            for (x0, x1, mode) in segs:
                mk = pm[y0:y1 + 1, x0:x1 + 1]; src = po[y0:y1 + 1, x0:x1 + 1]; h, w = mk.shape
                dy = int(round((y0 + h / 2.0) * SY - h / 2.0))
                dx = int(round((x0 + w / 2.0) * SX - w / 2.0)) if mode == 'center' else int(round(x0 * SX))
                reg = out[dy:dy + h, dx:dx + w]; under = st[dy:dy + h, dx:dx + w]
                assert 0 <= dy and dy + h <= INT_H and 0 <= dx and dx + w <= INT_W
                touched = int(((under[mk] != field).any(1)).sum())      # glyph px that land on anything but the empty field (border/rule/bar)
                reg[mk] = src[mk]; pasted[dy:dy + h, dx:dx + w] |= mk
                ok = np.array_equal(out[dy:dy + h, dx:dx + w][mk], src[mk])
                bbox_clear = int(((under != field).any(2)).sum())
                m_edge = min(dx, dy, INT_W - (dx + w), INT_H - (dy + h))
                lab.append({'src_panel_xy': [int(x0), int(y0)], 'size': [w, h], 'dst_xy': [dx, dy], 'anchor': mode, 'glyph_px': int(mk.sum()), 'matches_source_px_for_px': bool(ok),
                            'glyph_px_over_non_field_bg': touched, 'non_field_bg_px_in_bbox': bbox_clear, 'min_margin_to_INT_edge': int(m_edge)})
                assert ok
        diff = (out != st).any(2)
        G['int_outside_pasted_glyphs_equals_nearest_stretch_of_text_free_panel'] = bool(not (diff & ~pasted).any()); assert G['int_outside_pasted_glyphs_equals_nearest_stretch_of_text_free_panel']
        G['int_changed_px_vs_stretch'] = int(diff.sum())
        G['int_labels'] = len(lab); G['int_labels_all_match_source_px_for_px'] = all(l['matches_source_px_for_px'] for l in lab)
        G['int_labels_glyph_px_over_border_or_rule'] = sum(l['glyph_px_over_non_field_bg'] for l in lab)
        G['int_min_label_margin_to_edge'] = min(l['min_margin_to_INT_edge'] for l in lab)
        R['int_labels'] = lab; R['int_field_rgb'] = [int(v) for v in field]
        out_int[name] = out.astype(np.uint8)
        R['gates'] = G; rep['bots'][name] = R
    # ---- write
    for key, name, pg in BOTS:
        if name == 'CONTROLbot':
            Image.fromarray(out_ext[name]).save(f'{H}/ext_1x/{name}_rev6_4_rollout_marquee2_EXT320x240.png')
            r64 = load(f'{M}/rev6_4/ext_1x/CONTROLbot_rev6_4_marquee2_EXT320x240.png')
            rep['bots'][name]['gates']['pipeline_reproduces_rev6_4_CONTROLbot_marquee2_byte_for_byte'] = bool(np.array_equal(out_ext[name], r64)); assert np.array_equal(out_ext[name], r64)
        else:
            Image.fromarray(out_ext[name]).save(f'{H}/ext_1x/{name}_rev6_4_rollout_marquee2_EXT320x240.png')
        Image.fromarray(out_int[name]).save(f'{H}/int_1x/{name}_rev6_4_rollout_INT240x135.png')
    # labeled frames
    for key, name, pg in BOTS:
        c, ii = out_ext[name], out_int[name]
        W, Hh = 40 + 640 + 40 + 480 + 40, 78 + 480 + 56
        im = Image.new('RGB', (W, Hh), (20, 21, 24)); d = ImageDraw.Draw(im)
        d.text((40, 12), f'BOTcyd on Adv, landscape rev6.4 rollout  |  {name} (home page {pg} of 7)  |  marquee position 2 of 3', font=font(20, True), fill=(235, 238, 245))
        d.text((40, 40), 'MOCK ONLY, not firmware. EXT = rev6.4 layout with this bot\'s own real banner + face. INT = this bot\'s own panel, stretched edge to edge, text 1:1.', font=font(12), fill=(150, 156, 166))
        d.text((40, 56), 'EXT 320x240 (main) | face 148px at x86-233 y46-193, plate x69-250 y29-210', font=font(12, True), fill=(220, 224, 232))
        d.text((720, 56), 'INT 240x135  |  ' + ('CONTROLbot control panel (rev6.4)' if name == 'CONTROLbot' else 'terminal printout panel 152x71 -> 240x135, labels 1:1'), font=font(12, True), fill=(220, 224, 232))
        im.paste(Image.fromarray(c).resize((640, 480), Image.NEAREST), (40, 80)); im.paste(Image.fromarray(ii).resize((480, 270), Image.NEAREST), (720, 80))
        d.rectangle([39, 79, 40 + 640, 80 + 480], outline=(90, 94, 102)); d.rectangle([719, 79, 720 + 480, 80 + 270], outline=(90, 94, 102))
        im.save(f'{H}/frames/{name}_rev6_4_rollout_marquee2_labeled.png')
    # contact sheet
    cw, chh = 330, 24 + 240 + 6 + 135 + 10
    sheet = Image.new('RGB', (4 * cw + 10, 2 * chh + 54), (20, 21, 24)); d = ImageDraw.Draw(sheet)
    d.text((10, 8), 'BOTcyd v1.2.37 on Adv, landscape, rev6.4 rollout: all 7 home pages (EXT 320x240 over INT 240x135, 1x)   MOCK ONLY, not firmware', font=font(16, True), fill=(235, 238, 245))
    d.text((10, 30), 'EXT: rev6.4 layout, each bot\'s own banner + face.  INT: each bot\'s own terminal panel (CONTROLbot: its control panel).  Font 1:1.', font=font(11), fill=(150, 156, 166))
    for n, (key, name, pg) in enumerate(BOTS):
        x = 10 + (n % 4) * cw; y = 54 + (n // 4) * chh
        d.text((x, y), f'{pg + 1 if False else pg}  {name}', font=font(14, True), fill=(235, 238, 245))
        sheet.paste(Image.fromarray(out_ext[name]), (x, y + 22)); sheet.paste(Image.fromarray(out_int[name]), (x + 40, y + 22 + 240 + 6))
    sheet.save(f'{H}/frames/contact_sheet_rev6_4_rollout.png')
    json.dump(rep, open(f'{H}/report_rev6_4_rollout.json', 'w'), indent=1, default=int); print(json.dumps({k: v['gates'] for k, v in rep['bots'].items()}, indent=1, default=int))
main()
