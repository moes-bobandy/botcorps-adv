# LOCKED: ui_split_themes (6 two-colour split Color UI themes)

- **Locked:** 2026-11-29 3:00 PM ET. Mobandy kept all 6 split themes (and picked IR WHITE-HOT over NV WHITE PHOSPHOR as the one grey theme).
- **Source:** `e57af08098e1de08f8441f22c76e1197c3684c64` on `backup/cyd-split-themes-mock-2026-11-29` (botcorps-adv worktree `/workspace/cyd-mock-splitthemes`), off v1.2.32 `4034af8`. Renders from `/workspace/out/cyd-split-themes-mock/`. Code change in `mock_patch.diff`.
- At lock time this is a mock (sim renders), not a board pass.

## What is locked
- Structure: POLICE SIREN's split (themes_spec_v2.h SEC_SIREN) — left colour for x < 120, right colour for x >= 120, every 15th row (y % 15 == 14) 45 % darker (LED gaps). NO white seam / divider (SIREN keeps its own 9 px white seam; it is not part of this lock).
- The 6 themes, in this order, appended after ACID GRID in the CONTROLbot face-tap cycle:

| # | name | left | right | ACC = FRAME | ACCD | HDR |
|---|---|---|---|---|---|---|
| 01 | PINK BLUE SPLIT | #FF2EA6 | #2F6BFF | #FF2EA6 | #681244 | #82A6FF |
| 02 | PURPLE LIME SPLIT | #9A2CFF | #8CFF1E | #9A2CFF | #3F1268 | #BAFF78 |
| 03 | ORANGE DARK BLUE SPLIT | #FF7618 | #1E3CD2 | #FF7618 | #683009 | #788AE4 |
| 04 | TEAL CORAL SPLIT | #00C8B4 | #FF6A50 | #00C8B4 | #005249 | #FFA596 |
| 05 | GOLD VIOLET SPLIT | #FFC420 | #8A3CFF | #FFC420 | #68500D | #B88AFF |
| 06 | MAGENTA MINT SPLIT | #FF20D0 | #40FFA8 | #FF20D0 | #680D55 | #8CFFCA |

- CONTROLbot still per theme: the locked v6 base re-inked by the v1.2.22 pipeline (tools/splitthemes/pack_split_themes.py), ticker stripes ACC / HDR.
- Stills: `stills/NN_<name>_{controlbot,home_board}@{1x,3x}.png` (CONTROLbot page and home board = pager page 0; @3x is a pixel-exact 3x nearest-neighbour of @1x). Theme name is in the file name, not on the image.
- seam_check.json: no white column on any split face (SIREN: x 118..122).

## Rules
- Never change this lock; only add.
- Do not treat a simulator pass as a board pass. No SD upload, flash, or merge without Mobandy's word for that exact step.
