# rev5 MOCK ONLY (not firmware, not a bin): CONTROLbot INT fills 240x135, font unstretched

EXT 320x240 is byte-identical to rev4 (dccc32e8), which was byte-identical to rev3. Coil still off.

INT 240x135: the real CYD CONTROLbot panel's boxes, buttons, borders and bars are nearest-neighbor stretched from 152x71 to exactly 240x135, edge to edge (x 240/152 = 1.578947, y 135/71 = 1.901408). Every text label stays at its original 1:1 glyph pixels.

## Text-free panel
Re-rendered by the real host sim (`tools/livescan/sim_live.cpp`, which includes `src/live/lv_core.h`). Quoted includes resolve next to the including file, so src+tools were copied to `/tmp/bca/r5/tree` and only that copy of `src/live/controlbot/lv_controlbot_panel.h` was patched: at the start of `lv_cb_text`, `if (getenv("LV_CB_NOTEXT")) return;`. Diff: `src/lv_controlbot_panel_notext.diff`. The BOTcyd worktree was not modified.

- Baseline sim dump vs `native_portrait/05_pager3_CONTROLbot.png`: 0 pixel diffs.
- Text-free dump vs baseline: 820 pixel diffs, all inside the panel (portrait bbox x49-193 y224-280). Boxes, borders, meters and button fills remain; labels are gone.

Panel crops (portrait x45-196 y220-290): `src/panel_orig_152x71.png`, `src/panel_notext_152x71.png`.

## Labels
The stretched text-free panel is the background. Each of the 12 original labels is pasted as glyph pixels only (mask = original panel != text-free panel), so the stretched background inside a label box is not replaced by unscaled background.

Anchor: compare the label's source offsets to its cell's edges. If the two opposite offsets differ by at most 1 px, center on that axis; otherwise anchor to the nearer edge and keep that source pixel offset (not scaled).

The CONTRAST value "OFF" is anchored to its own purple value badge (source badge x48-66 y3-11, 1 px inset on all four sides, so center/center). Anchoring it to the whole CONTRAST bar put the top row of the OFF glyphs on the black gap above the badge, where the black glyph disappeared. Centered in the badge, the whole word is visible.

Asserted in `src/build_rev5_ctl.py`:
- each pasted label's glyph pixels equal the source crop glyph pixels (12/12)
- all 820 source glyph pixels are covered
- no pasted glyph pixel is the same color as the stretched background under it (none invisible)
- INT differs from the stretched text-free panel only at those 820 glyph pixels

No label touches a border. Closest: the top-row labels (CONTRST, RECAL, ROTATE) and the SLEEP / BRIGHT labels sit 1 px below their top border (source gap 2 px). SLEEP's OFF and BRIGHT's 80% sit 1 px from the right border (source gap 2 px).

## Stretch artifacts
Nearest-neighbor makes 1 px lines uneven:
- vertical rules: left outer border 2 px -> 3 px; the 1 px divider between the left bars and RECAL becomes 2 px, the 2 px gap beside it becomes 3 px; one inner button divider stays 1 px.
- horizontal rules: top border 2 px -> 4 px; bar separators that were 1 px line / 1 px gap / 1 px line become 2/2/2, and the lower separator becomes 1/2/2.
- meter segments about 5 px tall become about 10 px; some 1 px gaps stay 1 px.

## EXT
`ext_1x/CONTROLbot_rev5_marqueeN_EXT320x240.png` is a byte copy of the matching rev4 file. sha256 asserted.
