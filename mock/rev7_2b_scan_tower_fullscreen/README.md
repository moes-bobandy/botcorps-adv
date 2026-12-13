# rev7.2b MOCK: GIBSON scan tower FULL-SCREEN on EXT + INT terminal / folders - MOCK ONLY, no bin, no flash, not locked

Mobandy (Dec 13 2026, ~5:53 AM ET): "it doesnt stay in that box, the whole screen changes like on botcyd" / "for dojo, hackbot, and gibson tower". Based on rev7.2 (8152b0f).
Folder name is the mock author's choice.

## EXT 320x240 (whole screen; no face window, pins, bezel or side frame)
- Rows 0-23: the rev7.2 banner rows (gold rim + the firmware ticker `lv_scene_ticker`), unchanged (0 px vs rev7.2). The firmware radar screen keeps the same ticker on top; its "GIBSON // JACKED IN" line is a second header row below the ticker, not a replacement, so both are kept.
- The firmware drawer `lv_scene_radar` (which also draws the `lv_rd_pad_draw` deck) is called once into a 320-wide band (portrait x -40..279). Its 240 portrait columns land at EXT x 40-279; the 40 px wings are the same drawer's own output past the CYD edge (floor, rain, skyline continue; the header bar and the deck stay 240 wide, as drawn).
- Rows 24-166 = portrait rows 24-166 (header + city + folders), same y. Rows 167-239 = the deck, portrait rows 247-319, 80 rows up. Layout = the firmware's own arrangement (deck below the city).
- NOTHING IS SCALED. City, deck, text and header are firmware pixels at 1:1. What gives: portrait rows 167-246 (the near floor, 80 rows) are not shown, and in states 3-5 the WATCH folder (rows 174-228) and the bottom of the tower list are cut off on EXT (WATCH is on INT as a tab).
- Theme re-ink: `lv_theme_ink` at the portrait position (as `lv_blit_dirty` does); 0 theme-sentinel pixels fell in the wings in any frame.

## INT 240x135
- States 1-2 (before LOCK): the sim's log ring through the LOGbot rev7.0h log renderer (`ls_layout` / `ls_win_row`, copied verbatim from tools/adv_land66/logmock70h.cpp = the v1.2.37 `lv_lsb_layout` / `lv_lsb_face_row` bodies with the window rect as a parameter), window 240x135 = 58 cols x 18 lines, 1:1. Log lines are sim example data.
- States 3-5 (locked): firmware `lv_rd_fold_draw` drawn into a black band, pixels 1:1: HUNT card (portrait rows 42-97) at INT rows 14-69, IGNORE card (108-163) at rows 70-125, WATCH tab only (174-182) at rows 126-134; x 92-239 -> 46-193. Every folder pixel equals the sim glass (0 px).
- Header rows 0-13 (MOCK layout, firmware painters and strings): tower name (`lv_label`, colour `lv_rd_col`, b_text 5x7) + "LOCK k/n" (pad_status's string, b_text35, magenta), 1 px rule in LV_ACCD.
- State 5 header: MOCKED STRING (not in v1.2.37) "TRACK ALERT: <NAME> WARMER +6DB" (WARMER = lv_radar.h:1290; name capped at 13 like lv_hunt_bar, lv_radar.h:1266) in the firmware alert-banner colours (lv_core.h:829-845: 0x3a0000 / 0x6a0000 flash, red / gold stripes, white text + dark shadow), laid into 14 rows (stripes 2 rows, 1x text) - the 23-row 2x alert banner does not fit with the two cards.

## Gates (0 px) - gates/
- gate_rad72b.json: 15 frames: banner rows 0-23 == rev7.2 (state 05 vs rev7.2 04) 0 px; 320-wide scene band centre 240 cols == sim glass rows 24-319 0 px; INT folder pixels == glass 0 px. Changed vs rev7.2: EXT rows 24-239 (bbox 0,24-319,239, 55-60k px), INT whole 240x135.
- home_compose / home_live s00 7 pages + s27/s38 CONTROLbot vs locked rev6.8b renders 0 px; ab_home.log 7 pages x 3 themes x compose/live vs locked rev7.0h compositor 42/42 identical.
- g2.log G2 rev6.9c 13 frames x 3 themes 0 px; logbot_rev70h_regress.json 1080/1080 identical; mogo_rev71b_regress.json 54 files (27 frames) identical.
Firmware tree unchanged since rev7.2 (only the mock harness src/radmock2.cpp is new).
