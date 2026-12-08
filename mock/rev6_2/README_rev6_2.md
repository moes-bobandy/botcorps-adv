# rev6.2 MOCK ONLY (not firmware, not a bin): CONTROLbot EXT even plate + clean face leads

Built on rev6.1 (2b467071: x1.0963, face 148 px centered at (160,120)). Two changes, EXT only. Banner, side pin columns, bottom frame, chip row, gap rows, face region, the removed 7 dots and INT (sha256 825fb2d7...) are byte-identical to rev6.1.

## 1. Even plate
Plate = x77-242 y37-202 (166x166). Bezel line (90,97,107) 1 px at x85-234 y45-194 around the face. Band from bezel to plate edge = **8 px on all four sides** (top 8, bottom 8, left 8, right 8), one colour: the original plate colour (107,117,132).
Removed from the rev6.1 plate area (all gone): the lighter grey staircase band (148,146,140), the grey bevel highlight and old grey ticks (181,190,198), and the 1 px gutter columns (portrait x31 / x208, purple-magenta gradient with a light notch (173,154,173)): 50 distinct colours in all. Nearest-neighbor had introduced no new colour: every rev6.1 plate colour exists in the 1:1 original render. The staircase (148,146,140) is original art, removed because it makes the band uneven.
The plate is narrower than rev6.1's board and the chip row (unchanged, x62-256) is now wider than the plate: the plate cannot grow because the chip row cannot move (byte-identical) and the face stays centered.

## 2. Face leads
The firmware has no pin art better than the plate ticks (checked lv_core.h and the pager headers: no chip-pin drawing; the plate and ticks are baked in the locked CONTROLbot stills and do not change with theme). So the original tick shape is kept, cleaned: flat 5x2 (left/right) and 2x5 (top/bottom) leads, scale 1:1, 5 per side, 20 total, same count as the source, even pitch 25 px (23 x 1.0963), symmetric about the face center, touching the bezel line on the outside, 3 px of plate margin beyond. The source ticks have no shading, so none is added.
Colour = CONTROLbot colour-UI ink: `lv_cb_reink(role 4)` for the selected theme. Chain: `lv_theme` = 22 -> `lv_cb_slot()` = 0 (VAPOR GRID) -> `lv_cb_g_t` = `LV_CB_REINK_T[0]` = 23 -> `ext_theme_at(12, x, y)` through `sec_legible`. VAPOR is a multi-colour theme, so the ink depends on position: sampled at x=120, y = the source tick centre (portrait). `src/probe_pin_color.cpp` (host, includes real lv_core.h via sim_live) printed the values in `src/pins_color.txt`:
top x5 (156,138,239); bottom x5 (165,134,239); left and right pairs (189,121,231) (222,101,222) (255,40,206) (239,85,222) (206,109,231).
Role 4 (value + lit ink) was chosen over role 3 (label + frame, lighter); role 3 values are in the probe if wanted.

## Gates (src/build_rev6_2_ctl.py, all 3 marquee positions)
- face region byte-identical to rev6.1; INT byte-identical
- band 8/8/8/8; plate colours outside the leads are only plate, bezel and face colours, all present in the original render; (148,146,140) and (181,190,198) absent
- 20 leads, each one flat colour, identical size, pitch 25 on each side
- everything outside the rebuilt region x62-256 y37-202 byte-identical to rev6.1, incl. banner, pin columns, bottom frame, chip row, gap rows 203-206
- nothing non-black between the pin columns and the board or above the bottom frame
