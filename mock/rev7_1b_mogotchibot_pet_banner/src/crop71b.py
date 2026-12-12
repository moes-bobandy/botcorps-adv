import numpy as np, sys
from PIL import Image, ImageDraw, ImageFont
A, B, OUT = sys.argv[1:4]
E = lambda d, t: Image.fromarray(np.fromfile(f'{d}/{t}_ext.rgb', np.uint8).reshape(240, 320, 3)[0:25])
F = ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf', 26); Fs = ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf', 18)
ST = [('01_awake', 'AWAKE'), ('03_scanning', 'SCANNING'), ('06_hungry', 'HUNGRY'), ('07_dead', 'DEAD')]
W = 1280; PAD = 24; RH = 25 * 4
sheet = Image.new('RGB', (W + 2 * PAD, 90 + len(ST) * (2 * RH + 100)), (20, 20, 20)); d = ImageDraw.Draw(sheet)
d.text((PAD, 14), 'MOGOTCHIbot banner, EXT y0-24, 4x, VAPOR: rev7.1 vs rev7.1b', fill=(255, 255, 255), font=F)
d.text((PAD, 50), 'rev7.1b = firmware pet LCD banner laid out for 318 px, stripes unchanged. Phase: hold (600 ms into the 2.1 s loop). Values: sim example data.', fill=(200, 200, 200), font=Fs)
for k, (n, nm) in enumerate(ST):
    y = 90 + k * (2 * RH + 100)
    d.text((PAD, y), f'{nm} (state {n[:2]})', fill=(255, 230, 120), font=F)
    d.text((PAD, y + 34), 'rev7.1: normal home banner', fill=(160, 200, 255), font=Fs)
    sheet.paste(E(A, f's00_{n}').resize((W, RH), Image.NEAREST), (PAD, y + 62))
    d.text((PAD, y + 62 + RH + 4), 'rev7.1b: firmware pet LCD banner', fill=(160, 200, 255), font=Fs)
    sheet.paste(E(B, f's00_{n}').resize((W, RH), Image.NEAREST), (PAD, y + 62 + RH + 32))
sheet.save(OUT); print(sheet.size)
