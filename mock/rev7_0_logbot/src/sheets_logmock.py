#!/usr/bin/env python3
"""rev7.0 LOGbot sheets + per-frame PNGs. usage: sheets_logmock.py <run outdir> <frames outdir> <sheets outdir>"""
import sys, os, numpy as np
from PIL import Image, ImageDraw, ImageFont
O, FR, SH = sys.argv[1:4]; os.makedirs(FR, exist_ok=True); os.makedirs(SH, exist_ok=True)
rd = lambda p, h, w: Image.fromarray(np.fromfile(p, np.uint8).reshape(h, w, 3))
TH = {0: 'VAPOR', 27: '27 PINK BLUE SPLIT', 38: '38 NEBULA'}
ST = ['all', 'wifi', 'ble', 'sys', 'pause', 'clear', 'save_ok', 'save_empty', 'save_sderr']
SN = {'all': 'ALL filter (live)', 'wifi': 'WIFI filter', 'ble': 'BLE filter', 'sys': 'SYS filter', 'pause': 'PAUSE (view frozen)', 'clear': 'CLEAR (CLEARED)',
      'save_ok': 'SAVE -> SAVED', 'save_empty': 'CLEAR then SAVE -> EMPTY', 'save_sderr': 'SAVE no SD -> SD ERR'}
GR = [ST[0:3], ST[3:6], ST[6:9]]
try: F = ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf', 11)
except Exception: F = ImageFont.load_default()
def lab(im, text, h=38):
    c = Image.new('RGB', (max(im.width, 400), im.height + h), (20, 20, 24)); d = ImageDraw.Draw(c)
    for i, t in enumerate(text.split('\n')): d.text((2, 1 + 12 * i), t, fill=(235, 235, 235), font=F)
    c.paste(im, (0, h)); return c
def frame(k, s, kind):
    w, h = {'cyd': (240, 320), 'extA': (320, 240), 'extB': (320, 240), 'int': (240, 135)}[kind]
    return rd(f'{O}/s{k:02d}_{s}_{kind}.rgb', h, w)
NAME = {'cyd': 'CYD240x320', 'extA': 'A_EXT320x240', 'extB': 'B_EXT320x240', 'int': 'INT240x135'}
DESC = {'cyd': 'CYD original 240x320 (v1.2.37 sim)', 'extA': 'Adv EXT 320x240 mock A (locked chrome)', 'extB': 'Adv EXT 320x240 mock B (full-width)', 'int': 'Adv INT 240x135 (chips)'}
for k in TH:
    for s in ST:
        for kind in NAME: frame(k, s, kind).save(f'{FR}/LOGbot_logsub_{s}_rev7.0_s{k:02d}_{NAME[kind]}.png')
def row(k, s, kinds):
    ims = [lab(frame(k, s, kd), f'LOGbot | live log subscreen | {SN[s]}\nrev7.0 | {TH[k]}\n{DESC[kd]}') for kd in kinds]
    H = max(i.height for i in ims); W = sum(i.width for i in ims) + 8 * (len(ims) - 1)
    r = Image.new('RGB', (W, H), (60, 60, 66)); x = 0
    for i in ims: r.paste(i, (x, 0)); x += i.width + 8
    return r
def stack(rows):
    W = max(r.width for r in rows); H = sum(r.height for r in rows) + 8 * (len(rows) - 1); c = Image.new('RGB', (W, H), (60, 60, 66)); y = 0
    for r in rows: c.paste(r, (0, y)); y += r.height + 8
    return c
out = []
for k in TH:
    for gi, g in enumerate(GR):   # CYD original vs Adv landscape (A, B, INT) side by side
        p = f'{SH}/sbs_CYD_vs_Adv_{TH[k].replace(" ", "_")}_g{gi + 1}.png'; stack([row(k, s, ['cyd', 'extA', 'extB', 'int']) for s in g]).save(p); out.append(p)
for k in TH:   # per-subscreen EXT + INT: every state of the live-log subscreen, mock A EXT over INT, 3 x 3 grid
    cells = []
    for s in ST:
        a = lab(frame(k, s, 'extA'), f'LOGbot | live log | {SN[s]}\nrev7.0 mock A EXT 320x240 | {TH[k]}'); i = lab(frame(k, s, 'int'), f'LOGbot | live log | {SN[s]}\nrev7.0 INT 240x135 | {TH[k]}')
        c = Image.new('RGB', (400, a.height + i.height + 4), (60, 60, 66)); c.paste(a, (0, 0)); c.paste(i, (0, a.height + 4)); cells.append(c)
    W, H = cells[0].size; g = Image.new('RGB', (3 * W + 16, 3 * H + 16), (60, 60, 66))
    for n, c in enumerate(cells): g.paste(c, ((n % 3) * (W + 8), (n // 3) * (H + 8)))
    p = f'{SH}/extint_A_{TH[k].replace(" ", "_")}.png'; g.save(p); out.append(p)
    cells = [lab(frame(k, s, 'extB'), f'LOGbot | live log | {SN[s]}\nrev7.0 mock B EXT 320x240 full-width | {TH[k]}') for s in ST]
    W, H = cells[0].size; g = Image.new('RGB', (3 * W + 16, 3 * H + 16), (60, 60, 66))
    for n, c in enumerate(cells): g.paste(c, ((n % 3) * (W + 8), (n // 3) * (H + 8)))
    p = f'{SH}/ext_B_{TH[k].replace(" ", "_")}.png'; g.save(p); out.append(p)
print('\n'.join(out))
