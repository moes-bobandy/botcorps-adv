# CYD banner speed diagnosis (2026-12-02 ~8:45 AM ET). DIAGNOSE ONLY. SIM-ONLY numbers, NOT tested on a CYD. No commit to fw, no bin, no SD, no flash.
Mobandy: "The banner gets slow on some subscreens. Lag" / "check all screens because it changes speed with each screen".
Base: v1.2.34 code b060263 (cyd_livescan flags in docs/v1.2.34/gate/sim_build_flags_fw.txt); lag tip 1db487f (Dojo draw path) also measured.

## Root cause
src/live/lv_core.h:879  `if (!lv_hunt_bar_on()) lv_tk_off += lv_speed + 1;` inside lv_ticker_tick() (875-881): the banner text advances a fixed
(lv_speed+1) = 2 px (MED, lv_speed=1 default, only changed in CT screen which is unreachable) PER CALL, not per elapsed ms.
lv_ticker_tick() is called once per UI frame (lv_pager.h:775/784 home + every pager subscreen, lv_core.h:1443 GIBSON radar, lv_inside_towers.h:91 itw_top -> Dojo lv_morpheus_v13.h:926).
Frame period on the board = max(30 ms, draw time): lv_ui.cpp:930-931 (`if (now-next>=30) next=now; next+=30`), lv_tick at :934.
So banner px/s = 2 * fps = 2000/period_ms. 30 ms frame -> 66.7 px/s; 136 ms frame -> 14.7 px/s. The stripe phase (lv_core.h:821 `lv_now/40`) and the MOGOTCHIbot awake LCD banner
(lv_pager_mogotchibot.h:359-374 lv_mg_de_phase, lv_now-based) are already time-based; only the text scroll is frame-bound.
HACKbot game (DL) and G2 terminal never call lv_ticker_tick (no scrolling banner there). GIBSON selected-tower banner is static (lv_rd_sel_banner). CT/TR inside screens are not reachable (go refuses, v1.2.28).

## Method
tools/livescan/sim_live.cpp (real lv_core.h, fake radio) devrec device-timeline model, SIM_DEV_K=120.7 (host CPU x 120.7 + SPI/DMA model), 120 frames per scene, first 15 skipped,
patched COPY only (devrec line also prints lv_tk_off). banner px/s = sum(delta tk_off) / sum(frame period). 3 runs, median. Host box was loaded (load avg ~1.9), noise a few ms.
Files: scen/*.txt, run.sh, analyze.py, agg.py, out/final_table.md, out/tab_*.md, banner_time_based.proto.diff, scen_gate.txt.

## Prototype (sim only, NOT in any tree): time-based advance, see banner_time_based.proto.diff
All scrolling-banner screens -> 66.6 px/s (see out/tab_f_r*.md). Pixel gate: 300-tick warmup + 60 rec frames each on home p0, p3, p1, GIBSON radar, Dojo at the 30 ms sim step: byte-identical vs b060263.
| screen | v1.2.34 frame ms (med of 3) | banner px/s | lag-tip 1db487f frame ms | px/s |
|---|---|---|---|---|
| HOME p0 LOGbot | 107 (period 108) | 18.6 | 113 (period 113) | 17.7 |
| HOME p1 BOTpheus | 55.3 (period 55.9) | 35.8 | 56.7 (period 57.3) | 34.9 |
| HOME p2 GIBSONbot | 55.8 (period 56.3) | 35.5 | 54.9 (period 55.5) | 36.0 |
| HOME p3 CONTROLbot | 2.9 (period 30.0) | 66.7 | 2.9 (period 30.0) | 66.7 |
| HOME p4 TERMINALbot | 61.8 (period 62.4) | 32.0 | 59.0 (period 59.6) | 33.5 |
| HOME p5 HACKbot | 52.0 (period 52.6) | 38.0 | 51.2 (period 51.8) | 38.6 |
| HOME p6 MOGOTCHIbot still | 61.8 (period 62.3) | 32.1 | 63.7 (period 64.4) | 31.1 |
| HOME p7 SONARbot | 63.4 (period 64.0) | 31.2 | 57.6 (period 58.2) | 34.4 |
| LOGbot sub | 52.3 (period 52.7) | 37.9 | 49.1 (period 49.5) | 40.4 |
| SONARbot sub | 136 (period 136) | 14.7 | 133 (period 133) | 15.0 |
| MOGOTCHIbot awake (LCD banner) | 79.4 (period 79.8) | 25.1 | 79.4 (period 79.9) | 25.0 |
| G2 terminal | 9.0 (period 30.0) | n/a | 9.9 (period 30.0) | n/a |
| HACKbot intro | 25.5 (period 30.0) | n/a | 25.9 (period 30.7) | n/a |
| HACKbot play | 26.1 (period 30.0) | n/a | 26.3 (period 30.0) | n/a |
| HACKbot tower open | 40.3 (period 40.8) | n/a | 41.4 (period 41.8) | n/a |
| GIBSON radar | 33.9 (period 34.4) | 58.1 | 35.6 (period 36.0) | 55.4 |
| GIBSON radar sel | 35.3 (period 35.8) | 55.7 | 35.4 (period 35.9) | 55.6 |
| Dojo idle | 48.8 (period 49.3) | 40.6 | 52.1 (period 52.6) | 37.9 |
| Dojo pillar open | 91.8 (period 93.3) | 21.3 | 86.6 (period 88.2) | 22.5 |
