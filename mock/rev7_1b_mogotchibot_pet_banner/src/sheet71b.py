import numpy as np, json, sys
from PIL import Image, ImageDraw, ImageFont
D = sys.argv[1]; OUT = sys.argv[2]
R = json.load(open(f'{D}/render_log.json'))
E = lambda t: Image.fromarray(np.fromfile(f'{D}/{t}_ext.rgb', np.uint8).reshape(240, 320, 3))
I = lambda t: Image.fromarray(np.fromfile(f'{D}/{t}_int.rgb', np.uint8).reshape(135, 240, 3))
F = ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf', 30); Fs = ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf', 24)
ST = [
 ('01_awake',      '01 AWAKE - pet FED', 'tap the pet on the home page: the awake screen (pet + 4 control buttons)'),
 ('02_stats',      '02 STATS control button open', 'STATS pane in the face window; STATS control button stays lit'),
 ('03_scanning',   '03 SCAN pressed - SCANNING', 'real Wi-Fi scan job running (sim example APs); SCAN control button reads SCANNING'),
 ('04_scanned',    '04 SCAN done - food in the bowl', '9 APs collected (sim example data); FEED control button lit'),
 ('05_fed',        '05 FEED pressed - bowl eaten', 'hunger up (9 APs x 4); FEED control button no longer lit'),
 ('06_hungry',     '06 HUNGRY - hunger under 30', 'dimmer pet, drooped eyes (no scan for 190 s of sim time)'),
 ('07_dead',       '07 DEAD - hunger 0', 'dim pet, no rain, no blink; HATCH control button lit (firmware line: RE-HATCH ME)'),
 ('08_dead_stats', '08 DEAD + STATS pane', 'STATE DEAD, HUNGER 0%'),
 ('09_rehatched',  '09 HATCH pressed on the dead pet', 're-hatched: FED, L1, hunger 60, rain back'),
]
S = 4; EW, EH, IW, IH = 320 * S, 240 * S, 240 * S, 135 * S
PAD = 30; LH = 130; BW = EW; BH = LH + EH + 12 + IH
COLS = 3; ROWS = 3
sheet = Image.new('RGB', (PAD + COLS * (BW + PAD), 110 + ROWS * (BH + PAD)), (20, 20, 20)); d = ImageDraw.Draw(sheet)
d.text((PAD, 14), 'MOGOTCHIbot awake screen rev7.1b MOCK (4x, VAPOR slot 0) - real v1.2.37 drawers via the real host sim + rev6.6 chrome; EXT 320x240 above, INT 240x135 below each', fill=(255, 255, 255), font=F)
d.text((PAD, 58), 'Control buttons (INT): SCAN | STATS / FEED | HATCH, labels 1:1.  Banner = the firmware pet LCD banner (1:1, laid out for 318 px, stripes unchanged).  APs / hunger values are sim example data, not live.', fill=(200, 200, 200), font=Fs)
for k, (n, a, b) in enumerate(ST):
    x = PAD + (k % COLS) * (BW + PAD); y = 110 + (k // COLS) * (BH + PAD)
    t = f's00_{n}'
    bm = R[t]['pet_banner'][0].split("msg='")[1].split("'")[0]
    d.text((x, y), a, fill=(255, 230, 120), font=F)
    d.text((x, y + 40), b, fill=(200, 200, 200), font=Fs)
    d.text((x, y + 78), f'EXT 320x240 / VAPOR / pet banner text: "{bm}"', fill=(160, 200, 255), font=Fs)
    sheet.paste(E(t).resize((EW, EH), Image.NEAREST), (x, y + LH))
    d.text((x, y + LH + EH + 0), '', font=Fs)
    sheet.paste(I(t).resize((IW, IH), Image.NEAREST), (x, y + LH + EH + 12))
    d.text((x + IW + 20, y + LH + EH + 40), f'INT 240x135 / VAPOR\n{a.split(" - ")[0]}\ncontrol buttons', fill=(160, 200, 255), font=Fs)
sheet.save(OUT); print(sheet.size)
