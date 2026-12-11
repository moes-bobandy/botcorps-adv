# rev6.8b MOCK: CONTROLbot INT control-panel labels moved down off the button top border

Mobandy 2026-12-11 9:23 AM ET: "The font for the control panel buttons needs to not share the top line. Bring the texts down so they aren't touching the edge of the button."
Base: 0106805 (48-slot landscape mock). MOCK ONLY: no bin, no flash, no merge.

Change (src/lv_land66_rev6_8b.patch, full file src/lv_land66_rev6_8b.h): in `l66_layout_ctl` (CONTROLbot INT label layout only), a label whose top
sits 1 px below its cell's 2 px top border (portrait offset dt == 3) is placed 2 px lower. x, font, 1:1 size and colour unchanged.
Moved (8 labels): CONTRST, SLEEP, SLEEP value (OFF), BRIGHT, BRIGHT value (80%), RECAL, ROTATE, EXIT. Gap border -> cap top: 1 px before, 3 px after.
Not moved (not near a top border): CONTRST value chip OFF (inside its badge, 4 px below badge top), TOUCH / PORT / EXIT-OFF (centred in their inner buttons).
Other bots' INT panels use `l66_layout_pager` and are untouched.

Gates: see gates/gate_ext_otherpages.txt and gate68b_labels.json. Before/after 4x sheet: rev6_8b_before_after_4x.png.
