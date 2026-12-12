# rev7.0d MOCK: LOGbot subscreen, two-line status banner at 1:1 inside the EXT log art box — MOCK ONLY, no bin, no flash

Mobandy picked (Dec 12 6:38 AM ET) "Two-line banner at 1:1, sharp". Based on rev7.0c (bbedb6e). Only the EXT banner inside the art box changed.

- Banner: the real CYD strip cells from `lv_ls_strip_row`, copied 1:1 (no scaling). 2 rows x 2 cells: row 1 SD + TOUCH, row 2 HEAP + UPTIME.
  Each cell is 43 x 36 px (CYD x34+43j.., y34..69), with its label, value and sub line. Pair width 86 px, centred in the 121 px box: cells x116..201.
  Banner area x99..219, y57..128 (72 px tall); the area beside the cells is the strip fill rgb(24,24,24).
  Cell width 43 px < ~60 px, so nothing is clipped.
- Log window directly below: y129..177 (49 px): 28 cols x 5 lines (rev7.0c: 28 x 12).
- INT unchanged from rev7.0c (= rev7.0).

Gates (`gates/gate_rev70d.json`): EXT outside the art box 0 px vs rev7.0c (9 states + home x 3 themes); INT 0 px vs rev7.0; the 4 cells 0 px vs the CYD strip
cell crops (108 cell checks); 7 rev6.8 home pages 0 px compose + live (slot 0), CONTROLbot page 3 slots 27/38 0 px; G2 rev6.9c 0 px.
Sheet: `sheets/before_after_4x_VAPOR_all_rev7.0c_vs_rev7.0d_EXT.png`, both frames labelled.
