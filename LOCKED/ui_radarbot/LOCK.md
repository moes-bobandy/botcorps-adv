# LOCKED: ui_radarbot (RADARbot pager page + radar subscreen)

- **Locked:** 2026-11-29 12:44 PM ET. Mobandy said "Lock radar bot in".
- **Source:** `8d2d8b23655df35877b0a8d176686a9d355380f3` on `backup/cyd-radarbot-mock-2026-11-28` (botcorps-adv worktree `/workspace/cyd-mock-radarbot`), renders from `/workspace/out/cyd-radarbot-mock/` (byte-identical to `docs/mocks/radarbot-2026-11-28/` in that commit). Base firmware look is v1.2.31 `bcd9c72`.
- **This is a mock only.** Not in any bin, not on the SD, not flashed, not merged to `fw/*`. Flag `LV_MOCK_RADARBOT` defaults to 0 (locked screens stay 0 px with the flag off).

## What is locked
- Main pager page: flat Blaze Pink #FF1F8E face, purple code rain, typed "> RADARbot" panel.
- Subscreen: mode chips RADAR / FIND / LIST / TRACK in the lower panel (LOGbot-style chip row). The centre square (65,88)-(174,197) never moves or resizes.
- Sweep beam, range rings and blips follow the live Color UI accent (`lv_theme_at`), multi-colour themes too (PRISM). Purple rain stays.
- Top banner and back-arrow slot follow the same Color UI tint as the home pager (`LV_BANNER_BACK_RS`, `lv_rs_banner_back_draw`); VAPOR / AMBER / ACID / PRISM proven.
- Stills: `stills/radarbot_{1_main,2_sweep,2_sweep_amber,2_sweep_acid,2_sweep_prism,3_finder,4_nearest,5_track}@{1x,3x}.png`.
- Clip: `radarbot_modes@3x.mp4` sha256 `bae48a8c1a5bbdd26e6f602a31946d9b7d1b225ec7d9c0823bd7fdc541f82ff1` (modes on VAPOR GRID, then the sweep on AMBER CRT, ACID GRID, PRISM). Script `sim_script.txt`, patch `mock_patch.diff`.

## Rules
- Never change this lock; only add.
- Do not treat a simulator pass as a board pass. No SD upload, flash, or merge without Mobandy's word for that exact step.
