# rev7.1b MOCK: MOGOTCHIbot awake screen with the firmware PET LCD BANNER - MOCK ONLY, no bin, no flash (LOCKED)

Mobandy (Dec 12 2026, 6:44 PM ET) answered the rev7.1 questions. Based on rev7.1 (25d3623).
1. Banner while the pet is awake = the firmware pet LCD banner, re-laid out for the 318 px EXT banner interior (x1-318, y4-20). Stripes y1-3 and y21-23 unchanged.
2. HUNGRY feed-time lead-in: skipped, left as is (the landscape banner does not add FEED ME / FEEDING TIME; the pet banner shows the pet's own line, e.g. NEED SCAN).
3. Rain: stays scaled with the face, as in rev7.1.
4. Lock it.

## What changed vs rev7.1 (only the awake-screen banner interior)
- The firmware's own `lv_mg_banner_e` (lv_pager_mogotchibot.h) is called at 1:1 with rect (1, 4)-(318, 20) instead of the portrait strip (1, 1)-(238, 23). Font (`b_text35` HUN / DIS, `LV_GLCD` 5x7 x2 message), colours, LCD well and grain, hearts, DIS bar, `lv_mg_line()` content and the 2.1 s pop-slide-exit loop are the firmware's. No scaling, no blending.
- Positions follow the firmware's own anchors: HUN + hearts at x0+3, DIS + bar at x1-46 (right-anchored), message centred on the whole banner (x0 + (W - tw) / 2), clip x0+30 .. x1-50.
- One position had to change because the interior is 17 rows, not 23: the message clip margin is 1 row (y0+1 .. y1-1) instead of 2 (y0+2 .. y1-2); with 2 the 14 px text would lose its last row. The text then sits on rows 5-18, the same rows as in the portrait banner, so it touches the top border row (y4) and has 1 px above the bottom border (y20).
- The stock banner is drawn first (stripes), then the pet banner covers x1-318, y4-20.
- Capture point: the pet banner loops every 2.1 s (hidden / dim / hold / slide-out). The mock freezes the capture at 600 ms into the loop (hold, text fully visible) by setting the firmware's loop start `lv_mg_t0` for the banner draw only (`L66_MG_PHASE=600`). Nothing else uses it.
- Mock-only code: src/rev7_1b_vs_7_1_*.patch (vs rev7.1) and src/rev7_1b_vs_locked7_0h_*.patch (vs the locked rev7.0h tree).

## Gates (all 0 px) - gates/
- gate_diff71b.log: 27 awake frames (9 states x slots 0 / 27 / 38) vs rev7.1: EXT outside the banner interior 0 px, INT 0 px; interior changed (5406 px each).
- gate_awake.log: outside the face window and banner = home page 6 of the same theme 0 px; banner stripes y1-3 / y21-23 = stock home banner of the same tour 0 px.
- gate_fidelity71b.log: the landscape pet banner vs the firmware's own portrait pet banner at the same sim tick (hold phase), 12 cases (awake, scanning, hungry, dead x 3 themes): HUN + hearts, DIS bar, message bitmap, 0 px each.
- home_compose_s00 / home_live_s00 / home_*_s27_38_p3: 7 home pages compose + live and CONTROLbot slots 27 / 38 vs the locked rev6.8b renders, 0 px.
- ab_home.log: all 7 home pages x slots 0 / 27 / 38, compose + live, this compositor vs the locked rev7.0h compositor, 42 / 42 identical.
- g2.log: TERMINALbot G2 rev6.9c, 13 frames x 3 themes, 0 px.
- logbot_rev70h_regress.log: LOGbot rev7.0h, 1080 frame files byte-identical to the locked render.

Sheets: sheets/MOGOTCHIbot_awake_4x_VAPOR_rev7.1b.png (9 states), sheets/MOGOTCHIbot_banner_rev7.1_vs_rev7.1b_4x_VAPOR.png (AWAKE, SCANNING, HUNGRY, DEAD).
Values (APs, hunger, level) are sim example data.
