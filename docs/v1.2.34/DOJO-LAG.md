# Dojo lag analysis and draw-path fix (2026-11-30)

SIM-ONLY. Not yet tested on your CYD. No bin was built, uploaded, or flashed. No merge to `fw/`.

Branch: `backup/cyd-dojo-lag-2026-11-30` off `fw/cyd-v1.2.34-2026-11-30` @ b060263.
Look: pixel-identical to v1.2.34 (colors included). A wireframe / lighter-fill look was **not** taken — Mobandy did not approve a look change.

## Dojo tower vs scan tower (lead comparison)

Mobandy: the Dojo tower and the GIBSON scan tower are "pretty much the same thing" and "the only difference is the color scheme."

Architecturally they **share one engine**. The Dojo frame (`itw_mo_frame`, `lv_morpheus_v13.h`) calls `lv_render(..., itw_mo_scene)`, and `itw_mo_scene` sets `lv_rd_skin = 1` and calls `lv_scene_radar` — the same function the GIBSON scan-tower screen uses (`lv_radar.h`). Layout (`lv_rd_layout` / `lv_rd_place`), the camera, the ground grid, the rain, and the first tower pass are that shared path.

What is **not** "just a recolor":

1. **A second, heavier paint pass.** After the shared translucent face/edge pass (`b_blend` with Gibson `fa = 3`, one color from `lv_rd_col` per tower), the Dojo skin calls `mo11_tower_fx` (`botpheus/mo_mix.inc`, locked `MO_BODY = 5` in `lv_build_3locks.h`). That fills the front face **opaque** with a per-column lit→mid→shadow gradient (`mo_mixc` / `mo_mixc_hex`, `MO_EMB_COL[i]`), then draws the cap, side faces, LED well, scrolling `mo3_files` list, rims, plate, and vector emblem. Colors come from a const per-device table, not a theme LUT rebuilt every frame. The gradient *is* recomputed each frame (towers drift), but the expensive part is the solid fill + extras, not a palette rebuild.
2. **Always 10 enamel pillars** plus forced rain (`lv_rain = 1`). GIBSON draws live nodes as thinner translucent needles (`lv_rd_skin_tw = 1.0` vs Dojo `MO11_TW = 1.35`).
3. **Dojo room chrome** the scan tower does not have: `mo11_horizon` (white wall + brown posts; `LV_MO_BG = 1` so the old tatami mats are off), `mo11_overlay` (search, folders, terminal), and `mo_strip` (draw the pad, then HSL-invert every pixel in y 247–319).
4. **On open:** `mo12_wash` blends the whole field toward parchment each band; faded pillars can still take both the shared blend pass and the enamel pass (`mo11_body_rows` only skips the shared front face when the enamel is fully opaque).
5. **Dirty rows are already on** (`lv_blit_dirty_hw` on the field y 24–319). Idle still pushes ~111 KB / ~232 of 296 field rows (rain + drift change almost every row). SPI at 40 MHz is ~23 ms/frame (estimate: 16 bit/px + 8 µs/window). CPU is the rest. A faster frame rate alone is not the fix; motion and touch still hitch while a frame is ~50–100 ms.

Host-sim device-timeline (`tools/livescan/dev_model.h`, `SIM_DEV_K=120.7`, 40 MHz SPI; **estimate, not measured on the board**): v1.2.34 Dojo idle ~52 ms vs GIBSON idle ~33 ms on this host. Full 240×320×2 push at 40 MHz is ~30.7 ms of SPI; the Dojo already dirty-skips some rows, so SPI is not the whole story.

## What we changed (draw path only; no other screen)

Dojo-only files: `src/live/lv_morpheus_v13.h`, `src/live/botpheus/mo_mix.inc`. `lv_radar.h` and the pager were not touched. GIBSON rec (10 idle frames) SHA-identical.

- Skip `mo11_tower_fx` when the pillar (cap, sides, front, 16 px pad for `mo3_shadow`) misses the current band. Same pixels: every write already clipped.
- Skip `mo3_files` when the list is wholly outside the band.
- Skip off-band posts / shoji panels in `mo11_horizon`.
- `mo_strip` invert: same `mo_inv` per pixel, one-entry memo (the pad is long runs of one colour).
- `mo11_tatami` run-length + band clip (0 px, same xc/k law). **Dead on this build** because `LV_MO_BG = 1` returns before the mats; kept for the locked-tatami compile.

A first tight 3 px early-out shifted open/drop pixels; the 16 px pad restored 0 px vs v1.2.34.

## Gate (host sim)

Full-file SHA256 identical (0 differing bytes, not only a prefix):

- `dj_gate.txt`: 9 clips, 345 frames (idle, open, drop, fold, fold2, close, close2, open2, theme 5).
- All-themes: 35 idle clips + default-theme open (185 frames).
- GIBSON idle rec: 15 frames, untouched.

Renders viewed (RGB888 stills, same pixels as v1.2.34): `docs/v1.2.34/dojo-lag-renders/dojo_{idle,open,drop,fold,close,th5_idle}.png`. Locked enamel pillars, white floor, folders, pad, theme-5 header tint all look like the locked Dojo.

## Timing (host sim estimate, not board)

Device model: host thread-CPU × 120.7 + 40 MHz SPI, DMA overlap. Three interleaved before/after runs of `dj_dev.txt` on this host. Ranges are min–max of the three run averages. A mock is not a bin; a sim pass is not a board pass.

| clip | v1.2.34 avg ms | after avg ms | delta | v1.2.34 >100 ms (mean of 3) | after >100 ms |
|---|---:|---:|---:|---:|---:|
| idle  | 52.3 (50.2–55.2) | 45.8 (44.5–48.1) | **−6.5** | 0 | 0 |
| open  | 72.4 (67.5–75.8) | 59.6 (57.2–61.8) | **−12.8** | 15 | 7 |
| drop  | 111.1 (102.3–119.8) | 98.0 (93.4–104.3) | **−13.1** | 33 | 14 |
| fold  | 106.5 (102.7–112.5) | 99.6 (96.4–102.6) | **−7.0** | 22 | 14 |
| close | 104.8 (101.7–110.4) | 97.2 (94.9–99.4) | **−7.6** | 33 | 12 |

Idle is still about 46 ms (over a 30 ms tick). Open/drop/fold/close are still often near or over 100 ms. This is smoother in the model, not a complete fix for hitching. SPI barely moved (~23 KB idle still ~111 KB/frame) because rain and drift still dirty almost every row.

## Option not taken (needs his OK): outline / lighter fill

If Dojo towers used the scan-tower *fill method* (one color, translucent `b_blend` fa=3, edges only — or a true wireframe) but kept Dojo colors, we would drop the opaque enamel pass, the per-pixel gradient, the LED well, and likely the interior file list (the look would change). Rough estimate only, not measured: a large part of the ~18 ms idle CPU gap vs GIBSON lives in that enamel pass; maybe ~8–15 ms off idle and more on the close-up, still leaving room, rain, and ~23 ms of SPI. **Not built.** Colors stay locked until he asks for that look.

## What is still expensive (ranked, file:line)

Estimates, not board ms.

1. **Opaque enamel body + sides + emblem + files** — `mo11_tower_fx` in `src/live/botpheus/mo_mix.inc:209` (fill ~300–340). Ten solid pillars every idle frame; a huge close-up on open. CPU, not SPI.
2. **Near-full field SPI push** — `itw_mo_frame` `lv_render(lv_blit_dirty_hw, {0,24,239,319}, ...)` in `lv_morpheus_v13.h:922`. ~111 KB / ~23 ms at 40 MHz even with dirty rows.
3. **`mo12_wash` on open** — `lv_morpheus_v13.h:482`, called from `mo11_ink:497` once per band. ~50 k blends/frame over y 35–246.
4. **`mo_strip` pad + invert** — `lv_morpheus_v13.h:785` (invert memo now at 822). y 247–319 every frame; CPU now cheaper, pixels unchanged.
5. **Radio / emblem** — first-open 0.6 s freeze is already gone (flash table). Scan start on Dojo enter (`itw_mo_enter:878`) and `mo_emb_request_free` (radio core, wait ≤ 2 s) can still hitch **on the board only**; the sim has no radio. `lv_job_tick` only polls; it does not block the UI loop for the scan duration.

## Next (not done, needs his word)

A larger idle cut without a look change needs a room/tower cache or a way to skip rows that we can prove will hash equal *before* redrawing them. A wireframe / translucent-Dojo-color fill needs his OK. Nothing goes to the SD or the board until he says so.
