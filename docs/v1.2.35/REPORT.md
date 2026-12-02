# BOTcorps CYD v1.2.35 (branch backup/cyd-v1.2.35-neon-speed-2026-12-02, code commit 187e5a8, base v1.2.34 = b060263)

SIM-ONLY. NOT tested on a CYD. NOT uploaded to SD, NOT flashed, NOT merged. Mobandy 2026-12-02 8:55 AM ET: "Keep the neon banner and build the speed fix".

## Changes (src only; 3 files + version strings)
1. lv_core.h lv_ticker_tick(): time-based banner advance (lv_now, carried remainder, 200 ms clamp). Ported from the 7d35d0a prototype. A 30 ms frame still steps exactly lv_speed+1 px.
2. lv_draw.h b_text_neon() + controlbot/lv_controlbot_tint.h: neon text, `git apply` of the src diff of backup/cyd-neon-banner-2026-12-02 @ 1f08730 (verbatim, no edits).
   Only the tinted ticker (pager home + its subscreens incl. SONARbot sub) gets neon, as in the approved mock. Dojo and GIBSON radar use the stock lv_scene_ticker and keep the stock text (speed fix applies to them).
3. Version v1.2.35 (LV_VERSION, BOOT log, G2 terminal lines). Nothing else.

## Gates (host sim, firmware's own lv_core.h, flags = sim_build_flags_fw.txt, fake radio)
- Banner bbox = LV_R_TICK (1,1)-(238,23). Comparator gate/cmpbb.py.
- Four named scenes (home p0..p7, SONARbot sub, GIBSON radar, Dojo, several tick offsets): 17 frames, 19,256 px changed, ALL inside the banner bbox, 0 px outside. Dojo and GIBSON radar: 0 px total (no neon there). four_scenes_new_vs_b060263.txt
- 35-theme x 18-screen gate (gate35.txt, 630 frames) vs b060263: 613,993 px changed, all in the banner bbox, 0 outside. dl, dlplay, g2, gib, gibdeck, logsub, mo: 0 px total. gate35_new_vs_b060263.txt (also vs b060263 with only the version string bumped: identical result).
- New vs the neon mock build (1f08730) on the same scripts: 0 px in the banner on all four scenes and all 35 themes (same neon pixels); only 515 px in the logsub SD/heap digit box (host statvfs noise, same class as v1.2.34). gate35_new_vs_neon_mock_1f08730.txt
- Speed: the time-based advance gives 66.6 px/s on every scrolling-banner screen in the sim (docs/v1.2.35/gate/speed_before_v1.2.34_sim.md is the before table); prototype identical code, 7d35d0a on backup/cyd-banner-speed-diag-2026-12-02.

## Build (env cyd_livescan, same as v1.2.34)
See FLASH.md for files, sha256, esptool command.
- App bin 1,832,576 B vs v1.2.34 1,832,032 B (+544). Slot ref 2,741,824 B: headroom 909,248 B, FITS.
- Flash (pio): 1,832,079 B = 58.2 % of 3,145,728 (v1.2.34 1,831,535 B, 58.2 %): +544 B.
- RAM (pio): 121,916 B = 37.2 % of 327,680 (v1.2.34 114,244 B, 34.9 %): +7,672 B. That is b_text_neon's static 240x32 alpha pad (7,680 B, taken verbatim from the mock) minus 8 B of other .data/.bss.
- IRAM (iram0 vectors+text): 126,811 B of 131,072 B (96.7 %), 0 B change vs v1.2.34.
- Static DRAM (dram0 data+bss): 121,916 B of 124,580 B segment (97.9 %), was 114,244 B (91.7 %): 2,664 B static headroom left. Free heap on the board drops by about 7.7 KB (the typist swipe needs a 21,584 B block, two while sliding). NOT measured on a CYD: check the [fps] heap= largest= serial line.
- Pixel-identical shrink if heap is tight (not applied; the brief said same code as the mock): size the pad to 240x24 = 5,760 B (bands are lv_band_rows=24), saves 1,920 B.

## Pad shrink rebuild (code commit d37a1bc, Mobandy 2026-12-02 9:04 AM ET "Shrink the neon pad first, then rebuild v1.2.35")

SIM-ONLY. NOT tested on a CYD. NOT uploaded to SD, NOT flashed, NOT merged.

src/live/lv_draw.h only: `static uint8_t A[240 * 32]` (and the B.h > 32 fallback) became `A[240 * 24]` / B.h > 24. Banner bands are lv_band_rows=24. Neon look and the time-based speed fix are unchanged.

### Gates
- Four named scenes vs b060263: 17 frames, 19,256 px changed, ALL inside the banner bbox, 0 px outside. Dojo and GIBSON radar: 0 px total. four_scenes_pad_vs_b060263.txt
- Four named scenes vs 187e5a8 (the pre-shrink v1.2.35 render): 17 frames, 0 px total (neon is pixel-identical). four_scenes_pad_vs_187e5a8.txt
- 35-theme x 18-screen (630 frames) vs b060263: 613,993 px in the banner bbox (same count as 187e5a8). 348 px outside the banner, ALL in the known logsub SD/heap digit box (50,47)-(66,53); 0 px outside that box. Host statvfs noise, same class as v1.2.34. gate35_pad_vs_b060263.txt
- 35-theme vs 187e5a8: 0 px in the banner on every screen. Only the same 348 logsub digit-box px (statvfs). gate35_pad_vs_187e5a8.txt

### Build (env cyd_livescan, id "v1019z d37a1bc")
See FLASH.md for files, sha256, esptool command. App bin still 1,832,576 B; slot headroom still 909,248 B; FITS.

| | v1.2.34 b060263 | v1.2.35 187e5a8 (7,680 B pad) | v1.2.35 d37a1bc (5,760 B pad) |
|---|---|---|---|
| Flash (pio) | 1,831,535 B (58.2%) | 1,832,079 B (58.2%), +544 | 1,832,079 B (58.2%), 0 vs 187e5a8 |
| RAM (pio) | 114,244 B (34.9%) | 121,916 B (37.2%), +7,672 | 119,996 B (36.6%), −1,920 vs 187e5a8, +5,752 vs v1.2.34 |
| IRAM (vectors+text) | 126,811 B of 131,072 (96.7%) | 126,811 B (96.7%), 0 | 126,811 B (96.7%), 0 |
| Static DRAM data+bss | 114,244 B of 124,580 (91.7%) | 121,916 B (97.9%), 2,664 B left | 119,996 B (96.3%), 4,584 B left |

The typist swipe still needs a 21,584 B heap block (two while sliding). Free heap on the board should be about 1,920 B higher than the 187e5a8 build. NOT measured on a CYD.
