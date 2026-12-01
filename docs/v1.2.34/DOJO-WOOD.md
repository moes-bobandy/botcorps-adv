# Dojo translucent-wood pad + action sheet (2026-12-01)

SIM-ONLY. Mock only. Not yet tested on your CYD. No bin was built, uploaded, or flashed. No merge to `fw/`.

Branch: `backup/cyd-dojo-scanfill-2026-12-01` off `backup/cyd-dojo-lag-2026-11-30` @ 1db487f (itself off v1.2.34 b060263). Parent of this mock: `1c5e1ff` (folder spoof + selectable options). This document lands in the same commit as the wood restyle.

Mobandy (t2032u / t2033u, “Because everything is white” / “Could be a transparent wood and dojo look”): the Dojo control panel / bottom control pad and the folder action sheets read too white. Restyle them to translucent wood — warm wood color + grain, semi-transparent so the scene behind shows through faintly — instead of the solid white / parchment invert.

## What changed (Dojo only)

Files: `src/live/lv_morpheus_v13.h`, `src/live/botpheus/mo_mix.inc`. `lv_radar.h` and every other screen were not touched. Behind `MO_DOJO_WOOD` (on in this mock). Glass towers, folders, spoof options, typist words, and all other chrome stay on the same draw path; only the pad plate and the action-sheet background fill are restyled.

1. **Bottom control pad.** The white HSL inversion (`mo_inv` over a black fill) is gone. The pad rect first lays a parchment undercoat and a few floor-grid seams (the Dojo floor continuing under the console), then `mo_wood_fill` blends a warm oak/walnut grain at alpha 176 so that undercoat shows through faintly. Controls (octagon, SPEED, A / B, typist plaque) are drawn in their natural dark-on-wood colours, not inverted to white. Cream typist text stays readable on the dark plaque.

2. **Action-sheet background.** The solid look-tinted card body (including the near-white paper look) is replaced by a dark timber undercoat (alpha 200) plus the same wood grain (alpha 200, denser header). The close-up glass tower already in the band remains a faint tint / grain shadow, not a busy overlay. Title, options, highlight bar, and “NOT LIVE RADIO” stay on top, opaque and readable.

3. **Hidden under-strip panels.** `mo_panel` and `mo_terminal` are not drawn when the strip owns y 247–319, so their parchment / charcoal text cannot ghost through the translucent plate. They were already fully covered by the old inverted strip.

GIBSON and other non-Dojo screens: 0 px vs 1db487f (see Gates).

## Renders (portrait 240×320, one screen per file; `@3x` is nearest-neighbor)

All under `docs/v1.2.34/dojo-wood-renders/`. Looked at every PNG (1× and @3x) before this report.

| file | clip | sha256 | bytes |
|---|---|---|---:|
| `dojo_wood_idle.png` | Dojo idle, wood control pad | cc11dc0342b5720237483f48a2c721d3a09ca9c52567f631c7ced1a7f44cff7f | 27566 |
| `dojo_wood_idle@3x.png` | same, 720×960 | 4bf8d28e65755d7cc9c8e71e999fc0e3dfd719a72c31d6f80ec756e2093bef73 | 41838 |
| `dojo_wood_sheet.png` | AIR TAG spoof sheet, wood card + wood pad | 04f8d10d4281754249705b04f68a411cea2fba17a85c36da61af60e1b612fdbd | 46457 |
| `dojo_wood_sheet@3x.png` | same | b5523db7536a19d036565bb92df419f8513fb2ee88ff52608ea6020f4127415e | 68822 |

Look notes: idle pad is a warm grain plate with faint floor seams, not a white invert; L/R PICK PILLAR, A OPEN / B BACK, SPEED 1X, and the arcade buttons stay readable. The spoof sheet is the same options UI on a wood card; a slight mint tint and a vertical grain shadow are the close-up glass tower showing through, not leftover white parchment. Folders, search, banner, and glass pillar (outside the card) are the locked spoof layout.

## Gates (host sim, v1.2.34 flags in `docs/v1.2.34/gate/sim_build_flags_fw.txt`)

Vs 1db487f `sim_new`, same scripts, RGB888 dumps:

- GIBSON idle, 10 frames: **identical** (2,304,000 bytes).
- Home page 0, 10 frames: **identical** (2,304,000 bytes).
- `tools/livescan/scripts/pg_screens.txt` except the Dojo dump (pager 0–3, GIBSON scan, GIBSON selected deck, DOWNLOAD intro, DOWNLOAD play): **8/8 identical**.
- GIBSON × 35 themes × 3 frames: **35/35 identical**.

The Dojo dump in `pg_screens.txt` differs, as intended (scanfill + spoof + this wood plate). Sim-only; a sim pass is not a board pass.

## Timing (host sim estimate, not board)

Device model: host thread-CPU × `SIM_DEV_K=120.7` + 40 MHz SPI, DMA overlap, same as the lag / scanfill write-ups. Two interleaved runs of `dj_dev.txt` on this host, skip frame 0: this wood sim vs the parent `1c5e1ff` spoof sim (`sim_spoof`). A mock is not a bin; a sim pass is not a board pass. Run-to-run spread is wide on this host (the spoof idle mean moved 70.16 → 49.07 between the two runs).

| clip | 1c5e1ff this host (2-run mean) | wood this host (2-run mean) | delta |
|---|---:|---:|---:|
| idle | 59.61 | 67.55 | +7.93 |
| open | 71.19 | 67.80 | −3.40 |
| drop | 89.93 | 108.61 | +18.68 |
| fold | 99.01 | 142.76 | +43.75 |
| close | 95.45 | 145.10 | +49.65 |

Idle is a little slower (wood grain wash of the pad every frame instead of the inverted memo fill). Open is a wash. Drop / fold / close are slower on this host: fold is the opened spoof sheet (wood undercoat + grain over the 84×188 card on top of the pad wash). These are estimates, not board milliseconds.

## Caveats

- Mock only. Nothing goes to the SD or the board until Mobandy says so.
- The main Dojo floor is still the locked white / brown-grid construct (`LV_MO_BG=1`). This mock restyles only the pad plate and the action-sheet fill, not the room.
- Sheet translucency is kept faint on purpose so option text stays readable; a first lower-alpha pass let the tower file list fight the type, and was tightened before these stills.
- Timing above is a 2-run host estimate with wide spread, not a board pass.
