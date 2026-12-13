import numpy as np, sys
from PIL import Image, ImageDraw, ImageFont
D = sys.argv[1]; OUTD = sys.argv[2]
E = lambda t: Image.fromarray(np.fromfile(f'{D}/{t}_ext.rgb', np.uint8).reshape(240, 320, 3))
I = lambda t: Image.fromarray(np.fromfile(f'{D}/{t}_int.rgb', np.uint8).reshape(135, 240, 3))
F = ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf', 30); Fs = ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf', 22)
TH = {0: 'VAPOR (slot 0)', 27: 'slot 27', 38: 'slot 38'}
ST = [
 ('01_slots_1', '01 SAVE SLOTS: SLOT 1', 'LV_DL_SLOTS picker, slot 1 (USED, EX.DATA example save: L3 score 860)'),
 ('02_slots_2', '02 SAVE SLOTS: SLOT 2', 'cursor on slot 2 (NEW GAME)'),
 ('03_slots_3', '03 SAVE SLOTS: SLOT 3', 'cursor on slot 3 (NEW GAME)'),
 ('04_slot1_continue', '04 SLOT 1 CONTINUE', 'USED slot applied: straight to PLAY at L3, 3/5 towers checked, files 2/3'),
 ('05_intro_L1_typing', '05 INTRO L1 TYPING', 'LV_DL_INTRO: mission terminal types out (new game, level 1)'),
 ('06_intro_L1_ready', '06 INTRO L1 READY', 'level 1: 1 target file, notice lines moved up (see header)'),
 ('07_intro_L3_ready', '07 INTRO L3 READY', 'level 3: 3 targets, each in a different tower'),
 ('08_intro_L5_ready', '08 INTRO L5 READY', 'level 5: 5 targets (longest list), notice lines clear it'),
 ('09_field_L1_idle', '09 FIELD L1 IDLE', 'LV_DL_PLAY: 5 towers T1-T5, trace 0%, LIVE'),
 ('10_tower_cursor', '10 TOWER CURSOR', 'right = cursor box on T2 (pick a tower)'),
 ('11_camera_to_tower', '11 CAMERA TO TOWER', 'tower 5 opens: camera eases in (400 ms), fuse armed'),
 ('12_folders_dropping', '12 FOLDERS DROPPING', 'the 3 file folders fall in one by one'),
 ('13_folders_landed', '13 FOLDERS LANDED', 'tower 5 open, FILE 1 / 2 / 3 on the cards, fuse 10.8'),
 ('14_downloading', '14 DOWNLOADING', 'FILE 3 tapped: download bar 50%, trace climbing'),
 ('15_denied_wrong_name', '15 DENIED: WRONG NAME', 'tower 1 file 1 SYSLOG.OLD: ACCESS DENIED / WRONG FILE'),
 ('16_denied_wrong_size', '16 DENIED: WRONG SIZE', 'tower 2 look-alike GARBAGE.DAT 6.3MB: ACCESS DENIED'),
 ('17_download_complete', '17 DOWNLOAD COMPLETE', 'the right file (GARBAGE.DAT 4.0MB): DOWNLOAD COMPLETE'),
 ('18_level_clear_card', '18 LEVEL CLEAR CARD', 'LV_DL_WIN: LEVEL 1 CLEAR, score 980 (card buttons dropped)'),
 ('19_file_found_L3', '19 FILE FOUND (L3)', 'level 3: one of 3 found, FILE FOUND / 1 OF 3. KEEP GOING'),
 ('20_checked_towers', '20 CHECKED TOWER', 'tower closed: its label dims and gets a green tick; trace 3%'),
 ('21_fuse_running', '21 FUSE RUNNING', 'tower open, SELF-DESTRUCT 7.5 s'),
 ('22_fuse_urgent_flash', '22 FUSE URGENT', 'fuse under 3 s: red flash frame + readout flash (frame on)'),
 ('23_fuse_close_call', '23 CLOSE CALL', 'closed with 2.4 s left: CLOSE CALL banner'),
 ('24_tower_blew', '24 TOWER BLEW', 'fuse ran out, no target inside: TOWER 1 BLEW, NOTHING LOST'),
 ('25_self_destruct_banner', '25 SELF DESTRUCT', 'fuse ran out on the target tower: SELF DESTRUCT, FILE LOST'),
 ('26_blown_up_card', '26 BLOWN UP CARD', 'LV_DL_OVER (blown): BLOWN UP card, retry = same level'),
 ('27_trace_hot_80pct', '27 TRACE HOT 80%', 'trace 80%+: HOT!, red border flashes (frame on)'),
 ('28_trace_complete_banner', '28 TRACE COMPLETE', 'trace 100%: TRACE COMPLETE / CONNECTION CUT banner'),
 ('29_traced_card', '29 TRACED CARD', 'LV_DL_OVER: TRACED card, retry = same level'),
 ('30_pause_menu', '30 PAUSE MENU', 'LV_DL_PAUSE: RESUME / SAVE / EXIT, cursor on RESUME'),
 ('31_pause_save_selected', '31 PAUSE: SAVE', 'cursor on SAVE'),
 ('32_slot_saved', '32 SLOT SAVED', 'LV_DL_SAVEOK: SLOT SAVED card (SD path, example)'),
 ('33_L3_four_folders', '33 L3: 4 FOLDERS', 'level 3-4 tower: 4 file cards, cursor on file 1'),
 ('34_L5_five_folders', '34 L5: 5 FOLDERS', 'level 5-6 tower: 5 file cards'),
 ('35_L7_six_folders', '35 L7: 6 FOLDERS', 'level 7+ tower: 6 file cards (cap)'),
 ('36_L5_field', '36 L5 FIELD', 'level 5 field (different tower set / camera)')]
S = 4; EW, EH, IW, IH = 320 * S, 240 * S, 240 * S, 135 * S; PAD = 30; LH = 150; BW = EW; BH = LH + EH + 12 + IH
COLS, ROWS = 4, 3; PER = COLS * ROWS
for slot in (0, 27, 38):
    for part in range(3):
        sub = ST[part * PER:(part + 1) * PER]
        sheet = Image.new('RGB', (PAD + COLS * (BW + PAD), 250 + ROWS * (BH + PAD)), (20, 20, 20)); d = ImageDraw.Draw(sheet)
        d.text((PAD, 14), f'HACKbot DOWNLOAD (LV_SC_DL) rev7.4 MOCK - full-screen subscreen, {TH[slot]}, sheet {part + 1}/3 (4x; EXT 320x240 above, INT 240x135 below)', fill=(255, 255, 255), font=F)
        d.text((PAD, 58), 'EXT: the real v1.2.37 lv_dl_scene (lv_scanbot_download.h) + lv_radar.h skin drawn natively into ONE 320-wide band at 1:1. Centre 240 columns == the firmware portrait frame (0 px, proven per frame by the FID build). Firmware banner/chrome rows 0-33 kept; no deck, no card buttons, no on-screen controls.', fill=(200, 200, 200), font=Fs)
        d.text((PAD, 88), 'Extended to 320: top bar + stripes, header strip, intro terminal frame, red trace/fuse flash frames, far wall, floor grid, code rain. Left-aligned chrome text moved 40 px left, right-aligned 40 px right (same size). Towers spread x1.07 about the centre, size unchanged (largest spread with no tower cut at the EXT edge over 30 levels x 3000 ticks).', fill=(200, 200, 200), font=Fs)
        d.text((PAD, 118), 'NOT 1:1: firmware rows 240+ are cut (bottom card border row, field floor below 240); intro notice lines moved up 38 px and ">_ TAP TO START" dropped; cards, folder cards and the open tower stay at portrait x (not spread). Deck (A/B/L/R/SPEED, status text) dropped: its info is in the README.', fill=(200, 200, 200), font=Fs)
        d.text((PAD, 148), 'INT: v1.2.37 has no HACKbot INT content (portrait CYD) -> the LOGbot rev7.0h terminal readout (sim example log lines). Slot picker / save slots / towers / files / scores in EXT = firmware EX.DATA example data, not real saves or scan data.', fill=(200, 200, 200), font=Fs)
        d.text((PAD, 178), f'EXT theme: {TH[slot]} (accent colours of frames/intro follow the theme; the 3D field and cards are fixed colours).', fill=(200, 200, 200), font=Fs)
        for k, (n, a, b) in enumerate(sub):
            r, c = divmod(k, COLS); tag = f's{slot:02d}_{n}'; x = PAD + c * (BW + PAD); y = 250 + r * (BH + PAD)
            d.text((x, y), f'{a}  [{TH[slot]}]', fill=(255, 230, 120), font=F)
            d.text((x, y + 40), b, fill=(200, 200, 200), font=Fs)
            d.text((x, y + 76), f'EXT 320x240 / {TH[slot]} / HACKbot state {n[:2]}', fill=(160, 200, 255), font=Fs)
            d.text((x, y + 108), 'INT 240x135 below: LOGbot terminal readout (no firmware HACKbot INT)', fill=(160, 200, 255), font=Fs)
            sheet.paste(E(tag).resize((EW, EH), Image.NEAREST), (x, y + LH)); sheet.paste(I(tag).resize((IW, IH), Image.NEAREST), (x, y + LH + EH + 12))
        p = f'{OUTD}/HACKbot_rev7.4_fullscreen_4x_{"VAPOR_slot00" if slot == 0 else "slot%02d" % slot}_{part + 1}of3.png'; sheet.save(p); print(p, sheet.size)
