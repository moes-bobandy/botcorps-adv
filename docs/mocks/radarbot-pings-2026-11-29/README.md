# RADARbot pings: bigger, brighter, on top of the rain (MOCK ONLY, 2026-11-29)

Mock only. No bin, nothing on the SD, nothing flashed, nothing merged. Build is ON HOLD.
Ask: Mobandy 2026-11-29 3:07 / 3:09 PM ET: "the rain looks ok but its hard to track the pings" -> pings BRIGHTER and BIGGER, drawn ON TOP of the rain; rain stays exactly as is; change nothing else.
Base: fw/cyd-v1.2.32-2026-11-29 tip ceae9db. Branch: backup/cyd-radarbot-fix-2026-11-29 (never merge / flash).
Code: src/live/pager/lv_pager_radar.h, lv_rs_radar_row, the blip loop only (see ping_patch.diff).

## What changed (RADAR mode pings only)
- Size: core radius 2.6 / 1.9 / 1.3 px (strong / mid / weak dBm) -> 3.4 / 2.8 / 2.2 px, plus a 1 px theme ring. Kept under the NEAREST bracket (h 5) so the bracket still reads.
- Brightness: the core is the theme LEAD ink lifted toward white (a fresh hit flares whiter for ~1 rad of sweep, then holds 4/16 white). As a ping ages it now dims only to 11/16 (was down to 5/16, which is why old pings vanished into the rain).
- On top of the rain: pass 0 cuts a dark 1.5 px keyline around every ping; pass 1 paints ring + core over black, not over the rain glyphs.
- The sweep echo ring on a fresh hit is a touch brighter (6..16/16, was 0..14/16).
- NOT changed: rain, sweep beam, range rings, crosshair, NEAREST bracket, text, chips, banner, FIND / LIST / TRACK, main RADARbot page, every other screen.

## Files (@3x portrait, 720x960, one screen each, exact nearest-neighbour 3x of the 240x320 sim frame)
01..04: lock-script sample data (the locked mock's sim_script, page 7), VAPOR GRID / AMBER CRT / ACID GRID / PRISM.
05: firmware path (LV_RS_SAMPLE 0) with the sim's FAKE radio, VAPOR GRID (the fake radio's fixed dBm bunch the pings).
06: BEFORE (ceae9db), same frame as 01, for comparison.

## Gates (host sim, real C++ renderer) - SIM ONLY, not a board pass
- gate_fw_35themes_vs_ceae9db.txt: fw flags, 35 themes x 18 screens = 630 frames. Only rsradar differs (14,375 px over 35 frames), 0 px outside the radar disk.
  logsub t33 shows 21 px: host-disk SD-free digit (statvfs); ceae9db vs ceae9db on the same disk differs the same way, so it is not this change.
  RADARbot main page, FIND, LIST, TRACK: 0 px on all 35 themes.
- gate_sample_lockscript_vs_ceae9db.txt: sample build, the locked mock's script: main / FIND / NEAREST / TRACK 0 px; the 4 sweep stills differ only inside the radar disk (544..681 px).
