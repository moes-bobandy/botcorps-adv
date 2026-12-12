# rev7.1 MOCK: MOGOTCHIbot awake screen (the subscreen) on the locked rev6.6 landscape chrome - MOCK ONLY, no bin, no flash

Mobandy picked MOGOTCHIbot as the next subscreen: "Mock its subscreen the same way you mocked LOGbot." Based on rev7.0h (e54bcd4).
Folder name / rev number are the bot's choice (the brief gave none).

## What the firmware has (v1.2.37, 5049370, read-only)
One subscreen: the MOGOTCHIbot **awake screen** (page 6 `LV_PG_MOGOTCHI`, tap the pet or its readout = `lv_mg_wake()`; left pin = back = `lv_mg_sleep()`).
- Face window: the pet (`lv_mg_face_row`: locked chip art + `lv_mg_face_map`, black code rain `lv_pg_rain_row`, blink / sad / gleam lids `lv_mg_lids`, HUN + HS meters) or the STATS pane (`lv_mg_stats_row`, pane 1).
- Control buttons (drawn by `lv_mg_panel_render` -> `lv_lsb_btn`, rects `LV_MG_CHIPR`, tap `lv_mg_tap`): SCAN, STATS, FEED, HATCH (2 x 2).
  Note: the firmware comments still say "SCAN / STATS / LOG / HATCH"; the v1.2.37 code has FEED instead of LOG (`LV_MG_CLAB`).
- States (real firmware, `LV_MG_SAMPLE 0`): FED, HUNGRY (hunger < 30), DEAD (hunger 0, HATCH re-hatches). `CAUGHT HS` (LV_MG_FEED view) is not reachable (no handshake capture), not mocked.
- Nothing was drawn fresh. Every pixel of the pet, rain, meters, STATS pane and control buttons comes from those firmware functions through the real host sim (`sim_live.cpp`, gate66 compose).

## What the mock does
- Real sim tour -> `l66_port_blit` + `l66_update` -> `l66_ext_row` / `l66_int_row` (rev6.6 chrome: pins both sides, banner on top, 148 px face window, art box x99-219 y57-177; INT 240x135).
- Face art is scaled into the art box exactly as the locked home page 6 does; text (HUN / HS on the pet, the whole STATS pane) is pasted back 1:1.
- INT: the 4 control buttons are the firmware buttons scaled to the INT panel, labels 1:1, each centred in its button.
- Banner: the normal home banner (stock `lv_scene_ticker`), NOT the awake pet LCD banner. The LOGbot marquee is not used here.
- Sim data (APs, hunger, level) is example data, not live.

## Mock-only source changes (src/*.patch, tree = tools/adv_land66 + src/live of the rev7.0h mock tree)
1. `lv_pager_mogotchibot.h`: STATS text goes through `lv_mg_gl_row`, which is `lv_lb_gl_row` except it is skipped in the compositor's text-free pass (`lv_notext`, same pattern as `lv_mg_text35` / `lv_mg_gchar`), so the compositor can paste the text 1:1.
2. `lv_land66.h` `l66_layout_pager`: MOGOTCHIbot awake = one label per control button, centred in the stretched button (the default row-band rule merged two buttons into one label).
3. `lv_land66.h` `l66_update`: the banner is drawn with `lv_mg_awake` off, so the stock home ticker is used.
All three are behind `LV_LAND66` / `LV_MOCK_MOGOTCHIBOT` and only act while the MOGOTCHIbot awake screen is up.

## States (9, x 3 themes: VAPOR slot 0, 27, 38) - frames/
01 AWAKE (FED) | 02 STATS | 03 SCANNING | 04 SCAN done (9 APs, FEED lit) | 05 FEED pressed | 06 HUNGRY | 07 DEAD (HATCH lit) | 08 DEAD + STATS | 09 re-HATCHED
Sheet: sheets/MOGOTCHIbot_awake_4x_VAPOR_rev7.1.png (also /workspace).

## Gates (all 0 px) - gates/
- 7 home pages, compose + live, slot 0 vs the locked rev6.8b renders; CONTROLbot p3 slots 27 / 38 (home_*.log).
- All 7 home pages x slots 0 / 27 / 38, compose + live, rev7.1 compositor vs the locked rev7.0h compositor, raw RGB (ab_home.log): 42 / 42.
- TERMINALbot G2 rev6.9c, 13 frames x 3 themes (g2.log).
- LOGbot rev7.0h: 1080 frame files re-rendered from this tree, byte-identical to the locked render (logbot_rev70h_regress.log).
- Awake frames: EXT outside the face window and banner = home page 6 of the same theme, 0 px; banner = stock home banner with the pet asleep (same tour, same sim time), 0 px; no LOGbot marquee text (gate_awake.log).
