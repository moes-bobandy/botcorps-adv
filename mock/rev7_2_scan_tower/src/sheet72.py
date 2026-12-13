import numpy as np, json, sys, re
from PIL import Image, ImageDraw, ImageFont
D = sys.argv[1]; OUT = sys.argv[2]
R = json.load(open(f'{D}/render_log.json'))
E = lambda t: Image.fromarray(np.fromfile(f'{D}/{t}_ext.rgb', np.uint8).reshape(240, 320, 3))
I = lambda t: Image.fromarray(np.fromfile(f'{D}/{t}_int.rgb', np.uint8).reshape(135, 240, 3))
F = ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf', 30); Fs = ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf', 22)
TH = {0: 'VAPOR (slot 0)', 27: 'slot 27', 38: 'slot 38'}
ST = [('01_idle', '01 IDLE', 'scan done, no tower picked; 3D city in the art box, deck hint line'),
      ('02_picked', '02 TOWER PICKED', 'rocker > : tower in the deck strip (HOLD TO LOCK) and as the banner label'),
      ('03_locked', '03 LOCKED', 'A pressed: HUNT / IGNORE / WATCH folders (window panned to the HUNT folder)'),
      ('04_hunting', '04 HUNTING', 'HUNT tapped: STOP HUNT card + live meter in the folder (firmware: banner keeps scrolling)')]
ALT = [('A1_locked_homewin', 'ALT A1 LOCKED, home-page window', 'fixed window (65,88) like the pager pages: folders cropped'),
       ('A2_locked_P2', 'ALT A2 LOCKED, window (91,125)', 'window panned to IGNORE + WATCH folders'),
       ('A3_hunting_homewin', 'ALT A3 HUNTING, home-page window', 'fixed window (65,88): folders cropped'),
       ('A4_hunting_P2', 'ALT A4 HUNTING, window (91,125)', 'window panned to IGNORE + WATCH folders'),
       ('A5_hunting_bannerbar', 'ALT A5 HUNTING + banner hunt bar', 'NOT v1.2.37 behaviour: lv_hunt_bar() (compiled, unused) forced into the banner')]
S = 4; EW, EH, IW, IH = 320 * S, 240 * S, 240 * S, 135 * S
PAD = 30; LH = 150; BW = EW; BH = LH + EH + 12 + IH
COLS = 5; ROWS = 4
sheet = Image.new('RGB', (PAD + COLS * (BW + PAD), 130 + ROWS * (BH + PAD)), (20, 20, 20)); d = ImageDraw.Draw(sheet)
d.text((PAD, 14), 'SCAN TOWER (LV_SC_RADAR) rev7.2 MOCK (4x, VAPOR + slots 27 / 38) - real v1.2.37 lv_radar.h / lv_radar_pad.h via the real host sim + rev6.6 chrome; EXT 320x240 above, INT 240x135 below each', fill=(255, 255, 255), font=F)
d.text((PAD, 58), 'EXT art box = the 110x110 radar window nearest-scaled to 121 (x1.1, same table as the home pages; any text inside it is scaled too).  INT = control deck 238x73 stretched to 240x135, labels 1:1 centred in their buttons.', fill=(200, 200, 200), font=Fs)
d.text((PAD, 88), 'Banner = firmware lv_scene_ticker, 1:1 at 318 px, frozen at one scroll offset.  Towers / RSSI / counts are sim example data, not live.  ALT row = options, not the proposed frames.', fill=(200, 200, 200), font=Fs)
def put(k, x, y, tag, a, b, slot, win):
    msg = [l for l in R[tag]['lines'] if 'banner fidelity' in l][0]
    bm = re.search(r"msg='(.*)'", msg).group(1)[:44]
    d.text((x, y), a, fill=(255, 230, 120), font=F)
    d.text((x, y + 40), b, fill=(200, 200, 200), font=Fs)
    d.text((x, y + 76), f'EXT 320x240 / {TH[slot]} / art window src {win}', fill=(160, 200, 255), font=Fs)
    d.text((x, y + 108), f'banner line: "{bm}"', fill=(160, 200, 255), font=Fs)
    sheet.paste(E(tag).resize((EW, EH), Image.NEAREST), (x, y + LH))
    sheet.paste(I(tag).resize((IW, IH), Image.NEAREST), (x, y + LH + EH + 12))
    d.text((x + IW + 20, y + LH + EH + 40), f'INT 240x135 / {TH[slot]}\ncontrol buttons: BACK | LOCK | SPEED | rocker', fill=(160, 200, 255), font=Fs)
for r, slot in enumerate((0, 27, 38)):
    for c, (n, a, b) in enumerate(ST):
        tag = f's{slot:02d}_{n}'; win = '(91,42)' if n[:2] in ('03', '04') else '(65,88)'
        put(c, PAD + c * (BW + PAD), 130 + r * (BH + PAD), tag, a, b, slot, win)
for c, (n, a, b) in enumerate(ALT):
    win = {'A1': '(65,88)', 'A2': '(91,125)', 'A3': '(65,88)', 'A4': '(91,125)', 'A5': '(91,42)'}[n[:2]]
    put(c, PAD + c * (BW + PAD), 130 + 3 * (BH + PAD), f's00_{n}', a, b, 0, win)
sheet.save(OUT); print(sheet.size)
