import sys, numpy as np, os, json
sys.path.insert(0, '/tmp/r67/src')
from PIL import Image, ImageDraw, ImageFont
import build_tpl as bt
OUT = '/tmp/r67/out_themes'
NAMES = ["VAPOR GRID", "HI-VIS BLUE", "NV GREEN BLOOM", "NV WHITE PHOSPHOR", "IR IRONBOW", "IR RAINBOW HEAT","IR WHITE-HOT", "IR RED-HOT", "ALARM STROBE", "POLICE SIREN", "PERIMETER GRID", "CYBER TEAL", "HOLO FOIL", "TOXIC", "ICE", "AMBER CRT","BLAZE ORANGE", "GOLD RUSH", "SYNTHWAVE", "AURORA", "PRISM", "GLITCH", "HOT ROSE", "DIGI CAMO", "SUNSET GRID", "TRON GRID", "ACID GRID","PINK BLUE SPLIT", "PURPLE LIME SPLIT", "ORANGE DARK BLUE SPLIT", "TEAL CORAL SPLIT", "GOLD VIOLET SPLIT", "MAGENTA MINT SPLIT"]
FW = [22, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 0, 24, 2, 3, 23, 5, 6, 7, 8, 9, 10, 11, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34]
try: F = ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSansMono-Bold.ttf', 13)
except Exception: F = ImageFont.load_default()
def sheet(tiles, cols, path, title, tw=320, th=240, scale=1):
    # tiles: [(img, label)]
    rows = (len(tiles) + cols - 1) // cols; lh = 20; pad = 6
    W = cols * (tw + pad) + pad; H = 26 + rows * (th + lh + pad) + pad
    S = Image.new('RGB', (W, H), (24, 24, 28)); d = ImageDraw.Draw(S); d.text((pad, 5), title, font=F, fill=(230, 230, 230))
    for i, (im, lab) in enumerate(tiles):
        x = pad + (i % cols) * (tw + pad); y = 26 + (i // cols) * (th + lh + pad)
        S.paste(im, (x, y + lh)); d.text((x, y + 2), lab, font=F, fill=(255, 255, 255))
    S.save(path); return path
if __name__ == '__main__':
    t = []
    for k in range(33):
        if k == 3: continue
        t.append((Image.open(f'{OUT}/s{k:02d}_CONTROLbot_EXT320x240.png'), f'{k:02d} {NAMES[k]} (th{FW[k]})'))
    sheet(t[:16], 4, '/tmp/r67/sheet_A.png', 'rev6.7 CONTROLbot home EXT 320x240 - slots 0-16 (3 = NV WHITE PHOSPHOR out of cycle, not rendered)')
    sheet(t[16:], 4, '/tmp/r67/sheet_B.png', 'rev6.7 CONTROLbot home EXT 320x240 - slots 17-32')
