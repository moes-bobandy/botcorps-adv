# rev7.0c MOCK: LOGbot subscreen, status strip as a banner inside the EXT log art box — MOCK ONLY, no bin, no flash

Order (Mobandy, Dec 12 6:07 AM ET): "Move the status bar to a banner within the external readout." Based on rev7.0b (b9ea01b).

- INT: the strip is removed and the INT is the rev7.0 (c6b5a79) INT again (rev7.0c is built from the rev7.0 renderer, which never had the INT strip).
  Gate: INT 0 px vs rev7.0 INT, 9 states x 3 themes.
- EXT A: the SD / TOUCH / HEAP / UPTIME strip is a full-width banner at the top inside the art box: x99..219, y57..81 (121 x 25).
  Source pixels: the real CYD strip renderer `lv_ls_strip_row` output (172 x 36 at CYD x34..205, y34..69), scaled uniformly by 121/172 (area average,
  then back to RGB565). The log window is below it, y82..177: 28 cols x 12 lines (rev7.0/7.0b: 28 x 16).
- Scaling choice: plain nearest-neighbour of the same pixels makes the 5x7 text unreadable, and narrowing the strip cells to fit at 1:1 clips the text
  (see `alternatives/`). Area averaging keeps it readable but softens the glyphs. This is a layout choice for Mobandy.

Gates: EXT outside the art box 0 px vs rev7.0 (9 states x 3 themes); INT 0 px vs rev7.0; home frames 0 px vs rev7.0; 7 rev6.8 home pages 0 px compose + live
(slot 0), CONTROLbot page 3 slots 27/38 0 px; G2 rev6.9c 0 px.
Sheet: `sheets/before_after_4x_VAPOR_all_rev7.0b_vs_rev7.0c.png` (EXT and INT, before = rev7.0b, after = rev7.0c), every frame labelled.
