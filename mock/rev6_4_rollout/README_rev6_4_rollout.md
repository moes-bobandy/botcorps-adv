# rev6.4 rollout to all BOTcyd v1.2.37 home pages (MOCK ONLY, not firmware, no bin, no flash, no merge)

Base: rev6.4 `2b1a325fa4fc2c016653e3ac8e9c379bccc9a77a` (CONTROLbot). Source: moes-bobandy/botcorps-adv @ 5049370, real `src/live/lv_core.h` via `tools/livescan/sim_live.cpp` (read-only worktree untouched; a copied tree in /tmp was patched only for the text-free renders, see `src/notext_sim_patch.diff`).

Home pages (7, `LV_PG_N=7` with the mock flags in `../tour/sim_flags.txt`): 0 LOGbot, 1 BOTpheus, 2 GIBSONbot, 3 CONTROLbot, 4 TERMINALbot, 5 HACKbot, 6 MOGOTCHIbot.

## EXT 320x240
rev6.4 marquee2 pixels, with only two real windows replaced per bot:
- banner interior x1-318 y1-23: that page's real `lv_scene_ticker_tint` render at 318 px (`assets/banner`, `src/tick_band_rollout.cpp` run on the tour prefix of that page; ticker text `SCANNING WIFI...`, offset 260 = marquee 2).
- face window x86-233 y46-193 (148px, centered 160,120): nearest scale `round(i*148/135)` (1.0963x) of that page's real LV_CB_FACE crop (portrait x53-187 y78-212).
Side pin columns, 16 px plate, bezel, 20 rev6.4 face terminals (CONTROLbot UI ink, `lv_cb_reink` role 4, theme 22 slot 0), chip row, no 7 dots/line: the rev6.4 pixels. Proven identical on every page (gate: outside face and panel and y0-29, all 7 real renders equal CONTROLbot's).
MOGOTCHIbot's face HUD labels `HUN` / `HS` are kept at 1:1: text-free face (real sim, `LV_CB_NOTEXT`, `lv_mg_text35` skipped), nearest scaled, labels pasted back at 1:1, asserted pixel for pixel.

## INT 240x135
Each bot's own terminal printout panel (portrait x45-196 y220-290, 152x71). Settled state (tour `tick 400`, typist finished).
Text-free panel: the real sim re-run with `LV_CB_NOTEXT=1` (patch makes `lv_c17_char`, `lv_mg_gchar`, `lv_mg_text35` return; glyphs and their bloom vanish, the real plate frame, field, tab rule/underline remain). Stretched PIL NEAREST to 240x135 (x1.578947, y1.901408). Each text line / tab label (pixels = full-vs-text-free diff) pasted back at 1:1: left edge and vertical centre at the scaled source anchor (LOGbot tab labels SCAN / SYS / EX.DATA: horizontal centre). Gate: each label equals its source pixels, nothing else differs from the stretch.
CONTROLbot keeps its rev6.4 control panel (file copy). No other bot shows it.

## Files
- `ext_1x/<bot>_rev6_4_rollout_marquee2_EXT320x240.png`, `int_1x/<bot>_rev6_4_rollout_INT240x135.png`
- `frames/<bot>_rev6_4_rollout_marquee2_labeled.png` (EXT 2x + INT 2x), `frames/contact_sheet_rev6_4_rollout.png`
- `report_rev6_4_rollout.json` (all gates and label geometry), `src/build_rollout.py`, `src/tour_settled.txt`, `src/banner_tours/`, `assets/` (real sim dumps full / text-free, banner renders)
