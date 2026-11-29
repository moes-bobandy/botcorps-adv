# MOCK ONLY — MOGOTCHIbot AWAKE UI variants (2026-11-29)

Not in any bin, not on the SD, not flashed. Sim-only, not yet tested on the CYD.

Base: v1.2.32 (`ceae9db`). Tree `/workspace/cyd-mogo-awake-wt`, branch `backup/cyd-mogo-awake-ui-2026-11-29` (never merge to `fw/*`).
Real C++ renderer (`sim_live`), firmware flags plus `-DLV_MG_SAMPLE=1`. Pick a look with `SIM_MOG_UI=A|B|C|S`.

On the home screen he sits still with a terminal readout (still S). Tapping him goes to the awake screen. These stills are the three banner+control looks for that awake screen. The locked pet is unchanged: same chip-plate, FED UP / NEED SCAN / CAUGHT HS / RE-HATCH ME, HUN+HS meters, centered 5x7-x2 scoreboard pop (no scrolling text), theme-following colors, no baby-blue plate.

Only the banner chrome and the four controls (SCAN / STATS / HATCH / LOG) change:

- **A terminal** — RADARbot termlist look from `52b232e` (`lv_pager_radar.h`): typist plate, 5x7 GLCD, CRT odd-scanline, selected row `>` in terminal green `#00FF41`.
- **B chip panel** — GIBSON scan-board chip panel (`lv_rd_panel_buttons` in `lv_radar.h`): 1 px colored frame, black fill, 3x5 label; selected = dim fill + white text. Palette: SCAN cyan, STATS grey, HATCH magenta, LOG lime.
- **C home chip frames** — locked home portrait board (variant O) chips via `drawBotChipK` at k16=6 (32×45, fits the typist well): gold meander header, silk body, side/bottom gold pins, metallic faces (`e_gold_face` SCAN, `e_silver_face` STATS, `hb_gib_face` + variant O cream ramp HATCH, `cb_face` in the live theme LOG). The selected chip holds a white+accent ring on the still (the locked painter only flashes that ring for 200 ms).
- **S still home** (included, it was cheap) — pet frozen (no rain, no breath, no blink), terminal readout (`> MOGOTCHIBOT`, HUN/HS/L, `TAP TO WAKE`).

Stills are VAPOR GRID (theme 22) at FED UP, with SCAN selected on A/B/C so the selected-control treatment is visible. Small A/B/C/S labels sit in the banner.

Files: `A_terminal`, `B_chip_panel`, `C_home_chip_frames`, `S_still_home` (`@1x` + `@3x`), `sim_script.txt`, `GATE.txt`, `SHA256SUMS`.
