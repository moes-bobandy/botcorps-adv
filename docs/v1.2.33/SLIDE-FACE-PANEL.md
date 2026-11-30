# Home pager slide: face + typist only (backup, no bin)

Field (Mobandy 2026-11-30): HACKbot and BOTpheus are slow/glitchy to slide to; switching pages leaves the CONTROL typist readout showing the last bot. He wants only the face and the typist plate to move; shell, pins, banner/ticker, and pips stay put during the swipe.

## Root cause

Full-screen compose + one typist buffer.

- `lv_pg_scene_row` / `lv_pg_blit` (lv_pager.h) slid the whole 240x296 body. Each 240x296 push is ~30 ms of SPI (no TE/DMA). HACKbot's neighbors are TERMINALbot and MOGOTCHIbot; BOTpheus's are LOGbot and GIBSONbot — all typist pages.
- The typist plate is one 21,584 B buffer and one key (`lv_pager_term17.h` `lv_c17_buf` / `lv_c17_row`). A two-page slide composed both pages every panel row into that buffer. `lv_c17_row` resets `t0`/`settled` when `page != lastpg`, so the typist re-rastered (or skipped with the other bot's pixels) ~71×2 times per frame. CONTROLbot and GIBSONbot-from-CONTROL were cheap (`LV_C17_CTL=0`, only one typist).
- On the board that leaves a torn 100 ms slide and a typist plate that can still show the last bot after the face has changed.

Oil-slick metal (`lv_lb_metal` in lv_pager_log19.h) is LOGbot's face only, not HACKbot/BOTpheus.

## Fix (performance + typist, 0 px on still homes)

- During a swipe, only the face window (65,88)-(174,197) and the typist plate (45,220) 152x71 slide in the swipe direction. Shell, pins, banner, and pips stay on the glass from the from-page still. Ticker is frozen for the 100 ms anim and resumes on land. Pips update on the landed still.
- Two typist slots: a second 21,584 B buffer is allocated only while the slide cache is on, so each page rasters its plate at most once per tick. Freed on `cache_end`. Malloc fail falls back to the single-buffer path.

No bin. Not on `fw/cyd-v1.2.33-2026-11-29`.

## Sim gates (sim-only timing)

Still homes, same `page N` script vs unpatched 0bbddcc/a4e616c: **0 px** on all 8 pages.

Mid-slide vs pre-swipe still, 7 swipes × 3 frames, all 8 pages in the row: **0 px** outside the face + typist plate (banner 0, pips 0).

Settled typist after each swipe matches that page's typist (0 px vs page-jump and vs unpatched ref) for GIBSONbot, BOTpheus, TERMINALbot, HACKbot, RADARbot. Not the previous page. LOGbot / MOGOTCHIbot plates carry live figures (expected px drift; not the previous typist). Landed pips 0 px vs that page.

Slide compose (host, **sim-only**, not board ms):

| swipe | unpatched avg us | fixed avg us |
|---|---:|---:|
| CONTROLbot -> GIBSONbot | 358 | 190 |
| GIBSONbot -> BOTpheus | 2171 | 310 |
| BOTpheus -> LOGbot | 1011 | 807 |
| CONTROLbot -> TERMINALbot | 435 | 269 |
| TERMINALbot -> HACKbot | 2236 | 320 |
| HACKbot -> MOGOTCHIbot | 590 | 682 |
| MOGOTCHIbot -> RADARbot | 637 | 451 |

## Board only

Whether the typist updates on the glass after a pin-strip swipe, whether HACKbot/BOTpheus slides feel smooth, and whether the shell stays put during the swipe. A sim pass is not a board pass.
