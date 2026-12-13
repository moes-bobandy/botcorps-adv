import numpy as np, sys
from PIL import Image, ImageDraw, ImageFont
D = sys.argv[1]; OUTD = sys.argv[2]
E = lambda t: Image.fromarray(np.fromfile(f'{D}/{t}_ext.rgb', np.uint8).reshape(240, 320, 3))
I = lambda t: Image.fromarray(np.fromfile(f'{D}/{t}_int.rgb', np.uint8).reshape(135, 240, 3))
F = ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf', 30); Fs = ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf', 22)
TH = {0: 'VAPOR (slot 0)', 27: 'slot 27', 38: 'slot 38'}
ST = [('01_hall_idle', '01 HALL IDLE', 'LV_SC_MO hall: 10 pillars, banner = live threat summary'),
 ('02_push_in', '02 PUSH-IN', 'A / pillar tap: camera pushes in, other pillars wash to parchment'),
 ('03_search_typing', '03 SEARCH BAR TYPING', 'search bar wipes in and types the device name'),
 ('04_folders_dropping', '04 SCROLLS DROPPING', 'the 3 scrolls (folders) drop in one by one'),
 ('05_pillar_open', '05 PILLAR OPEN (IDLE)', 'DEAUTH open, 3 scrolls landed; banner = THREAT: HIGH'),
 ('06_scan_running', '06 SCAN RUNNING', 'A on the open pillar: SCANNING, pillar pulses bright'),
 ('07_scan_stopped', '07 SCAN STOPPED', 'B stops the scan: STOPPED, pillar dims'),
 ('08_scan_done', '08 SCAN DONE', 'scan settles to DONE after 2.4 s, pillar green-mix'),
 ('09_scroll1_sheet', '09 SCROLL 1 OPEN', 'tap scroll 1: option sheet (START TX / HOLD ID / STOP TX)'),
 ('10_scroll2_sheet', '10 SCROLL 2 OPEN', 'tap scroll 2: option sheet (ADD COPIES / FLOOD ON / CLEAR FAKES)'),
 ('11_scroll3_sheet', '11 SCROLL 3 OPEN', 'tap scroll 3: option sheet (START BEACON / HOLD PAIR / STOP BEACON)'),
 ('12_option_highlight', '12 OPTION HIGHLIGHT', 'R steps the option highlight (scroll 1, option 2)'),
 ('13_option_selected', '13 OPTION SELECTED', 'A selects the option (scroll 1: TX STARTED)'),
 ('14_closing', '14 CLOSING', 'B from the open pillar: camera eases back to the hall'),
 ('15_pillar3_open_FLOCK', '15 FLOCK OPEN', 'pillar 3, T2 white-light look, banner THREAT: LOW'),
 ('16_pillar5_open_AIRTAG', '16 AIR TAG OPEN', 'pillar 5, T3 lantern look, banner THREAT: MEDIUM')]
S = 4; EW, EH, IW, IH = 320 * S, 240 * S, 240 * S, 135 * S; PAD = 30; LH = 150; BW = EW; BH = LH + EH + 12 + IH
COLS, ROWS = 4, 4
for slot in (0, 27, 38):
    sheet = Image.new('RGB', (PAD + COLS * (BW + PAD), 190 + ROWS * (BH + PAD)), (20, 20, 20)); d = ImageDraw.Draw(sheet)
    d.text((PAD, 14), f'DOJO (LV_SC_MO) rev7.3b MOCK - full-screen subscreen, {TH[slot]} (4x; EXT 320x240 above, INT 240x135 below; all 16 states)', fill=(255, 255, 255), font=F)
    d.text((PAD, 58), 'EXT: the real v1.2.37 Dojo scene (itw_mo_scene -> lv_scene_radar skin 1, mo11_* chrome / pillars / folders / option sheet) drawn natively into ONE 320-wide band at 1:1. Centre 240 columns == the firmware portrait frame (0 px, proven per frame). Banner rows 0-23 = firmware ticker, unchanged.', fill=(200, 200, 200), font=Fs)
    d.text((PAD, 88), 'Extended to 320: far wall, rafters, header bar, floor grid rows, code rain (wings). Pillars spread x1.154 about the centre, size unchanged (rev7.3 was x4/3; 1.154 = largest spread with no pillar cut at the EXT edge). NO deck, NO footer terminal, NO < TOWERS panel, no on-screen controls. CUT: firmware rows 240-246 (bottom 7 rows of the field) and everything below 246.', fill=(200, 200, 200), font=Fs)
    d.text((PAD, 118), 'INT: v1.2.37 has no Dojo INT content (portrait CYD) -> the LOGbot rev7.0h terminal readout, as on the scan tower. Log lines = sim example data. Pillar data / threat levels / dBm in the Dojo = firmware EX.DATA or sim live finds.', fill=(200, 200, 200), font=Fs)
    d.text((PAD, 148), 'Dojo EXT is theme-independent (fixed parchment / timber / Matrix-green palette): the three theme sheets differ on INT only.', fill=(200, 200, 200), font=Fs)
    for k, (n, a, b) in enumerate(ST):
        r, c = divmod(k, COLS); tag = f's{slot:02d}_{n}'; x = PAD + c * (BW + PAD); y = 190 + r * (BH + PAD)
        d.text((x, y), f'{a}  [{TH[slot]}]', fill=(255, 230, 120), font=F)
        d.text((x, y + 40), b, fill=(200, 200, 200), font=Fs)
        d.text((x, y + 76), f'EXT 320x240 / {TH[slot]} / Dojo state {n[:2]}', fill=(160, 200, 255), font=Fs)
        d.text((x, y + 108), 'INT 240x135 below: LOGbot terminal readout (no firmware Dojo INT)', fill=(160, 200, 255), font=Fs)
        sheet.paste(E(tag).resize((EW, EH), Image.NEAREST), (x, y + LH)); sheet.paste(I(tag).resize((IW, IH), Image.NEAREST), (x, y + LH + EH + 12))
    p = f'{OUTD}/Dojo_rev7.3b_fullscreen_4x_{"VAPOR_slot00" if slot == 0 else "slot%02d" % slot}.png'; sheet.save(p); print(p, sheet.size)
