# rev7.0b MOCK: LOGbot subscreen, INT with the health strip above the chips — MOCK ONLY, no bin, no flash

Mobandy's picks on rev7.0 (c6b5a79): lock Mock A (locked chrome, log in the art box); drop Mock B (its files stay in the rev7.0 commit, not in these sheets);
put the SD / TOUCH / HEAP / UPTIME health strip on INT (240x135), above the chips.

Only the INT layout changed. EXT A is byte-identical to rev7.0 (0 px, 9 states + home x 3 themes).

## INT layout (240x135)
- Health strip: the real v1.2.37 `lv_ls_strip_row` (5x7 glyphs, 1:1, theme ink), CYD size 172x36 (x34..205 on the CYD), centred on INT at x34..205, y5..40.
  Pixel-identical to the CYD strip of the same frame (0 px).
- Chips: the real `lv_lsb_btn` draws them in the panel at new rows (filter chips panel rows 24..41, action chips 45..65), then the unchanged l66 INT scaling.
  x positions, widths, labels, lit / flash states unchanged. INT: filter chips y46..79 (34 px; rev7.0: y11..58, 48 px), action chips y86..124 (39 px; rev7.0: y67..124, 58 px).
- Labels: 1:1, centred in the scaled chip by the rev7.0 rule (l66_layout_ctl placement incl. the rev6.8b `dt == 3 -> +2`; dt is 5 / 7 here, so no shift).
- Gaps (vertical): frame inner edge y4 | 1 px | strip y5..40 | 5 px | filters | 6 px | actions | 6 px | frame y131.

## Gates (`gates/`)
- EXT A vs rev7.0: 0 px (`extA_vs_rev70.json`).
- 7 rev6.8 home pages 0 px compose + live (slot 0); CONTROLbot page 3 slots 27, 38: 0 px (`home_*.log`).
- G2 rev6.9c: 0 px, 3 themes x 13 frames (`gate_g2_regress.json`).
- INT gaps (`gaps_int.json`): min gap chip label ink to chip border inner edge = 11 px (top; any side >= 11), all 7 chips, 9 states x 3 themes.
  Strip text to strip edge: top 3, bottom 6, left >= 7, right 1 px (the CYD strip's own spacing, identical to the CYD). Strip to frame / chips: see README gaps above.

## Sheets
`sheets/int_before_after_4x_<theme>_g{1,2,3}.png`: rev7.0 INT vs rev7.0b INT at 4x, 3 states per sheet.
`sheets/extA_int_9states_<theme>.png`: EXT A (1x) over INT (2x) for the 9 states.
`frames/`: one PNG per screen, unlabelled. Every sheet frame has a label strip: bot / subscreen / state / rev / screen / theme.
