#!/usr/bin/env python3
import sys, numpy as np
from PIL import Image, ImageDraw, ImageFont
O, B, FR, SH = sys.argv[1:5]
import os; os.makedirs(FR, exist_ok=True); os.makedirs(SH, exist_ok=True)
rd = lambda p, h, w: Image.fromarray(np.fromfile(p, np.uint8).reshape(h, w, 3))
TH = {0: 'VAPOR', 27: '27 PINK BLUE SPLIT', 38: '38 NEBULA'}
ST = ['all', 'wifi', 'ble', 'sys', 'pause', 'clear', 'save_ok', 'save_empty', 'save_sderr']
for k in TH:
    for s in ST:
        rd(f'{O}/s{k:02d}_{s}_extA.rgb', 240, 320).save(f'{FR}/LOGbot_logsub_{s}_rev7.0c_s{k:02d}_A_EXT320x240.png')
        rd(f'{O}/s{k:02d}_{s}_int.rgb', 135, 240).save(f'{FR}/LOGbot_logsub_{s}_rev7.0c_s{k:02d}_INT240x135.png')
F = ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf', 22)
def lab(im, text):
    im = im.resize((im.width * 4, im.height * 4), Image.NEAREST)
    lines = text.split('\n'); h = 8 + 26 * len(lines)
    c = Image.new('RGB', (im.width, im.height + h), (20, 20, 24)); d = ImageDraw.Draw(c)
    for i, t in enumerate(lines): d.text((4, 3 + 26 * i), t, fill=(235, 235, 235), font=F)
    c.paste(im, (0, h)); return c
k = 0; s = 'all'
cells = [
  lab(rd(f'{B}/s00_all_extA.rgb', 240, 320), 'LOGbot | live log subscreen | ALL filter (live)\nrev7.0b EXT A 320x240 (before) | VAPOR | 4x'),
  lab(rd(f'{O}/s00_all_extA.rgb', 240, 320), 'LOGbot | live log subscreen | ALL filter (live)\nrev7.0c EXT A 320x240 (after: strip banner in art box) | VAPOR | 4x'),
  lab(rd(f'{B}/s00_all_int.rgb', 135, 240), 'LOGbot | live log subscreen | ALL filter (live)\nrev7.0b INT 240x135 (before: strip above chips) | VAPOR | 4x'),
  lab(rd(f'{O}/s00_all_int.rgb', 135, 240), 'LOGbot | live log subscreen | ALL filter (live)\nrev7.0c INT 240x135 (after: = rev7.0 INT) | VAPOR | 4x'),
]
cw = max(c.width for c in cells); ch = max(c.height for c in cells); g = 16
sheet = Image.new('RGB', (2 * cw + 3 * g, 2 * ch + 3 * g), (60, 60, 66))
for n, c in enumerate(cells): sheet.paste(c, (g + (n % 2) * (cw + g), g + (n // 2) * (ch + g)))
sheet.save(f'{SH}/before_after_4x_VAPOR_all_rev7.0b_vs_rev7.0c.png')
print('ok')
