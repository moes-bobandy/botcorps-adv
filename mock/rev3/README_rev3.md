# rev3 MOCK ONLY (not firmware, not a bin): BOTcyd CONTROLbot (boot page) laid out natively at 320x240 on Adv EXT
Supersedes rev2 (rotated frames; rejected). Native layout, no rotation, no scaling.
Layout: banner marquee along the TOP; pin strips back on the VERTICAL left/right edges; chip face 135x135 upright, unscaled, dead center (x93-227 y53-187, center 160,120); INT 240x135 = empty "menu toggle controls (TBD)" placeholder.

## Sourcing (BOTcyd v1.2.37, commit 5049370, real renderer: src/live/lv_core.h via tools/livescan/sim_live.cpp, worktree /workspace/cyd-v1237-wt)
- Banner interior (x1-318, y1-23): the REAL lv_scene_ticker_tint (the CONTROLbot banner scene, neon text, stripes, theme 22 colours) rendered at 318 px wide instead of 238 (src/tick_band.cpp includes sim_live.cpp unchanged; only the band width differs). Message "SCANNING WIFI..." = the real ticker text in the same sim state as native_portrait/05. Three scroll offsets (lv_tk_off 120 / 260 / 400) = marquee positions 1-3.
- Banner edge: gold border row y0 and edge columns x0/x319 = copies of portrait row 0 / col 0 / col 239.
- Pin strips: left = portrait x0-30, right = portrait x209-239, pads 0-13 of 20 per side (portrait rows 25-220), then the real mounting-hole ring/bottom border (portrait rows 308-319).
- Plate + face block: portrait x31-208, y70-219 (real plate bevel, tick marks, LV_CB_FACE face), unmodified, centered. Face == portrait LV_CB_FACE crop pixel for pixel (asserted in the build).
- Page pips (7 dots) = portrait x84-156 y25-30; bottom chip row (12 squares + pip line) = portrait x31-208 y293-311.

## Honest list: fills, seams, and what was NOT placed
- FILLS (not real art): black base between elements; 8 filler rows under pad 13 on each strip (copies of the pad-free strip row, portrait row 26); 1px plate bottom edge (copy of the plate's own top-edge row, because the control panel that overlapped the plate bottom is not placed); bottom frame between the strips = copy of pad-free portrait columns rows 310-319.
- PADS: only 14 of the 20 pads per strip fit the 240px height at the real 14px pitch. Hidden: left D2 D15 SD1 SD0 CLK GND; right SD2 SD3 CMD 3V3 GND 5V (so the 5V/3V3 power pads are not on screen). Nothing was squeezed or scaled.
- NOT PLACED: the coil waveform box (portrait 32,30-207,69) and the control panel (BRIGHT/SLEEP/CONTRST/RECAL/ROTATE/EXIT, portrait 45,220 152x71). Neither fits around a centered 135x135 face in 320x240 without scaling, and the panel's toggles are what INT is reserved for. Open question for Mobandy.
- The 1px baked remnant row under the banner (portrait row 24) is dropped; the chip row box has no top border line (it was the panel's bottom edge).
- Data on screen is the sim's example state, not live telemetry. Sim pass is provisional, not a board pass.
Rebuild: g++ ... src/tick_band.cpp (flags in ../tour/sim_flags.txt) with src/tour_ctl.txt, then python3 src/build_rev3_ctl.py
