# LOCKED: ui_sonarbot (SONARbot D)

- **Locked:** 2026-11-30, 1:40-1:52 PM ET. Mobandy said "Lock SONARbot D and build it in" (widget t1983s7790 / t1983s7793).
- **Source mock:** `backup/cyd-radarbot-clear-prompt-2026-11-30` @ `21f589e`, variant D only.
- **Firmware:** `fw/cyd-v1.2.34-2026-11-30` (env cyd_livescan, `-DLV_MOCK_RADAR_CLEAR=1`). Default `lv_rs_ui = 3`.
- **This lock is in the v1.2.34 firmware path.** Sim stills at SAMPLE=1 are 0 px vs the locked D mocks below. Sim-only, not yet tested on the CYD. No SD upload, flash, or merge without Mobandy's word for that exact step.

## What is locked
- Name SONARbot on the home typist (`> SONARbot`, same length as `> RADARbot`) and on the subscreen readouts.
- Subscreen face `(65,88)-(174,197)`: full square grid edge to edge, no static range rings, no circular bezel or compass ticks. N/E/S/W, BRG, Wi-Fi square / BLE diamond marks, selected + nearest labels, header/footer readouts.
- Scan: B's expanding sonar pulse (leading ring, residuals, wash, blips lighting as it passes) growing out from the centre across the grid and into the corners. A moving ping, not a static circle. Pulse period 2200 ms.
- Prompt (cloned from MOGOTCHIbot F / control-A): typist rows PING LIST / RADAR STYLE, selected row `>` in terminal green. RIGHT pin steps, LEFT pin Back one level. PING LIST opens the existing ping termlist. On D, RADAR STYLE stays on this locked look (full grid + sonar pulse, header `SONARbot  GRID`).
- No code rain on the radar face.
- Stills: `stills/D_{home,after_radar,prompt}@{1x,3x}.png`.
- Clip: `D_interact@3x.mp4` sha256 `340642a689f387ebb5f083756c60dd223ee1a9b67e31c60c177aa84f02388df2`.

## Rules
- Never change this lock; only add.
- Do not edit any other LOCKED/ folder.
- Do not treat a simulator pass as a board pass.
