# BOTcyd v1.2.37 subscreen inventory: Cardputer Adv landscape (LIST ONLY)

- **Source:** BOTcyd v1.2.37, commit 5049370 (read-only worktree). Every `file:line` below points into `src/live/` of that tree.
- **Adv landscape build:** `backup/botcyd-adv-landscape/fw-rev6.6` at ffe55cb, the rev6.6 layout (tag `lock/botcyd-adv-landscape-rev6.6` = e51e3bf).
- **Status:** list only. No mocks, no builds, no code changes, no flash. Mobandy said to leave the rev6.6 bin as is.
- **Thumbnails:** host sim built from the v1.2.37 source, using the v1.2.37 sim flags in `/tmp/fw/docs/v1.2.37-dojo/sim_build_flags.txt`. They are portrait 240x320, the way the firmware draws them today. A few states use sim-only shortcuts, and those are marked where they appear.

## 0. Mobandy's landscape rules (to record)

1. **Scan tower and Gibson scan board:** each needs a landscape layout that does not break its UI. See the flags below.
2. **Scan tower in landscape:** the rooms get bigger and the bottom control gets longer. **The towers stay the same**: no rescale and no redraw.
3. **LOGbot:** works just as it does on the CYD. Entering a log subscreen changes the face, and the INT control screen switches to that subscreen's controls. See section 2.
4. **TERMINALbot:** works the same way as LOGbot. See section 6.
5. **HACKbot game:** goes landscape the same way as the scan tower. Its rooms or play area get bigger and its bottom control gets longer, while its sprites and objects stay the same size. See the flags below.
6. **CONTROLbot:** every colour UI must be there. See section 5, which includes the gap where the EXT chrome is fixed to VAPOR GRID.
7. **MOGOTCHIbot:** works the same as LOGbot and TERMINALbot. On a subscreen, the face comes to life (animated) and INT switches to that subscreen's special subset of controls. See section 8.

### Flagged for landscape: the scan tower, the Gibson scan board and the HACKbot game

| item | draw code (v1.2.37) | fixed portrait sizes / coordinates | what breaks if it is stretched |
|---|---|---|---|
| **Scan tower** (the INFO monolith: the locked/pulled-up tower on the GIBSON radar, also used by HACKbot) | `lv_rd_info_tower` `lv_radar.h:1421`, fade-in `lv_rd_info_tower_fade` `:1434`. Pull-up close-up law in `lv_select.h:42-44`. | Monolith box x16-120, y38-245 (`LV_RD_INFO_TX0/TX1/TY0/TY1` `lv_radar.h:1433`). Close-up: `LV_SEL_SX 38`, `LV_SEL_ZC 0.72`, `LV_SEL_YT 60`. The folders on the right are HUNT/IGNORE/WATCH, `LV_RD_FTAP` {88,33-238,98}, {88,99-238,164}, {88,165-238,230}, each 151x66 (`lv_radar.h:201`). | Non-uniform stretch skews the 3D monolith faces and its text rows (node file rows). Uniform 3/4 shrink (today's Adv fallback) makes the towers smaller, which breaks rule 2. The monolith sits at fixed columns left of the folders, so widening the field must add room around it, not inside it. |
| **Gibson scan board** (the radar city) | `lv_scene_radar` `lv_radar.h:1065`, tap `lv_radar_tap` `:1832`, deck `lv_rd_pad_draw` `lv_radar_pad.h:431`, deck tap `lv_rd_pad_tap` `:496`, folders `lv_rd_fold_draw` `lv_radar.h:1655`. | Radar field y34-246 (`LV_RD_Y0 34`, `LV_RD_Y1 246`, `lv_radar.h:15-16`), x0-239. Bottom pad deck y247-319 (`PAD_Y0/PAD_Y1` `lv_radar_pad.h:21-22`): rocker, SPEED 1X, A/B 40x40 (`PAD_HIT_A/B` `:32-33`). Header/banner y0-33. | Stretching the whole frame rescales the towers and the deck buttons, and the 3D grid floor goes out of perspective. Rule 2: grow the field (the "room") sideways and make the deck longer. Keep every tower at its pixel size and the A/B/rocker at their sizes. |
| **HACKbot DOWNLOAD game** | `lv_dl_scene` `lv_scanbot_download.h:643`, which draws the shared city with `lv_scene_radar` (`:683`). Frame `lv_dl_frame` `:738`, tap `lv_dl_tap` `:814`. Game deck `pad_hc_deck` `lv_radar_pad.h:455`. Folders (files) `lv_dl_folder` `:477`. Cards: win/lose `lv_dl_card` `:419`, save/pause `lv_dl_save_card` `:578`. | Same city field y34-246 and deck y247-319. File folders: `LV_DL_FX 92`, `LV_DL_FW 143`, `LV_DL_FY0 42` (`:66`), 152x59 each for 3 files (`lv_dl_ftap` `:163-168`). Slot rows 196x42 (`lv_dl_slot_rect` `:161`), pause rows 196x36 (`:162`). Cards 216x181 at (12,60). Tower tags T1..Tn under each base. | Same as the scan tower: a stretch rescales the towers, the folders, the tower tags and the cards. Rule 5: enlarge the play area and lengthen the deck. Keep the towers, folders, tags and cards at their pixel sizes. |

**Adv today (fw-rev6.6):** a screen that is not HOME is shown on EXT as the portrait UI scaled uniformly to 3/4 (180x240 at x70, `lv_adv.cpp:57`, `:67`). INT shows a fixed keyboard-help text (`adv_int_help` `lv_adv.cpp:129`). So all three flagged items, plus the Dojo, G2 and CALbot, come out shrunk, and INT has no subscreen controls. That is the gap against rules 2, 3, 4, 5 and 7.

## 1. Counts

| bot / group | home pages | subscreens / states behind it | notes |
|---|---|---|---|
| 0 LOGbot | 1 (with the SCAN/SYS tab) | 1 subscreen (live log + chips), with filter/PAUSE/CLEAR/SAVE as chip states | rule 3 |
| 1 BOTpheus | 1 | 3 (Dojo hall, pillar open, scroll + option sheet) | |
| 2 GIBSONbot | 1 | 3 (scan board city, tower selected, locked open tower = scan tower) + 1 sim-only INFO screen | flagged |
| 3 CONTROLbot | 1 (the settings panel) | 2 popups/screens (EXIT ARE YOU SURE?, CALbot via RECAL); 33 theme slots (32 live) | rule 6 |
| 4 TERMINALbot | 1 | 1 (G2 typist) | rule 4 |
| 5 HACKbot | 1 | 6 (save slots, level intro, play, tower open, pause menu, slot saved) + banners (ACCESS DENIED / FILE FOUND) + end cards (LEVEL CLEAR / TRACED) | flagged |
| 6 MOGOTCHIbot | 1 (still) | 2 (awake with chips, STATS pane) + pet views (FED/HUNGRY/FEED/DEAD) | rule 7 |
| shared | | CALbot (boot + RECAL), EXIT confirm modal | |

Nesting depth is at most 3 below a home page: home → sub → inner state → inner state. For example, GIBSONbot home → radar → locked tower; HACKbot home → slots → play → open tower; BOTpheus home → Dojo → pillar → scroll/option.

## 2. 0 LOGbot (rule 3: face + INT controls per subscreen)

| id | name | how you reach it | face (v1.2.37) | INT / bottom controls (v1.2.37) | draw code | Adv fw-rev6.6 today |
|---|---|---|---|---|---|---|
| L0 | LOGbot home, SCAN LOG / SYS tabs | pager `,`/`/` | LOGbot face art, `lv_lb_face_row` `pager/lv_pager_log19.h:109` | panel = SCAN/SYS tab strip + log lines `lv_lb_panel_row` `pager/lv_pager_log19.h:200`; a panel tap toggles the tab (`pager/lv_pager.h:872-875`) | pager scene `pager/lv_pager.h:590` | rev6.6 landscape OK |
| L1 | LOGbot subscreen (live log) | tap the face → `lv_ls_enter` `pager/lv_pager_logsub.h:50` (tap routing `pager/lv_pager.h:872-875`) | **the face becomes the live log window**: `lv_lsb_face_row` `pager/lv_pager_logsub.h:212`, in the exact face rect (65,88)-(174,197), near-black field with a theme-ink rim (`pager/lv_pager_fx.h:166`) | **the panel becomes chips**: `lv_lsb_panel` `pager/lv_pager_logsub.h:277`. Row 1 filters ALL/WIFI/BLE/SYS, `LV_LSB_F[4]` y226-250 (`:256`). Row 2 actions LIVE/PAUSE, CLEAR, SAVE, `LV_LSB_A[3]` y255-285 (`:257`). | plus the **health strip** SD/TOUCH/HEAP/UPTIME, which replaces the coil band y34-69: `lv_ls_strip_row` `pager/lv_pager_logsub.h:125` (`pager/lv_pager.h:482`) | Inside HOME, so the rev6.6 compositor runs. The log face and the chip panel are captured (face 53,78 and panel 45,220, `lv_land66.h:74-87`), but **the health strip y34-69 is not captured** (gap). Keys switch to cursor mode on the subscreen (`lv_adv.cpp:912`), and backtick/Del = left strip = Back (`lv_adv.cpp:925-927`). SAVE writes to SD, and the Adv has no SD, so it reads SD ERR / EMPTY. |

Back: left pin strip → `lv_back` → `lv_ls_leave` (`lv_core.h:1488`). Depth 1.

## 3. 1 BOTpheus

| id | name | how you reach it | shows / controls | draw code | Adv today |
|---|---|---|---|---|---|
| B0 | BOTpheus home | pager | face + panel text | pager scene | rev6.6 landscape OK |
| B1 | Dojo / Construct, pillar hall | face tap → LV_SC_MO (`pager/lv_pager.h:853`) | pillars. Deck: L/R pick, A open, B back, SPEED (`mo_strip_tap` `lv_morpheus_v13.h:900-921`) | `itw_mo_scene` `lv_morpheus_v13.h:923` | portrait 3/4 on EXT; INT = help text |
| B2 | Pillar open: 3 scrolls (folders) | tap a pillar, or deck A | open pillar + 3 folders SPOOF BROADCAST / CLONE & MULTIPLY / IMPERSONATE PAIR | `itw_mo_scene`; `mo_b_action` `:447` | same |
| B3 | Scroll open: option sheet | tap a scroll | option sheet on the left (EXITING AS / OPTIONS / HOLD ID / STOP TR). Deck steps the highlight and A selects (`:906-909`) | `itw_mo_scene` | same |

The route from the Dojo to G2 (`y >= 287` → TERMINALbot, `lv_morpheus_v13.h:1035`) sits behind the deck, which owns y ≥ 247 (`:1033`), so it is **unreachable**.

## 4. 2 GIBSONbot (flagged)

| id | name | how you reach it | shows / controls | draw code | Adv today |
|---|---|---|---|---|---|
| G0 | GIBSONbot home | pager | face + panel | pager scene | rev6.6 landscape OK |
| G1 | Radar = Gibson scan board (city) | face tap → LV_SC_RADAR (`pager/lv_pager.h:855`) | towers in a 3D grid. Deck: rocker L/R cycle, SPEED 1X, A lock, B back | `lv_scene_radar` `lv_radar.h:1065`, `lv_rd_pad_draw` `lv_radar_pad.h:431` | portrait 3/4 on EXT; INT = help text |
| G2 | Tower selected | tap a tower, or rocker | highlight + "HOLD TO LOCK". A = lock (`lv_radar_pad.h` pad-a-lock, `:117-124`) | same | same |
| G3 | Locked / open tower = **scan tower** | A on a selected tower | INFO monolith on the left, folders HUNT / IGNORE / WATCH on the right, LOCK 1/3 in the deck | `lv_rd_info_tower` `lv_radar.h:1421`, `lv_rd_fold_draw` `:1655` | same |
| (sim) | full INFO screen | host-sim `infoscr` only | 4 category cards, BACK / HUNT | `lv_rd_info_draw` `lv_radar.h:1525` | **not reachable on device**: `LV_RD_INFO_UI 0` (`lv_build_3locks.h:41`), so there is no INFO button |

## 5. 3 CONTROLbot (rule 6: every colour theme)

CONTROLbot home is its settings panel:
- The face cycles the theme: `controlbot/lv_controlbot_screen.h:126-131`.
- Panel blocks, `LV_CB_BLK[6]` `controlbot/lv_controlbot_screen.h:44-45`:
  - CONTRST cycles (`:144`)
  - SLEEP cycles (`:145`)
  - BRIGHT ±10 (`:146`)
  - RECAL → CALbot (`:147`, `lv_cb_recal_go` `lv_core.h:1373`)
  - ROTATE (`:148`)
  - EXIT → ARE YOU SURE? [OFF] [LAUNCHER] (`:149`, box `lv_cb_confirm_row` `controlbot/lv_controlbot_panel.h:169`, buttons `LV_CB_CONF_BTN` `:168`)

### Themes

The 33 slots are in `LV_CB_FW` / `LV_CB_NAME` `controlbot/lv_controlbot_screen.h:11-15`. Slot 3, NV WHITE PHOSPHOR (theme 14 = `LV_THEME_GONE` `lv_core.h:176`), is skipped in the cycle (`controlbot/lv_controlbot_screen.h:128`) and shows IR WHITE-HOT. That leaves **32 live themes**.

On the rev6.6 landscape build:
- **EXT chrome** (everything except the banner interior x1-318 y1-23 and the face window) is the baked VAPOR GRID template `L66_TPL`: `l66_ext_row` copies it first (`lv_land66.h:290`), and `lv_land66_data.h:50`.
- **The EXT banner** is the live ticker, which is themed.
- **The EXT face** is live portrait, which is themed. For CONTROLbot it takes the full `LV_CB_FACE`.
- **INT** is the live panel (`l66_int_row` `lv_land66.h:308-316`), which is themed.

So for every theme, the face, banner and INT follow the theme, and **the EXT chrome stays VAPOR GRID. This is a gap for all 31 non-VAPOR live themes.**

| slot | theme | fw theme idx | CONTROLbot home thumbnail | rev6.6 EXT face / banner / INT | rev6.6 EXT chrome |
|---|---|---|---|---|---|
| 0 | VAPOR GRID (default, `lv_core.h:183`) | 22 | yes | follows | VAPOR GRID (matches) |
| 1 | HI-VIS BLUE | 12 | yes | follows | **fixed VAPOR GRID (gap)** |
| 2 | NV GREEN BLOOM | 13 | yes | follows | **gap** |
| 3 | NV WHITE PHOSPHOR | 14 | yes (shows IR WHITE-HOT) | removed from the cycle | n/a |
| 4 | IR IRONBOW | 15 | yes | follows | **gap** |
| 5 | IR RAINBOW HEAT | 16 | yes | follows | **gap** |
| 6 | IR WHITE-HOT | 17 | yes | follows | **gap** |
| 7 | IR RED-HOT | 18 | yes | follows | **gap** |
| 8 | ALARM STROBE | 19 | yes | follows | **gap** |
| 9 | POLICE SIREN | 20 | yes | follows | **gap** |
| 10 | PERIMETER GRID | 21 | yes | follows | **gap** |
| 11 | CYBER TEAL | 0 | yes | follows | **gap** |
| 12 | HOLO FOIL | 24 | yes | follows | **gap** |
| 13 | TOXIC | 2 | yes | follows | **gap** |
| 14 | ICE | 3 | yes | follows | **gap** |
| 15 | AMBER CRT | 23 | yes | follows | **gap** |
| 16 | BLAZE ORANGE | 5 | yes | follows | **gap** |
| 17 | GOLD RUSH | 6 | yes | follows | **gap** |
| 18 | SYNTHWAVE | 7 | yes | follows | **gap** |
| 19 | AURORA | 8 | yes | follows | **gap** |
| 20 | PRISM | 9 | yes | follows | **gap** |
| 21 | GLITCH | 10 | yes | follows | **gap** |
| 22 | HOT ROSE | 11 | yes | follows | **gap** |
| 23 | DIGI CAMO | 25 | yes | follows | **gap** |
| 24 | SUNSET GRID | 26 | yes | follows | **gap** |
| 25 | TRON GRID | 27 | yes | follows | **gap** |
| 26 | ACID GRID | 28 | yes | follows | **gap** |
| 27 | PINK BLUE SPLIT | 29 | yes | follows | **gap** |
| 28 | PURPLE LIME SPLIT | 30 | yes | follows | **gap** |
| 29 | ORANGE DARK BLUE SPLIT | 31 | yes | follows | **gap** |
| 30 | TEAL CORAL SPLIT | 32 | yes | follows | **gap** |
| 31 | GOLD VIOLET SPLIT | 33 | yes | follows | **gap** |
| 32 | MAGENTA MINT SPLIT | 34 | yes | follows | **gap** |

The theme sheet is `sheets/controlbot_themes.png`. It shows the portrait CONTROLbot home for all 33 slots; no landscape-per-theme render was made.

On the Adv, RECAL opens CALbot, which is touch-only, and the Adv skips it on backtick/Enter (`lv_adv.cpp:911`).

## 6. 4 TERMINALbot (rule 4: face + controls per subscreen)

| id | name | how you reach it | face | controls | draw code | Adv today |
|---|---|---|---|---|---|---|
| T0 | TERMINALbot home | pager | gold face with black code rain, `pager/lv_pager_fx.h:179-186` | panel = CYD-17 typist `lv_pg_pan_terminal` `pager/lv_pager_fx.h:356` | pager scene | rev6.6 landscape OK |
| T1 | G2 typist (THE TERMINALbot screen) | face tap (`pager/lv_pager.h:858`) or panel tap (`:865-867`) → LV_SC_TPSG2 | **no bot face**: the whole 240x320 is the CRT-black typist (title "BOT / cores", device rows, SAMPLE) | **no controls**: taps do nothing. Exit is a ~1 s long-press (`LV_G2_HOLD_MS 1000` `lv_core.h:134`, `lv_tps_g2_touch` `lv_term_ps.h:1849`) | `lv_tps_g2_scene` `lv_term_ps.h:1563` | portrait 3/4 on EXT; INT = help text; backtick/Del = `lv_back` (`lv_adv.cpp:927`) |

**Gap against rule 4:** in v1.2.37 the G2 subscreen has no face and no control subset, so there is nothing in v1.2.37 to carry over as "TERMINALbot's INT controls". The only way out is the long-press, and on the Adv the keyboard back replaces it.

## 7. 5 HACKbot DOWNLOAD game (flagged)

| id | name | how you reach it | shows / controls | draw code | Adv today |
|---|---|---|---|---|---|
| H0 | HACKbot home | pager | face + panel | pager scene | rev6.6 landscape OK |
| H1 | SAVE SLOTS (3) | face tap → LV_SC_DL (`pager/lv_pager.h:854`), `lv_dl_boot` `lv_scanbot_download.h:248` | slot rows (SD, or NVS `hbsl1-3` if there is no SD). Deck: UP/DN pick, A open | `lv_dl_save_card` `:578` | portrait 3/4; INT = help |
| H2 | LEVEL INTRO (terminal) | open a slot | mission types out, "TAP TO START" | `lv_dl_scene` `:645-680` | same |
| H3 | PLAY, city of towers | tap on the intro | towers T1..Tn with tags, trace timer, GOT x OF y. Deck: L/R pick tower, A open | `lv_dl_scene` `:683`, `pad_hc_deck` `lv_radar_pad.h:455` | same |
| H4 | Tower open: 3 file folders | A / tap a tower | open tower (scan-tower monolith) + 3 folders. A = download | `lv_dl_folder` `:477` | same |
| H5 | Banners: ACCESS DENIED / FILE FOUND / SELF DESTRUCT | wrong file / right file | banner over the open tower | `lv_dl_banner` `:451` | same |
| H6 | PAUSE menu | deck / pause | RESUME / SAVE / EXIT (`lv_dl_pause_rect` `:162`) | `lv_dl_save_card` `:578` | same |
| H7 | SLOT SAVED | SAVE in pause | saved card | `lv_dl_save_card` `:578` | same |
| H8 | End cards: LEVEL CLEAR (WIN) / TRACED (OVER) | all files / trace 100% | card 216x181 at (12,60) | `lv_dl_card` `:419` | **not rendered** in this list |

Back: corner BACKbot (221,301-239,319; hit 210,289-239,319, `lv_core.h:949-950`) → home (`lv_scanbot_download.h:843-844`).

## 8. 6 MOGOTCHIbot (rule 7: live animated face + special INT controls)

| id | name | how you reach it | face (v1.2.37) | INT / bottom controls | draw code | Adv today |
|---|---|---|---|---|---|---|
| M0 | MOGOTCHIbot home, still | pager | still pet (static art + HUN/HS meters), panel readout "> MOGOTCHIBOT / HUN / L# / TAP TO WAKE" | none special | `lv_mg_face_row` `pager/lv_pager_mogotchibot.h:360`, `lv_mg_panel_render` `:569`. Still = `lv_mg_still()` = `!lv_mg_awake` (`:225`) | rev6.6 landscape OK |
| M1 | **Awake** | tap the face or the panel → `lv_mg_wake` `:621` (`lv_mg_tap` `:656-662`) | **the face comes to life:** black code rain starts only when awake (`:369-372`), breath lift on a 1.8 s cycle (`lv_mg_breath` `:227-236`), blink for 120 ms every 2.4 s (`lv_mg_blinking` `:239-243`), eyelids / sad hungry lids / fed gleam (`lv_mg_lids` `:296-`). The banner becomes the pet dialogue (FED UP / FED / N FOOD) (`lv_mg_banner_draw` `:561`, active `:217-224`) | **2x2 chip subset SCAN / STATS / HATCH / FEED**: `LV_MG_CHIPR` (`:33`), labels (`:31`). The chips are drawn in the LOGbot chip style (`:595-`). SCAN collects APs, FEED eats the bowl, HATCH revives a dead pet (`:672-688`) | as listed | Inside HOME, so the rev6.6 compositor shows the awake face and chips on EXT/INT. The pet banner is in the banner interior, so it is live. Keys go to cursor mode (`lv_adv.cpp:912`), and the left strip = Back → still (`lv_core.h:1482`) |
| M2 | STATS pane | STATS chip (`:670`) | **the face is replaced by the STATS plate** (LEVEL / STATE / HUNGER / ATE / NEXT LV / HS), `lv_mg_stats_row` `:337` (`:363`) | same 4 chips, STATS lit | as listed | same as M1 |
| views | pet views FED / HUNGRY / FEED (caught) / DEAD | hunger drain, SCAN/FEED | lids and breath change per view (`:227-243`, `:296-`) | same chips | as listed | same |

**Rule 7 verdict:** v1.2.37 **does have a live face for MOGOTCHIbot**. The awake screen turns on the code rain, breath and blink/lids (`:369`, `:227`, `:239`, `:296`), and the still home keeps it static. Its INT subset is the 4 chips. Two gaps:
- The STATS pane replaces the live face with a text plate.
- On the Adv, INT shows those chips only because the awake screen lives inside HOME. The non-HOME screens get help text.

## 9. Shared subscreens / popups

| id | name | how you reach it | shows | draw code | Adv today |
|---|---|---|---|---|---|
| S1 | CALbot | boot (`lv_core.h:316`), or CONTROLbot RECAL (`lv_core.h:1373-1376`) | 4 corner targets + centre. With a saved cal it leaves after 2 s (`lv_cal_tick` `lv_core.h:1266`) | `lv_scene_cal` `lv_core.h:1234` | skipped on backtick/Enter (`lv_adv.cpp:911`) |
| S2 | EXIT ARE YOU SURE? | CONTROLbot EXIT | modal over the face: OFF / LAUNCHER. Modal: pins and ticker are blocked (`pager/lv_pager.h:840`) | `lv_cb_confirm_row` `controlbot/lv_controlbot_panel.h:169` | inside HOME → landscape, but the box is drawn in the face |
| (sim) | radar INFO screen | sim `infoscr` | | `lv_radar.h:1525` | not reachable |

## 10. Contact sheets (`sheets/`)

All are real-renderer portrait 240x320 from the v1.2.37 host sim, with labels.
- `sheet_0_logbot.png`, `sheet_1_botpheus.png`, `sheet_2_gibsonbot.png`, `sheet_3_controlbot.png`, `sheet_4_terminalbot.png`, `sheet_5_hackbot.png`, `sheet_6_mogotchibot.png`, `sheet_S_shared.png`
- `controlbot_themes.png`: CONTROLbot home, one tile per theme slot (33)

`thumbs/` holds the individual portrait frames.
