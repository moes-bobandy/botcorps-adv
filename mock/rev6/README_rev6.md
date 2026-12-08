# rev6 MOCK ONLY (not firmware, not a bin): CONTROLbot EXT board + face scaled together

Built on rev5 (5c4354c4). Changed on EXT only: (1) the 7 page dots and the line under them, above the board, are removed; (2) the chip board and bot face are scaled together to fill the free interior. Banner, pin columns (position, pitch, labels), bottom frame and the INT 240x135 panel are byte-identical to rev5.

## Why nearest-neighbor, not a re-render
The big face and plate are locked baked stills in the real renderer (`lv_controlbot_data.h`, fixed 240x320, LV_CB_FACE 135x135). The sim cannot draw them larger, so the real render pixels are scaled nearest-neighbor.

## What is scaled (group, rev5 EXT x71-248 y45-218, 178x174)
Plate with bevel and tick marks, the 135x135 face, and the 12-square chip row under it, scaled as one block so their relationship does not change. The group has no text (checked: the text-free sim dump differs from baseline only inside the control panel, 0 px in the plate/face/chip-row source rows). Pin labels are in the pin columns, which are not scaled and are byte-identical to rev5.

## Size
Uniform factor 156/135 = 1.1556 on both axes (no aspect change). Face 135 -> 156 px, exactly square. Block boundaries are anchored on the face so the face is square and symmetric about the screen centre line.
- face dst x82-237 y35-190 (156x156)
- block dst x57-261 y26-226 (205x201) from 178x174
- free interior: x31-288 (between the pin columns), y24-229 (below banner, above bottom frame at y230)
- the limit is height: 2 px under the banner (y24-25), 3 px above the bottom frame (y227-229). Width has about 26 px spare each side to the pin columns, but a uniform scale cannot use it.

## Removed
7 page dots (y26-30) plus the line under them (y31), x123-195, 185 non-black px, replaced by black. It is the only row of 7 dots on EXT. The chip row's small dots below the board are part of the board and are kept.

## Gates (src/build_rev6_ctl.py, asserted for all 3 marquee positions)
- source group equals real portrait crops pixel for pixel; face equals LV_CB_FACE crop
- before: interior non-black pixels are only the old pips/line and the old group
- face dst = nearest map of the source face, 156x156, symmetric about x=159.5
- block inside the free interior; nothing non-black in the interior outside the block
- everything outside the free interior (banner y0-23, pin columns x0-30 and x289-319, bottom y230-239) byte-identical to rev5
- INT byte-identical to rev5 (sha256 825fb2d7...)
