# rev6.9b MOCK: solid text-art TERMINALbot with empty square eyes (G2 typist, mock B) — MOCK ONLY, no bin, no flash

Mobandy: "Make it more solid with eyes empty and make the squares more symmetrical with the home bots eyes. These are rectangles."

Changed only the text-art face on the right of the landscape G2 typist (mock B of rev6.9, 49b1f1e):
- Head body filled with '#' (the densest glyph in the 5x7 font, 20 of 35 px). The square outline `_ |` stays as in rev6.9.
  Same 13x10 cells, same position, same size.
- Eyes: empty pixel squares cut out of the fill. Only pixels already typed are cleared, so no eye shows before its line is typed.
- Eye size from the home bots: LV_PG_EYE (pager/lv_pager_fx.h:14) = 22x22 eyes in the 110 px art. Left margin, gap, right
  margin and top margin are all 22, i.e. 1/5 of the face. Head outer ink x242-314, y90-162 = 73x73. 73/5 = 14.6, so eyes are
  15x15. Top margin 15 (= eye). Side margins 14 and gap 15 (14+15+15+15+14 = 73), mirror-symmetric about x = 278.
  Left eye x256-270, right eye x286-300, both y105-119.
- Unchanged: the line-by-line cadence (same 13-char lines, ~200 ms per line, starts at 18.095 s when the readout is done), the
  G2 readout, the cut-off rows, mock A, the home pages.

Gates (gates/):
- vs rev6.9 frames, slots 0 / 27 / 38, 13 frames each: 0 px outside the art bbox x239-318, y83-164.
- vs the plain G2 frame: 0 px outside the bbox. The plain final frame is 0 px vs rev6.9.
- rev6.8 home, all 7 VAPOR pages, compose + live: 0 px.
- eyes_measure.txt: both eyes 15x15 (W == H) in all 3 themes, mirror-symmetric about x278.
