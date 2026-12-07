# BOTcyd on Adv, landscape: MOCK ONLY (not firmware, not a bin)
EXT 320x240 (main) = each real BOTcyd 240x320 portrait frame, rotated 90 deg CLOCKWISE as one unit (np.rot90 k=-1; (x,y)->(319-y,x)). No scale, crop or reflow. Lossless: rotating back reproduces the original frame byte for byte (asserted in src/build_mock.py).
INT 240x135 = empty placeholder labeled "INT 240x135 — menu toggle controls (TBD)". No controls invented.
Source: BOTcyd v1.2.37, repo moes-bobandy/botcorps-adv, commit 5049370 (branch backup/cyd-v1.2.37-2026-12-02), host sim tools/livescan/sim_live.cpp (the real src/live/lv_core.h), flags in tour/sim_flags.txt, scripts in tour/.
All 17 screens are portrait in BOTcyd; none is already landscape. Data on screen is the sim's fake radio (EX.DATA / SAMPLE), not live telemetry.
Counter-clockwise alternative: change np.rot90 k=-1 to k=1 in src/build_mock.py (banner would land on the LEFT, pins swap top/bottom).
Layout: native_portrait/*.png (real renderer output), ext_1x/*_EXT320x240.png, frames/*.png (EXT+INT, 2x nearest), contact_sheet.png (1x), report.json (per-frame bbox + pin position).
Rebuild: python3 src/build_mock.py
