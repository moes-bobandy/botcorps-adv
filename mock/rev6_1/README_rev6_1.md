# rev6.1 MOCK ONLY (not firmware, not a bin): CONTROLbot EXT face centered at y120

Built on rev6 (ccbd9b0c). Only the scale and position of the board group change. Banner, pin columns, bottom frame and INT are unchanged; the 7 dots and their line stay removed. INT is byte-identical to rev5 (sha256 825fb2d7...).

## Size and position
Board = plate + face + 12-square chip row (rev5 EXT x71-248 y45-218, 178x174), scaled together, one uniform factor on both axes, nearest-neighbor on the real render pixels (the face is a baked still, no larger render exists).
- scale 148/135 = 1.0963 (rev6 was 1.1556)
- face 148x148 at x86-233 y46-193: centered on x=160 and y=120 (symmetric about both lines)
- board x62-256 y37-227 (195x191)
- limit is the bottom: the chip row ends at y227, 2 px clear of the bottom frame (y230). The next even face size (150, x1.111) would leave 1 px, so 148 is used to keep 2 px, the same clearance as the banner gap in rev6.
- clear of the pin columns (x0-30, x289-319) by 31 px each side and of the banner (y0-23) by 13 px.

## Gates (src/build_rev6_1_ctl.py, all 3 marquee positions)
- source group equals real portrait crops; face equals the LV_CB_FACE crop
- face dst is the nearest map of the source face, exactly 148x148, centered at (160, 120)
- board inside the free interior (x31-288, y24-229) with 2 px clear at the bottom; nothing non-black in the interior outside the board
- everything outside the free interior byte-identical to rev5, and everything outside the old (rev6) and new board boxes byte-identical to rev6
- INT byte-identical to rev5 and to rev6
- no labels in the scaled group (see rev6 README); pin labels untouched
