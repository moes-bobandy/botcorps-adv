# Neon home banner mock — 2026-12-02

MOCK ONLY. No bin, no SD, no flash, no field-branch merge.
Off v1.2.34 (`b060263`, `cyd_livescan`, LovyanGFX), branch `backup/cyd-neon-banner-2026-12-02`.

Mobandy (2026-12-02 8:43 AM ET): "the content of the banner i wish popped out more without changing anything. Like a neon light banner. maybe a mock".

## What changed
Only the standard home ticker *text* on the tinted banner path (`lv_scene_ticker_tint`). The plate, hazard stripes, font (GLCD 5x7 at scale 2), message, position (`tx, 5`), and scroll step (`lv_tk_off += lv_speed + 1`) are untouched.

The letters are a neon tube: a bright almost-white core in the live theme accent (`LV_ACC[lv_theme]`, lifted toward white) plus a soft radius-2 halo in that same accent, with a faint ~480 ms brightness breathe. Split two-color themes use their accent (first color), never the second-color HDR — so PINK BLUE SPLIT is pink neon, not baby blue. The banner plate is not recolored.

Compile flag `LV_MOCK_NEON_BANNER` defaults to 1 on this branch; set it to 0 for stock text.

## Renders
Host `sim_live` (real `lv_core.h`), CONTROLbot home (pager page 3) after the 2 s saved-cal splash. Stills use `tkstill 2160 180 0` so the default line `NO THREATS - TAP SCAN` sits in the same place. Portrait 240x320, `@3x` is exact nearest-neighbor 720x960.

| file | what |
|---|---|
| `home_banner_before@3x.png` | VAPOR GRID (theme 22), stock banner text |
| `home_banner_neon@3x.png` | same page and clock, neon text (cyan accent) |
| `home_banner_neon_split@3x.png` | PINK BLUE SPLIT (theme 29), pink accent neon |
| `home_banner_neon_scroll@3x.mp4` | 120 frames, 30 fps, h264 yuv420p, 720x960, banner scrolling with neon |

`@1x` PNGs of the three stills are next to them. Scripts: `scripts/home_stills.txt`, `scripts/home_scroll.txt`.

## Gate
`gate/diff_outside_banner.py` — pixel-diff outside `LV_R_TICK` {1,1,238,23} must be 0.

- VAPOR neon vs before: **outside_banner=0**, inside_banner=2300 (text + halo only; halo bbox (57,3,238,20)).
- SPLIT neon vs stock split: **outside_banner=0**, inside_banner=2241.

Looked at the three `@3x` stills and four scroll banner frames (0, 40, 80, 119). Plate, pin strips, face, and chips match the before shot. No baby-blue plate.

## Draw cost (estimate, not a board measurement)
Stock text is two `b_text` scale-2 passes (shadow + ink). Neon keeps one core fill and adds a 238x23 memset, radius-2 max-stamps around each on-pixel, and one `lv_mix` pass over the band (~2300 mixed pixels on this still). About **6x** the stock banner-text pixel work, on the order of a few tenths of a millisecond on a CYD if the band stays in internal RAM. Scroll timing is unchanged. A banner lag audit is running in parallel; this mock does not retune it.

SIM-ONLY. Not tested on a CYD.
