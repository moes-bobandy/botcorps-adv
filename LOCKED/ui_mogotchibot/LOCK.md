# LOCKED: ui_mogotchibot (MOGOTCHIbot pet page)

- **Locked:** 2026-11-29 12:42 PM ET. Mobandy said "Yes lock that in to mogotchi bot."
- **Source:** `ded8d716dc7bb654b00f83c51528e6c735791cea` on `backup/cyd-mogotchibot-mock-2026-11-29` (botcorps-adv worktree `/workspace/cyd-mock-mogotchibot`), renders from `/workspace/out/cyd-mogotchibot-mock/`. Base firmware look is v1.2.31 `bcd9c72`.
- **This is a mock only.** Not in any bin, not on the SD, not flashed, not merged to `fw/*`. Porting it into firmware needs Mobandy's word. Flag `LV_MOCK_MOGOTCHIBOT` defaults to 0 (locked screens stay 0 px with the flag off).

## What is locked
- The pet is the locked home-board bot in its locked spot: the same 110×110 chip-plate art (blob 2, face window (65,88)–(174,197)). Come-to-life effects are layered on that art (no new face).
- Theme-accent breathing glow (live Color UI, `lv_theme_at`).
- Wi-Fi / scan-driven emotion in the art's own square sockets: well-fed and open when fed, sad droop when there is no scan to eat, energized gleam when a handshake comes in, empty/dark when dead.
- Talkative scoreboard phrases: FED UP, NEED SCAN, CAUGHT HS, RE-HATCH ME.
- HUN + HS meters on the lower plate. Lower chips: SCAN, STATS, HATCH, LOG (locked LOGbot chip rects).
- Banner uses the locked ticker rect {1,1,238,23} and the original diagonal stripe border (`lv_cb_tint_colors`, same treatment as the stock HOME ticker). Dialogue is a centered 5x7-x2 house-font scoreboard line that scan-grid materializes in place and does not scroll. EX.DATA is stamped on the banner, typist, and plate.
- Stills: `stills/mogotchibot_{1_fed,2_hungry,3_feeding,4_dead}@{1x,3x}.png` (@3x is a pixel-exact 3× nearest-neighbor of @1x).
- Clip: `mogotchibot_walkthrough@3x.mp4`, 400 frames, 13.3 s, 30 fps, 720×960 (3x), H.264 yuv420p faststart, sha256 `b62ee34019bedc970716b96e529f3f50e87696d71bac9210a9e1bffea183aa13`. Live sim_live recording (not a PNG slideshow).

## Rules
- Never change this lock; only add.
- Do not treat a simulator pass as a board pass. No build, SD upload, flash, or merge without Mobandy's word for that exact step.
