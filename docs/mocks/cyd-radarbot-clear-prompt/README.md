# MOCK ONLY — RADARbot clearer scanner + prompt (2026-11-30)

Not in any bin, not on the SD, not flashed. Sim-only, not yet tested on the CYD.

Base: v1.2.33 (`0bbddcc` code, docs tip `a4e616c` on `fw/cyd-v1.2.33-2026-11-29`).
Tree `/workspace/cyd-radarbot-clear-wt`, branch `backup/cyd-radarbot-clear-prompt-2026-11-30` (never merge to `fw/*`).
Real C++ renderer (`sim_live`) with `-DLV_MOCK_RADAR_CLEAR=1 -DLV_RS_SAMPLE=1`. Stock path is unchanged when the flag is 0.

Mobandy (2026-11-30 10:05 AM ET): clear the radar scanner up for better definition, and add a prompt like MOGOTCHIbot so you can pull up the list or change the look of the radar. "Like before but way way better, try your hardest, give a couple mocks."

## What changed (subscreen only)

The home page is pixel-identical to v1.2.33 (0 px at theme 22). The board, pins, banner, coil and typist chrome stay. Only the 110×110 radar face `(65,88)-(174,197)` and the typist plate `(45,220)-(196,290)` change.

- No code rain on the radar face (earlier rain-on-radar clutter is gone).
- Crisper 1 px range rings (2 px outer ring on B), 10°/30°/90° compass ticks, a sharp crosshair with a centre gap, a thin bright sweep plus a short tight trail.
- Readable blips: opaque cores, thin rings, selected ping still glows terminal green `#00FF41`. 3x5 labels (selected + nearest on A/C; B also labels the next strongest). C uses square (Wi-Fi) and diamond (BLE) marks, plus BRG of the selection and N/E/S/W.
- Sample figures are tagged `EX.DATA`. Terminal / HUD ink follows the live theme accent (`C17_LEAD` / `TAG` / `BODY` / `MID`).

## Prompt (cloned from MOGOTCHIbot F / control-A)

Same typist plate, 5x7 GLCD, CRT odd-scanline, selected row `>` in terminal green. Same interaction:

- Tap the typist (or the face) on the radar view, or the RIGHT pin strip, to open the prompt.
- RIGHT pin strip steps the selection (top half up, bottom half down, 280 ms guard).
- Tap a row to select it and act: **PING LIST** opens the existing ping termlist (unchanged row law, green selected ping); **RADAR STYLE** cycles CLASSIC / SONAR / GRID.
- LEFT pin strip is Back one level (list → prompt → radar → home).

## Variations (pick one)

- **A CLEAR PPI** — airy classic plan-position indicator. Default style CLASSIC. Tight trail, labels only on the selected and nearest blips, variant mark `A`.
- **B SONAR WELL** — deeper well, stronger rings, range numerals, pulse-first. Default style SONAR. Expanding pulse plus residual rings; more labels. Variant mark `B`, cardinal `N`.
- **C SCOPE GRID** — instrument / grid scope. Default style GRID. Square grid, N/E/S/W, IFF blip marks, `BRG` readout. Variant mark `C`.

RADAR STYLE works in every variation (the scan method changes; A/B/C chrome stays). Default after stills match that variation's default style (`A_after_radar` == `A_style_classic`, and so on).

## Stills and scripts

VAPOR GRID (theme 22), SAMPLE art, CAFE-5G selected so the green glow is visible. Still script: `tick 300; motion 1; theme 22; page 7; tick 40; tap 120 140; tickto 14000; dump shot` (enter at t=10200). Video script: same enter, `recstart` at t=12000, typist tap opens the prompt, RIGHT pin steps to RADAR STYLE, two style cycles, pin back to PING LIST, tap opens the list, `recstop` at t=18000 (~6.7 s, 202 frames @ 30 fps).

Env: `SIM_RADAR_UI=A|B|C`, `SIM_RADAR_STYLE=0|1|2`, `SIM_RADAR_VIEW=0|1|2` (radar / prompt / list), `SIM_RADAR_MENU=0|1`, `SIM_RADAR_SEL=<id>`.

Files: `00_before_radar`, `A|B|C_after_radar`, `A|B|C_prompt`, `A|B|C_style_classic|sonar|grid`, `A|B|C_pinglist` (`@1x` + `@3x` PNG); `A|B|C_interact@3x.mp4`; `sim_script_still.txt`, `sim_script_video.txt`, `sim_script_home.txt`; `mock_patch.diff`; `GATE.txt`; `SHA256SUMS`.

## D — SONARbot (full square grid + sonar pulse)

Mobandy 2026-11-30 10:32–10:36 AM ET: "full grid without radar circles," then "make the radar screen have the sonar," then rename RADARbot to SONARbot in this mock.

D is C's scope grid taken edge to edge across the whole 110×110 face: square grid, no static range rings, no circular bezel or compass ticks. N/E/S/W, BRG, Wi-Fi square / BLE diamond marks, selected + nearest labels, and the header/footer readouts stay. The scan is B's expanding sonar pulse (leading ring, residuals, wash, blips lighting as it passes), growing out from the centre across the grid and into the corners — a moving ping, not a static circle.

On D every visible name is SONARbot: home typist `> SONARbot` (same length as `> RADARbot`, only those glyphs move; 0 px elsewhere), sub readout `> SONARbot  D`, prompt header `SONARbot  GRID`. A/B/C stills and names are unchanged. Firmware path is untouched (`LV_MOCK_RADAR_CLEAR` is 0 in stock).

Default style is GRID, and on D that style *is* this look (sonar is always on; no rotating PPI sweep). Prompt is the same F/control-A list: PING LIST / RADAR STYLE.

Files added: `D_after_radar`, `D_prompt`, `D_home` (`@1x`+`@3x` PNG), `D_interact@3x.mp4` (~5.4 s, one full 2.2 s pulse then prompt then ping list), `sim_script_video_D.txt`, `GATE_D.txt`.
