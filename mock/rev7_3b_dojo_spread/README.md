# rev7.3b - Dojo full-screen subscreen, smaller pillar spread (MOCK ONLY, not a bin)

Only change vs rev7.3 (feb9193): mock-only compile switch LV_RD_LAND_SPREAD 1.3333333 -> 1.154 (pillar positions spread about x=120, sizes unchanged).
No source change; the harness radmock6.cpp and the ifdef patches are the rev7.3 ones.

Spread choice: sweep of the pillar geometry (renderer debug print of tower boxes) over all 48 frames. At 1.154 the leftmost pillar that is fully on screen at spread 1.0
(portrait positions) keeps >= 1 px margin to the left edge; at 1.1542 pillar 5 in the open states reaches x=0. Next larger values touch/cut.
Pillars that the firmware camera itself moves past the left edge (pillar 1 in push-in / closing / AIR TAG, already cut at spread 1.0) stay partly off-screen; that is firmware behaviour, not the spread.
