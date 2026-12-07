#!/usr/bin/env python3
"""rev5 MOCK (not firmware): CONTROLbot INT only.
Panel boxes/buttons/borders/bars: nearest-neighbor stretch 152x71 -> 240x135, edge to edge.
Text labels: original 1:1 glyph pixels, pasted into their stretched cells at the same relative anchor.
Text-free panel: real host sim, copy of lv_controlbot_panel.h with lv_cb_text returning when LV_CB_NOTEXT is set.
EXT 320x240: byte-identical copy of rev4."""
import os, json, hashlib, shutil
import numpy as np
from PIL import Image, ImageDraw, ImageFont

H = os.path.dirname(os.path.abspath(__file__)) + '/..'
REV4 = H + '/../rev4'
FONT = '/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf'
FONTB = '/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf'
def font(sz, b=False): return ImageFont.truetype(FONTB if b else FONT, sz)
def sha(p): return hashlib.sha256(open(p, 'rb').read()).hexdigest()

PW, PH = 152, 71
INT_W, INT_H = 240, 135
REV4_EXT_SHA = {
    1: '2964f3ab420f4fa699bf93edc1953fb2e7ae27c68ab2bc6c6bdaa3032d9d0685',
    2: '7031552b6ec7fafb5abe470c328adb3dfd3a23c7aa44f714b7993cfd99dca87c',
    3: 'cc15209a6d81b5a57d2993995b73770cb2b84d46f6e2798daf6d041759af3f4d',
}

# Label draw positions, panel-relative (portrait - (45, 220)), from lv_cb_bar / lv_cb_btn.
# GLCD 5x7, advance 6, text width = 6*n - 1, height 7.
TW = lambda n: 6 * n - 1

def bar(x, y, label, value):
    w = 68
    vx = x + w - 3 - TW(len(value))
    return [(label, x + 3, y + 3), (value, vx, y + 3)]

def btn(x, y, label, value, w=39):
    h = 34
    by = y + 12
    bh = h - 15
    bx = x + 3
    bw = w - 6
    return [(label, x + (w - TW(len(label))) // 2, y + 3),
            (value, bx + (bw - TW(len(value))) // 2, by + (bh - 7) // 2)]

L = []
L += bar(46, 221, 'CONTRST', 'OFF')
L += bar(46, 244, 'SLEEP', 'OFF')
L += bar(46, 267, 'BRIGHT', '80%')
L += btn(116, 221, 'RECAL', 'TOUCH')
L += btn(157, 221, 'ROTATE', 'PORT')
L += btn(116, 256, 'EXIT', 'OFF', 80)
keys = ['CONTRST', 'OFF@bar1', 'SLEEP', 'OFF@bar2', 'BRIGHT', '80%',
        'RECAL', 'TOUCH', 'ROTATE', 'PORT', 'EXIT', 'OFF@exit']

# Cells, panel-relative inclusive.
# BAR* outer frames. Button outer frames. Inner value boxes of buttons: bx=x+3, by=y+12, bw=w-6, bh=h-15.
# CONTRST value badge from lv_cb_bar: {vx-1, ty-1, vx+vw, ty+7} inclusive = x48-66 y3-11.
CELLS = {
    'BAR1': (1, 1, 68, 22), 'BAR2': (1, 24, 68, 45), 'BAR3': (1, 47, 68, 68),
    'RECAL': (71, 1, 109, 34), 'ROTATE': (112, 1, 150, 34), 'EXIT': (71, 36, 150, 69),
    'CONTRST_BADGE': (48, 3, 66, 11),
}
def inner(x, y, w):
    h = 34
    by = y + 12; bh = h - 15; bx = x + 3; bw = w - 6
    return (bx - 45, by - 220, bx + bw - 1 - 45, by + bh - 1 - 220)
CELLS['RECAL_IN'] = inner(116, 221, 39)
CELLS['ROTATE_IN'] = inner(157, 221, 39)
CELLS['EXIT_IN'] = inner(116, 256, 80)

LAB = {
    'CONTRST': 'BAR1',
    'OFF@bar1': 'CONTRST_BADGE',  # own purple value badge, so the 1px inset is kept
    'SLEEP': 'BAR2', 'OFF@bar2': 'BAR2', 'BRIGHT': 'BAR3', '80%': 'BAR3',
    'RECAL': 'RECAL', 'TOUCH': 'RECAL_IN', 'ROTATE': 'ROTATE', 'PORT': 'ROTATE_IN',
    'EXIT': 'EXIT', 'OFF@exit': 'EXIT_IN',
}

def main():
    P = np.array(Image.open(H + '/src/panel_orig_152x71.png').convert('RGB'))
    N = np.array(Image.open(H + '/src/panel_notext_152x71.png').convert('RGB'))
    assert P.shape == (PH, PW, 3) and N.shape == (PH, PW, 3)
    glyphs = (P != N).any(2)
    assert int(glyphs.sum()) == 820

    stretched = np.array(Image.fromarray(N.astype(np.uint8)).resize((INT_W, INT_H), Image.NEAREST)).astype(int)
    assert stretched.shape == (INT_H, INT_W, 3)

    # nearest source-index maps
    ix = np.zeros((PH, PW, 3), np.uint8)
    ix[:, :, 0] = np.arange(PW)[None, :]
    ix[:, :, 1] = np.arange(PH)[:, None]
    M = np.array(Image.fromarray(ix).resize((INT_W, INT_H), Image.NEAREST))
    xm = M[0, :, 0].astype(int)
    ym = M[:, 0, 1].astype(int)

    def dspan(m, a, b):
        da = np.where(m == a)[0]
        db = np.where(m == b)[0]
        return int(da.min()), int(db.max())

    labels = []
    for key, (name, x, y) in zip(keys, L):
        rx, ry = x - 45, y - 220
        w = TW(len(name))
        labels.append((key, name, rx, ry, w))

    out = stretched.copy()
    placed = []
    covered = np.zeros_like(glyphs)
    for key, name, rx, ry, w in labels:
        cx0, cy0, cx1, cy1 = CELLS[LAB[key]]
        lx0, ly0, lx1, ly1 = rx, ry, rx + w - 1, ry + 6
        dl, dr = lx0 - cx0, cx1 - lx1
        dt, db = ly0 - cy0, cy1 - ly1
        DX0, DX1 = dspan(xm, cx0, cx1)
        DY0, DY1 = dspan(ym, cy0, cy1)
        ax = 'center' if abs(dl - dr) <= 1 else ('left' if dl < dr else 'right')
        ay = 'center' if abs(dt - db) <= 1 else ('top' if dt < db else 'bottom')
        lw, lh = w, 7
        if ax == 'center':
            px = (DX0 + DX1 + 1 - lw) // 2
        elif ax == 'left':
            px = DX0 + dl
        else:
            px = DX1 - dr - lw + 1
        if ay == 'center':
            py = (DY0 + DY1 + 1 - lh) // 2
        elif ay == 'top':
            py = DY0 + dt
        else:
            py = DY1 - db - lh + 1
        m = glyphs[ly0:ly1 + 1, lx0:lx1 + 1]
        src = P[ly0:ly1 + 1, lx0:lx1 + 1]
        dst = out[py:py + lh, px:px + lw]
        dst[m] = src[m]
        out[py:py + lh, px:px + lw] = dst
        eq = bool(np.array_equal(out[py:py + lh, px:px + lw][m], src[m]))
        under = stretched[py:py + lh, px:px + lw]
        invisible = int((m & (src == under).all(2)).sum())
        covered[ly0:ly1 + 1, lx0:lx1 + 1] |= m
        assert eq, key
        assert invisible == 0, (key, invisible)
        placed.append({
            'label': key,
            'text': name,
            'src_bbox': [int(lx0), int(ly0), int(lx1), int(ly1)],
            'cell': LAB[key],
            'cell_src': [int(v) for v in CELLS[LAB[key]]],
            'cell_dst': [DX0, DY0, DX1, DY1],
            'src_offsets_LRTB': [int(dl), int(dr), int(dt), int(db)],
            'anchor': [ax, ay],
            'paste_xy': [int(px), int(py)],
            'glyph_px': int(m.sum()),
            'pasted_equals_source_crop': eq,
            'invisible_on_stretched_bg': invisible,
        })

    assert int((glyphs & ~covered).sum()) == 0
    # outside pasted glyphs, INT equals the nearest stretch of the text-free panel
    diff = (out != stretched).any(2)
    assert int(diff.sum()) == 820

    int_path = f'{H}/int_1x/CONTROLbot_rev5_INT240x135.png'
    Image.fromarray(out.astype(np.uint8)).save(int_path)

    rep = {
        'scope': 'CONTROLbot only. MOCK ONLY, not firmware, no bin, no flash, no merge.',
        'int_rule': 'boxes, buttons, borders and bars nearest-neighbor stretched 152x71 -> 240x135 edge to edge; every text label stays original 1:1 glyph pixels',
        'scale': {'x': '240/152 = 1.578947', 'y': '135/71 = 1.901408', 'filter': 'PIL NEAREST'},
        'text_free_panel': 'real host sim (tools/livescan/sim_live.cpp including src/live/lv_core.h). A /tmp copy of src+tools was patched only in lv_controlbot_panel.h: lv_cb_text returns immediately if getenv("LV_CB_NOTEXT"). Baseline dump pixel-identical to native_portrait/05_pager3_CONTROLbot.png (0 diffs). Text-free dump differs by 820 pixels, all inside the panel (portrait bbox x49-193 y224-280).',
        'glyph_pixels': 820,
        'all_pasted_labels_equal_source_crops': True,
        'labels': placed,
        'ext_byte_identical_to_rev4': {},
        'frames': {},
    }

    int_im = Image.fromarray(out.astype(np.uint8))
    for k in (1, 2, 3):
        src = f'{REV4}/ext_1x/CONTROLbot_rev4_marquee{k}_EXT320x240.png'
        dst = f'{H}/ext_1x/CONTROLbot_rev5_marquee{k}_EXT320x240.png'
        shutil.copy2(src, dst)
        h = sha(dst)
        assert h == REV4_EXT_SHA[k], (k, h)
        a = np.array(Image.open(src).convert('RGB'))
        b = np.array(Image.open(dst).convert('RGB'))
        assert a.shape == (240, 320, 3) and np.array_equal(a, b)
        rep['ext_byte_identical_to_rev4'][f'marquee{k}'] = h

        W, Hh = 40 + 640 + 40 + 480 + 40, 78 + 480 + 56
        im = Image.new('RGB', (W, Hh), (20, 21, 24))
        d = ImageDraw.Draw(im)
        d.text((40, 12), f'BOTcyd on Adv, landscape rev5  |  CONTROLbot (boot page)  |  marquee position {k} of 3', font=font(20, True), fill=(235, 238, 245))
        d.text((40, 40), 'MOCK ONLY, not firmware. EXT is byte-identical to rev4. INT: panel stretched 152x71 -> 240x135, nearest. Font unstretched: original 1:1 labels pasted on the stretched boxes.', font=font(12), fill=(150, 156, 166))
        d.text((40, 56), 'EXT 320x240 (main)', font=font(12, True), fill=(220, 224, 232))
        d.text((720, 56), 'INT 240x135  |  panel stretched 152x71 -> 240x135, nearest  |  labels 1:1', font=font(12, True), fill=(220, 224, 232))
        im.paste(Image.fromarray(a).resize((640, 480), Image.NEAREST), (40, 80))
        im.paste(int_im.resize((480, 270), Image.NEAREST), (720, 80))
        d.rectangle([39, 79, 40 + 640, 80 + 480], outline=(90, 94, 102))
        d.rectangle([719, 79, 720 + 480, 80 + 270], outline=(90, 94, 102))
        path = f'{H}/frames/CONTROLbot_rev5_marquee{k}.png'
        im.save(path)
        rep['frames'][f'marquee{k}'] = os.path.relpath(path, H + '/..')

    json.dump(rep, open(f'{H}/report_rev5.json', 'w'), indent=1)
    print(json.dumps(rep, indent=1))
    print('INT', int_path, sha(int_path))

main()
