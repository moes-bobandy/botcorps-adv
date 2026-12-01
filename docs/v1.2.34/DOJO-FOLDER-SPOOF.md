# Dojo folder spoof actions + selectable options (2026-12-01)

SIM-ONLY. Mock only. Not yet tested on your CYD. No bin was built, uploaded, or flashed. No merge to `fw/`. This is not live radio.

Branch: `backup/cyd-dojo-scanfill-2026-12-01` off `backup/cyd-dojo-lag-2026-11-30` @ 1db487f (itself off v1.2.34 b060263). Parent of this mock: `fef75d7` (scan-tower fill + stained-glass emblems). This document lands in the same commit as the folder-spoof mock.

Mobandy (t2009u / t2010u): mock the three folders on an opened pillar as per-device spoof actions. (1) SPOOF BROADCAST — emit as that device so other scanners pick you up as it. (2) CLONE & MULTIPLY — throw out many copies so the area floods with fakes. (3) IMPERSONATE PAIR — mimic its pairing/beacon so a phone thinks it’s the real tag. Tailored to that pillar’s device type. A tap shows what the action does. UI mocks only.

Steering (t2027u / t2028u): inside a Dojo subscreen the prompts/options must be selectable. The right pin strip scrolls through the options (highlight moves). Tapping the control/pad screen (A OPEN) selects the highlighted one.

Example device in the stills: AIR TAG (pillar 5/10). AIR TAG was chosen because IMPERSONATE PAIR is a tag story.

## What changed (Dojo only)

Files: `src/live/lv_morpheus_v13.h`, `src/live/botpheus/mo_mix.inc`. `lv_radar.h` and every other screen were not touched. Scan-tower fill and stained-glass emblems from `fef75d7` are unchanged.

1. **Folder labels and instruments.** The three folders on every device keep the locked layout, position, tab (“SCROLL n”), and timber look. Titles are now SPOOF BROADCAST / CLONE & MULTIPLY / IMPERSONATE PAIR. Fact lines and instruments are per-device (AIR TAG: “EMIT AS THIS AIRTAG” / “FLOOD AREA WITH FAKE TAGS” / “PHONE SEES A REAL AIRTAG”; TX/BEACON/SEEN, COPIES + FLOOD badge, PAIRING shield).

2. **Action sheet.** Tapping a landed folder (or cycling onto it with the pad when no sheet is open) opens a left-hand timber card (x 4, y 56, w 84, h 188) over the close-up tower: title, “EX.DATA  MOCK”, 16 px emblem, device name, status pill, three body lines, then a selectable OPTIONS list. Footer “NOT LIVE RADIO”. Tap the same folder again to close the sheet. The open-with-folders-only frame does not draw the sheet.

3. **Selectable options (t2027u / t2028u).** Each sheet has three options:

   | folder | opt 1 | opt 2 | opt 3 |
   |---|---|---|---|
   | SPOOF BROADCAST | START TX | HOLD ID | STOP TX |
   | CLONE & MULTIPLY | ADD COPIES | FLOOD ON | CLEAR FAKES |
   | IMPERSONATE PAIR | START BEACON | HOLD PAIR | STOP BEACON |

   When a folder sheet is open: right pin (`PAD_HIT_R`, id 2) steps the highlight forward; left pin (`PAD_HIT_L`, id 1) steps it backward; A / pad (`PAD_HIT_A`, id 5) selects the highlighted option. A tap on an option row highlights it; a second tap on the already-highlighted row also selects. The typist shows `OPT n/3` while browsing and `SEL n/3` after a confirm. After selection the row is marked, a confirm line appears (e.g. “TX STOPPED  EX.DATA”), and the status pill updates (e.g. TX OFF). Mock state only.

4. **Unchanged, on purpose.** Locked glass-tower look, folder geometry, pad chrome (A still reads OPEN), search, banner, rain, and horizon stay on the same draw path. B BACK still leaves the pillar for the towers. GIBSON and every other non-Dojo screen are untouched.

## Renders (portrait 240×320, one screen per file; `@3x` is nearest-neighbor)

All under `docs/v1.2.34/dojo-folder-spoof-renders/`. Looked at every PNG (1× and @3x) before this report.

| file | clip | sha256 | bytes |
|---|---|---|---:|
| `dojo_airtag_open.png` | AIR TAG close-up, three folders labeled, no sheet | bfffe1d59420f62d030c3fa5bbe55408a9d6efbd9d01bd816c11ef27bb5b237c | 19188 |
| `dojo_airtag_open@3x.png` | same, 720×960 | a72fab91eeda0a32d8039801ce779212bdd87aedc4c0a00ec8f5496e8bdf7e8b | 29437 |
| `dojo_airtag_spoof.png` | folder 1 sheet, START TX highlighted (OPT 1/3) | 1304c9709941903bdc730237f6d7a27ac4b74f3aaa1a8fb5f1e194c33a606fbb | 13493 |
| `dojo_airtag_spoof@3x.png` | same | dd8673d7fb2cb760680d7bbce0e4932f825635cf17f03c8eb4e61fb938cc623b | 20967 |
| `dojo_airtag_clone.png` | folder 2 sheet, ADD COPIES highlighted | 8a53761f3abfc2d59b66a32d2c9cf46c6b0de2c9912fbe4594fb3d789b189bd7 | 13534 |
| `dojo_airtag_clone@3x.png` | same | 5d8344387f5d8c8fd91963c1deec699e7390c0dbfc6ab55dd751e704315586b6 | 21022 |
| `dojo_airtag_impersonate.png` | folder 3 sheet, START BEACON highlighted | 6f0c8781204745bd705d62b647588558645be9e40641006adfee73809e5f4488 | 13477 |
| `dojo_airtag_impersonate@3x.png` | same | 6bd603aca638526ea1510eba1a6f0b83777272ccf4f5339ef0be034304f8094c | 20968 |
| `dojo_airtag_opt_hi.png` | SPOOF sheet after two right-pin steps, STOP TX highlighted (OPT 3/3) | 2339953c4c5adf5d8f9f4e5bf1220c48cb5cc14b80c139d276bee53ffeff31f4 | 12797 |
| `dojo_airtag_opt_hi@3x.png` | same | bdd3bb70575af56b2e5753ecd3b6a86325c510ffb4a1ca1edf7773d04d1f3245 | 20156 |
| `dojo_airtag_opt_sel.png` | same sheet after A / pad confirm, STOP TX selected, TX OFF, “TX STOPPED  EX.DATA” (SEL 3/3) | 7a4747419d8f0fd48e5ab710a747bb3bc802d23c0307f89cc7737b8627f581c2 | 12958 |
| `dojo_airtag_opt_sel@3x.png` | same | aa20f828026aa7c607dc164bbb80786587d9aca13a4476b3795d54483a02a123 | 20286 |

Look notes: open still keeps the glass AIR TAG pillar, file list, and locked folder geometry with the three new labels and instruments. Each action sheet sits in the left field under the search bar, green-frames the open folder, and shows a gold highlight on option 1 by default. Right pin moves that gold bar (STOP TX on `opt_hi`). A confirm marks the row, changes the pill to TX OFF, and writes the confirm line; typist flips from OPT to SEL. “NOT LIVE RADIO” is clear of the options and no longer collides with the widget. The threat banner is a scrolling marquee, so it crops differently from still to still (pre-existing, not a spoof regression).

## Gates (host sim, v1.2.34 flags in `docs/v1.2.34/gate/sim_build_flags_fw.txt`)

Vs 1db487f `sim_new`, same scripts, RGB888 dumps:

- GIBSON idle, 10 frames: **identical** (2,304,000 bytes).
- Home page 0, 10 frames: **identical** (2,304,000 bytes).
- `tools/livescan/scripts/pg_screens.txt` except the Dojo dump (pager 0–3, GIBSON scan, GIBSON selected deck, DOWNLOAD intro, DOWNLOAD play): **8/8 identical**.
- GIBSON × 35 themes × 3 frames: **35/35 identical**.

The Dojo dump in `pg_screens.txt` differs, as intended (scanfill + glass from `fef75d7`, and this mock does not change idle Dojo further). Sim-only; a sim pass is not a board pass.

Interaction proof from the host script (not a board pass): after opening AIR TAG folder 1, `tap 72,290` twice returned `mo-opt-next`, then `tap 215,290` (A) returned `mo-opt-sel`.

## Caveats

- Mock only. UI only. Not live radio. Nothing goes to the SD or the board until Mobandy says so. Not in any bin.
- A mock is not a bin. A sim pass is not a board pass.
- Pad chrome is unchanged: A still says OPEN. When a spoof sheet is open, A / pad selects the highlight instead of cycling folders.
- The 3×5 asterisk on a selected row reads a bit like a small “x”.
- Option and confirm strings are capped at 19 glyphs so they fit the 84 px card. Folder fact lines on the wider folders may be longer.
- Copy counts and status pills are EX.DATA / animated mock values, not a radio.
