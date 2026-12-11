# rev6.9 MOCK: TERMINALbot G2 typist subscreen, landscape Adv (MOCK ONLY, no bin, no flash, no merge)

TERMINALbot has one subscreen in v1.2.37: **T1 = G2 typist** (`LV_SC_TPSG2`, `lv_tps_g2_scene` lv_term_ps.h:1563). You reach it by
tapping the face (pager/lv_pager.h:858) or the panel (:865-867). On the CYD it fills the whole 240x320 screen, has no bot face and
no controls, and you leave it with a ~1 s long-press. On the Adv, the keyboard back key does that instead.
Renderer: the real v1.2.37 sim (sim_live + lv_core.h/lv_term_ps.h) on the rev6.8 tree (fw-rev6.8 146613a = mock ca0fee9 + the
themed chrome in firmware). `lv_land66.h` is unchanged. Tour: rev6.4 settled tour to `dump p4_TERMINALbot`, `controlbot <slot>`
after `motion 0`, then `tap 120 140` (face) -> G2, `tick 900`.

## Mock A: EXT face box + INT controls change; nothing else does
- EXT 320x240 = the TERMINALbot home EXT from the rev6.8 compositor (same theme). Only the 121 px face box (x99-219, y57-177) changes.
- INT 240x135 = a G2 control panel on the CONTROLbot panel grid: the real `lv_cb_bar` / `lv_cb_btn` primitives with the theme
  re-ink (`lv_cb_g_t = LV_CB_REINK_T[slot]`). It goes through the real l66 INT path (152x71 -> 240x135 scale, `l66_layout_ctl`
  1:1 labels, the rev6.8b label rule).

### New elements I composed for G2 (none of these exist in v1.2.37)
1. Face: the locked TERMINALbot silver face (`ITW_TR_FACE`, lv_inside_faces.h, the old LV_SC_TERM face), cropped to the face plus its
   black frame (x5-62, y0-55 of the 67x79 capture), scaled x2 nearest (116x112), centred on black in the 121 box.
2. INT BAR1 `WIFI <n>`, BAR2 `BLE <n>`, BAR3 `DEAUTH <n>`: the values are G2's own scan row (`wifi 9 ble 11 deauth 0`, read
   from the real `lv_c22_script_build` model). Meter lit = clamp(count, 1, 8). No value badge.
3. INT button `VIEW / DEVS` (the active tmux tab, `2:devs*`), button `SCAN / AUTO` (G2 rescans every 2 s), wide button `EXIT / BACK`
   (= the long-press / Adv back key).
4. A WIFI value placement fix in this harness only: l66_layout_ctl would place a BAR1 value like the CONTRST badge, so here it
   uses the same label->value offset as BAR2 (BLE).

## Mock B: landscape G2 typist + text-art TERMINALbot on the right
- Base: the real `lv_tps_g2_scene` drawn on a 320x240 band (the plain frame). The readout is unchanged on the left: x<240, y<240
  is 0 px vs the CYD original at the same instant. The 80 px strip x240-319 is empty in the plain frame.
- The art: a square face with two eyes, built from the BOT logo's own figlet strokes (`_` `|`, the G2 `LOGO[]` "BOT corps" style).
  It is drawn with a verbatim copy of `lv_tps2_draw_char` (g2_wide_glyph.h, generated; the only change is that the clip is the
  band width instead of 240). Glyphs are 5x7 GLCD on the readout's 6x8 grid, kind-5 (logo) colour role HOT, fresh glyph LEAD +
  MID bloom, and the theme-following per-pixel palette.
- Grid: column 39 (x240, one empty column after the 38-column readout), rows 10-19 (y84-163). 13 columns x 10 rows. Actual art
  bbox x241-314, y84-162 (74x79). Declared gate bbox x239-318, y83-164.
- Timing: the same cadence law as a kind-5 readout line (10 ms/char + (r*7+c*11)%3 * 3 ms jitter, 32 ms pause, 120 ms after the
  last line), plus the readout's block cursor (6x8, theme ink) riding the art while it types. The art starts when the readout has
  finished typing (18.095 s after entering G2 with this tour's 20 devices) and finishes at 20.070 s: 10 lines, ~200 ms per line.

## Gates (gates/)
- rev6.8 home, all 7 VAPOR pages, compose + live: EXT565 0 px, INT 0 px vs ca0fee9 renders (gate66 binary == the fw-rev6.8 one).
- Mock A, slots 0 VAPOR / 27 PINK BLUE SPLIT / 38 NEBULA / 1 HI-VIS BLUE: EXT px outside the face box vs TERMINALbot home EXT = 0
  (14,084 px change inside the box).
- Mock B, slots 0 / 27 / 38, 13 frames each: px outside the art bbox vs the plain G2 frame = 0 in every frame.

## Known limits
- The landscape glass is 240 tall, so mock B loses the readout rows below y240 (856 non-black CYD px: the last ~4 device rows and
  the `Gibson>` prompt).
- Mock A EXT and mock B EXT are two different answers to where the typist lives in landscape (see the open questions).
