# MOCK ONLY — pin-scroll (2026-11-28)

Not a firmware commit, not on the SD card, not flashed.

Mobandy asked to drop the pager arrow chips and make the whole side pin UI the
LEFT / RIGHT cycle control (same action as the old chips; never back/forward).

- Base: v1.2.30 (`0389859`, `fw/cyd-v1.2.30-2026-11-28`).
- Pre-arrow pin art (proof): `9f01f0a09f7a1f7133a6606d7548f5fb1dccaca6` (CYD v1.2.1).
  The v1.2.30 stills already carried the same pin-pixel *mask* under the chips
  (0 px vs a no-pill render of 9f01f0a). This mock only stops drawing the chips.
  Theme ink recolours the pads; the shape and length match 9f01f0a.
- Source edits: `src/live/pager/lv_pager.h` (chips off, stepped hit zones,
  optional accent press flash). Host-only `redraw` in `tools/livescan/sim_live.cpp`.
- Branch: `backup/cyd-pin-scroll-mock-2026-11-28`. Never merge to fw/*.

See `TOUCH_ZONES.txt`, `GATE.txt`, and the labeled `@3x` PNGs.
