# rev7.0f MOCK: LOGbot log subscreen, SD + HEAP marquee in the EXT top banner (banner font/colour) — MOCK ONLY, no bin, no flash

Mobandy (Dec 12 6:54 AM ET), rejecting rev7.0e: "make the values move across at the same font and color ui that the banner function.
One line text where you state the name of value and then value one after another."
Change (6:57 AM ET): the marquee keeps ONLY SD and HEAP; TOUCH and UPTIME dropped.
Based on rev7.0e (c8d7319).

- Log subscreen only: the EXT top banner interior (x1..318, y4..20) shows one line, scrolling right to left and looping:
  "SD OK 14.5G FREE   HEAP -- FREE" (live values from the same CYD strip feed, lv_ls_strip_row formulas).
  No card (SD ERR state): "SD NONE   HEAP -- FREE" (the strip's own SD text when there is no card).
- Text: the REAL banner text call from lv_scene_ticker_tint (controlbot/lv_controlbot_tint.h): b_text_neon(B, tx, 5, msg, glow, core, 2, gk),
  glow = LV_ACC[theme], core = lv_lift(glow, 6), scale 2 (5x7 -> 10x14 px), y = 5, tx = 319 - off.
  On the 318 px wide landscape banner band, b_text_neon falls back to plain b_text in the core colour (its halo pad is limited to bands <= 240 wide),
  so the normal "SCANNING WIFI..." banner is flat core-coloured text with no halo, and the marquee is the same.
  Self-test: the same call with "SCANNING WIFI..." at off 260 reproduces the normal banner 0 px, all 3 themes.
- Scroll: the firmware ticker scroll rule (lv_core.h:899-909): (lv_speed+1) px per 30 ms, lv_speed = 1 (MED) -> 2 px every 30 ms = 66.7 px/s.
  Wraps (restarts at off 0, text enters from the right) when off > 318 + w, w = strlen * 12.
- Loop: w = 372 px -> loop = 692 px = 346 steps x 30 ms = 10.38 s. No card: w = 264 px -> loop 584 px = 292 steps = 8.76 s.
- Frame, stripes and border are the rev7.0 pixels (only interior rows copied back). LOGbot home keeps the normal banner. INT unchanged.
- GIF: VAPOR ALL, one full loop, 346 frames at 30 ms (the last two blank frames are stored as one frame of 60 ms), exact palette, 0 px vs renders.

Gates (gates/): 462 frames (9 states x 3 themes x 4 offsets, VAPOR ALL whole loop, home x 3 themes x 4 offsets):
outside the banner interior 0 px vs rev7.0e and vs rev7.0; frame + stripes 0 px; INT 0 px vs rev7.0e and rev7.0; LOGbot home 0 px;
interior uses only the normal banner's colours. 7 rev6.8 home pages 0 px compose + live (slot 0), CONTROLbot p3 slots 27/38 0 px; G2 rev6.9c 0 px.
Note: SAVE writes outdir/logs/logbot_<n>.txt, so the saved file number in the log depends on the tmp dir contents; renders use a fresh tmp dir per run.
