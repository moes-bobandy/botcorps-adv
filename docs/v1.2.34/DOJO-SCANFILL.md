# Dojo scan-tower fill + stained-glass emblems (2026-12-01)

SIM-ONLY. Mock only. Not yet tested on your CYD. No bin was built, uploaded, or flashed. No merge to `fw/`.

Branch: `backup/cyd-dojo-scanfill-2026-12-01` off `backup/cyd-dojo-lag-2026-11-30` @ 1db487f (itself off v1.2.34 b060263).

Mobandy (7:56 AM ET, t1995u): "Ok could we make the towers their same color but remake them like the scan tower towers."
Clarification (7:57 AM ET, t1997u): "Like a glass art image on the tower" — each device emoji logo is a stained-glass / glass-art panel set into the tower face, translucent (tower and rain show through), with a light glass sheen / edge highlight, in the pillar's same colors. Not a solid opaque plate.

## What changed (Dojo only)

Files: `src/live/lv_morpheus_v13.h`, `src/live/botpheus/mo_mix.inc`. `lv_radar.h` and every other screen were not touched. Behind `MO_DOJO_SCANFILL` (on in this mock).

1. **Pillar front fill reuses the real scan-tower path.** `mo11_ink` now feeds `lv_scene_radar`'s existing `b_blend(face, fa)` / `b_line(edge)` pass the pillar's `MO_EMB_COL[i]` (signal-brightened accent edge). `mo11_body_rows` returns false so that pass is no longer skipped. The opaque enamel front fill in `mo11_tower_fx` (`MO_BODY == 5` per-column gradient) is not painted.

2. **Stained-glass emblems.** The solid `0x14100c` plate and the opaque `mo_emb_draw` blit are skipped. `mo_emb_glass` draws the same vector emblem as a recessed 1 px lip, dark lead came from the halo, and translucent body/detail panes in `MO_EMB_COL` / `MO_EMB_DET` (left-lit, diagonal sheen, rim highlight). Alpha is capped at 220/256 so the tower fill and rain show through. Never a filled opaque plate.

3. **Unchanged, on purpose.** Tower heights, depths, RSSI tables, and camera sway are not overridden. Caps, side faces, LED well, scrolling file lists, rims, folders, rain, horizon, pad, strip, and banner stay on the same draw path as 1db487f.

GIBSON and other non-Dojo screens: 0 px vs 1db487f (see Gates).

## Color match (looked at every still)

Idle and theme-5 idle: the ten pillars keep the same per-device hues as the locked enamel Dojo (lime, magenta, mint, blue, gold, etc. from `MO_EMB_COL`). Because the front is now the scan-tower translucent fill (`fa = 4/8`) over the parchment floor, the faces read glassier and a step lighter than the old opaque enamel, and the floor grid / green rain show through the body. Hues match closely; saturation is not a 1:1 enamel match — that is the scan-tower fill on a light room, not a palette error. Caps and sides still use the darker enamel mixes, so the 3D edges stay rich.

Open / folder-open (META close-up): the big face is the same mint (`0x26ffc9`) as enamel META, but as tinted glass, so it is paler than the locked solid green. The Ray-Ban glasses logo is readable as a stained-glass panel (dark came, glass panes, sheen) set into that face; the file list, LED well, folders, pad, and typist are the locked layout. Grid and rain show through the glass and through the logo. Theme-5 typist / pad / banner chrome matches the lag theme-5 stills (ticker scroll position differs by frame time only).

## Renders (portrait 240×320, one screen per file; `@3x` is nearest-neighbor)

All under `docs/v1.2.34/dojo-scanfill-renders/`. Looked at every PNG before this report.

| file | clip / frame | sha256 | bytes |
|---|---|---|---:|
| `dojo_idle.png` | dj_gate idle, frame 30 | a18e84470f52c5e20e5b920b0fa7a7fcc0c4867f8bb44c6bd427c6c42e302e51 | 19089 |
| `dojo_idle@3x.png` | same, 720×960 | a6325b64a0e1a2816a3721f1b00d38a40538dd3b390e8bc3b2294859c62c7ba7 | 30196 |
| `dojo_open.png` | dj_gate open, frame 20 (close-up, folders not yet landed) | 4538464f09d0d0b46b28c2a8102e80c045fefa2abff591118ad1c22c578d0325 | 18621 |
| `dojo_open@3x.png` | same | 61904ee4874d132d206389f62f0c696113b29284eccd6c6d6364a8b625b96e4d | 29111 |
| `dojo_drop.png` | dj_gate drop, frame 40 (folder open) | 62cc7b60f657b276a0e54f46b8ce4f08ea6af3fa8ae740667b1a4b6f6c3146f4 | 19036 |
| `dojo_drop@3x.png` | same | 2e4de55cc26af6c5a29195595fa2d8e574456bd9b4242d6081df91b36fca79c7 | 28947 |
| `dojo_th5_idle.png` | theme 5 from a clean Dojo idle (not dj_gate's post-close clip) | a684f356d0d913d83f243038e6345a9560e32dbba72893f86b67df2622fe156a | 18748 |
| `dojo_th5_idle@3x.png` | same | b678d13d8ce43180826f6ce373ef87646a5f920381e0c0735fceb80638a5b54b | 29614 |

## Gates (host sim, v1.2.34 flags in `docs/v1.2.34/gate/sim_build_flags_fw.txt`)

Vs 1db487f `sim_new`, same scripts, RGB888 dumps:

- GIBSON idle, 10 frames: **identical** (2,304,000 bytes).
- Home page 0, 10 frames: **identical**.
- `pg_screens.txt` except the Dojo dump (pager 0–3, GIBSON scan, GIBSON selected deck, DOWNLOAD intro, DOWNLOAD play): **8/8 identical**.
- GIBSON × 35 themes × 3 frames: **35/35 identical**.

Dojo frames differ, as intended (new fill + glass emblems). Sim-only; a sim pass is not a board pass.

## Timing (host sim estimate, not board)

Device model: host thread-CPU × `SIM_DEV_K=120.7` + 40 MHz SPI, DMA overlap, same as the lag write-up. Three interleaved 1db487f / scanfill runs of `dj_dev.txt` on this host (skip frame 0). Ranges are min–max of the three run averages. A mock is not a bin; a sim pass is not a board pass.

The published 1db487f column is from the lag report (idle 45.8, open 59.6, drop 98.0, fold 99.6, close 97.2). Today's same-host 1db487f re-run is a fairer delta; that host load is a few ms different from the Nov 30 session.

| clip | 1db487f published | 1db487f this host (3-run mean) | scanfill this host (3-run mean) | vs published | vs this-host 1db487f |
|---|---:|---:|---:|---:|---:|
| idle | 45.8 | 49.71 | 51.33 | +5.5 | +1.6 |
| open | 59.6 | 79.24 | 59.02 | −0.6 | −20.2 |
| drop | 98.0 | 116.71 | 107.44 | +9.4 | −9.3 |
| fold | 99.6 | 108.05 | 99.13 | −0.5 | −8.9 |
| close | 97.2 | 106.13 | 93.68 | −3.5 | −12.5 |

Idle is a wash / slightly slower (the scan-tower `b_blend` now runs on every front row that enamel used to overpaint, and the glass logo is extra work; SPI is still ~23 ms of the idle frame). Close-up clips (open / drop / fold / close) are faster on this host than today's enamel baseline, with fewer >100 ms frames (open 3.7 vs 16.7, drop 21.3 vs 37.3, fold 7.7 vs 25.3, close 3.7 vs 28.7; means of 3). Run-to-run spread is wide, especially on drop. These are estimates, not board milliseconds.

## Caveats

- Mock only. Nothing goes to the SD or the board until Mobandy says so.
- Small far pillars: the glass logos are readable on the near towers (skull, glasses, gold mark) and fainter on the far/narrow ones; lead came is what carries them at 5–10 px.
- The close-up META face will look paler than locked enamel because `0x26ffc9` at `fa=4` over parchment is tinted glass, not solid lacquer.
