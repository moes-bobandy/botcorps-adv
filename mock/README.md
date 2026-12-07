# BOTcyd on Adv, landscape: MOCK ONLY (not firmware, not a bin)

EXT 320x240 (main), frames 01-16 = each real BOTcyd 240x320 portrait frame, rotated 90 deg CLOCKWISE as one unit (np.rot90 k=-1; (x,y)->(319-y,x)). No scale, crop or reflow of the frame. Then, on pages that have the 135x135 chip face (LV_CB_FACE), that face region alone is rotated 90 deg COUNTER-CLOCKWISE in place so the face sits upright and matches the portrait source pixel for pixel. Everything else stays as the CW-rotated frame.

INT 240x135 = empty placeholder labeled "INT 240x135 — menu toggle controls (TBD)". No controls invented.

Frame 17 CALbot (pager-style, corner hold targets) is a composed page, not a straight rotation of the old CALbot board:
- Chrome, plate, coil, pin rows, banner stripes and chip row: from HACKbot (frame 07) after the same CW + face-upright treatment.
- Center face: HACKbot's green LV_CB_FACE (lime eyes + matrix rain), upright, 135x135, pixel-identical to the HACKbot portrait face.
- Four hold targets: the real CALbot CAL 1-4 chip packages from the v1.2.37 CALbot portrait (tight crop, dark board keyed out, unscaled 39x54 so the labels stay readable). One in each corner of the content area, 2px clear of the pins/banner/chip row. CALbot has no separate crosshair; these chips are the hold targets.
- The HACKbot terminal readout was covered with the real plate color (107,117,132) sampled from HACKbot pixels around the face bezel. The HACKbot "SCANNING WIFI" ticker was replaced with a 10px tile of that same banner's own stripes; the gold edge at y239 was kept.

Source: BOTcyd v1.2.37, repo moes-bobandy/botcorps-adv, commit 5049370 (branch backup/cyd-v1.2.37-2026-12-02), host sim tools/livescan/sim_live.cpp (the real src/live/lv_core.h), flags in tour/sim_flags.txt, scripts in tour/.
Data on screen is the sim's fake radio (EX.DATA / SAMPLE), not live telemetry.
Rebuild: python3 src/build_mock.py
