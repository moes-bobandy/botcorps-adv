# rev6.9c MOCK: G2 text-art TERMINALbot moved up into the top-right corner — MOCK ONLY, no bin, no flash

Mobandy: "Try moving up to corner and make sure the word corps in the title doesn't get lost." Built from rev6.9b (0712e49).

- The same 73x73 head ('#' fill, 15x15 empty square eyes) and the same line-by-line timing, moved UP 71 px. x is unchanged.
  It is not scaled, because the full head fits in the empty right strip x234-319.
- Topmost art px (the typing cursor on line 1) is at y13, which is 2 px below the tab row (y4-10). The head outline is at
  y19-91, x242-314. Right margin to x319 = 5 px (same as rev6.9b), no clipping.
- Why 71 and not a multiple of 8: the art is no longer on the 8 px row grid. The glyphs are unchanged.
- The old art area shows the plain G2 frame. The readout, title, tabs and rows are unchanged (plain frames 0 px vs rev6.9b).

Bboxes: "corps" x156-184, y54-58. Tab row x12-232, y4-10. Art union over all frames x241-314, y13-91.
Gaps (Chebyshev): art to "corps" 56 px, art to tab row 2 px, art to any plain G2 pixel 8 px.
