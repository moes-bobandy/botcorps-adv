# rev7.2 MOCK: GIBSON scan tower (LV_SC_RADAR) + control deck as one subscreen - MOCK ONLY, no bin, no flash, not locked

Mobandy (Dec 13 2026, 5:29 AM ET) picked option A: the scan tower (`LV_SC_RADAR`) with its control deck. Built from rev7.1b (a7854c4).
Folder name `rev7_2_scan_tower` is the mock author's choice (no name was given).

## What it is
Real v1.2.37 firmware drawers run in the real host sim (sim_live + lv_core.h / lv_radar.h / lv_radar_pad.h). The sim tour: GIBSONbot home page, centre tap -> radar screen.
- EXT 320x240 = rev6.6 chrome (pins, banner, 148 px face window, art box x99-219 y57-177) taken from the GIBSONbot home frame of the same theme. Art box = the radar's 110x110 window nearest-scaled to 121 (x1.1, the firmware table `L66_AX121`, same as the home pages).
- INT 240x135 = the control deck (`lv_rd_pad_draw`, portrait rect x1-238 y247-319, 238x73) re-rendered text-free by the real drawer, nearest-stretched to 240x135; every deck label (BACK, LOCK, SPEED + pips, strip line / HOLD TO LOCK / LOCK n/20 / hints) pasted back at 1:1; BACK / LOCK / SPEED groups centred in their buttons (within a half pixel). The rocker has no text.
- Banner = the firmware `lv_scene_ticker` at 1:1 in the 318 px banner (stock red / yellow ticker; radar tint is 0). Frozen at one scroll offset (`lv_tk_off = 314`). A selected tower shows its held name via the firmware hook `lv_rd_sel_banner`.
- Example data: towers, RSSI, counts come from the sim's example scan (CoffeeShop Guest etc.), not live.

## States (tour in src/run72.py; slots 0 VAPOR, 27, 38 via `controlbot <slot>`)
1. IDLE: scan done, nothing picked.
2. PICKED: rocker right once -> CoffeeShop Guest in the deck strip with HOLD TO LOCK, and as the banner label.
3. LOCKED: A pressed -> HUNT / IGNORE / WATCH folders. 4. HUNTING: HUNT tapped -> STOP HUNT card with the live meter.

## Scaled / changed - plainly
- The art window is scaled x1.1 (110 -> 121), as on the home pages. In states 3 and 4 the window shows folder text too, and that text is scaled with it (not pasted 1:1): the folders carry more text bands than the home-page label rule (8) allows.
- States 3 and 4 use the window panned to the HUNT folder (portrait source (91,42)), not the home-page window (65,88): at (65,88) the folders are cropped to fragments. Both are in the ALT row. Even panned, a 110 px window shows HUNT + the top of IGNORE; WATCH is not visible in the primary frames (ALT A2 / A4 show IGNORE + WATCH).
- The deck is stretched 238x73 -> 240x135 (x1.01 horizontally, x1.85 vertically), nearest, text-free; labels are not stretched.
- Banner hunt meter: v1.2.37 has none. `lv_hunt_bar_on()` returns false (lv_radar.h:1256, "the hunt meter is gone from the top banner, it lives in the HUNT folder"), so the banner keeps scrolling (frame 04 shows "HUNT: WIFI: CoffeeShop ..."). ALT A5 forces the compiled-but-unused `lv_hunt_bar()` into the banner for comparison; that is NOT firmware behaviour, and its 11-bar meter is compiled out (`LV_RD_HM_TOPBAR 0`).

## Mock-only code
- src/radmock.cpp: harness (links the firmware headers, no firmware change).
- src/rev7_2_lv_draw_rt_hooks.patch: lv_draw.h hooks `lv_rt_off` / `lv_rt_rec` in `b_text` / `b_text35`, compiled only under `LV_LAND66`, inert unless set (the regression gates below prove it).
- The harness applies the firmware's own re-ink `lv_theme_ink` to its capture, as `lv_blit_dirty` does, so the capture equals the glass.

## Gates (all 0 px) - gates/
- gate_rad72.json: 12 frames + 5 ALT: deck re-render by `lv_scene_radar` vs the sim glass 0 px; banner = the firmware's portrait ticker re-render vs glass 0 px; EXT outside art box + banner vs the GIBSONbot home frame (same theme) 0 px; label centring <= 1 half pixel; the 4 states differ pairwise.
- home_compose / home_live (s00 7 pages; s27, s38 CONTROLbot) vs the locked rev6.8b renders: 0 px. ab_home.log: 7 home pages x 3 themes, compose + live, vs the locked rev7.0h compositor: 42/42 identical.
- g2.log: TERMINALbot G2 rev6.9c, 13 frames x 3 themes, 0 px.
- logbot_rev70h_regress.json: LOGbot rev7.0h, 1080 files byte-identical to the locked render.
- mogo_rev71b_regress.json: MOGOTCHIbot rev7.1b, 27 frames (54 files, EXT + INT) byte-identical to the locked render (run with L66_MG_PHASE=600).

Sheet: sheets/ScanTower_rev7.2_4x_VAPOR_slots27_38.png (3 themes x 4 states + ALT row). Frames: frames/ (1x PNG, EXT + INT).
