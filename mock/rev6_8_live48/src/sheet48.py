import sys; sys.path.insert(0, '/tmp/r67/src')
from sheets import *
CN = ["DAWN BREAK","TEST CARD","CHECKER POP","TIDE POOL","SUNBURST","NEBULA","TARTAN","CHEVRON FLASH","HALFTONE","TRI SPLIT","QUAD SPLIT","OIL SLICK","CANDY BANDS","FIRE ICE","CODE RAIN"]
ALL = NAMES + CN; O = '/tmp/r67/out_live48'
FB = ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSansMono-Bold.ttf', 15)
def make(kind, tw, th, cols, path, title):
    pad, lh = 6, 22; rows = 48 // cols
    S = Image.new('RGB', (cols * (tw + pad) + pad, 32 + rows * (th + lh + pad) + pad), (24, 24, 28)); d = ImageDraw.Draw(S); d.text((pad, 8), title, font=FB, fill=(235, 235, 235))
    for k in range(48):
        x = pad + (k % cols) * (tw + pad); y = 32 + (k // cols) * (th + lh + pad)
        new = k >= 33
        d.text((x, y + 2), f'{k+1:>2} {ALL[k]}' + (f'  [slot {k}]' if tw > 300 else ''), font=FB, fill=(255, 220, 90) if new else (255, 255, 255))
        if k == 3:
            d.rectangle((x, y + lh, x + tw - 1, y + lh + th - 1), outline=(120, 120, 120)); d.text((x + 10, y + lh + th // 2 - 18), 'OUT OF CYCLE', font=FB, fill=(200, 200, 200)); d.text((x + 10, y + lh + th // 2 + 2), '(th14 -> IR WHITE-HOT)', font=F, fill=(160, 160, 160))
        else: S.paste(Image.open(f'{O}/f{k:02d}_{kind}.png'), (x, y + lh))
    S.save(path)
make('EXT320x240', 320, 240, 6, '/tmp/r67/cycle48_landscape_EXT.png', 'rev6.7 live cycle, 48 slots (1-48 = slot+1; slot 4 NV WHITE PHOSPHOR out of cycle = 47 live) - CONTROLbot home, LANDSCAPE EXT 320x240. Yellow = 15 new (34-48)')
make('INT240x135', 240, 135, 8, '/tmp/r67/cycle48_landscape_INT.png', 'rev6.7 live cycle, 48 slots - CONTROLbot home, LANDSCAPE INT 240x135')
