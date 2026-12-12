# rev7.0e MOCK: LOGbot log subscreen, SD/TOUCH/HEAP/UPTIME readout in the EXT top banner — MOCK ONLY, no bin, no flash

Mobandy (Dec 12 6:44 AM ET): "Put the info readout in the banner while on the log subscreen only." Based on rev7.0d (8b86fd7).

- Art box back to rev7.0 (c6b5a79): 28 cols x 16 lines, no banner inside. 0 px vs rev7.0.
- Banner interior measured: x1..318, y4..20 = 318 x 17 px (top stripes y1..3, bottom stripes y21..23, outer border x0/x319, y0).
  The 36 px tall CYD strip cells do NOT fit one 17 px row.
- Rendered option: label + value at 1:1, sub line dropped. Cell rows 3..19 (17 px: label rows 3..9, gap, value rows 13..19) of each of the 4 real cells,
  4 x 43 = 172 px wide, centred at x74..245, y4..20. No scaling, no blending. Glyph and divider pixels are the CYD pixels unchanged; the strip fill
  rgb(24,24,24) is replaced by the banner interior colour so the readout sits on the banner.
- The label row touches the top stripe and the value row touches the bottom stripe (0 px gap), because 17 px fills the interior exactly.
- Only on the log subscreen; the LOGbot home frame keeps the normal banner (0 px vs rev7.0).
- INT unchanged (= rev7.0).

Gates (`gates/gate_rev70e.json`): outside the banner interior 0 px vs rev7.0 EXT; art box 0 px vs rev7.0; INT 0 px vs rev7.0; home frame 0 px;
readout glyph/divider pixels == CYD cell pixels (0 mismatches, 27 frames); 7 rev6.8 home pages 0 px compose + live (slot 0), CONTROLbot p3 slots 27/38 0 px; G2 rev6.9c 0 px.
Sheet: `sheets/before_after_4x_VAPOR_all_rev7.0d_vs_rev7.0e_EXT.png`.
