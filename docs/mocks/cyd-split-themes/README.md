# CYD split colour themes + grey themes (MOCK ONLY, 2026-11-29)

Mock only. No firmware commit on fw/cyd-v1.2.32-2026-11-29, no bin, nothing on the SD, nothing flashed.
Base: fw/cyd-v1.2.32-2026-11-29 tip 4034af8. Branch: backup/cyd-split-themes-mock-2026-11-29.
Renders: the real C++ sim (tools/livescan/sim_live.cpp, v1.2.32 fw flags), 240x320 portrait, @3x exact nearest-neighbour. The theme name is in each file name (house practice: no label on the image).

## A) Split colour themes (6 new, appended; nothing removed or changed)
The red/blue one is POLICE SIREN (theme 20, SEC_SIREN in themes_spec_v2.h): red left | 9 px WHITE seam (x 116..124) | blue right, every 15th row 45 % darker (LED gaps).
The new ones copy that split exactly (same halves, same LED-gap rows), with NO white seam: the halves meet at x 120. SIREN itself is unchanged.

| file no. | theme index | CONTROLbot slot | name | left | right |
|---|---|---|---|---|---|
| 01 | 29 | 27 | PINK BLUE SPLIT | #FF2EA6 | #2F6BFF |
| 02 | 30 | 28 | PURPLE LIME SPLIT | #9A2CFF | #8CFF1E |
| 03 | 31 | 29 | ORANGE DARK BLUE SPLIT | #FF7618 | #1E3CD2 |
| 04 | 32 | 30 | TEAL CORAL SPLIT | #00C8B4 | #FF6A50 |
| 05 | 33 | 31 | GOLD VIOLET SPLIT | #FFC420 | #8A3CFF |
| 06 | 34 | 32 | MAGENTA MINT SPLIT | #FF20D0 | #40FFA8 |

Table inks (ACC = FRAME = left, ACCD = left at 41 %, HDR = right mixed 40 % to white, so the CONTROLbot ticker stripes show both colours; SIREN's ticker is red only):
ACCD 681244 3f1268 683009 005249 68500d 680d55, HDR 82a6ff baff78 788ae4 ffa596 b88aff 8cffca.
Face-tap cycle: ... ACID GRID -> the 6 splits -> VAPOR GRID.
Seam check (seam_check.json): pure-white columns on the CONTROLbot face: POLICE SIREN 118..122, every split: none.

## B) The two grey themes (not removed; Mobandy picks)
- index 14, CONTROLbot slot 3, NV WHITE PHOSPHOR (short NVWHT): ACC #E4EEF6, ACCD #5D6165, HDR #EFF5F9. Cool blue-grey night-vision bloom: white centre -> #E4EEF6 -> #AFC2D2 -> #6C8096 -> #2A3644 edge, scanline every 4th row, white sparkle dots. -> grey_t14_nv_white_phosphor_home_board@3x.png
- index 17, CONTROLbot slot 6, IR WHITE-HOT (short WHHOT): ACC #D0D4D8, ACCD #55575A, HDR #E2E5E7. Neutral greyscale thermal: 6 grey steps #303030..#FFFFFF, hot centre, dark contour lines. -> grey_t17_ir_white_hot_home_board@3x.png

## Gate
gate_existing_themes_vs_4034af8.txt: 29 existing themes x 18 screens = 522 frames, new code vs 4034af8 code, 0 px different.
(The 4034af8 sim build itself matches the shipped v1.2.32 gate renders: 522 / 522 identical.)
No-heap CONTROLbot path (LV_SIM_CB_NOHEAP) = heap path, 0 px, on all 6 splits and both greys.
Sim only. Not tested on the CYD.

## Cost (from the data added; no bin was built)
Flash: +37,773 B const data (LV_CB_Z +36,492 for the 6 baked CONTROLbot stills, LV_CB_OFF +480, corners +486, ink tables +168, slot maps +12, names +135) plus about 0.3 KB code, so about 38 KB. v1.2.32 headroom 952,208 B -> about 914 KB left.
Heap / RAM: 0 B. The stills inflate into the existing clip buffer, the panel malloc (21,584 B) and corner buffer (722 B) are unchanged, and the new tables are const (flash).

## How it was made
tools/splitthemes/pack_split_themes.py re-inks the locked CONTROLbot v6 base with the v1.2.22 pipeline (pack_v1222_themes.py). Sanity: it reproduces stored slots 0 / 24 / 25 / 26 and their corners at 0 px before appending slots 27..32. tools/splitthemes/export.py writes the @3x files and checks each is an exact 3x of the 1x frame.
