# rev6.7 MOCK: landscape EXT chrome follows the CONTROLbot theme (MOCK ONLY: no bin, no flash, no merge; fw-rev6.6 untouched)

Base: rev6.6 (e51e3bf). rev6.6 baked the VAPOR GRID chrome into `lv_land66.h` (L66_TPL). rev6.7 re-inks that template per selected
CONTROLbot theme with the REAL v1.2.37 path, nothing hand-picked:

* pin columns, bottom frame, banner edge columns/row 0 and the chip row = the portrait CONTROLbot frame rendered under theme T (the pixels the portrait firmware already recolours by `lv_cb_reink`),
* face leads (20) and their 1px darker shade = `lv_cb_g_t = LV_CB_REINK_T[slot]; lv_cb_reink(4, 0, 120, py, 120, py)` (role 4), shade = round(0.62 x ink) (`leadink_per_slot.txt`),
* plate (107,117,132), bezel (90,97,107), face-window rim, black border, black base are theme independent in the portrait renderer, so they stay as in rev6.6 (verified: identical in all 32 themes).
* banner, face and INT already followed the theme through the real renderer; unchanged.
Theme applied exactly as the firmware: `controlbot k` = `lv_set_theme_any(LV_CB_FW[k])`.

## Gates
* VAPOR GRID: all 7 home pages EXT + INT, 0 px diff vs rev6.6 frames (raw RGB888, after patching the 160 non-565 lead-shade px). `vapor_gate_7pages.log` (run twice: no theme cmd, and `controlbot 0`).
* Every theme (32 live): chrome geometry identical to VAPOR (non-black mask 0 px mismatch), only colours change. `geom_gate_32themes.json`.
* Frames: chrome region of every rendered CONTROLbot/GIBSONbot frame == the theme template, 0 px.

## Files
`ext_1x`, `int_1x` (CONTROLbot x 32 live themes, GIBSONbot x 6), `sheets/` (labeled contact sheets), `src/` (build_tpl.py, chrome_map.py, gate67.py, runners, patched lv_land66.h / gate66.cpp + patches, leadink.cpp), `report_rev6_7.json`.

## Notes / limits
* Slot 3 NV WHITE PHOSPHOR (theme 14) is out of the cycle: not rendered.
* Split themes (27..32) and VAPOR: all 20 leads take the ink sampled at x=120 (the rev6.2 sample column), so on a split theme every lead takes the RIGHT-half colour. Sampling per lead x would move VAPOR lead pixels (a grid line sits at y=215) and break the 0px gate.
* 160 lead-shade px are not RGB565-representable: the mock PNGs keep the exact 0.62x RGB888, firmware would show the nearest 565 level.
* This is a mock: the harness feeds the template at runtime (`G66_TPL`). A firmware implementation would build the same template from the live portrait frame/reink at theme change (not done, no fw change).
