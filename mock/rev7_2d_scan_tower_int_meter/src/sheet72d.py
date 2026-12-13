import numpy as np, sys
from PIL import Image, ImageDraw, ImageFont
D = sys.argv[1]; OUTD = sys.argv[2]
E = lambda t: Image.fromarray(np.fromfile(f'{D}/{t}_ext.rgb', np.uint8).reshape(240, 320, 3))
I = lambda t: Image.fromarray(np.fromfile(f'{D}/{t}_int.rgb', np.uint8).reshape(135, 240, 3))
F = ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf', 30); Fs = ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf', 22)
TH = {0: 'VAPOR (slot 0)', 27: 'slot 27', 38: 'slot 38'}
VN = {'A': 'A  NEEDLE DIAL', 'B': 'B  SIGNAL HISTORY GRAPH', 'C': 'C  HOT / COLD RINGS'}
VD = {'A': 'INT: 270-degree dial of the 14 firmware thermometer bands, needle at the signal; data panel right',
      'B': 'INT: dB-over-time history, 76 reads, newest right (columns in the firmware thermometer colours)',
      'C': 'INT: the lit ring closes in on the target as the signal rises (cold cyan -> thermometer greens -> hot red)'}
ST = [('weak', 'LOCKED / HUNTING - WEAK', 'rssi -88 dBm = the sim\'s real read of the target; COLDER -3DB is example data'),
      ('mid', 'LOCKED / HUNTING - MID', 'EXAMPLE data: -64 dBm, WARMER +3DB, READ 11'),
      ('strong', 'LOCKED / HUNTING - STRONG', 'EXAMPLE data: -43 dBm, STEADY, READ 16'),
      ('alert', 'TRACK ALERT FIRING', 'EXAMPLE data: -58 dBm, WARMER +6DB; top line = MOCKED string')]
S = 4; EW, EH, IW, IH = 320 * S, 240 * S, 240 * S, 135 * S; PAD = 30; LH = 150; BW = EW; BH = LH + EH + 12 + IH
def variant(v):
    sheet = Image.new('RGB', (PAD + 4 * (BW + PAD), 160 + 3 * (BH + PAD)), (20, 20, 20)); d = ImageDraw.Draw(sheet)
    d.text((PAD, 14), f'SCAN TOWER rev7.2d MOCK - INT VARIANT {VN[v]} (4x; VAPOR + slots 27 / 38; EXT 320x240 above, INT 240x135 below)', fill=(255, 255, 255), font=F)
    d.text((PAD, 58), VD[v] + '. Real v1.2.37 firmware primitives / fonts / thermometer palette / frame + vias / rain code. Nothing scaled or blended by the mock (the 4x is the sheet zoom only).', fill=(200, 200, 200), font=Fs)
    d.text((PAD, 88), 'EXT = rev7.2c as approved (0 px different, every frame). No HUNT / IGNORE / WATCH folders and no on-screen controls on INT. All dB / trend / read values are sim EXAMPLE data except weak rssi; alert string is MOCKED (not in v1.2.37).', fill=(200, 200, 200), font=Fs)
    d.text((PAD, 118), 'Header rows 0-13: tower name + LOCK k/n (rev7.2b header); alert state replaces it with the TRACK ALERT line. Name truncated to 13 chars in the alert line. NOTE: the EXT hunt card is rev7.2c (0 px) and always shows the sim\'s real -88 dBm read; only INT carries the example mid / strong / alert values.', fill=(200, 200, 200), font=Fs)
    for r, slot in enumerate((0, 27, 38)):
        for c, (sg, a, b) in enumerate(ST):
            tag = f's{slot:02d}_{v}_{sg}'; x = PAD + c * (BW + PAD); y = 160 + r * (BH + PAD)
            d.text((x, y), f'{v} / {a}  [{TH[slot]}]', fill=(255, 230, 120), font=F)
            d.text((x, y + 40), b, fill=(200, 200, 200), font=Fs)
            d.text((x, y + 76), f'EXT 320x240 / {TH[slot]} / rev7.2c unchanged (HUNT tour)', fill=(160, 200, 255), font=Fs)
            d.text((x, y + 108), f'INT 240x135 below: variant {v} / {sg} / {TH[slot]}', fill=(160, 200, 255), font=Fs)
            sheet.paste(E(tag).resize((EW, EH), Image.NEAREST), (x, y + LH))
            sheet.paste(I(tag).resize((IW, IH), Image.NEAREST), (x, y + LH + EH + 12))
    p = f'{OUTD}/ScanTower_rev7.2d_INT_{v}_{VN[v].split("  ")[1].replace(" / ", "_").replace(" ", "_")}_4x_VAPOR_slots27_38.png'; sheet.save(p); print(p, sheet.size)
for v in 'ABC': variant(v)
# compare sheet: A/B/C at locked mid, 3 themes, INT only + one EXT strip
IW2, IH2 = 240 * S, 135 * S; W = PAD + 3 * (IW2 + PAD); H = 150 + 3 * (IH2 + 60 + PAD)
sh = Image.new('RGB', (W, H), (20, 20, 20)); d = ImageDraw.Draw(sh)
d.text((PAD, 14), 'SCAN TOWER rev7.2d MOCK - COMPARE A / B / C at LOCKED MID (INT 240x135, 4x)', fill=(255, 255, 255), font=F)
d.text((PAD, 58), 'Same example data in all three: CoffeeShop Guest, -64 dBm, WARMER +3DB, READ 11 (EXAMPLE data). EXT (rev7.2c, 0 px different) is the same in every cell and is omitted here; see the per-variant sheets.', fill=(200, 200, 200), font=Fs)
d.text((PAD, 88), 'Columns: A needle dial | B signal history graph | C hot/cold rings. Rows: VAPOR (slot 0), slot 27, slot 38. Rows 0-13 = header (tower name + LOCK k/n).', fill=(200, 200, 200), font=Fs)
for r, slot in enumerate((0, 27, 38)):
    for c, v in enumerate('ABC'):
        x = PAD + c * (IW2 + PAD); y = 150 + r * (IH2 + 60 + PAD)
        d.text((x, y), f'{VN[v]} / MID / {TH[slot]}', fill=(255, 230, 120), font=Fs)
        sh.paste(I(f's{slot:02d}_{v}_mid').resize((IW2, IH2), Image.NEAREST), (x, y + 40))
p = f'{OUTD}/ScanTower_rev7.2d_INT_compare_A_B_C_locked_mid_4x.png'; sh.save(p); print(p, sh.size)
