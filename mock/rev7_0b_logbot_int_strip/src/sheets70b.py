#!/usr/bin/env python3
"""rev7.0b sheets. usage: sheets70b.py <rev7.0b outdir> <rev7.0 outdir> <frames dir> <sheets dir>"""
import sys, os, numpy as np
from PIL import Image, ImageDraw, ImageFont
O, R, FR, SH = sys.argv[1:5]; os.makedirs(FR, exist_ok=True); os.makedirs(SH, exist_ok=True)
rd = lambda p, h, w: Image.fromarray(np.fromfile(p, np.uint8).reshape(h, w, 3))
TH = {0: 'VAPOR', 27: '27 PINK BLUE SPLIT', 38: '38 NEBULA'}
ST = ['all', 'wifi', 'ble', 'sys', 'pause', 'clear', 'save_ok', 'save_empty', 'save_sderr']
SN = {'all': 'ALL filter (live)', 'wifi': 'WIFI filter', 'ble': 'BLE filter', 'sys': 'SYS filter', 'pause': 'PAUSE (view frozen)', 'clear': 'CLEAR (CLEARED)',
      'save_ok': 'SAVE -> SAVED', 'save_empty': 'CLEAR then SAVE -> EMPTY', 'save_sderr': 'SAVE no SD -> SD ERR'}
F = ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf', 11)
BG = (60, 60, 66)
def lab(im, text):
    lines = text.split('\n'); h = 4 + 12 * len(lines)
    c = Image.new('RGB', (max(im.width, 7 * max(len(t) for t in lines) + 6), im.height + h), (20, 20, 24)); d = ImageDraw.Draw(c)
    for i, t in enumerate(lines): d.text((2, 1 + 12 * i), t, fill=(235, 235, 235), font=F)
    c.paste(im, (0, h)); return c
def row(ims, gap=8):
    W = sum(i.width for i in ims) + gap * (len(ims) - 1); H = max(i.height for i in ims); r = Image.new('RGB', (W, H), BG); x = 0
    for i in ims: r.paste(i, (x, 0)); x += i.width + gap
    return r
def stack(rows, gap=8):
    W = max(r.width for r in rows); H = sum(r.height for r in rows) + gap * (len(rows) - 1); c = Image.new('RGB', (W, H), BG); y = 0
    for r in rows: c.paste(r, (0, y)); y += r.height + gap
    return c
def up(im, n): return im.resize((im.width * n, im.height * n), Image.NEAREST)
tn = lambda k: TH[k].replace(' ', '_')
for k in TH:
    for s in ST:
        rd(f'{O}/s{k:02d}_{s}_extA.rgb', 240, 320).save(f'{FR}/LOGbot_logsub_{s}_rev7.0b_s{k:02d}_A_EXT320x240.png')
        rd(f'{O}/s{k:02d}_{s}_int.rgb', 135, 240).save(f'{FR}/LOGbot_logsub_{s}_rev7.0b_s{k:02d}_INT240x135.png')
    # before / after INT at 4x, 3 states per sheet
    for gi in range(3):
        rows = []
        for s in ST[gi * 3:gi * 3 + 3]:
            old = lab(up(rd(f'{R}/s{k:02d}_{s}_int.rgb', 135, 240), 4), f'LOGbot | live log subscreen | {SN[s]}\nrev7.0 INT 240x135 (before) | {TH[k]} | 4x')
            new = lab(up(rd(f'{O}/s{k:02d}_{s}_int.rgb', 135, 240), 4), f'LOGbot | live log subscreen | {SN[s]}\nrev7.0b INT 240x135 (after: health strip above chips) | {TH[k]} | 4x')
            rows.append(row([old, new]))
        stack(rows).save(f'{SH}/int_before_after_4x_{tn(k)}_g{gi + 1}.png')
    # full EXT A + INT, 9 states, 3x3
    cells = []
    for s in ST:
        a = lab(rd(f'{O}/s{k:02d}_{s}_extA.rgb', 240, 320), f'LOGbot | live log | {SN[s]}\nrev7.0b EXT A 320x240 | {TH[k]}')
        i = lab(up(rd(f'{O}/s{k:02d}_{s}_int.rgb', 135, 240), 2), f'LOGbot | live log | {SN[s]}\nrev7.0b INT 240x135 (2x) | {TH[k]}')
        W = max(a.width, i.width); c = Image.new('RGB', (W, a.height + i.height + 4), BG); c.paste(a, (0, 0)); c.paste(i, (0, a.height + 4)); cells.append(c)
    W = max(c.width for c in cells); H = max(c.height for c in cells); g = Image.new('RGB', (3 * W + 16, 3 * H + 16), BG)
    for n, c in enumerate(cells): g.paste(c, ((n % 3) * (W + 8), (n // 3) * (H + 8)))
    g.save(f'{SH}/extA_int_9states_{tn(k)}.png')
print('ok')
