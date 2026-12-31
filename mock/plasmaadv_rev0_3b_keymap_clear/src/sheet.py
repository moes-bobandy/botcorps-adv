#!/usr/bin/env python3
"""PLASMAadv rev0.3b sheet (same layout/labels as rev0.1): 12 labelled frames, labels OUTSIDE the 240x135 images. 1x native and 4x nearest-neighbour."""
from PIL import Image, ImageDraw, ImageFont
import sys
R = sys.argv[1]; OUT = sys.argv[2]
names = ["1 BOOT / NO LINK", "2 LINKED IDLE AT ORIGIN", "3 JOG +X 100%", "4 JOG DIAGONAL 10% FINE", "5 Z UP", "6 XY ZERO SET",
         "7 Z=0 SET", "8 PLASMA ON", "9 START HOLD 50%", "10 CUTTING (RED TORCH, BIG STOP)", "11 STOP PRESSED / STOPPED", "12 KEY LEGEND"]
frames = [Image.open(f"{R}/f{i:02d}.png").convert("RGB") for i in range(1, 13)]
for f in frames: assert f.size == (240, 135), f.size
def sheet(scale, path):
    fw, fh = 240 * scale, 135 * scale
    cols, rows = 3, 4
    pad = 8 * scale; lab = 12 * scale; title = 16 * scale
    W = pad + cols * (fw + pad); H = title + pad + rows * (lab + fh + pad)
    S = Image.new("RGB", (W, H), (18, 18, 22)); d = ImageDraw.Draw(S)
    try: font = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSansMono-Bold.ttf", 8 * scale)
    except Exception: font = ImageFont.load_default()
    d.text((pad, 4 * scale), "PLASMAadv rev0.3b  VIRTUAL PLASMA TABLE  -  MOCK ONLY  -  VAPOR  -  EXAMPLE DATA", fill=(255, 255, 255), font=font)
    for k, (f, n) in enumerate(zip(frames, names)):
        cx = pad + (k % cols) * (fw + pad); cy = title + pad + (k // cols) * (lab + fh + pad)
        d.text((cx, cy), n, fill=(255, 176, 0), font=font)
        S.paste(f.resize((fw, fh), Image.NEAREST), (cx, cy + lab))
    S.save(path); print(path, S.size)
sheet(1, f"{OUT}/PLASMAadv_rev0.3b_keymap_clear_sheet_1x.png")
sheet(4, f"{OUT}/PLASMAadv_rev0.3b_keymap_clear_sheet_4x.png")
