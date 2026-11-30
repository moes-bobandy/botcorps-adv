# MOCK ONLY — MOGOTCHIbot AWAKE UI variants (2026-11-29)

Not in any bin, not on the SD, not flashed. Sim-only, not yet tested on the CYD.

Base: v1.2.32 (`ceae9db`). Tree `/workspace/cyd-mogo-awake-wt`, branch `backup/cyd-mogo-awake-ui-2026-11-29` (never merge to `fw/*`).
Real C++ renderer (`sim_live`), firmware flags plus `-DLV_MG_SAMPLE=1`. Pick a look with `SIM_MOG_UI=A|B|C|S|D|E|F`.

On the home screen he sits still with a terminal readout (still S). Tapping him goes to the awake screen. A/B/C are three banner+control looks for that awake screen. D and E are two more awake-screen banner looks (Tamagotchi-styled), still in the same ticker strip. The locked pet is unchanged: same chip-plate, FED UP / NEED SCAN / CAUGHT HS / RE-HATCH ME, HUN+HS meters, theme-following colors, no baby-blue plate. A/B/C keep the centered 5x7-x2 scoreboard pop (no scrolling text). D/E override no-scroll for the banner phrase only: the font pops in, then slides across the banner and exits.

## A / B / C / S

Only the banner chrome and the four controls (SCAN / STATS / HATCH / LOG) change:

- **A terminal** — RADARbot termlist look from `52b232e` (`lv_pager_radar.h`): typist plate, 5x7 GLCD, CRT odd-scanline, selected row `>` in terminal green `#00FF41`.
- **B chip panel** — GIBSON scan-board chip panel (`lv_rd_panel_buttons` in `lv_radar.h`): 1 px colored frame, black fill, 3x5 label; selected = dim fill + white text. Palette: SCAN cyan, STATS grey, HATCH magenta, LOG lime.
- **C home chip frames** — locked home portrait board (variant O) chips via `drawBotChipK` at k16=6 (32×45, fits the typist well): gold meander header, silk body, side/bottom gold pins, metallic faces (`e_gold_face` SCAN, `e_silver_face` STATS, `hb_gib_face` + variant O cream ramp HATCH, `cb_face` in the live theme LOG). The selected chip holds a white+accent ring on the still (the locked painter only flashes that ring for 200 ms).
- **S still home** — pet frozen (no rain, no breath cycle, no blink), terminal readout (`> MOGOTCHIBOT`, HUN/HS/L, `TAP TO WAKE`). The banner is the exact standard home ticker every other home pager page uses (cloned by leaving `lv_scene_ticker` in place, not redrawn). The special A–F banners appear only after tap, on the awake screen. The frozen pet is full brightness (held peak lift + expanded source luma), not a greyed-out freeze — at least as bright as CONTROLbot on its home page.

- **F ctrl A + banner E** (Mobandy pick) — A's termlist controls verbatim (52b232e: rows, selected `> SCAN` in terminal green) plus E's Tamagotchi LCD banner verbatim (HUN hearts, DIS bar, pop-slide-exit). No new styling. The banner still carries E's in-strip mark so it stays 0 px vs E.

## D / E — Tamagotchi banners (same strip)

D and E stay a banner in `LV_R_TICK {1,1,238,23}`. They are not a mini device and they do not replace the typist controls. Flavor is the LCD text behavior plus P1 styling accents. House 5x7 / 3x5 only (LCD-dot cells, no new typeface). Controls stay the locked typist chips (the current awake base); SCAN is selected on the stills. Phrase cycle: blank 0–120 ms, dim pop-in 120–240 ms, hold 240–1000 ms, slide right and exit 1000–1900 ms, short rest, loop (period 2100 ms). Stills are taken mid-hold at t=9900 (FED UP readable, centered). Each variant also has a short portrait `@3x` MP4 of one appear-slide-exit cycle plus the next pop.

Styling is from researched original (1996) P1 imagery, not from memory:

- 32×16 monochrome LCD, printed icon rows above and below the well, cracked eggshell bezel.
- Top icons L→R: Food (fork and knife), Light (bulb), Play (bat and ball), Medicine (syringe). Bottom: Duck, Meter/scale, Discipline, plus Attention (happy/sad faces, not selectable).
- Hungry / Happy meters are 4 hearts (filled vs empty outline) in 25% steps. Discipline is a 0/25/50/75/100 bar.
- P1 faceplate: yellow icon row, pale olive LCD with the printed card (checker / ripple) showing through; LCD pixels are dark on that light well.

References used (fetched and inspected):

- https://cctp506m.github.io/tamagotchi/architecture/ — official-style P1 faceplate (`tama-sm.png`) and icon diagram (`tamagotchi-diagram.png`) showing the eight icons in order.
- https://www.thaao.net/tama/p1/?p=guide — P1 care guide (icon order, meter screens).
- https://buy-tamagotchis.com/tamagotchi-p1-p2-guide/ — P1 vs P2 printed backgrounds (P1 yellow icon row / blue-pink checker; P2 pink icon row).
- https://jennystroom.nl/powerup/2020/06/20/tamagotchi-gen1-virtual-pet/ — gen-1 LCD and icon-row notes.
- Wikimedia Commons device photos: `Tamagotchi_(9174345467).jpg`, `Gele_tamagotchi,_objectnr_78041.JPG` (egg bezel, LCD well).

Takes:

- **D Tamagotchi A** — P1 yellow icon-row (Food cursor-inverted when FED UP, Attention faces at the right) over a warm olive checker LCD well and a gold eggshell frame. Dark LCD-dot 5x7-x2 phrase pops, then slides off the right of the well.
- **E Tamagotchi B** — cooler grey-green monochrome LCD (scanline grain, no printed yellow row): HUN + 4 hearts on the left, DIS bar (lvl 3 = 75%) on the right, same pop-slide-exit in the middle well. Hearts and the bar stay put while the phrase moves.

## Stills and scripts

Stills are VAPOR GRID (theme 22) at FED UP, with SCAN selected on A/B/C/D/E so the selected-control treatment is visible. Small A/B/C/S/D/E labels sit in the banner.

Still script (`sim_script.txt`): `tick 300; motion 1; theme 22; page 6; tickto 9900; dump shot`.
Video script (`sim_script_de_video.txt`): same setup, then `tickto 11130; recstart cycle; tickto 13630; recstop` (one 2100 ms cycle after the page slide has settled, plus the next pop).

Files: `A_terminal`, `B_chip_panel`, `C_home_chip_frames`, `S_still_home`, `D_tamagotchi_a`, `E_tamagotchi_b`, `F_ctrlA_bannerE` (`@1x` + `@3x` PNG); `D_tamagotchi_a@3x.mp4`, `E_tamagotchi_b@3x.mp4`, `F_ctrlA_bannerE@3x.mp4`; `LOGbot_home_before` / `LOGbot_home_after` (`@1x` + `@3x`); `sim_script.txt`, `sim_script_de_video.txt`, `GATE.txt`, `SHA256SUMS`.

A–E stills and the D/E videos were re-rendered with the brighter pet face (banner and typist 0 px vs the previous stills). LOGbot home brightness is a face-only lift on the oil-slick chip; everything outside that chip is 0 px vs the ceae9db look (before still).
