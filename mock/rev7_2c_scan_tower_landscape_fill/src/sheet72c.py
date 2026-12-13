import numpy as np, json, sys, re
from PIL import Image, ImageDraw, ImageFont
D = sys.argv[1]; OUT = sys.argv[2]
R = json.load(open(f'{D}/render_log.json'))
E = lambda t: Image.fromarray(np.fromfile(f'{D}/{t}_ext.rgb', np.uint8).reshape(240, 320, 3))
I = lambda t: Image.fromarray(np.fromfile(f'{D}/{t}_int.rgb', np.uint8).reshape(135, 240, 3))
F = ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf', 30); Fs = ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf', 22)
TH = {0: 'VAPOR (slot 0)', 27: 'slot 27', 38: 'slot 38'}
ST = [('01_idle', '01 IDLE', 'scan done, nothing picked', 'INT: terminal readout (LOGbot rev7.0h log renderer, 1:1)'),
      ('02_picked', '02 TOWER PICKED', 'rocker > : CoffeeShop Guest, HOLD TO LOCK; banner = tower name', 'INT: terminal readout (LOGbot rev7.0h log renderer, 1:1)'),
      ('03_locked', '03 LOCKED', 'A pressed: tower list + HUNT / IGNORE / WATCH folders (firmware)', 'INT: header = tower name; HUNT + IGNORE 1:1, WATCH tab'),
      ('04_hunting', '04 HUNTING', 'HUNT tapped: STOP HUNT, live meter; banner keeps scrolling (fw)', 'INT: header = tower name; STOP HUNT card + meter'),
      ('05_track_alert', '05 HUNTING + TRACK ALERT', 'same EXT as 04 (the alert is INT only)', 'INT header: MOCKED string "TRACK ALERT: <NAME> WARMER +6DB"')]
S = 4; EW, EH, IW, IH = 320 * S, 240 * S, 240 * S, 135 * S
PAD = 30; LH = 150; BW = EW; BH = LH + EH + 12 + IH
COLS = 5; ROWS = 3
sheet = Image.new('RGB', (PAD + COLS * (BW + PAD), 130 + ROWS * (BH + PAD)), (20, 20, 20)); d = ImageDraw.Draw(sheet)
d.text((PAD, 14), 'SCAN TOWER (LV_SC_RADAR) rev7.2c MOCK (4x, VAPOR + slots 27 / 38) - FULL-SCREEN EXT: real v1.2.37 lv_scene_radar at 1:1, NO on-screen controls (Adv keys control everything); background grid / horizon / sky / rain extended to 320 wide and down to row 239; towers spread x4/3, same size; EXT 320x240 above, INT 240x135 below each', fill=(255, 255, 255), font=F)
d.text((PAD, 58), 'EXT: banner rows 0-23 = rev7.2b (firmware ticker, 0 px change). Rows 24-239 = firmware scene rows 24-239 at 1:1, 320 wide: floor grid, horizon, header bar and rain extended across the full width; deck + status strip removed. Towers: positions spread x4/3 about the centre, drawn size unchanged. NOTHING SCALED. CUT: firmware rows 240-246 (bottom 7 rows of the near floor) do not fit below the banner.', fill=(200, 200, 200), font=Fs)
d.text((PAD, 88), 'INT: idle / picked = the sim log ring through the LOGbot rev7.0h log renderer (example data); locked = firmware folders 1:1 (HUNT + IGNORE, WATCH as tab) under a mock header. Towers / RSSI / log lines = sim example data.', fill=(200, 200, 200), font=Fs)
for r, slot in enumerate((0, 27, 38)):
    for c, (n, a, b, ii) in enumerate(ST):
        tag = f's{slot:02d}_{n}'; x = PAD + c * (BW + PAD); y = 130 + r * (BH + PAD)
        bm = re.search(r"msg='(.*)'", [l for l in R[tag]['lines'] if 'banner fidelity' in l][0]).group(1)[:40]
        d.text((x, y), f'{a}  [{TH[slot]}]', fill=(255, 230, 120), font=F)
        d.text((x, y + 40), b, fill=(200, 200, 200), font=Fs)
        d.text((x, y + 76), f'EXT 320x240 / {TH[slot]} / full-screen scan tower', fill=(160, 200, 255), font=Fs)
        d.text((x, y + 108), f'banner line: "{bm}"', fill=(160, 200, 255), font=Fs)
        sheet.paste(E(tag).resize((EW, EH), Image.NEAREST), (x, y + LH))
        sheet.paste(I(tag).resize((IW, IH), Image.NEAREST), (x, y + LH + EH + 12))
        d.text((x + IW + 20, y + LH + EH + 40), f'INT 240x135 / {TH[slot]}\n' + ii.replace('; ', '\n'), fill=(160, 200, 255), font=Fs)
sheet.save(OUT); print(sheet.size)
