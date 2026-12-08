# rev6.4 MOCK ONLY (not firmware, not a bin): CONTROLbot EXT face leads back next to the face, lengthened outward

Built on rev6.3 (3c5e975c). Plate stays 16 px band, x69-250 y29-210 (182x182). Face, bezel, side pins, banner, chip row (overlap as in rev6.3) and INT unchanged.

## Lead change
1. The 20 face leads are back at their rev6.2 (9f2bd9c4) positions, size and UI ink, right next to the face. The rev6.3 lead spots (out at the plate edge) are filled with plate colour (107,117,132).
2. Tweak (castellated-style terminals of the ESP32/GPS bot chip): each lead is lengthened 3 px outward, same UI ink, and gets a 1 px darker shade of its own UI ink (62% of each channel) along one long edge: the right edge for top/bottom leads, the bottom edge for left/right leads. No new grey.

## Lead geometry (inclusive)
rev6.2 core, 5 px long x 2 px wide, pitch 25, 5 per side:
- top x109-110, 134-135, 159-160, 184-185, 209-210, y40-44 (inner end y44 touches bezel y45)
- bottom same x, y195-199 (inner end y195 touches bezel y194)
- left x80-84, y69-70, 94-95, 119-120, 144-145, 169-170 (inner end x84 touches bezel x85)
- right x235-239, same y (inner end x235 touches bezel x234)
After +3 px outward: total length 8 px. top y37-44, bottom y195-202, left x77-84, right x235-242. Outer end is 8 px from the plate edge (plate x69-250 y29-210). The shade is 1 px: right column of each top/bottom lead over its full 8 px length; bottom row of each left/right lead over its full 8 px length.
Shade RGB (ink -> shade): top (156,138,239)->(97,86,148); bottom (165,134,239)->(102,83,148); left/right pairs (189,121,231)->(117,75,143), (222,101,222)->(138,63,138), (255,40,206)->(158,25,128), (239,85,222)->(148,53,138), (206,109,231)->(128,68,143).

## Gates (src/build_rev6_4_ctl.py, all 3 marquee positions)
- the 20 rev6.2 lead cores match rev6.2 pixel for pixel
- rev6.3 lead spots are plate colour
- every pixel that differs from rev6.3 lies inside the lead boxes (rev6.2 + rev6.3 leads, padded for the extension and shade)
- everything outside the plate region x69-250 y29-210 is byte-identical to rev6.3
- extension same ink, shade present, inner end touches bezel, outer end >= 1 px from plate edge: all 20
