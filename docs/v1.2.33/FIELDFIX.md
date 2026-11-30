# MOGOTCHIbot field fix (draft only)

Branch `backup/cyd-mogo-fieldfix-2026-11-30` off `fw/cyd-v1.2.33-2026-11-29` (a4e616c / code 0bbddcc).
No bin, no flash, no SD upload, no merge. Sim-only, not yet tested on the CYD.

Mobandy, 2026-11-30 10:01 AM ET, on the real CYD running v1.2.33:
"Mogotchi bot just blinks fed up at the top, and there's no way to select the control items."

The 0bbddcc `lv_ui.cpp` preprocess (`/tmp/g33/lv_ui.ii`) already had `lv_mg_banner_e`, `lv_mg_step`, `lv_mg_tap`, and the awake-path pin hooks compiled in. `LV_MG_SAMPLE` was 0. `lv_band_touch_scr` sampled mid-frame only on RADAR and the Dojo, not on the awake pet page.

## Root causes

1. Banner only blinks "FED UP" — `lv_pager_mogotchibot.h` `lv_mg_load` (device path) starts FED at hun=60; `lv_mg_line` has one phrase per state, and "CAUGHT HS" is unreachable without handshake capture. Until hunger drops below 30 (~3 min) or a scan is selected, the 2100 ms pop-slide-exit (`lv_mg_de_phase`) loops the same "FED UP" with a ~320 ms blank.

2. Control items can't be selected — handlers are registered (`lv_pager.h` awake path: left pin Back, right pin steps, row `lv_mg_tap`). On the board, `lv_band_touch_scr` (`lv_core.h`) did not include `lv_mg_active()`, so a quick tap that begins and ends inside one long awake frame (rain + LCD banner + termlist) is lost: the same class of bug as the Dojo (v1.2.10) and GIBSON folders (v1.2.30). The 10 px middle row bands are also ~1.8 mm on the 2.8" glass.

## Fix (additive; SAMPLE=1 pixels unchanged)

- Device path only (`#if !LV_MG_SAMPLE`): after the first "FED UP" cycle, alternate `HUN n`; after SCAN show `ATE n` / `NO APS` for one cycle.
- Mid-frame touch sampling on the awake pet page (`lv_mg_active()` in `lv_band_touch_scr`).
- 8 px tap pad outside the typist plate (`lv_mg_row_at_pad`). Draw rects untouched. Pin strips are still claimed first.

## Gate (host sim, not a board pass)

SAMPLE=1 vs the v1.2.33 dumps and the 989b337 mock, 34 kept themes (theme 14 excluded):

- S still vs prior `mgSn` / mock `mgSr`: 0 px
- F awake (after tap+pin) vs prior `mgN`: 0 px
- S after left-pin Back vs prior `mgN` / mock `mgRS`: 0 px
- F vs mock `mgRF`: same 10 px E-mark box as v1.2.33 (t00), no new pixels

Firmware-path tour (`LV_MG_SAMPLE` 0): face wake, right-pin down = `mogosub-pin-down`, SCAN row = `mg-scan`, pad above the plate (120,216) = `mg-scan`, STATS row = `mg-stats`, left pin = `backbot-mogosub`. Banner mid-well changes between the first and second 2.1 s cycle (224 px) with the panel 0 px.

Only the board can confirm: mid-frame taps on the real glass, the `HUN n` / `ATE n` lines, and that a row or right-pin tap now sticks a `>` on SCAN/STATS/HATCH/LOG.
