# rev7.2c MOCK: scan tower fills the whole 2.8" landscape EXT, no on-screen controls - MOCK ONLY, no bin, no flash, not locked

Based on rev7.2b (27074d5). Mobandy (Dec 13 2026, ~7:15 AM ET): "Remove and make scan tower screen to fit the whole 2.8 landscape" / "The adv controls will control everything" / "Keep top banner" / "Just extended back ground grid across screen, spread out towers a bit and don't change towers by stretching. Keep same parameters for towers".

## EXT 320x240
- Rows 0-23: banner = rev7.2b, unchanged (0 px).
- No control deck, rocker, SPEED, BACK, LOCK, and no "L/R CYCLE TOWERS" / "HOLD TO LOCK" / "LOCK k/n" strip (the deck draw lv_rd_term -> lv_rd_pad_draw is skipped under LV_RD_LAND_NODECK).
- Rows 24-239 = firmware scene rows 24-239 at 1:1, same vertical projection as the firmware (LV_RD_HOR 138, LV_RD_F 120, LV_RD_CAMH 0.9 unchanged). The scene is rendered by lv_scene_radar into a 320-wide band (portrait x -40..279).
- Extended across the full 320 width (LV_RD_LAND_W): floor grid horizontal lines, sweep line, horizon line, header bar ("GIBSON // JACKED IN" row), and 3 extra rain streaks of the same generator in each 40 px wing. Sky / floor background already fills the band.
- Towers: positions spread horizontally by 4/3 about x=120 (LV_RD_LAND_SPREAD=1.3333333): each tower's drawn x coordinates are shifted by round(120 + 4/3*(centre-120)) - centre. Width, height, depth, colours, outlines and the height-from-RSSI mapping are unchanged. Per-tower check (gates/tw_fw_*.txt vs tw_new_*.txt): 20 towers x 4 states, front/back widths, depth offsets and all y coordinates identical to the firmware portrait placement: 0 mismatches.
- CUT: firmware scene rows 240-246 (bottom 7 rows of the near floor) do not fit: the area below the banner is 216 rows (24-239) and the portrait scene is 223 rows (24-246). Nothing is scaled.
- Locked states: the firmware folders and tower list stay on EXT as in rev7.2b.

## INT 240x135
Unchanged from rev7.2b (0 px): terminal log before lock; locked header + HUNT / IGNORE cards + WATCH tab; mocked TRACK ALERT header in state 5. rev7.2b INT had no control strip.

## Mock-only firmware patch
src/rev7_2c_lv_radar_landscape.patch (lv_radar.h, all inside #ifdef LV_RD_LAND_W / LV_RD_LAND_SPREAD / LV_RD_LAND_NODECK; inactive unless the mock build defines them). Build: -DLV_RD_LAND_W=1 -DLV_RD_LAND_NODECK=1 -DLV_RD_LAND_SPREAD=1.3333333f

## Gates - gates/
gate_rad72c.json: 15 frames vs rev7.2b: banner rows 0-23 0 px, INT 0 px, changes only in EXT rows 24-239.
home_compose/live s00 7 pages + s27/s38 CONTROLbot 0 px; ab_home 42/42; g2 rev6.9c 0 px; LOGbot rev7.0h 1080/1080; MOGOTCHIbot rev7.1b 54 files.
