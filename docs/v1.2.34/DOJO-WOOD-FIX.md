# Dojo wood fix: close-up tower stays glass (2026-12-01)

SIM-ONLY. Mock only. Not yet tested on your CYD. No bin was built, uploaded, or flashed. No merge to `fw/`.

Branch: `backup/cyd-dojo-scanfill-2026-12-01`. Parent: `d82fc57` (translucent-wood pad + sheet). This document lands in the same commit as the fix.

Mobandy (t2038u): the wood restyle bled onto the opened / pulled-up close-up tower and turned it brown. Wrong. The close-up tower must keep its real device glass color (as in `dojo_airtag_open` before wood). Only the bottom control pad stays wood. The action-sheet panel may keep a subtle wood if readable, but it must not recolor the tower itself.

## What was wrong, and the fix

The pad wood wash never touched y ≤ 246. Pixel compare of the open-pillar field against `docs/v1.2.34/dojo-folder-spoof-renders/dojo_airtag_open.png` at `d82fc57` is already 0 px above the pad. The brown tower was the spoof sheet: its fill was a translucent wood blend over the already-drawn glass face (alpha 200 undercoat + grain), so the pulled-up AIR TAG pillar read as a brown wooden tower (file list and emblem ghosted through the grain).

Fix (Dojo only, `src/live/botpheus/mo_mix.inc`): the action sheet is an **opaque** wood card in front of the tower. A solid timber base (alpha 256) covers those pixels first; grain is then applied onto that plate only. The close-up glass face around the card is not blended or recolored. Pad wood is unchanged. Glass towers, folders, search, banner, and other chrome stay on the same path.

## Renders (portrait 240×320, one screen per file; `@3x` is nearest-neighbor)

All under `docs/v1.2.34/dojo-wood-fix-renders/`. Looked at every PNG (1× and @3x) before this report.

| file | clip | sha256 | bytes |
|---|---|---|---:|
| `dojo_woodfix_open.png` | AIR TAG open, glass tower + wood pad | 1ba1c12be5aa20d94afcebb95b04391b1169eeb2b009e15918343ebf8d0e0b5b | 27292 |
| `dojo_woodfix_open@3x.png` | same, 720×960 | 098f42f94869aa62a74f829a5d747c927666d242630f51090acd08153ae74f35 | 41096 |
| `dojo_woodfix_sheet.png` | spoof sheet as an opaque wood card; glass side still visible | d8d743598fdb13350b23343eaba215601acbf0fcd3e86c883e4d1252c962d4fc | 39874 |
| `dojo_woodfix_sheet@3x.png` | same | fd0e8a9c8acfd1ff967e5d809e8d0e7b83aa3740caf642a2e95ee06ae90fd733 | 59816 |

Open-pillar field (y ≤ 246) is pixel-identical to pre-wood `dojo_airtag_open.png`; only the pad rows 247–319 differ (wood plate). The mint/cyan AIR TAG glass face, emblem, file list, and teal side are back. On the spoof still, the card is a separate wood panel; the tower’s teal glass side remains between the card and the folders, not stained brown. Options stay readable.

## Gates (host sim, v1.2.34 flags in `docs/v1.2.34/gate/sim_build_flags_fw.txt`)

Vs 1db487f `sim_new`, same scripts, RGB888 dumps:

- GIBSON idle, 10 frames: **identical** (2,304,000 bytes).
- Home page 0, 10 frames: **identical** (2,304,000 bytes).
- `tools/livescan/scripts/pg_screens.txt` except the Dojo dump: **8/8 identical**.
- GIBSON × 35 themes × 3 frames: **35/35 identical**.

The Dojo dump differs, as intended. Sim-only; a sim pass is not a board pass.

## Caveats

- Mock only. Nothing goes to the SD or the board until Mobandy says so.
- The sheet still occupies the same left-field rect as before; it no longer tints the glass pixels it covers. The visible tower around the card stays the device glass color.
