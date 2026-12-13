# rev7.4 - HACKbot DOWNLOAD game (LV_SC_DL) full-screen subscreen (MOCK ONLY, not a bin, not locked)

## Firmware refs (v1.2.37, git archive of 5049370)
- Screen: `LV_SC_DL = 12` (`lv_core.h:104`); the "HACKbot DOWNLOAD" game, `src/live/lv_scanbot_download.h` (868 lines).
- Entry: face tap on the HACKbot pager page (`LV_PG_HACKBOT`, `pager/lv_pager.h:43`) -> `lv_go_soon(LV_SC_DL, 0)` "pager-hackbot-game" (`pager/lv_pager.h:854`).
- Render: `lv_dl_scene(LvBand&, void*)` `lv_scanbot_download.h:643`; `lv_dl_frame` :738, `lv_dl_tick` :339; helpers `lv_dl_chrome` :392 (the firmware banner/chrome, kept), `lv_dl_card` :419, `lv_dl_banner` :451, `lv_dl_folder` :477, `lv_dl_save_card` :578, `lv_dl_sel_frame` :573. DL frame path `lv_core.h:1427-1431`, banner-back flag `lv_core.h:304`.
- Phases (:34): SLOTS, INTRO, PLAY, DONE->WIN, TRACED->OVER, PAUSE, SAVEOK. Sub-states: tower open (camera ease, folders drop), file download / ACCESS DENIED / FILE FOUND, self-destruct fuse (urgent flash, CLOSE CALL, TOWER BLEW, blown TRACED), trace >= 80% flash, checked-tower dim+tick, 3..6 folders by level, 1..5 targets by level.
- Touch deck (dropped): `lv_radar_pad.h:450-480` `pad_hc_deck`; card buttons `LV_HC_BTN_L/R` `lv_scanbot_game.h:53`.
- Candidates considered: (1) this game = unambiguous full-screen subscreen; (2) `LV_PG_HACKBOT` home page (a home page, already covered by the 42/42 home gate); (3) `lv_ui.cpp:902` tour case and HACKbot save-slot I/O `lv_ui.cpp:500-577` (not screens).
- No firmware HACKbot INT content (portrait CYD) -> INT = the LOGbot rev7.0h terminal readout.

## What is here
- `frames/` 108 EXT 320x240 + 108 INT 240x135 PNG (36 states x slots 0 (VAPOR) / 27 / 38). `sheets/` 9 labelled 4x sheets (EXT above INT, 12 states each, 3 per theme).
- `src/` harness `radmock7.cpp`, driver `run74.py`, `sheet74.py`, sweeps, `gatefid74.py`, `build7.sh`, and the ifdef patches (`rev7_4_vs_rev7_3_tree.patch` = this job only; `rev7_4_vs_pristine_v1237_src.patch` = all Adv mock patches vs v1.2.37).
- `gates/` logs.

## Method
`lv_dl_scene` (real firmware renderer, firmware art) is drawn natively at 1:1 into ONE 320x240 band (portrait x -40..279, rows 0..239). No scaling, stretching, blending or Pillow. Mock-only macro `LV_DL_LAND` (+ the existing LV_LAND66 / LV_RD_LAND_W / _NODECK / _RAINW / _SPREAD switches); firmware parameters unchanged; builds without the macros are byte-identical to before.
Sim tour: BOTpheus/Dojo example scan (fills the LOGbot ring with example lines) -> HACKbot page -> face tap -> slot picker -> game inputs.

## Changes for the 320 screen (all under LV_DL_LAND)
- Extended across the width: top bar + stripes, header strip, intro terminal frame, red trace/fuse flash frames (fitted to rows 34..239), far wall, grid, rain (existing switches).
- Left-aligned chrome text moved 40 px left, right-aligned 40 px right (same size); trace meter stays centre.
- Towers spread x1.07 about the centre, size unchanged. Sweep: 30 levels x 3000 ticks (every 17 ticks) + open/close camera states + the 36 shown states: at 1.07 every tower box stays within EXT x 2..317 (limit: 0 / 319); 1.076 is the arithmetic cap, 1.07 keeps a 1-2 px margin because the sweep is sampled.
- Dropped: deck (rows 247+), card buttons NEXT LEVEL / RETRY / BACK, ">_ TAP TO START" prompt (intro). No on-screen controls anywhere.

## Not held at 1:1 / cut
- Firmware rows >= 240 (bottom border row of the 216x181 cards at y 240, flash frame rows 240-246 fitted to 239, field floor below 240, the whole deck/backbot) are not on screen.
- Intro: the 3 notice lines (TRACE MODE / FAKE GAME FILES / DEFAULT...) moved up 38 px (252 -> 214) to fit 240 rows and clear the level-5 list; ">_ TAP TO START" dropped.
- Cards (slot picker, pause, saved, level clear, traced, blown up), banners, folder cards and the open tower stay at portrait x (not spread), so wings are background only. Level/traced cards keep an empty strip where the buttons were.
- Firmware itself cuts towers at spread 1.0: the field sway takes tower boxes to EXT x 12..307 (portrait -28..267) over the sweep, i.e. past both portrait edges; the 320 screen now shows them. At 1.0 the 36 shown states span EXT x 16..298.
- Frame colours of the intro / chrome follow the theme (slot); the 3D field and cards are fixed colours.

## Info only on the dropped deck (not on screen now)
Status text "GOT n OF m  L/R PICK TOWER", "TOWER n FILE k/n", "A=DOWNLOAD", "SLOT n OF 3 UP/DN PICK", "PAUSE SLOT n", "SAVED SLOT n" and the A=OK / A=SELECT / A=OPEN hints, the SPEED 1X/2X/3X button, the d-pad and A/B buttons. The mission line (target file name + size) is on screen only in the INTRO terminal (the old panel/terminal that carried it during play is replaced by the deck in firmware).

## Gates (all 0 px / byte-identical)
- Portrait: `LV_DL_FID` build (band widened, every element where the firmware has it, spread 1.0), centre 240 cols x rows 0..239 of all 108 frames vs the no-switch sim glass = 0 px (`gates/portrait_fid_vs_noswitch_sim.log`); slots 0 and 27 (72 frames) also vs the pristine v1.2.37 sim = 0 px (slot 38 needs the 50-theme table of the mock tree, so the reference is the same tree without any switch). Harness self-check (band centre vs its own glass) diff=0 on all 108 frames.
- Dojo rev7.3b 48 frames (EXT+INT, 96 files) 0 diff; scan tower rev7.2d 84 0 diff; home pages 42/42 and compose/live gate68 ALL_PASS; G2 39 ALL_PASS; LOGbot 1080 0 diff; MOGOTCHIbot 27 (54 files) 0 diff. Gate binaries (gate66, g2mock, logmock70h) and the scan-tower / Dojo harnesses rebuilt from the patched tree are byte-identical to the locked builds.

## Example data
Slot picker (slot 1 USED L3 score 860, slots 2/3 NEW, stamped EX.DATA), tower names, file names/sizes, scores, times are firmware game/EX.DATA or fake game data, not real saves or scan data. INT log lines (WiFi/BLE) are sim example scan data. EXT depends slightly on theme (frame accents).
